# Animation transparent-pixel processing

FixAnimationTextureTransparentPixels at0x004534C0 now has complete maintained
source in `AnimationTransparentPixels.cpp`. It is a non-exact reconstruction.
It fills transparent texels' RGB from opaque horizontal/vertical neighbors,
leaves alpha intact, and performs the original surface acquisition/lock/unlock/
release sequence without new validation or cleanup paths.
Its original game-versus-library source attribution is indeterminate; generic
surface/pixel operations and game callers alone do not establish authorship.

## Complete target ownership

The old1,381-byte Ghidra code candidate is not the complete owner. Direct
full-text-attested Ghidra instruction, flow, incoming/interior-reference and
owned-tail reference review establishes this complete1,427-byte range:

| Owned region | Inclusive addresses | Bytes |
| --- | --- | ---: |
| Contiguous code, through RET | 0x004534C0..0x00453A24 | 1,381 |
| Compiler alignment | 0x00453A25..0x00453A27 | 3 |
| Four absolute switch destinations | 0x00453A28..0x00453A37 | 16 |
| Format-to-destination selector | 0x00453A38..0x00453A52 | 27 |

The selector maps formats0/21 to the32-bit case,25 to A1R5G5B5,26 to A4R4G4B4,
and all other indices0..26 to the default exit. Unsigned values above26 also
take the default path. The four apparent external code-interior references
come from this owner's jump table; they are internal to the complete span.
Every owned-tail byte was checked for references: only the two internal table
reads enter it. Three reviewed callers enter the function itself. Preceding
RET/CC, following thirteen CC bytes and the next code at0x00453A60 were checked.
That next entry is now the independently exact 237-byte
`LoadAnimationTextureFile`; its body and the intervening padding are separate.

Ghidra's default decompilation has incorrect COM prototypes/stack recovery;
its vertical-neighbor expressions must not override the signed pitch/division
instructions.

## Surface and pixel behavior

Native input is the20-byte texture entry in EAX. The function initializes a
surface pointer to null, obtains level0, gets a32-byte D3DSURFACE_DESC and locks
the entire surface with flags0. It ignores every HRESULT. Unsupported formats
still acquire, describe and lock the surface, then unlock and release it.
UnlockRect and Release are unconditional; null acquisition and null locked
pixel pointers retain the observed fault behavior.

Each row starts at locked.pBits + row*Pitch, so padding is respected instead
of treating all rows as one tightly packed array. Width/height/row/column are
unsigned; Pitch is signed. Left/right neighbors are one pixel away. Vertical
neighbors use signed Pitch/4 or Pitch/2, truncated toward zero and then scaled
by the pixel stride, matching even negative and non-divisible pitch fixtures.

Only nonzero-alpha neighbors contribute. The order is left, right, above,
below; RGB channels sum as unsigned integers. More than one contributor is
averaged with unsigned integer division; one is copied, and no contributors
clear RGB. Alpha is never filled. UNKNOWN and A8R8G8B8 use byte RGB/alpha;
A1R5G5B5 and A4R4G4B4 use their real packed fields, retaining the original alpha
bits. The A4 case does not halve the averaged components; an unrelated text
surface routine has different behavior and is not evidence for this function.

## Code generation and validation

Before the current change, the canonical VC9 RTM `/O2 /Ob1 /EHsc /GL` family
produced a complete 1,403-byte public contribution. Full replay of all six
local address fields left 1,375 differing positions against the 1,427-byte
owner. The source frame was 0x40 versus native 0x44. Byte-pointer versus typed
32-bit pixel source and truth-test versus unsigned-positive condition syntax
previously produced the same candidate; do not repeat those probes unchanged.

That candidate also exposed the linear decoder's uncovered final selector
byte. The Oracle now recognizes bounded trailing selectors from their actual
guard/load/jump and relocated pointer table; see [RUNTIME_UPDATE](RUNTIME_UPDATE.md).
This function remains non-exact because its complete code generation differs.
Its tables and full extent must remain intact.

## Chain clearing restores the pixel-loop register choices

Replacing each `AnimationPixelSums sums = {0, 0, 0}` with an ordinary local
followed by `sums.red = sums.green = sums.blue = 0` gives a complete 1,423-byte
owner in the isolated helper family. All six local fields and every byte,
including alignment, four switch cells and the 27-byte selector, leave 650
differences. The previous canonical source gave 1,403 bytes and 1,375
differences. The clearing order recovers most of the native first pixel loop;
the operation and initialized values are
unchanged.

All fourteen exact units selected by the changed source pass nine affected
cold contexts in 1,116 seconds, including the three accumulator leaves, four
texture constructors, resource/decoder/slot/advance consumers, both wide
menu/clearing consumers and the new file loader. Log:
`.analysis/transparent-pixels-chain-zero-affected-cold-20261201.log`.

Using the actual texture-constructor/chunk/sprite/resource sources restores
the native 0x44 frame and all four prologue register saves. A separate cold
family with the pixel fixer as its public primary-TU owner retains 1,423
bytes and reduces the complete mismatch to 570 positions. The opening 33
instructions and the first pixel loop's 111 instructions agree, apart from
branches whose destinations move with the shorter later code. `/EHsc` controls
leave both the isolated and real-context measurements unchanged.

This real context is now canonical frontier
`fix-animation-texture-transparent-pixels`. The remaining gap lies in the two
16-bit branches' vertical-neighbor address calculations: native forms the
neighbor address before loading it, while the source folds some addresses
into the load. Keep those paths and the owned tables in every comparison.
The strict Oracle rejects the 1,423/1,427 size mismatch.

Cold build: `.analysis/transparent-pixels-real-context-canonical-cold-20261201.log`.
Full replay: `.analysis/transparent-pixels-real-context-canonical-full-replay-20261201.json`.
Context controls: `.analysis/transparent-pixels-context-controls-20261201.log`.
The isolated control moves three saves between selector load and jump; retain
its full 27-byte selector when inspecting that layout.

Direct Ghidra and independent PE review confirm 463 code instructions and all
six target fields. The three owned alignment bytes are `LEA ECX,[ECX]`.
Evidence: `.analysis/transparent-pixels-complete-review-20261201.txt` and
`.analysis/transparent-pixels-independent-owner-review-20261201.json`.

Function-scope counters alone, shared accumulators, grouped scan storage and
reusable sums do not improve this source. Their recipes and full comparisons
remain private in `.analysis/transparent-pixels-{lifetime,zero,storage}-trials-20261201.py`
and the corresponding logs.

Resolving the real helper through ordinary source declarations naturally gives
the file constructor its original EAX helper argument. Its complete 484-byte caller now matches all eleven fields and
every byte after moving the destination surface into function scope; see
[the constructor proof](ANIMATION_TEXTURES.md#function-scope-destination-restores-every-file-constructor-local-slot). The three existing exact constructors were
cold-replayed with the real pixel helper in their declared family; all423 bytes
and20 linked fields still agree. The other42 exact contexts were unchanged
and were not replayed. Decoder codegen remains811 bytes/10 diagnostic differences.

## Descriptor layout correction

D3DSURFACE_DESC contains eight DWORDs: MultiSampleQuality precedes Width at+24
and Height at+28. Earlier seven-DWORD fixtures misplaced the dimensions. The
source uses the SDK type; strict byte proofs are independent of those fixtures.
