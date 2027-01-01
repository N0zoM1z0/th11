# Text drawing and CPU pixel composition

Direct, read-only Ghidra review of the original Japanese TH11 v1.00a establishes
four complete spans. All have maintained C++ source, but none has an exact
proof. Existing canonical source and header inputs are unchanged.

| Target | Function | Native bytes | Current linked bytes | Unequal diagnostic positions |
| --- | --- | ---: | ---: | ---: |
| `0x004441C0..0x00444450` | `SurfaceCompositeView::BlendToSurface` | 657 | 686 | 563 |
| `0x00444890..0x00444A17` | `DrawTextToTexture` | 392 | 403 | 316 |
| `0x00443860..0x00443BC7` | `FillTransparentTextPixels` | 872 | 801 | 784 |
| `0x00443BD0..0x00443C74` | `InvertTextAlpha` | 165 | 182 | 163 |

These are complete compiler-owned linked contributions under pinned VC9 RTM
`/O2 /Ob1 /Gy /MT /GL`, not selected slices. Differences are diagnostic counts
outside candidate address fields; they grant no exact credit. The drawing TU
is primary and the two processing functions are support-owned in its probe.
No processing primary-TU exact claim is made. Source mappings add 2,086 native
bytes of coverage while exact totals stay at 38 functions / 8,514 bytes.

## Boundaries and calling conventions

Full explicit-span Ghidra decoding covers all four extents, preceding RET/CC,
following CC and zero external interior references. No embedded tables were
found. `InvertTextAlpha` has a 162-address sparse Ghidra body: its omitted
three-byte LEA at `0x00443C5D` belongs to the full 165-byte span.

The compositor receives its physical view in ECX, destination y in EAX, and
surface/x/copy-width/copy-height in four stack slots. It returns an AL boolean
with RET16. No incoming reference currently identifies its original owner.
The natural member source currently uses EAX for copy-height and an aligned
frame, so its private ABI and bytes remain different. Replacing RECT aggregate
initialization with individual field stores did not change the 686-byte result.
Do not repeat these two contexts without new evidence.

The two processing functions take one stack row count and return an AL boolean
with RET4; alpha inversion uses signed byte limits, neighbor filling unsigned
row/column comparisons. Drawing receives font choice in EAX and six stack
inputs: destination RECT, x, font-height, color, string and texture. It ends in
RET24. The real caller `0x00454BB0` prepares these at `0x00454C3B..0x00454C50`.

These operations and their callers establish their use, but do not independently
identify original game versus bundled library ownership. All four origin
classifications remain indeterminate.

## Surface composition

`SurfaceCompositeView` is a separate partial physical view, retaining format
at +100, logical dimensions at +104/+108, source row bytes at +110, presence at
+11C and pixels at +120. This checkpoint does not change earlier surface-copy
or text-creation headers and makes no complete original class-size claim.

Presence zero returns false without COM calls. GetDesc status is ignored;
LockRect must return exactly D3D_OK, including rejection of positive nonzero
HRESULTs. Its rectangle is always the entire logical source dimensions at
(0,0), independently of the destination offset and copy dimensions. A format
mismatch unlocks and returns true. Matching unsupported formats return false
without unlocking. UnlockRect status is ignored.

- A8R8G8B8 blends B/G/R with signed `(source-destination)*alpha >> 8`, leaves
  destination alpha unchanged, and advances by four bytes. Alpha255 therefore
  still uses denominator256.
- A1R5G5B5 copies a complete word only when the source alpha bit is set.
- A4R4G4B4 first replaces the high nibble of destination byte0. The low-nibble
  blend reads that newly written byte, whose low nibble is zero. Preserve this
  operation order even when source and destination overlap. Its output alpha
  is `min(((old_destination_byte1 >> 2) & 0x3C) + source_alpha, 15)`, followed
  by the red-nibble blend; it is not ordinary alpha accumulation.

Pointers advance by source and locked destination pitches after each row.
Nonpositive copy dimensions retain the native empty-loop behavior; no clipping
or validation is introduced.

## Text processing and drawing

The existing workspace at `0x004A57C0` supplies format/dimensions/image bytes/
pitch/DC/pixels. Font cells are large Gothic `0x004C2EEC`, large Mincho
`0x004C2EE8`, small Gothic `0x004C0EE4` and small Mincho `0x004A8ED4`.

Alpha inversion processes signed `pitch*rows` bytes. A8 complements every
fourth alpha byte; A4 XORs the high nibble of every second byte. A1 toggles bit15
and clears the complete pixel when the resulting alpha is zero. An odd positive
byte count includes the last complete word. Unsupported formats return false.
The maintained A1 bitfield representation is faithful in bounded diagnostics,
but does not reproduce the native bitfield instruction sequence.

Transparent-pixel filling supports A8 and A4; all other formats return true
unchanged. For a pixel with zero alpha it averages color channels from opaque
left/right/up/down neighbors; zero or one neighbor needs no division. A4 halves
the averaged components before storing, while preserving alpha. Current opaque
pixels remain unchanged. Traversal is contiguous by logical width, with no row
padding skip. Vertical neighbor displacement separately uses signed pitch/4 or
pitch/2 rounded toward zero. The lower-neighbor bound uses stored height,
independently of the requested number of processed rows.

Drawing selects fonts 0/1/2/other, clamps signed font-height to at least17 and
seeds image storage with 16-bit RGB nibbles extracted from color bits20/12/4,
regardless of the current format. The image-byte loop uses signed comparisons
and writes the final word for odd positive counts. It then selects the font,
inverts alpha, selects TRANSPARENT background mode, measures the byte string,
sets the unmodified color and calls TextOutA at `(x*2,0)`.

After text output it restores the selected object, inverts alpha, fills
transparent pixels and restores the same object again. Processing rows are
`font_height*2+6`. D3DX source bounds are `(0,0,(right-left)*2+22,
font_height*2+2)`, with only the right bound capped at1024. GetSurfaceLevel and
D3DXLoadSurfaceFromMemory results are ignored. Loading uses filter4, color key0,
the original destination RECT and the current workspace format/pitch. A non-null
surface is released regardless of HRESULT. The surface output is not initialized
before the COM call, matching native behavior; failure without writing it remains
indeterminate, and is not turned into a clean error path.

## Remaining codegen work

Original type/TU/frame context remains open. Drawing currently turns its
background word loop into REP stores, while native reloads the byte limit.
Do not force volatility, artificial padding or altered return/ABI declarations
to fit the Oracle. The sibling text path at `0x00444610` (631 bytes) and the
surface text routine at `0x00443E00` (525 bytes) now have maintained source in
`OUTLINED_TEXT.md`; formatting callers are tracked in `FORMATTED_TEXTURE_TEXT.md`.

### Transparent fill packs A4 channels through separate updates

The complete 872-byte `FillTransparentTextPixels` has 11 `DIR32` fields, all
in the shared `g_TextSurface` workspace, and no calls. Both pixel formats
read pitch once per transparent pixel, before testing the upper and lower
neighbors. The A4 output at `0x4439CC` builds red and green together, merges
with the original alpha and blue, then clears and replaces blue before one
word store. The maintained source instead builds the whole RGB word at once.
Separate 4-bit channel assignments are a focused way to test that boundary.

The focused cold link `fill-transparent-text-pixels-backlog` uses the
maintained formatted-text callers and measures the processing TU as primary.
It reproduces the ending-script link's 801-byte contribution and 784 masked
differences. Its manifest binds all 11 native workspace fields, including the
width reload after each transparent-pixel write. The strict comparison stops
at the extent mismatch.

A pitch snapshot alone leaves the ending-script contribution unchanged.
Three independent RGB444 bitfields grow it to 802 bytes, with 778 masked
differences. A switch in the focused link restores the native format-test
order and reduces the masked residual to 751, but still has a `0x0C` frame
instead of `0x18`. With the two-stage RGB444 pack and a width carried across
opaque pixels, the switch reaches 869 bytes, but its 756 masked differences
are worse. Width and pitch snapshots reduce the workspace references from
15 to 13; the two residual extra references are both to pitch, which C2 still
loads on each vertical-neighbor path. A typed BGRA cursor leaves the 869-byte
result unchanged. Next examine the A8 loop's two cursor live ranges: native
carries both the pixel base and a pointer biased by two bytes, with different
uses at the color writes. Evidence: `.analysis/text-fill-next/`
(`native-and-ending-support-goal.log`, `primary-cold-goal21.log`,
`channel-and-pitch-goal21.log`, `dispatch-width-and-4444-goal21.log`,
`dispatch-width-row-cursors-goal21.log`, `dispatch-bgra-cursors-goal21.log`).

### Independent pixel operations (2026-12-13)

The four omitted functions preceding `FillTransparentTextPixels` now
have maintained C++ in `TextPixelOperations.cpp`. The format lookup at
`4437D0` (55 bytes) and alpha-bearing RGB444 accumulation at `443830`
(45 bytes) are exact in the common VC9 /GL context, including the three
format-table references. The other two are full source frontiers: the
RGB444 background fill at `443780` has 66 bytes but caches the size
instead of reloading it (two of three address fields); the BGRA neighbor
accumulator at `443810` has 30 bytes and six differing instruction-order
bytes. The independent span reviews find CC neighbors and no observed
incoming or foreign interior references. Evidence:
`.analysis/gpt-web-20261213x/text-pixel-*-review.txt`, `text-pixels-cold.log`
and the two strict reports.

The background fill now also matches its complete 66-byte owner. A byte
cursor advances by two after each word store, and a signed `long` reference
to the corresponding unsigned DWORD image size retains the two native
signed comparisons against memory. This combines the exact channel packing
with the original loop (22 instructions, three address fields). All three
exact pixel operations pass the same scoped cold replay. The 32-bit color
accumulator remains at 30 bytes with six differing scheduling bytes; varying
parameter order did not resolve those differences. Evidence:
`.analysis/gpt-web-20261213x/pixel-fill-affected-cold.log` and
`fill-text-background-4444-final-strict.json`.

### Shared physical workspace (2026-12-14)

SurfaceCompositeView now uses the existing TextSurfaceView layout, rather
than redeclaring the DIB handle and buffer fields. This retains its full
686-byte candidate and all original arithmetic and byte-write ordering.
The new focused 657-byte target frontier has no address fields; its three
COM calls are indirect. Frame alignment and register lifetimes remain open.
Evidence: `.analysis/gpt-web-20261214o/blend-to-surface-frontier-final-diag.log`.

### Composite channel lifetime and independent paired caller (2026-12-14)

Keep the old destination channel for each A8 blend. In A4, publish the
high nibble, reread the source low nibble, capture the second destination
byte before the low-nibble OR, and use that captured byte for the red and
alpha calculations. These are the observed native read/write boundaries;
no standard alpha-compositing formula is substituted. An independent
non-tail caller composites two surfaces with independent dimensions and
positions. The resulting cold primary owner uses an unaligned stack
frame again, with 0x4C bytes rather than the native 0x44. Its full extent
improves from 686/657 bytes to 663/657, and the diagnostic residual from
563 to 531 (139 cleared positions, 107 new). All three indirect COM calls
retain their roles and both full owners have no absolute linked fields.
The private EAX argument still carries height instead of y, and the
register and loop scheduling remain nonexact. None of the existing exact
units consumes the modified source or probe. Evidence:
`.analysis/gpt-web-20261214-next14/blend-final-cold.log`,
`blend-final-disasm.txt`, `blend-new-residuals.txt`, and `blend-strict.log`.

### The 657-byte countdown control has the wrong call boundary

The existing paired caller still reproduces the 663-byte owner. Reordering
nominal parameters or deriving the position and dimensions from independent
rectangles does not make LTCG pass `y` in EAX. Counting down the height only
in A4 yields 657 bytes, but moves the surface view out of ECX and emits
`RET 0x14` instead of `RET 0x10`. Counting down the parameter in all three
formats gives the native `0x44` frame but emits `RET 0x18`. Keep the paired
caller and distinguish the physical arguments, frame and returns before
comparing the pixel-loop registers.

Evidence: `.analysis/surface-composite-{owner-current.txt,parameter-order.log,rectangle-callers.log,format-counts.log}`.
