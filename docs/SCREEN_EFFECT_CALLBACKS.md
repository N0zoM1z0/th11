# Screen-effect callbacks

Five update callbacks now reproduce their complete TH11 v1.00a
bodies under VC9 RTM `/O2 /Ob1 /EHsc /GL`. They use the physical effect view
from SecondaryHud.hpp, with signed views of opacity and the mode-4 repeat
counter. Shared layouts remain unchanged.

| Address | Callback | Bytes | Reviewed fields |
| --- | --- | ---: | ---: |
| 0x447F10 | ScreenEffectUpdate0 | 93 | 4 |
| 0x448720 | ScreenEffectUpdate1 | 265 | 11 |
| 0x448420 | ScreenEffectUpdate2 | 130 | 5 |
| 0x448500 | ScreenEffectUpdate6 | 123 | 7 |
| 0x448610 | ScreenEffectUpdate4 | 172 | 5 |

Mode 0 computes `int(255.0 - fraction * 255.0 / duration)` when duration is
nonzero, clamps negative opacity and returns 7 once the integer timer reaches
duration. Otherwise it advances time and returns 1. Mode 2 computes the rising
version, selects 255 after duration and keeps two trailing frames. It advances
only when there is no GameInf or neither flag0 nor flag2 is set. Both callbacks
return 7 immediately when the global initialization state at 0x4C2EF4 is nonzero.

Mode 4 takes the high alpha byte of color1 and subtracts the unsigned truncated
fraction of that alpha. Negative opacity is clamped. Once duration is reached,
it decrements the signed repeat count stored in color0, clears opacity and
returns 0 if no repetitions remain; otherwise it resets the timer and advances.
Its global-initialization exit also returns 0.

Mode 6 uses unknown02c as an externally controlled phase. In phase zero it
computes `int(fraction * 128.0 / duration)` only for nonzero duration and
current time at most duration, then advances. The other phase computes
`128 - int(fraction * 128.0 * 0.125)` through current time 8 and returns 7
after that. It does not consult the global initialization state or change phase.

Mode 1 advances before testing duration, interpolates from the signed color0
word to color1 through separately rounded float multiply/divide/add stages,
and chooses each camera offset from zero, positive amplitude and negative
amplitude using RandomNext32 modulo 3. It consumes two random words and writes
MainRuntime +0x51C/+0x520. The target camera starts at +0x434. A single
combined amplitude expression omitted two float round trips and gave 249
rather than 265 bytes.

## Compiler findings and exact evidence

Opacity is signed in these updates. Casting the result to int but assigning
it to the shared unsigned word let VC9 generate an unsigned 64-bit FISTP
conversion, growing modes 0/2/6 to 118/146/172 bytes. An int reference to the
same physical word recovers the signed ftol2 calls and register allocation.
The corresponding signed/unsigned integer views may alias in C++.

Mode 2 needs the bitwise OR of its two one-bit GameInf members. Logical OR
became a single TEST with mask 5 and shortened the owner to 121 bytes. The
bitwise form emits the native word load, shift, OR and low-bit test. Mode 4
converts alpha to float before multiplication; a double conversion used a
different-width unsigned-adjustment constant. Its two explicit opacity clears
around the repeat test recover the native CMP/store/JLE schedule. A positive
phase-duration guard in mode 6 places the terminal return after its update body.

The small ScreenEffectUpdates family links real StageTween timer and Random
bodies and keeps generic timer/frame/random callers. The probe publishes callback pointers so
LTCG retains their ECX callback interface. Complete public primary-TU PDB
contributions, PE/MAP/PDB identities and every address field are replayed with
zero byte differences. All five cold-replay in one compilation context.

Direct Ghidra spans and independent PE reviews cover all instructions,
branches, calls, returns, incoming callback references and adjacent INT3
padding. References into the larger span are starts of separate callbacks;
none enters an owner interior. There are no owned tables. Evidence:
`.analysis/screen-effect-update0-review-20261130.txt`,
`.analysis/screen-effect-updates-review-20261130.txt`,
`.analysis/screen-effect-updates-extents-20261130.txt` and
`.analysis/screen-effect-updates-cold-20261130.log`.

Mode 8 at 0x448830 is source-present at 362/361 bytes. It advances only with a
GameInf, clear flag0/flag2 and none of mask 0x72. Its color0/color1/value028
words supply rising/held/falling durations; duration is the amplitude. It
writes camera offsets at MainRuntime +0x2EC/+0x2F0 (camera +0x204). A separate
float decline numerator and a positive last guard recover the rounding and
exit placement. The only remaining difference is the third phase's end sum:
target LEA of two registers then ADD of a memory word versus candidate MOV
of that word then two register ADDs. Regrouping the sum, signed operand casts
and a named two-step finish value did not fix it; the latter also moved the
terminal return. It receives no exact credit. Evidence and cold replay of the
five exact functions: `.analysis/screen-effect-shake-cold-20261130.log`.

The verified current family still gives 362 bytes, 14 resolved fields and 244
complete-owner differences for mode 8; the one-byte insertion shifts the tail.
An inline unsigned phase-boundary helper gives 363/256. Signed helper arguments
and a mixed signed boundary retain 362/244. None was adopted. Current comparison:
`.analysis/screen-effect-update8-current-20261203jd-full-replay-20261201.json`;
bounded controls: `.analysis/screen-effect-update8-boundary-controls-20261203je.log`.
Widening either the partial or complete sum before narrowing, and reversing the
rise/hold prefix also retain 362/244:
`.analysis/screen-effect-update8-wrapping-controls-20261203jo.log`.

## Rectangle drawing callbacks

All five draw callbacks are complete linked exact in the separate
ScreenEffectDrawing family. They return 1 without a global-state guard.

| Address | Callback | Bytes | Reviewed fields |
| --- | --- | ---: | ---: |
| 0x448390 | ScreenEffectDraw0 | 132 | 11 |
| 0x4484B0 | ScreenEffectDraw2 | 74 | 5 |
| 0x4486C0 | ScreenEffectDraw4 | 81 | 5 |
| 0x448580 | ScreenEffectDraw6 | 64 | 3 |
| 0x4485C0 | ScreenEffectDraw7 | 74 | 5 |

Draw0 and Draw6 use the full-screen rectangle (0, 0, 640, 480). Draw0 first
flushes the renderer, clears viewport X/Y and sets width/height to 640/480 at
MainRuntime +0xDC, then calls SetViewport. It leaves MinZ/MaxZ alone. Draw6
has no viewport prefix. Draw2 and Draw7 use (32, 16, 416, 464); the separate
complete bodies have identical calculations. These four combine color0 with
opacity shifted left 24, without masking color0. Draw4 uses the same game
rectangle but masks color1 to RGB before combining opacity.

Natural four-float array initialization and calls to the real
DrawHudSolidRectangle/FlushRenderBatch bodies match every instruction on the
first compile. Generic rectangle/color/renderer callers retain the native
private callee interfaces; publishing all five callback pointers retains ECX
entry. Each strict comparison authenticates its complete public PDB owner and
all address fields. Only this new family needs cold replay; reused source and
shared headers are unchanged.

Direct Ghidra and PE reviews cover the complete bodies and incoming callback
pointers. Draw6 ends immediately before Draw7; the other bodies have reviewed
INT3 padding. No interior entry or table was found. Evidence:
`.analysis/screen-effect-draw0-review-20261130.txt`, the draw bodies in
`.analysis/screen-effect-updates-review-20261130.txt`,
`.analysis/screen-effect-draw-extents-20261130.txt` and
`.analysis/screen-effect-drawing-cold-20261130.log`.

## Four-color rectangle helper

DrawHudColoredRectangle at 0x448180 is also strict linked exact: all 517
bytes, 161 instructions and fourteen reviewed address fields. It accepts a
four-float rectangle in EDI and four stack colors, returning void through
RET16. Colors belong to top-left, top-right, bottom-left and bottom-right
vertices in that order. The target has no incoming reference in the image.

It flushes first, builds four 20-byte XYZRHW/diffuse vertices with z=0/rhw=1,
selects diffuse color/alpha, sets inverse-source-alpha destination blending
and FVF 0x44, then draws two triangle-strip primitives through DrawPrimitiveUP.
It invalidates the same six renderer-cache fields as the solid-color helper
and restores texture modulation/texture arguments. Reverse-order RHW setup
followed by independent color assignments reproduces the native scheduling
on the first compile, including all temporary vector copies in a 0x5C frame.

The independent ScreenEffectGradient family links the real flush body and
retains generic rectangle/color/renderer inputs. Complete direct Ghidra and
raw PE reviews find no interior entry or table; eleven trailing INT3 bytes
precede Draw0. Evidence:
`.analysis/screen-effect-colored-rectangle-review-20261130.txt`,
`.analysis/screen-effect-colored-rectangle-extents-20261130.txt` and
`.analysis/screen-effect-colored-rectangle-cold-20261130.log`.

## Exact three-phase update (2026-12-13)

Mode 8 now matches its complete 361-byte contribution. Use signed local rise
and hold durations, compare the signed elapsed time against their sum, then
add the signed decline duration for the third comparison. Keep the decline
numerator and divisor unsigned as the target's x87 conversion requires.
This distinguishes the signed boundary expression from the unsigned sum in
the numerator; VC9 emits the native LEA plus memory ADD at +0x6C instead of
three instructions. The complete 124-instruction owner and all 14 address
fields replay with zero differences. The same family cold-replays all six
exact update callbacks. Evidence: `.analysis/gpt-web-20261213t/`,
`screen-final-strict.json` and `screen-affected-cold.log`.
