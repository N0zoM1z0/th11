# Animation texture creation

The four constructors called by DecodeAnimationChunk have complete maintained
source in `AnimationTexture.cpp`. Reviewed bodies are contiguous, with no
embedded tables or external interior references. Default decompilation has
incorrect D3DX prototypes and removes real blocks; the instruction review and
ABI-correct SDK declarations take precedence.

| Function | Complete target span | Current source bytes | State |
| --- | --- | ---: | --- |
| CreateAnimationFileTexture | 0x00453D90..0x00453F73, 484 bytes | 484 | canonical linked-PE exact, 11 bindings |
| CreateAnimationEmbeddedTexture | 0x00453F80..0x0045409E, 287 bytes | 287 | canonical linked-PE exact, 10 bindings |
| CreateAnimationEmptyTexture | 0x004540A0..0x004540E2, 67 bytes | 67 | canonical linked-PE exact, 5 bindings |
| CreateAnimationRenderTarget | 0x004540F0..0x00454134, 69 bytes | 69 | canonical linked-PE exact, 5 bindings |

## Standalone texture lookup

`ReadAnimationFileTexture` (`42B650`, 13 bytes) returns the texture pointer
at the start of the indexed 20-byte entry in the animation file's `+120h`
table. The file and index arrive in ECX and EAX. The entry has no known
caller and matches all four instructions with no address fields.
Cold replay: `.analysis/runtime-late-texture-strict-cold-20261204.log`.

## Format and creation behavior

Independently reviewed target tables at0x00496548/0x00496560 map six indices to
D3D formats UNKNOWN, A8R8G8B8, A1R5G5B5, R5G6B5, R8G8B8 and A4R4G4B4, with
byte counts4,4,2,2,3,2. They remain external data owners, declared in
`AnimationTexture.hpp`; no array/index validation is added. When runtime+200
bit0 is set, the file and embedded constructors remap UNKNOWN/A8R8G8B8 to index5
and R8G8B8 to index3. Empty textures do not perform this remapping.

The file constructor clears flag bit0 before D3DXCreateTextureFromFileInMemoryEx.
It supplies the previously loaded source pointer/size, zero requested width,
height, mip levels and usage, the selected format, MANAGED pool, filter1,
mip-filter0xFFFFFFFF, color-key0 and null image-info/palette outputs. Every
nonzero HRESULT, including positive values, returns-1 without cleanup.

On success it gets surface0 and its description, ignoring both HRESULTs. If
actual dimensions equal the requested dimensions, it adopts the loaded texture
and releases the source surface; X/Y offsets are ignored in this branch. A size
mismatch creates a requested-size texture with levels0, usage0 and MANAGED pool,
gets its surface0, and copies from a source RECT. The rectangle uses signed
X/Y offsets and signed comparisons against actual dimensions; each far edge
is offset+min(requested size, actual size-offset). There is no lower clamp.
Creation, surface and copy results are ignored, including the native null-fault
paths. Source surface, destination surface and temporary texture are released
in that order when non-null, with local pointers then cleared.

File success calls the now-recovered transparent-pixel helper0x004534C0 before
publishing bytesPerPixel; the return is requested width*height*selected byte count,
not the copied rectangle size. Its complete1,427-byte ownership includes the
1,381-byte code body and owned switch tables. It is not a source-buffer free
operation. The real source definition naturally restores the native EAX helper
argument. Its complete 484-byte caller now has a strict proof after the
destination surface is moved into function scope. The complete pixel helper
also now matches; see
[pixel processing](ANIMATION_TRANSPARENT_PIXELS.md#packed-field-reads-close-the-complete-owner).

The embedded constructor reads a16-byte texture header: signed format+6 and
signed width/height+8/+A; pixel data starts at+10. Its zero-origin source and
destination RECT uses these signed source dimensions. Destination creation uses
the caller's dimensions, one level, usage0, selected destination format and
MANAGED pool. A nonzero creation HRESULT returns-1. The later surface acquisition
and D3DXLoadSurfaceFromMemory results are ignored. Source pitch is signed source
width times the original source-format byte count; destination fallback does
not change that source format. The same RECT is passed for source/destination,
filter1 and color-key0. It writes bytesPerPixel before conditionally releasing
the acquired surface, then returns selected bytesPerPixel*requested width*height.
No transparent-pixel pass runs on this path.

Empty creation clears flag bit0, requests one level/usage0/MANAGED pool and
ignores the creation HRESULT. Metadata and byte-accounting arithmetic still
happen after failure. Its ordinary source parameters are width,height,format;
VC9 naturally assigns the target's ESI entry/EDI format/EBX height/stack width.
Render-target creation sets bit0 first, uses runtime backbuffer dimensions and
format, one level, RENDERTARGET usage and DEFAULT pool. Its COM result is ignored;
bytesPerPixel is4 only for X8R8G8B8 and2 otherwise, and it returns0.

## Decoder progress and exact evidence

The new family contains the real chunk decoder and known resource/error helpers.
Its probe calls loading and postloading through their actual relationship: the
decoder has no extra synthetic direct caller. Removing that extra call restores
the native decoder's112-byte frame without stack realignment. Recovering the
real20-byte sprite and eight-byte script record types, restoring per-branch
texture-entry evaluation and the later table reload, and retaining the observed
sprite assignment order reduce the decoder from the former629-byte candidate
to the complete811 bytes with10 unequal diagnostic positions. Replacing
the pointer-increment script loop with indexed `script[i].offset` has
subsequently eliminated all five script-loop entry differences, leaving
**811 bytes with only five non-field sprite setup differences**.
Those remaining five were subsequently eliminated by restoring the
natural fileIndex/texture/textureIndex initialization order. The
decoder now has independent canonical cold linked-PE **811/811
exact** credit with 15 reviewed fields; see ANIMATION_CHUNKS.md.

Bounded alternate source contexts are retained privately: opaque helpers gave
629 bytes; real constructors with an extra decoder caller gave663; restricting
the caller gave667; restoring native table evaluation gave811/171 differences;
typed sprite records gave811/39; texture-first sprite assignment gave811/10.
The pointer-temporary assignment variant returned to39 and was not retained.
No inline bytes, padding, code patches or false ABI declarations were used.

```bash
scripts/repo-python scripts/replay-exact-units.py \
  --unit create-animation-embedded-texture \
  --unit create-animation-empty-texture \
  --unit create-animation-render-target \
  --unit store-animation-sprite
```

The three strict proofs share one cold VC9 /GL family with AnimationTexture.cpp
as primary TU. All423 bytes and all20 independently reviewed linked fields agree
after exhaustive replay. Receipts cover source/header/tool/producer/PE/MAP/PDB
identity and complete public primary-TU code ownership. Runtime member bindings
use the independently reviewed MainRuntime base plus offsets; D3DX thunks and
format tables bind separately. The affected existing149-byte sprite exact unit
was also cold-replayed. Earlier41 exact contexts were not modified or replayed.
The current family additionally includes AnimationTransparentPixels.cpp, and
only its three affected exact constructors were cold-replayed after that
addition. Original TU partition and full native product closure remain open.


## Function-scope destination restores every file-constructor local slot

`CreateAnimationFileTexture` now matches its complete **484-byte,
177-instruction owner and all eleven address fields** under VC9 RTM
`/O2 /Ob1 /Gy /MT /GL`. Move only the destination-surface declaration from
the mismatch branch into function scope beside the source surface. This
restores the native 0x4C-byte frame and every local offset; expressions,
pointer initialization and release order stay the same.

The old branch-scoped destination shared a slot with the cached format-table
pointer, producing a 0x44-byte frame and forty complete byte differences.
Declaring destination first, or declaring all three resource pointers at
function entry, gives the same complete match. Grouping source/destination
or created/destination into real pairs restores the frame but leaves 23/16
slot differences. The source/created pair retains forty differences; grouping
format with all resources changes early format scheduling and gives 464
bytes/453 differences. Those diagnostic forms remain private. The accepted
source needs only the moved declaration.

Direct hash-attested Ghidra and independent PE review cover the complete
owner, its sole caller at 0x4546AE, all internal branches, RET8 and twelve
following CC bytes. The D3DX calls bind to the actual D3DX9_37 thunks at
0x45FA0A/0x45FA16; the transparent-pixel call targets 0x4534C0. The remaining
fields name the runtime/device and format/bytes-per-pixel tables.

The new unit shares the existing `AnimationTexture` context with its three
already exact siblings. All **ten units in seven affected cold contexts pass,
716 seconds**, including decoder, loader, slot-update, advance and both wide
menu/clearing consumers. All four texture constructors now have complete
individual owner proofs. The pixel helper now has a complete 1,427-byte strict
proof after its 16-bit accumulators use the packed fields directly; see
[pixel processing](ANIMATION_TRANSPARENT_PIXELS.md#packed-field-reads-close-the-complete-owner).

Evidence: `.analysis/animation-file-texture-complete-review-20261201.txt`,
`.analysis/animation-file-texture-independent-review-20261201.txt`,
`.analysis/create-animation-file-texture-strict-20261201.json`,
`.analysis/animation-file-texture-affected-canonical-cold-20261201.log` and
`.analysis/animation-file-texture-{local-groups,resource-groups,pointer-scopes}-trials-20261201.py`.
The private expression trials reused verified support objects for diagnosis;
the accepted result uses the fresh canonical cold family.

## Existing-texture uploads at 0x453B50 and 0x453C50

`AnimationTextureUpload.cpp` now supplies both complete existing-surface
upload paths. `UpdateAnimationTextureData` covers 252 target bytes and 79
instructions; `UpdateAnimationTextureRegion` covers 319 bytes and 107
instructions. Direct Ghidra and independent PE review find contiguous owners,
no owned tables or foreign interior entries, and four/one following INT3 bytes.
Neither entry has an incoming target reference, so its original nominal API
and TU remain unknown. The generic ANM/D3D work does not establish authorship.

Both functions clear texture flag 1, publish the supplied source byte count,
obtain level zero, and choose encoded-file or embedded-ANM upload. The embedded
header is at the chunk's `textureOffset`; its signed format/width/height select
the source format, row pitch and rectangle. After uploading, both release the
surface without a null guard, call the real transparent-pixel owner at
0x4534C0 and publish the selected destination bytes per pixel. They return zero
and do not inspect the COM or D3DX results.

The region variant preserves a concrete difference between the branches:
encoded data uses a destination bottom of surface Height, while embedded
data uses header height plus the vertical offset.

The isolated VC9 RTM `/O2 /Ob1 /Gy /MT /GL` family includes real transparent-pixel
support and an ordinary caller with independent texture records and dynamic
inputs. It recovers native ESI texture/EAX format in both owners, EDI data/EBX
size/RET4 in the first, and EBX data/EDI offset/stack size and flag/RET8 in the
second. The data upload now matches all 252 bytes and eight fields after a
fresh canonical cold family. The region upload remains 319/319 bytes with 33
differences and no exact credit.

The data upload's former one-byte embedded-header address gap and ECX/EDX
allocation are resolved by direct field access, described below. The region
upload emits a 0x40 frame instead of 0x38; differences
are local/argument slots and the source-rectangle zero-store order. Its compiler
trace has six stack colors, eight four-byte-aligned elements and 56 payload
bytes. The earlier debugger and ordinary links reproduce all 2,258 text bytes
identically.
Field assignments, moved declarations, `/GS-` and member-owner controls retain
these measurements. Those controls remain private.

Evidence: `.analysis/texture-create-{453b50,453c50}-review-20261201.txt`,
`.analysis/animation-texture-upload-independent-review-20261201.txt`,
`.analysis/animation-texture-upload-canonical-cold-20261201.log`,
`.analysis/animation-texture-upload-{data,region}-canonical-full-replay-20261201.json`
and `.analysis/compiler-vc9/texture-upload-stack-20261201.txt`.

## Direct embedded-header fields close the 252-byte data upload

`UpdateAnimationTextureData` at 0x453B50 is complete linked exact under the
existing VC9 RTM `/O2 /Ob1 /Gy /MT /GL` family: 252 bytes, 79 instructions and
all eight fields. The full owner ends in RET4 at 0x453C49..0x453C4B and is
followed by four CC bytes. No extent or target binding changed.

Read width/height/format through the inline `EmbeddedTextureHeader(data)`
reference accessor at each use; form pixel data from the original byte base,
chunk offset and 16-byte header size. Caching a header pointer leaves a
251-byte body with 124 complete differences. Direct fields recover the native
LEA and ECX/EDX allocation. Keeping or removing the chunk pointer both match;
the maintained source keeps it for pixel addressing. The accessor preserves
the direct-expression match while avoiding repeated casts. This follows the
same useful control as the scene initializer's record-pointer gap.

Only this source's isolated family needed cold compilation. Its unchanged
region sibling still replays all eight fields with 33 differences; direct
header fields in that sibling also retain the gap. Original upload API and
source ownership remain indeterminate because neither entry has target
callers. Evidence:
`.analysis/texture-upload-direct-header-fields-20261201.log`,
`.analysis/texture-upload-direct-header-accessor-20261201.log`,
`.analysis/texture-upload-direct-fields-canonical-cold-20261201.log`,
`.analysis/update-animation-texture-data-strict-20261201.json` and
`.analysis/animation-texture-upload-after-direct-fields-region-full-replay-20261201.json`.

## Missing-entry file loader is complete linked exact

`LoadAnimationTextureFile` at 0x453A60..0x453B4C was absent from the initial
function inventory. Direct Ghidra explicit-span review and independent PE
decoding establish its complete 237 bytes, 76 instructions, internal branches,
shared RET8 and three following INT3 bytes. There are no owned tables or
foreign interior references; Ghidra entry references and raw entry-address
pointers are absent. The new ledger row retains indeterminate origin.

The source copies the requested filename into a `MAX_PATH` buffer using
`sprintf("%s")`, then calls the real resource loader in disk mode. It creates
a managed texture with the supplied color key, frees the source on creation
failure, and otherwise clears texture flag 1, fixes transparent pixels,
publishes bytes per pixel and retains the source pointer. The source byte
count is published before D3DX creation. These paths include the original
GS cookie prologue and shared cookie-check tail.

The isolated VC9 RTM `/O2 /Ob1 /Gy /MT /GL` family includes real resource-loader
and transparent-pixel bodies. Its ordinary caller supplies an independent
resource filename, output cell and dynamic mode, retaining the resource
loader's native EAX filename and two stack arguments. The new owner receives
texture in ESI, format in ECX and filename/color key on the stack naturally.
The first cold diagnostic matched, and the canonical cold family then passed
the strict linked Oracle across all 237 bytes and all thirteen fields.
No existing exact context includes the new source, header or probe.

Fields cover the cookie/check, runtime flags/device, format and byte-width
tables, the target `%s` string, sprintf, resource load, D3DX9_37 thunk at
0x45FA0A, failure free and pixel cleanup. Proof:
`.analysis/load-animation-texture-file-strict-20261201.json`; build:
`.analysis/animation-texture-file-load-canonical-cold-20261201.log`.
Reviews: `.analysis/texture-file-loader-453a60-span-review-20261201.txt` and
`.analysis/animation-texture-file-load-independent-review-20261201.json`.

Further upload controls remain private. Grouping surface and selected format
gives a 317-byte region owner with 314 differences; genuine rectangle
construction gives 328 bytes/293 differences. They do not resolve the
319-byte owner's frame. Recipes:
`.analysis/texture-upload-local-objects-trials-20261201.py` and its log.

## Upload frame padding comes from the LTCG alignment decision

The region owner's 0x40 frame consists of 56 packed local bytes plus eight
bytes added by VC9's `MdmFixFrameAlignment`. A read-only compiler trace sees
alignment 8 and call-graph flags 0x00300100 at stack packing. `Alloc_local`
finishes at -56; the later frame pass changes the function's stack adjustment
from zero to eight. The debugger and ordinary links produce identical full
2,258-byte text sections. This identifies an alignment decision rather than
an undiscovered eight-byte local.

Tracing `CgNewDoubleAlignDecision` further shows the region and data nodes
receiving 0x200000, propagating 0x100000 to their caller, then receiving
0x100000 themselves through the real pixel-cleanup edge. The region's six-word
input record begins `10, 15, 0`; the data node begins `2, 7, 0`. The collector
counts eight-byte operations and aggregate accesses, so these records do not
require floating-point source variables. A second trace identifies every
increment: the description address contributes four and three rectangle
addresses contribute two each, all at `CgDoubleAlignCollectInfo` RVA 0x28838.
The data owner has only one rectangle contribution. Each is the aggregate's
size divided by eight, not a floating-point operation.

Compiling the actual family with `/O2 /Os` gives 217/282 bytes, far from the
252/319-byte targets. Calling the region owner only once retains those
measurements. The size-optimization control therefore does not recover the
native frame. Evidence: `.analysis/compiler-vc9/texture-upload-collect3-20261201.txt`
and `.analysis/texture-upload-size-controls-20261201.log`.

Definition-order and caller-count controls do not change either complete
frontier. A separate cold family containing both uploads and the real file
loader retains the upload measurements, but adds eight bytes of loader frame
padding: its otherwise identical 237-byte owner has six differing bytes.
Moving the loader or reversing the upload definitions leaves those results
unchanged. Keep the loader's accepted isolated context.

Grouping the actual surface pointer with its description preserves all region
instructions except fourteen stack-displacement bytes, but grows the frame
to 0x50. Grouping format with description gives 317 bytes and 315 differences.
The smaller difference count therefore does not resolve the native layout;
both forms remain private. Recipe:
`.analysis/texture-upload-description-groups-20261201.py` and its log.
Explicit unions that reuse description/destination storage retain 319 bytes
and 33 differences; grouping all working fields gives 317 bytes and 314
differences. Recipe: `.analysis/texture-upload-union-storage-20261201.py`.

Evidence: `.analysis/compiler-vc9/texture-upload-frame-20261201.txt`,
`.analysis/compiler-vc9/texture-upload-graph-20261201.txt`,
`.analysis/compiler-vc9/texture-double-align-collect-20261201.asm`,
`.analysis/texture-combined-context-cold-20261201.log`,
`.analysis/texture-combined-file-semantic-diff-20261201.txt`,
`.analysis/texture-function-order-trials-20261201.log` and
`.analysis/texture-upload-call-count-trials-20261201.log`.

The pixel fixer's earlier chain-clearing change left 251/252 bytes with 124
differences and 319/319 bytes with 33 differences.
Signed chunk offsets, a header reference and `header + 1` pixel addressing
leave both complete measurements unchanged. Evidence:
`.analysis/animation-texture-upload-after-pixel-chain-{data,region}-full-replay-20261201.json`
and `.analysis/texture-upload-header-types-20261201.log`.

The later packed-field pixel match also retained both upload gaps after a
fresh cold family: 251/252 bytes with 124 differences and 319/319 bytes with
33 differences, all eight fields replayed in each. Historical evidence:
`.analysis/animation-texture-upload-after-bitfields-{data,region}-full-replay-20261201.json`.

Earlier type controls do not explain either gap. Grouped THTX dimensions,
full-width signed bitfields, LONG/POINT rectangle arrays, an eight-DWORD
surface descriptor and their combination all retain the same complete
measurements. Consistent source-and-caller APIs using opaque, mutable-byte,
signed-byte or chunk-header data pointers also retain all native private
arguments and the same 124/33 differences. Those equivalent views did not
recover the data upload's address choice or the region's final frame padding.
Recipes and full eight-field reports:
`.analysis/texture-upload-{header-layouts,api-storage,data-api-types}-20261201.py`
and the corresponding logs.

### Region source rectangle initialization (2026-12-14)

The embedded region branch now initializes the source rectangle's top
and left with a chained zero assignment before setting its dimensions.
This restores the native order of the two zero stores, retaining the
319-byte contribution and all eight reviewed fields while reducing the
strict residual from 33 to 32 bytes. The residual consists of frame size,
argument homes and local displacements. The 252-byte data upload in the
same TU remains exact. Shared destination objects and aggregate rectangles
do not improve the native frame; an independent pixel-cleanup caller
preserves the 32-byte residual and separate region forwarding callers
change the extent. Keep the original caller context.
Evidence: `.analysis/gpt-web-20261214d/texture-selected-strict.json`,
`texture-data-selected-strict.json` and `texture-affected-cold.log`.

### Independent texture storage release (2026-12-14)

The retained 44-byte entry at 454AE0 releases the texture at +0 and clears
it, then frees the source at +4 and clears it. The existing physical
AnimationDocumentTextureView describes both fields. An ordinary independent
caller restores the ESI receiver. The full owner and free call at +29 pass
cold strict replay. The neighboring 37-byte auxiliary storage initializer
at 40E070 also passes its own cold comparison: it clears the 0x24-byte
owner, sets flag 2 and publishes the singleton at 4A8D74, independently
corroborating the existing inline construction path. Original nominal
ownership remains indeterminate. Evidence:
`.analysis/gpt-web-20261214w/lifecycle-cold.log`.
