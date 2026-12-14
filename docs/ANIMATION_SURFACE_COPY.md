# Animation renderer surface-copy queue

The four pending surface-copy records stored at the start of the renderer
are each 40 bytes. `FlushScreenshotResources` at `0x00445460..0x0044548F`
(48 bytes) walks all four records and forwards each nonnegative document ID
to the 313-byte `CopyAnimationTextureSurface` at
`0x00454EC0..0x00454FF8`. After each call it sets the record's document ID
to `-1`, with no error-status check. The real queue is also invoked by the
screenshot/hotkey handler at `0x00446880`; that parent is the sole entry
reference to the scanner, and the scanner is the sole caller of the copy.

## Native operations and ownership

The copy function receives the renderer in ECX and the 40-byte record in EAX
under the original private LTCG convention. Its record begins with document
and texture indices. The **backbuffer source rectangle** consists of x, y, width and
height at record +8..+17; the **texture destination rectangle** uses x, y,
width and height at +18..+27. The native first checks the indexed document texture's COM pointer.
If absent it returns; otherwise it flushes the renderer and obtains
backbuffer 0 by `IDirect3DDevice9::GetBackBuffer(0,0,MONO)`.

If that call fails it returns. Otherwise it gets texture surface level 0,
releasing the backbuffer and returning if that fails. On success the code
builds two signed `RECT` values and calls
`D3DXLoadSurfaceFromSurface(textureSurface, 0, &destination, backBuffer,
0, &sourceRect, 2, 0)`. **The source is the backbuffer and the destination
is the texture level 0**, so this captures a backbuffer region into the
texture rather than blitting a texture onto the backbuffer. A successful
copy invokes the texture's `AddDirtyRect(NULL)` via vtable offset `+0x54`.
It always releases texture surface then backbuffer after the load. The target does not
add document-index bounds, rectangle clipping, source-null checks or extra
HRESULT recovery. The maintained C++ preserves this flow and independent
reloads after opaque D3D/COM calls, rather than keeping a texture pointer
alive across them.

Native owner review: the 48-byte producer has 19 instructions, one call,
one plain return, and no embedded data. Its preceding 12 CC bytes are
outside the owner; `0x445490` immediately begins a distinct three-byte
function. The 313-byte copy has 113 instructions, eight calls, two returns
and no embedded tables or interior foreign entries. Its final RET is at
`0x454FF8`; seven following CC bytes separate the owner at `0x455000`.
Direct Ghidra caller/xref review and a separate full mapped PE/Capstone
instruction decode agree on both boundaries. Their original translation-unit
partition and class names remain unknown.

## Focused VC9 codegen work

`AnimationSurfaceCopy.cpp/.hpp` and `AnimationSurfaceDispatch.cpp` compile
with pinned VC9 in both normal COFF and `/GL` profiles. The real
`FlushScreenshotResources` producer establishes the child private EAX/ECX
register contract. A first linked copy was **234 bytes**; removing a
long-lived local texture cache and reloading the entry after COM calls
restores **312 candidate bytes / 113 instructions**, compared with native
**313 / 113**, after the backbuffer-to-texture argument and record-field
direction were corrected. The current diagnostic has 55 non-address-field
byte differences; the remaining major differences are local `RECT` stack
placement and the final indexed texture pointer reload. The compile-only
producer context is under `.analysis/animation-surface-copy-context-20261111.cpp`;
linked artifacts and variant results are in
`build/probe-ltcg/AnimationSurfaceCopy-*` and `.analysis/try-surface-copy-*`.

The parent callback itself is normal-COFF **46/48** and focused `/GL`
**58/48** bytes in the maintained-child producer context, still non-exact. Tests of different natural loop forms
preserve this difference. These are diagnostic results, not canonical exact
match units. No executable byte patches, artificial padding or fake ABI
were used. Strict exactness awaits complete instruction/field agreement.

## Short-lived dirty-texture table reload (2026-11-11)

After `D3DXLoadSurfaceFromSurface` succeeds, the maintained copy owner
now reloads the current `AnimationDocumentTextureView *textures` table
from the indexed document into a short-lived local before calling the
texture's virtual `AddDirtyRect(nullptr)`. This preserves the native
backbuffer-to-texture direction, independent read after the opaque transfer,
all RECT source/destination fields and the original COM release order;
it does not cache the texture across D3D calls.

The real-parent context is the frontier unit `animation-surface-copy`
(`scripts/repo-python scripts/build-match-unit.py --unit animation-surface-copy`),
with ordinary source caller `probes/animation-surface-copy-real-context.cpp`, real
`AnimationSurfaceDispatch.cpp`, `RenderBatch.cpp` and `ScreenshotHotkey.cpp`.
It compiles pinned VC9 `/O2 /Ob1 /Gy /MT /EHsc /GL`, checks the complete
source.ltcg.obj PDB/MAP/PE code contribution and compares to the original
mapped text. The current **NON-EXACT** owner is **311/313 bytes,
112/113 decoded instructions, 8/8 calls, three candidate address fields,
46 positional non-address-field differences in the overlapping span**.
The earlier chained texture expression generated **312/313 bytes and
113/113 instructions** but 55 positional nonfield differences. The current
source reduces that positional mismatch count by nine, while still missing
one native instruction and two bytes; neither result is accepted exact.

Natural local-texture, entry-reference, pointer-to-texture and index-order
variants were independently compared but either retained 51+ differences
or disturbed the earlier codegen. They are retained as ignored experiment
receipts under `.analysis/probe-surface-table-aliasing-20261111.py`.
The remaining gap begins after the D3DX transfer: the original performs
`MOV ECX, [EAX+EDX*4]` before its redundant `LEA` and saves the texture
object in EAX before dispatch. The current VC9 register assignment uses
EDX for that texture and removes one instruction. This is a precise
unresolved codegen difference, not a license to add fake loads or patches.
The four-record producer remains source-present, non-exact at 58/48 bytes.
Log: `.analysis/animation-surface-copy-tracked-20261111.log`. No full
cold replay was run for this diagnostic.

## Bounded screenshot parent and child matrix (2026-11-13)

Earlier screenshot-flush caller experiments (four link variants around
`AnimationSurfaceDispatch.cpp`) were removed on 2026-11-15; the
`animation-surface-copy` frontier unit also links `FlushScreenshotResources`.

| Real scoped producer | Scanner / native 48 | Child / native 313 | Finding |
| --- | ---: | ---: | --- |
| Bare scanner or generic independent caller | 46 / 48 | Not present | Standard stack arguments; 20 positional nonfield differences |
| Scanner plus actual 313-byte child | 56 / 48 | 313 / 313 | Full-length child still has 287 positional nonfield differences; scanner gains an 8-byte aligned frame |
| Scanner, real child and renderer | 58 / 48 | 317 / 313 | Register scheduling and alignment still differ; no exactness claim |
| Previously retained full screenshot parent + renderer producer | 58 / 48 | **311 / 313** | Best child so far: 112/113 instructions, eight calls, 46 nonfield differences |

Twelve natural C++ lifetime variants for the texture entry, table and
short-lived COM texture pointer were tried in a bounded `/GL` producer: an
entry reference yielded 310 bytes/112 instructions and 51 differences, a
short-lived texture pointer 308/111 and 48 differences, and volatile index
or entry variants changed larger sections. None improved the retained
311-byte owner. The source deliberately continues to preserve the native
backbuffer-to-texture transfer and exact COM cleanup order. The remaining
private receiver/register and x87/stack-frame scheduling questions require a
real original translation-unit partition, not a byte patch or function
boundary adjustment. Scope logs are under
`.analysis/screenshot-flush-scope-20261113.log` and
`.analysis/probe-surface-dirtytext-20261113.log`.

## Complete texture-to-texture region copy (2026-12-13)

The adjacent omitted owner at 0x455000..0x45511C copies level-zero surface
regions between two existing document textures. The native renderer is EDX,
destination texture index EAX and source texture index ECX; the two document
indices and destination/source RECT pointers are stacked. Both texture
pointers are checked, the real renderer batch is flushed, and the tables are
reloaded before each GetSurfaceLevel call. Failure to acquire the first
surface returns without release; failure to acquire the second releases the
first. The D3DX transfer uses filter DEFAULT (-1), color key zero and null
palettes. Both success and failure release the destination then source;
the separate cleanup branches are retained in the natural C++ source.
No AddDirtyRect operation occurs here, unlike the adjacent backbuffer owner.

The complete 285-byte span has three RET16 paths, CC neighbors, no observed
entry references and no external interior references. The new independent
VC9 /GL context includes the actual FlushRenderBatch producer and dynamic
arguments. It emits the original private register convention and complete
body. Both REL32 fields (+78 FlushRenderBatch, +218
D3DXLoadSurfaceFromSurface) pass strict replay with zero differences.
Evidence: `.analysis/gpt-web-20261213f/texture-region-copy-review.txt`
and `texture-copy-strict.json` in that directory. Original provenance
remains indeterminate; existing renderer sources are unchanged.

## Standalone texture clear (2026-12-13)

The omitted 111-byte owner at 4567A0..45680E acquires the level-zero
surface, reads its description, locks the full rectangle, and clears
pitch*height bytes with memset. It unlocks and releases the surface if
non-null. The native path does not test the three acquisition HRESULTs.
The existing texture view and Direct3D COM interfaces reproduce the
private EAX receiver, 0x2C stack frame and all five virtual calls. The
complete cold linked owner passes strict replay of its sole memset
field. The explicit Ghidra span has distinct RET/CC boundaries and no
observed entry or foreign interior references.
Evidence: .analysis/gpt-web-20261213p/texture-zero-review.txt,
texture-zero-strict.json and texture-zero-cold.log.

### Direct document-table dirty-rectangle access (2026-12-14)

The backbuffer-copy owner now uses the direct document/texture expression
for the successful transfer's AddDirtyRect call, preserving the native
post-transfer reload and cleanup order. In the current focused context
the candidate improves from 311 to 312 bytes against native 313, and
from 98/113 to 107/113 operand-sensitive instruction keys. All three
native address fields are declared. The remaining differences are in
the final COM receiver setup; strict extent comparison still rejects
the owner. Both affected exact wide contexts pass cold replay.
Evidence: `.analysis/gpt-web-20261214l/surface-selected-diag.log`,
`surface-joystick-cold.log` and `surface-clearing-cold.log`.
