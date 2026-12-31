# Animation interpolation, layer dispatch and allocation


## Current pair-tween comparison

`StepAnimationFloatPairTween` is a 673-byte owner with 221 instructions and a
`0x28` frame. Its recipe now shares the current `AnimationTween` cold image
with the integer vector. The strict comparator replays its four native fields:
the timer call, scale address, double `3.0`, and factor call. Only `+0x11A`
and `+0x11D` differ. The verified `animation-execution-tween-context` support
owner shows the same two differences in a masked diagnostic. Evidence:
`.analysis/tween-next/{goal-pair-native-owner.txt,goal-pair-current-strict.json}`
and `.analysis/anm-last/pair-tween-current-verified-support.log`.

The maintained mode-17 source now expresses the second mutation as
`self->control2 = self->target + self->control2`. Its X-component x87 sequence
matches native. The remaining two bytes are the Y-component memory operands:
native loads `[edi+0x1c]` and adds `[edi+0xc]`; the candidate loads
`[edi+0xc]` and adds `[edi+0x1c]`. Both are valid commutative float additions,
but operand order remains part of strict code-generation matching.

2026-11-27 controls, all in the real frontier context: a D3DX-style member
`operator+`; `control2 + target` with either operator form; a field-by-field
operator body; `initial = initial + control2` (drops the native `previous`
stack copy, 661 bytes); `previous + control2` in the first statement; and
`Add()` in the second. In every form VC9 loads the right operand first for X
and the left operand first for Y, so one component is always reversed;
native loads `control2` first for both. Trace commutative-operand selection
in VC9's x87 code generator before trying more operand spellings. `LfFPCanonicalForm` (RVA 0x1F43E0) only
rewrites binary FP tuples into the ST0 form; the swap itself is more likely in
a caller of `LoFinalTupIsCommutative` or `TupIsCommutative`. The same rule
decides the two `ResetStageMesh` add operand orders.
`.analysis/compiler-vc9/claude-dis-c2.py NAME_PREFIX` disassembles c2.dll
publics with named call targets.

A controlled VC9 `/Op` build used a separate output directory and did not solve
the two-byte gap: with the original aggregate operand order it moved the
mismatch to X, and combining `/Op` with the swapped expression retained the Y
mismatch. The current receipt still verifies the two differences at +282 and
+285. A dedicated inline addition with mixed operand order, Y promotion to
double, or explicit `/fp:precise` reproduces the same bytes. Volatile field
reads add 21 bytes and disturb the initial/result copy; naming that result
removes only five of the added bytes. See
`.analysis/animation-float-pair-{helpers,x87,result-lifetime}-20261204.log`.

Qualifying only the Y control read in the addition does restore native Y
operand order, but VC9 then delays the hidden result copy and spills both
sums. The direct constructor grows to 694 bytes; the explicit component
form with a retained return value reaches 673 bytes but has 95 differences.
The existing two-byte frontier remains the best candidate. Controls:
`.analysis/animation-float-pair-live-y{,-components}-20261204.log`.

A plain `float` snapshot of either Y input changes both loads without adding
volatile access. It keeps 673 bytes and all four fields, but leaves 13 byte
differences: Y now starts at `control2`, X starts at `target`, and two integer
stores move across the x87 instructions. Reversing just the X expression or
moving the declaration past the initial-pair update gives the same body.
The snapshot does not replace the two-byte baseline.

Read-only traces of the pinned C2 backend put the differing operand orders
at `Lower` exit, before general register allocation or x87 stack mapping.
Both links already have their final order on entry to
`PerformPreMappingPeepholes`. `LfFPCanonicalForm` is therefore too late to
explain why these forms differ. Each debugger link matched its ordinary
control over all 6,748 `.text` bytes. The next useful comparison is the
argument loads entering `LowerFloat`, not another reversal of `operator+`.
Evidence: `.analysis/pair-tween-mode17-source-{use,order}-20261204.log` and
`.analysis/compiler-vc9/pair-x87-{base,snapshot-control-y}-20261204.txt`.

The primary owner of `animation-execution-tween-context` is `ExecuteAnimationVm`,
now exact at 12,056 bytes with all 415 linked fields replayed. This does not
make the separate pair-tween body exact. The earlier 11,976-byte interpreter
and `0xD4` frame belong to a historical build of that context. See
[the final interpreter comparison](ANIMATION_EXECUTION.md#finish-the-two-strip-loops).

A rejected 2026-11-23 expression experiment is saved in
`.analysis/AnimationTween.mode8-components-20261123.cpp`. It produced a 677-byte
pair owner with 219 normalized byte differences and 219/221 aligned keys. The
old 359-byte-difference figures below are earlier snapshots, not the current
baseline.


Historical topic snapshot (2026-11-20): twenty-two source mappings covered
3,129 target bytes, including the four interpolation owners and renderer
updates/layer/allocation. The four large interpolation bodies and two update
bodies were non-exact at that snapshot. Its 2,047-candidate inventory and
22-boundary/origin counts are superseded by the current generated project
inventory in PROGRESS.md; they are not current TH11 totals.

The origin conclusions from that review remain: interpolation, scalar field
access and engine roles do not prove original authorship or distinguish
templates, headers or reused code. No Ghidra function was created by that
topic review.

| Function | Address | Target bytes | Recorded candidate / diagnostic differences |
| --- | --- | ---: | --- |
| StepAnimationIntVectorTween | 44E4B0 | 768 | 768 /339 |
| StepAnimationIntScalarTween | 44E7C0 | 332 | 321 /283 |
| StepAnimationFloatPairTween | 44E910 | 673 | 673 /33 at HEAD `1cc8b50` (four fields replayed) |
| StepAnimationFloatScalarTween | 44EBD0 | 331 | 326 /282 |
| UpdateAnimationRenderer | 455480 | 221 | 231 /180 |
| UpdateOtherAnimationRenderer | 455560 | 249 | 232 /193 |
| DrawAnimationRendererLayer | 455660 | 127 | 127 / 2 after nine fields; prior exact claim withdrawn |
| AllocateSceneAnimationVm | 4569C0 | 177 | Exact;5 fields |
| ResetAnimationScalarTweenTime | 44ED80 | 52 | Exact;1 field |
| Four interpolation factors | 44EDD0 /44EE00 /44EE30 /44EE60 | 39 each | Exact;1 field each |

These rows describe historical measurements. Both scalar tweens now have
canonical exact proofs; only the float pair and integer vector remain open
in the narrow `AnimationTween` image.

## Renderer-layer call scheduling gap (2026-11-26)

A fresh affected cold replay of `DrawAnimationRendererLayer` resolves all nine
fields and preserves the complete 127-byte PDB contribution, but the two MOVs
before `DrawByMode` are reversed. Native sets EAX from the VM in ESI, then ECX
from the renderer in EDI; the candidate sets ECX first. Only bytes +76/+78
differ after complete field replay. The callee's private registers agree.

The manifest still named the earlier explicit-fastcall member, although
`5cd7357` changed the source to an ordinary member. Correcting that decoration
exposes this scheduling gap. Separating the renderer owner into a real `/GL`
support TU, with the same profile and bodies, produces the same two differences.
That result withdrew the exact claim at the time. The later renderer
dispatch checkpoint (`ffc04a74`) restored the full 127-byte proof in
`draw-animation-renderer-layer`, with all nine fields replayed.

Evidence: `.analysis/gpt-6.1-sol-execution-timer-consumer-resume.log` and
`.analysis/gpt-6.1-sol-renderer-layer-context-control.log`. The HUD front-draw
caller has only the stale decoration: its complete 105 bytes and five fields
pass after the binding correction.

## Interpolation types and arithmetic

Four physical layouts are independently distinguished by target arithmetic,
copy sizes and timer offsets. Integer XYZ has four12-byte value slots followed
by a20-byte timer, duration44 and mode48. Integer scalar and float scalar use
four4-byte values, timer10, duration24 and mode28. Float pair uses four8-byte
values, timer20, duration34 and mode38; it is not another XYZ vector. Size
assertions retain4C/2C/3C/2C layouts without claiming original class names.

For positive duration, each function calls the real timer advance459270 and
then re-reads duration. When current reaches duration, it sets timer current to
duration, previous to duration-1 and fraction to rounded float duration, clears
duration and returns initial for mode7 or target for other modes. Timer
initialization installs scale4A7948 and flag bit0 when needed. Nonpositive
duration skips this advance/completion gate, then executes the selected mode;
no divide-by-zero or nonpositive-duration recovery is invented.

Mode7 adds target to initial and returns the updated value. Mode17 adds
control2 to initial, then target to control2, returning the updated initial.
Integer additions/subtractions retain32-bit wrap through unsigned arithmetic.
Float pair operations preserve aggregate rounding phases. These actual
position/velocity mutations are distinct from ordinary interpolation.

Mode8 uses rounded float progress `time.fraction / duration`. With double `t`
promoted from that value, four coefficients round individually to float:

- initial: `((t - 1) * (t - 1)) * (t + t + 1)`;
- target: `t*t * (3 - 2*t)`;
- control1: `(1 - t) * (1 - t) * t`;
- control2: `(t - 1) * t*t`.

Integer XYZ converts every weighted component to integer before adding the
four integer vectors:12 native float-to-int conversion calls at4864E0. Integer
scalar instead sums all four weighted terms, then converts once. Its ordinary
path also adds initial before conversion; integer XYZ converts each delta
product before adding integer initial. A shared generic integer evaluator
would erase these observed truncation differences and is not substituted.

Float pair mode8 rounds component products and successive aggregate sums to
float. Float scalar keeps the arithmetic chain until its final float return
rounding. Ordinary modes use the actual factor function, signed/int or float
differences as appropriate, and the corresponding target-minus-initial path.
No clamp, saturation, reinterpretation of integer channels or replacement
math library is added.

The four39-byte factors divide fractional timer value by signed duration,
round the quotient to float, and call real EvaluateStageEasing459730 only for
unsigned mode-1<=15. Otherwise they return the quotient. The final float
store/reload matters. Scalar int/float factors have equal target bytes but
remain separate complete owners. Easing's own already reviewed764-byte
code/table ownership is not reinterpreted or newly credited here.

## Large-body compiler work

The first integer XYZ source produced723 bytes/647 diagnostic differences.
Explicit value snapshots for the mutating modes and separate completion
returns restored the full768-byte size and reduced differences to464. Returning
four coefficients as a real float aggregate reduced differences further to345.
That aggregate expresses the independently observed coefficient rounding; it
adds no inert code or padding.

That historical aggregate candidate used frame0x48 instead of native0x40. The
current integer value constructor and independent coefficients recover frame40
as described below; completion copies/epilogues and scheduling still differ.
Equal length and frame do not close any part of the full owner. Scalar/pair
diagnostics in the table likewise retain all instructions through their final RET or actual
float-to-int tail jump, not a prefix chosen to fit a comparator.

A four-output-reference coefficient helper gave integer scalar323/268, float
pair619/574 and float scalar328/263. The aggregate form gives321/263,
615/581 and326/269. It is retained for the coherent four-coefficient value
representation and improved large integer-vector result; the remaining paths
stay explicitly non-exact. Earlier handoff/compiler hypotheses were not used
as byte evidence.

With an opaque easing declaration, the four factor candidates were40 bytes:
they pushed curve on the stack. Compiling the maintained StageEasing source as
real support naturally recovered the native EAX-curve/stack-progress contract
and all four39-byte bodies. No ABI declaration was falsified to remove the
push. Similarly, real AnimationImmediateDraw support replaces two stack pushes
with the native private register call and closes layer draw127; the opaque
context was125 bytes with32 differences.

## Pair value and hidden-result ABI checkpoint

Fresh full direct Ghidra review retains the complete673-byte pair owner,221
instructions, six returns, no foreign interior entry and15 CC bytes before the
next owner. A fresh caller query finds only ExecuteAnimationVm44B4B0; the actual
call is44DBEC. Native EDI receives the tween and EBX receives caller storage;
each of the six paths writes both DWORDs to that buffer and returns its pointer
in EAX. The physical two-float value remains eight bytes, with four value slots
and the same timer/duration/mode offsets.

The earlier POD pair compiled to an EAX/EDX bit result. The maintained pair now
has a two-component constructor that initializes X/Y from its arguments, and
helpers construct their actual arithmetic results through it. This naturally
recovers the reviewed hidden-result interface under the existing /GL profile.
It models a value type; it does not prove the original nominal math class,
constructor API or TU partition. The original diagnostics for other rows above
retain their separate interpolation/renderer contexts.

The earlier 673/359 report was superseded first by the `1cc8b50` 673/33
checkpoint and then by HEAD `4adaf18`: 673/frame28, four relocation fields
replayed, 2 differing bytes and 221/221 aligned instruction keys. Mode8 x87
scheduling now aligns; only the mode-17 Y-component operand order remains. The
preceding POD candidate used a different result ABI and is not comparable.

Static arithmetic paths for modes7/17/8/ordinary contain target23/35/93/38 versus
source23/35/92/38 instructions. Corresponding float-round stores are2/4/19/7 on
both sides. A bounded operand trace now follows fields, temporary stores and
the result buffer through these four paths. Graphs agree only after commutative
add/multiply operand normalization; strict order still differs in17/8. This is
not an exceptional-value/status or full-function semantic proof. Separate X/Y
locals before pair construction were byte-identical in the earlier value model;
repeating that spelling is unhelpful.

The older 12,296-byte / frame-E0 caller figure is a historical full-owner
snapshot. The current tween-context interpreter is 11,636 bytes with frame
`0xD4`, VM pointer ESI, and 1,139/3,308 aligned instruction keys; native uses
frame `0xCC` and VM pointer EDI. The pair caller's EDI/EBX/EAX hidden-result
contract is modelled, but the result-buffer home and whole-interpreter frame/
register assignment remain open. The thirteen accepted factor/duration/
scalar-setting units affected by the shared header/source remain historical
exact proofs; do not infer new exact credit from this diagnostic context.

## Hermite grouping and pair temporary lifetimes

Fresh direct Ghidra reviews and bounded x87 operand traces establish the first
coefficient's multiplication grouping in all four complete interpolation bodies:
square t-1 first, then multiply by t+t+1. The old left-associated expression
multiplied the factor by one delta before the second delta. Matching float-store
counts had not detected this operand-tree difference. The shared helper now
uses the reviewed grouping; the other three coefficients keep their formulas.

The pair path uses four separate float coefficients and a named final pair for
both mode8 and ordinary interpolation. These are actual arithmetic values: the
rounded progress and promoted t are the same calculations previously inside
Hermite. A named pair restores the observed float temporary followed by DWORD
copies to the result buffer. Keeping independent coefficients instead of the
aggregate recovers the native28-byte frame and all local homes in that path.
No new class constructor, ABI declaration, padding or instruction is introduced.
These compiler observations do not identify the original math class or TU.

| Historical full-animation context snapshot | Prior source bytes / differences | Historical candidate bytes / differences |
| --- | ---: | ---: |
| Integer XYZ768 | 768 /353 | 768 /348 |
| Integer scalar332 | 329 /282 | 329 /286 |
| Float pair673 | 644 /597 | 673 /359 |
| Float scalar331 | 332 /279 | 332 /280 |

All complete bodies and fields remain in each comparison. The shared grouping
is retained from operand evidence even where the whole-byte diagnostic worsens.
The complete12292-byte interpreter is byte-identical to the prior candidate
after all407 fields replay; its pair result buffer remainsB0 versus native88.

Historical rejected probes: an explicit field-copy constructor gives648/569 but adds four
float-round stores to each of modes7/17, failing to reproduce their2/4 stores.
Named results with aggregate coefficients give674/frame30/625; separate
coefficients recover673/frame28/359. Using cached duration gives640/599 and
drops a target stack store. Reversing coefficient-B operands with a direct-field
completion comparison gives675/627 and retains the extra duration-register copy.
These variants receive no partial or masked credit.

Remaining pair gaps at HEAD `4adaf18` are the two Y-component mode17 add
operand-order bytes. Full extent, 221 instructions, six complete result returns
and frame `0x28` agree; 2 bytes differ after the four relocation fields and
221/221 instruction keys align. The function remains non-exact. Historical
cold replays of the fourteen shared-header exact units
are not new exact credit; use the generated ledger in PROGRESS.md for current
exact totals.

## Integer XYZ value and actual color consumers

Fresh direct Ghidra retains44E4B0..44E7AF:768 bytes/274 instructions, no table
or foreign interior entry; the following four-byte getter is separate. EAX
supplies the tween, EBX supplies12-byte output storage, and all six returns
write all three words and return the storage pointer in EAX. Both native color
calls44DB94/44DC50 pass EBX=ESP+24 and read three BYTEs directly from that
stack temporary, in Z/Y/X order, before publishing primary/alternate RGB.

The maintained integer value now has a three-component constructor assigning
its actual X/Y/Z fields. Add/Subtract/Scale construct their actual results;
no default/copy constructor or layout/ABI annotation is added. Mode8 uses four
independent rounded coefficients, with the same progress/promotion/formulas.
This combination recovers frame40 from48 while retaining768 bytes/274
instructions. All19 fields replay with339 full differences, down from348,
in both the public full-animation and canonical tween contexts. A constructor
alone gives370 differences; independent coefficients alone give frame50/336.
Neither isolated result is retained. Nominal class, constructor API and original
TU remain hypotheses; layout stays12 bytes and tween4C.

The current canonical AnimationTween link and the private constructed-result
interpreter graph both reproduce 747 of 768 bytes after all 19 fields are
replayed. Their only difference is `+0x2A5..+0x2B9`, before the ordinary
interpolation path's first float-to-int conversion. The window contains the
same eight instructions in a different order: native loads `initial.z` before
loading the factor, issues both remaining integer subtracts before `FMULP`,
and saves the Y difference before `FXCH`. The complete timer gate, mode 7/17,
and mode 8 already agree. The constructed result type does not alter this gap,
so resolving it can serve both the maintained helper and the interpreter's
`0xCC` caller. The 21-byte gap reproduces in the cold maintained VM and
in `rng-strip-view-second-via-vm`. Reordering the pure delta calculations
or binding the factor by reference keeps the gap. Calculating the delta
before the factor moves that call from `+0x285` to `+0x2AC`; updating the
vector in place instead moves the three conversion calls. Linking the real
VC9 `ftol2.obj` in place of the `__ftol2_sse` address anchor leaves the same
21 differences and the same normalized VM. See
`.analysis/anm-resume/color-factor-{controls,audit,inplace-audit,partial-audit}.log`
and `.analysis/anm-resume/crt-control/{relink,vector-audit,vm-delta}.log`.

`step-animation-int-vector-tween` now records the 19 native fields in the
ordinary `AnimationTween` unit. Its cold primary contribution reproduces
the 768-byte extent and the same 21-byte window. All 16 exact siblings pass
against that one cold image. In the verified VM support graph, naming the
delta and scaled result or writing the three delta expressions directly
ties the baseline; copying either input vector does not improve the schedule.
See `.analysis/tween-next/{int-vector-frontier-cold-strict.json,int-vector-frontier-shared-checks.log,int-vector-ordinary-result-flow.log}`.

A bounded static trace covers7/17/8/ordinary arithmetic after the timer gate.
All12 mode8 float-to-int arguments and their X/Y/Z conversion sequence agree
strictly; the ordinary path has three agreeing arguments. Output graphs agree
using only modular32-bit integer-addition reordering/flattening; no floating
commutation is required. Completion traversal checks all six full-buffer
returns. Factor/conversion operations remain opaque, self/result are disjoint,
and timer/status/exception/alias/full-runtime semantics are not established.

The two actual interpreter consumers now also read BYTEs directly from their
stack result, replacing DWORD reads through returned EAX. Their buffer is28
versus native24 and byte-register allocation differs. The full owner grows
12292 to12296 bytes, differences11727 to11741 after407 fields; ring/arc x87
add ordering and alignment code also change. FrameE0/VMEBP/no8 alignment,
262/260 calls and all416 static opcode skeletons remain. The target-backed
callee frame and consumer access forms motivate this retained type model;
the whole-byte diagnostic is not monotonically improved. No exact credit.

Other complete probes rejected: explicit weighted vectors and returning stored
initial are byte-identical to their respective coefficient baselines; output-
reference coefficients give frame48/507, or frame38/535 with the constructor.
For the pair, reversing timer-helper arguments or scalar/component multiplication
is fully byte-identical after four fields; direct helper results give677/551,
and 2.0*t gives673/367 with a changed ordinary-Y operand order. These probes
do not resolve the main alignment/frame or pair temporary-home gap.

The current source/header change cold-replays the same fourteen existing exact
units in two canonical families, all zero differences. Source mappings,
reviewed boundaries and234 exact functions/27,546 bytes are unchanged.

## Renderer update and layer traversal

The31 extra VMs at renderer7B563C are sentinel storage. Update455480 clears
next-draw fields at+1C of the first29 and builds29 local tail pointers. It
walks activeHead7B562C, saving the update-node next before callbacks or reclaim.
Flag bit26 causes immediate reclaim. Otherwise callback410 runs first and its
return is ignored; the actual44B4B0 interpreter then runs. A nonzero interpreter
result reclaims the VM; a surviving VM appends to its layer chain via+1C.
Every visited VM increments processedVmCountB8, including reclaimed VMs.

Update455560 first clears processedVmCount and the last two sentinel next-draw
fields. It walks otherHead7B5634 with the same callback/interpreter/reclaim
order. Surviving layer values other than29/30 become29. Its native biased
stack addressing is represented by a real two-element tails array indexed
layer-29, without an out-of-bounds31-element fiction or extra initialized slots.

Layer draw starts at `additionalVms[layer].nextDraw`. Bit26 suppresses both
callback414 and DrawAnimationVmByMode451EF0. Callback return is ignored and
nextDraw is read after drawing, so no pre-saved next is invented. There is no
layer clamp. All three functions independently test runtime flags8000 at entry
and exit, entering/leaving critical section9 and updating its byte depth.
They return chain status1.

The earlier update contexts lacked native8-byte stack realignment while the
interpreter was opaque. Its complete12056-byte owner now has maintained source;
the current full-family candidate still lacks native alignment. Renderer-update
closure and the interpreter's remaining frame/register gaps stay non-exact.

## Pool allocation and physical fields

Allocation reads signed nextPoolSlot4350BC through the global renderer4C3268.
It considers the current slot and, if occupied, advances using signed remainder
4096 and checks exactly one more. If that is also occupied, it allocates434
bytes, constructs a real StageEmbeddedVm and resets it. Native reset is still
called on the null allocation branch; no recovery is invented. A free pool
slot is merely marked used, relying on the reviewed reclaim/reset lifecycle.
All outcomes advance nextPoolSlot once more before returning the selected VM.
There is no scan of the other4,094 slots.

This recovers nextPoolSlot in the prior unknown4350BC prefix and confirms
used[4096] at4340BC. Header assertions check both offsets and the unchanged
7BD894 allocation size. Processed B8 and the already observed publication
counter7BD888 now have physical field names. Existing constructor/destructor,
buffer and reclamation source logic did not change.

## Small owners, extents and cold evidence

Nine newly recovered tiny owners are complete, independent functions:
44E7B0/4 reads integer-vector duration;44EBC0/4 reads pair duration;
44EDC0/4 reads scalar duration;44ED20/4 stores mode;44ED70/4 stores duration;
44ED30/5,44ED40/6,44ED50/6 and44ED60/6 copy pointed floats to the four scalar
value slots using x87 load/store. These physical names do not prove original
classes. Eight have exact proofs; duration setter44ED70 differs in one register
encoding byte and remains source-only. No arbitrary register promise is added.

The complete52-byte reset changes only the scalar timer prefix: lazy scale/flag
initialization followed by previous-1, current0 and fraction0. The value types
in its shared physical prefix remain unknown. It does not clear values,
duration or mode. Full reset code retains its sole scale-address field.

The integer-vector owner ends44E7AF; a separate getter starts immediately at
44E7B0. Other tiny entries are separated by CC padding. The explicit small-gap
review has two external interior references, both to the already partitioned
44ED80 reset entry; none reaches an instruction inside an individual function.
No jump tables, borrowed padding or cropped extents enter these proofs. The
original250-instruction vector query was truncated, so a separate full768-byte
explicit span supplies complete target review.

Canonical families are `AnimationTween` and `AnimationRendererDispatch`.
Fifteen new full primary-TU contributions replay551 bytes and19 independently
reviewed fields with zero differences. Fields bind easing459730, scale4A7948,
renderer4C3268, allocation45FCE4, VM ctor402270/reset401FD0, draw451EF0 and the
existing runtime/critical-section/IAT cells. Because the renderer physical
header changed, the two directly affected old units (buffer487/reclaim273)
were also cold-replayed, retaining760 bytes and29 fields. The17-unit selection
contains only15 new and these two affected old owners. No full cohort or broad
behavior suite was run; Oracle/build infrastructure is unchanged.

## 2026-11-14: shared tween template corrections

The four animation step functions (44E4B0, 44E7C0, 44E910, 44EBD0) follow the
same template as the stage tweens (see [STAGE_TWEEN](STAGE_TWEEN.md)). Two
findings from the stage fog step carry over:

- There is no `duration` local. Reading `self->duration` at each use
  reproduces native's reload into ECX and the extra stack store for the inlined
  timer reset.
- Hermite weights use the float progress directly with `2.0 * progress`. The
  float pair and scalar steps use `a = (2p+1)*((p-1)*(p-1))` and
  `b = (3-2p)*(p*p)`; the int-vector step instead matches
  `a = (p-1)*(p-1)*(2p+1)` and `b = p*p*(3-2p)`, so the operand order is not
  uniform across instantiations.

**StepAnimationFloatScalarTween 44EBD0 (331 bytes) is exact** (unit
`step-animation-float-scalar-tween`). Its mode 8 does not precompute the
weights: each is written inline in the sum and rounded to float,

```cpp
float t = self->time.fraction / self->duration;
return static_cast<float>(
    static_cast<float>((t - 1.0) * (t - 1.0) * (2.0 * t + 1.0)) * self->initial +
    static_cast<float>(t * t * (3.0 - 2.0 * t)) * self->target +
    static_cast<float>((1.0 - t) * (1.0 - t) * t) * self->control1 +
    static_cast<float>((t - 1.0) * t * t) * self->control2);
```

The other operand orders for the first two weights produce 95..100/124
aligned instructions; only this one spills `1-t` as a double exactly as native.
The int scalar step uses the same form but VC9 avoids that spill here
(324/332 bytes, 97/120); operand-order and `int * weight` variants did not
change it.

The two event/render controls and the fan/reset control preserve the exact
331-byte float scalar body and its four fields. Both VM calls bind to that
body at native field offsets `+0x27F2` and `+0x2811`. In the same graph the
int scalar calls already sit at native `+0x2717` and `+0x27D3`. Its body
still lacks the double `1-t` spill and uses EDX, not ESI, to carry the initial
integer across the factor call. The spill accounts for the four-byte frame
increase, and the longer Hermite block pushes its entry branch into the
near encoding. In the current composed VM, casting the integer channels
explicitly leaves the 324-byte scalar unchanged. Naming just the double
`1-t` makes it 343 bytes and shifts the Hermite constant field two bytes
past native; naming both complements restores that field offset but
leaves the arm seven bytes too long. The ordinary path still uses EDX in the
controls that retain its full shape. See
`.analysis/anm-resume/{int-scalar-review,int-scalar-complement,int-scalar-convert}.log`
and `resume/anm-int-scalar-hermite.txt`.

Earlier family measurements: int vector 768/768 bytes (254/274 instructions
aligned; final-add register scheduling remains), float pair 673/673 (217/221;
one mode-8 scaling schedule), int scalar 321/332, float scalar 324/331. The
scalar setter 44ED70 was an uncalled copy with the
EAX-this/ECX-value convention; it needs its real inlined use in this TU.
Using it inline only for the scalar step's `duration = 0` makes LTCG
constant-propagate the zero into the copy (`mov [eax+24],0`), so native must
also have a use with a variable duration (probably the script setter path).

### A progress reference recovers the integer Hermite block

Binding the mode-8 progress to `const float &t` restores the double `1-t`
spill and the native 332-byte size of `StepAnimationIntScalarTween`. All
six fields replay in the maintained and constructed-return contexts, and
both complete VM owners are unchanged after field replay. Five bytes still
differ in the default path: C2 keeps the initial value in EDX across the
factor call and subtracts it from EAX, instead of keeping it in ESI and
subtracting it from EDX. A value snapshot of both channels gets ESI/EDX
right, but hoists the target load before the factor call. Member receivers,
a separate `/GL` factor object and the real VC9 `ftol2.obj` retain the
five-byte gap.

The cold primary reproduces the whole warm VM, including all 415 fields
and 104 selectors. All 45 affected exact units passed: 42 in
`$HOME/th11-scalar-hermite-cold` with the committed script reader, and three
path-salted leaves at the canonical checkout. See
`.analysis/anm-resume/{scalar-hermite-cold,scalar-hermite-cold-canonical,scalar-hermite-cold-owner,int-scalar-before-factor,int-scalar-real-ftol}.log`.

### Keep the factor's inline definition and its call

Defining `AnimationIntScalarTweenFactor` inline but retaining
`__declspec(noinline)` makes the default path keep the initial value in ESI
across the call, then load and subtract the target in EDX. The old
out-of-line definition with `noinline` still gives the five-register-byte
gap; ordinary `inline` without the attribute grows the step to 346 bytes.
Byte-identical debugger relinks show why: the out-of-line definition
publishes EAX/ECX scratch, whereas the inline definition uses the default
set including EDX. The initial value can no longer stay in EDX across
the call (`int-scalar-inline-scratch-trace.log`).

The cold `AnimationTween` family in `$HOME/th11-scalar-factor-inline-cold`
matches the entire 332-byte step and 39-byte factor after replaying their
six and one fields, respectively. All 46 exact units that compile
`AnimationTween.cpp` passed: 16 in the narrow family, 27 in the scoped
replay, and three path-salted leaves at the canonical checkout. The only
other source caller of the factor is the narrow probe. Both cold VM
frontiers retain their prior code and linkage roles; the aligned VM
diagnostic retains 104 native selectors and its 68-byte code gap. See
`.analysis/anm-resume/int-scalar-inline-factor*.log` and the
`int-scalar-inline-factor-cold-{step,factor}.json` proofs.

### Exact scalar duration setter (2026-12-11)

The 44ED70 setter's value-first source signature restores the private
EAX scalar view and ECX duration at offset 24. The generic tween probe
uses the same signature; no other maintained caller references it.
Cold complete four-byte primary-TU proof has no fields and zero
differences. All 15 units in the existing context pass. The original
class and parameter declaration order remain unproved independently
of the observed private ABI. Wider shared-source consumers are pending.
Evidence: .analysis/gpt-web-20261211-resume14/tween-strict.json,
tween-cold.log and setter.log.

## Independent retained tween field and reset entries (2026-12-13)

Six previously unnamed complete owners in the 44F180..44F3F3 area
are byte-identical to independently reviewed counterparts at 405B50,
405B30, 419B70, 419AE0, 405C60 and 44ED80, respectively. The surrounding
integer-vector/scalar tween layout explains their four three-word
copies and two lazy timer resets. Use the existing physical tween
views and ordinary assignments / StageTimerView::SetFrame(-1). In
particular, the +0Ch copy describes the tween's target, not an
assertion that it is the same nominal motion member as 419AE0.

The separate AnimationTweenCopies.cpp context reproduces all six
public primary-TU PDB contributions (175 bytes total), including
the two DIR32 scale-pointer fields at +31 targeting 4A7948. All six
pass full cold strict replay in one context. There are no artificial
bytes or padding. Original nominal template/class/TU and authorship
remain indeterminate; no incoming entry references have been
established. Evidence: `.analysis/gpt-web-origin3-20261213/
complete-body-duplicates.json`, `tween-copies-cold.log` and the
six strict reports.

### Retained integer-vector operations

`SubtractRetainedAnimationIntVector` at `0x44EED0` subtracts the ECX vector
from the EDX vector using 32-bit wrap and writes the result through EAX.
Returning a C++ aggregate by value reproduces all 27 bytes with no link
fields. The adjacent `0x44EF20` addition is still open: in the nearest
27-byte control the operand registers are exchanged, leaving seven
differences. This establishes the out-of-line subtraction, not the
inlined schedule in `StepAnimationIntVectorTween`. Evidence:
`.analysis/tween-next/{goal-retained-int-vector-ops.txt,goal-retained-int-vector-subtract-cold-strict.json}`.

The separate scale at `0x44EEF0` multiplies three signed integer components
by a float and truncates each result to integer. Returning an aggregate by
value reproduces the private EDI input, ESI hidden
result and stack float. Its x87 schedule loads the next component before
publishing the previous result, unlike the otherwise similar explicit
output-pointer variant (48 bytes, 11 differences). The complete 48-byte
owner, including three conversion calls, matches. The independently
recovered physical vector layout does not establish nominal source ownership.
Evidence: `.analysis/gpt-web-20261214h/vector-scale-strict.json`.

### Retained integer scalar setters (2026-12-14)

The six independently reviewed entries at `0x44F360..0x44F3B5` correspond
physically to the integer scalar tween used by the alpha setup. Duration and
mode write the signed fields at +0x24/+0x28. The other four take an integer
pointer and copy into initial/target/control1/control2 at +0/+4/+8/+0xC,
not through the x87 path of the float scalar copies. Each maintained C++
function has its own cold public PDB owner, with dynamic inputs and its
observed private register ABI. All six strict comparisons pass (31 bytes,
no linked fields). Original nominal template ownership remains indeterminate.
Evidence: `.analysis/gpt-web-20261214u/int-scalar-cold.log`.
