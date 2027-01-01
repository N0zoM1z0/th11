# Secondary pair interpolation, vector leaves and CRT floor

This checkpoint reviews the complete4191F0/673 interpolation owner, its nearby
state/vector leaves and the real floor dependency of459A30/99. Evidence is the
original hash-pinned Japanese TH11 image, direct local read-only Ghidra queries,
independent PE decoding and pinned VC9 RTM21022 compilation. The diagnostic
images are never executed. Original class/header ownership remains unresolved.

## Complete interpolation source

The earlier source evaluated coefficient a as `(2*t+1)*(t-1)*(t-1)`. Independent
x87 stack reconstruction in all three native owners4191F0/673,405240/883 and
4055D0/737 instead establishes `(t-1)*(t-1)*(2*t+1)`: the square is formed first.
The source now preserves that multiplication tree. Coefficient b is spelled
`(3-2*t)*(t*t)` so VC9 also forms the square before multiplying the other factor.
Both retain double arithmetic and the observed float coefficient boundaries;
c/d and the rounded scale/add chain are unchanged.

Modes7/17 capture the previous initial vector before arithmetic, then publish
initial/output components in the observed order. Completion has distinct target
and initial returns. These natural changes recover the native EDI receiver,
frame28, six returns and full673-byte size. That checkpoint had 360 differences
after pairing four fields, versus 352 in the narrower context and 627 in the
former 632-byte build. The output-buffer/returned-pointer contract is observed;
nominal vector-return ABI and original member ownership remain open.

Private alternatives tested vector arguments by value, an actual member/free
adapter, all real callers, timer setter/reference spelling, terminal snapshots
and component publication. No invented constructor, frame alignment, volatile
access, padding or ABI declaration was used to force a match. Terminal snapshots
alone worsen673/356 to673/363; component publication gives673/352. A member model
and broad by-value copy do not improve the complete comparison.

The full4230-byte state caller is rebuilt with actual pair and math definitions.
It emits4161/3261; independent review again confirms all64 direct-call target
multiplicities, three callbacks and five returns. This is source/flow evidence,
not an exact or runtime claim.

That earlier shared StageTween correction left vector883 at source785/824
and fog737 at536/643 in its then-current context. Both now have separate exact
proofs documented in [STAGE_TWEEN](STAGE_TWEEN.md); those later contexts do not
close the pair owner.

The 2026-12-03 bounded pair controls keep the current source: an aggregate
result snapshot gives 673 bytes/364 differences, a local timer setter gives
669/510, and combining them gives 669/542. Earlier full comparison:
`.analysis/secondary-pair-tween-current-20261203jb-full-replay-20261201.json`;
controls: `.analysis/secondary-pair-tween-storage-controls-20261203jc.log`.

The actor's class-returning 3D tween does not transfer directly to this
pair tween. In the same aligned graph, returning a non-POD two-float
class gives 669 bytes and grows the caller from 4,214 to 4,278 bytes.
Using the timer-reference form recovers the 673-byte pair extent but not
its instructions; the caller still grows. Keep the explicit output buffer
while working on the pair body. Evidence:
`.analysis/gpt-6.2-sol-boss190/resume/actor-pair-class-values.log`.

## The animation pair tween is the native twin

The actor step at `0x4191F0` and the animation step at `0x44E910` have
identical 673-byte native instructions after pairing their four address
fields. They share the timer and the `3.0` constant; their respective factor
calls are distinct. The actor caller sets up the result in EBX, and its
separate stack result does not overlap the tween being updated.

The new `step-secondary-pair-tween-backlog` primary-TU link shares the
factor's existing context. The unchanged actor source emits 673 bytes with
352 masked differences; its exact factor still passes. This matches the
actor dispatcher support contribution, so the narrow link is sufficient
for testing the pair body. Evidence:
`.analysis/pair-tween-next/native-shared-owner-and-actor-calls-goal23.log`
and `narrow-pair-cold-goal23.log`.

Expressing the actor result as a separate output slot lets VC9 finish the
state updates before copying the pair. The animation twin also supplies the
native timer reset and coefficient expressions. Copying the two rounded
Hermite components separately preserves the product and publication order;
a whole-pair copy changes both. The cold owner now
replays all four fields and differs at just `+0x109` and `+0x10C`, the two
memory operand bytes of mode 17's X sum. Reversing the control-update
helper's formal order fixes X but moves the mismatch to Y. All 15 affected
exact functions passed scoped cold replay, including the 4,230-byte actor
state updater; the separate 16,556-byte instruction dispatcher still has
its prior six differences.
Publishing the output before the control update keeps the extent but
changes 69 bytes. Updating the controls through an output reference or
copying their two words separately changes the extent. Keep the current
mode-17 publication order while investigating the X operands.
Evidence: `.analysis/pair-tween-next/{pair-motion-cold-strict-goal23.json,pair-motion-and-caller-cold-goal23.log,pair-motion-remaining-affected-goal23.log,secondary-workable-clean-source-goal23.log,mode17-output-publication-goal24.log}`.

Promoting only the mode-17 X sum to `double` in the aggregate shortens the
body to 669 bytes. The same promotion in a pair-returning helper keeps
673 bytes, but leaves both X operand differences and changes the Hermite
arm. Neither provides the native X load order. Evidence:
`.analysis/pair-tween-next/mode17-promoted-x-and-component-view-goal35.log`.

## Independently reviewed small owners

All twelve full spans have complete PE decoding, actual adjacent bytes,
flow/return and incoming-reference review; direct Ghidra reports no foreign
interior entries or tables. Eleven were absent from the candidate inventory;
419520 already existed. No entry is created at4195D0 inside scaling4195C0.

| Owner | Address | Full bytes | Observed contract |
| --- | --- | ---: | --- |
| SetSecondaryPairMode | 4194A0 | 4 | Write mode38 |
| SetSecondaryPairInitial | 4194B0 | 11 | Copy two words to00/04 |
| SetSecondaryPairTarget | 4194C0 | 12 | Copy two words to08/0C |
| ResetSecondaryPairControl1 | 4194D0 | 19 | Global4C3278/7C to10/14 |
| ResetSecondaryPairControl2 | 4194F0 | 19 | Same global to18/1C |
| SetSecondaryPairDuration | 419510 | 4 | Write duration34 |
| ResetSecondaryPairTimer | 419520 | 52 | Conditional initialization; current/fraction0, previous-1 |
| GetSecondaryPairDuration | 419560 | 4 | Read duration34 |
| StopSecondaryPairTween | 419570 | 8 | Clear duration34 |
| SubtractSecondaryPair | 4195B0 | 16 | Two rounded differences to output |
| ScaleSecondaryPair | 4195C0 | 23 | Stack float, two rounded products, RET4 |
| AddSecondaryPair | 4195E0 | 16 | Two rounded sums to output |

The two preset-copy functions use raw 32-bit component transfers and
reproduce both DIR32 references at offsets 2 and 11. Their exact
canonical units remain unchanged.

On 2026-11-18 the ordinary C++ SetSecondaryPairDuration source was
restored with typed (int duration, SecondaryPairTween *self) parameter
order in the existing dynamic VC9 /GL pair context. The optimizer
assigns EAX to the real pair receiver and ECX to duration, reproducing
the entire four-byte native MOV/RET sequence with no ASM, volatile
padding or copied machine code. The complete unique PDB primary owner
has no address relocations; strict cold replay passes with zero
differences and all 11 selected exact pair units also pass. Its
original game class/TU ownership remains unknown; the proof
establishes native codegen only.

AddSecondaryPair at 4195E0 is now also exact as natural C++.
Qualifying the two live input views as const volatile and evaluating
the right view before the left view recovers the x87 source-operand
order (ECX then EDX) without any ASM or artificial bytes. The actual
float additions still produce the two vector components and return
the output pointer. The pinned VC9 /GL primary-TU PDB owner contributes
all 16 native bytes, with no address fields; its canonical strict
cold replay reports zero differences. All twelve exact PairAccess
units also pass a targeted source-family cold replay. The historical
ASM-dependent proof stays withdrawn; class/TU origin is not asserted.

The complete 101-byte 0x4195F0 owner is independently reviewed: two stack
floats, double pi/tau comparisons, three rounded RET8 paths and the actual
0x418D20 caller. Its original machine-code body is **byte-for-byte identical**
to the separately exact `SecondaryProjectileAngleDifference` at 0x435480.
A distinct natural C++ `SecondaryWrappedAngleDifference` body now lives in
`src/SecondaryWrappedAngle.cpp`; the private pinned VC9 RTM `/GL` compiler
reproduces the complete **101 bytes / 34 instructions** in its own PDB owner.
Selected cold linked-PE replay checks all three native DIR32 constant fields
(pi at +0x10 -> 0x497E80, tau at +0x23/+0x45 -> 0x497E78) and reports zero
differences. Its original nominal class/TU identity remains unknown, and
this does not claim that two identical native bodies shared a single original
source file. The adjacent 0x419660/31 owner is the independently reviewed
SecondaryUnaryMathB cosine wrapper calling 0x486BA0.

## Additional independently exact angle owner (0x40B830)

The separately inventoried 0x40B830..0x40B894 helper was reviewed directly
in the original TH11 Ghidra program on 2026-11-19. The contiguous 101-byte
body has all 34 instructions, three `RET 8` exits, exactly one observed call
at 0x40ABF8 and **no external references into the interior**; the following
alignment bytes are not claimed. Its complete native bytes agree with the
independently proved 0x4195F0 and 0x435480 angle helpers.

The maintained natural C++ `SecondaryAngleDifference40B830` is a separate
source owner, using the same float-rounded pi/tau arithmetic, not an ASM
alias or jump shim. The selected pinned VC9 `/GL` cold linked-PE comparison
matches **101/101 bytes** with all three reviewed DIR32 constant bindings
(`+0x10` pi, `+0x23` and `+0x45` tau) and zero differences. Exactness proves
this full code contribution, not the unknown original class/TU ownership.
Evidence: `.analysis/duplicate-angle-and-viewport-review-20261119.txt`
and `.analysis/secondary-angle-40b830-strict-20261119.log`.

The adjacent 0x419660 cosine owner is now exact through normal C++ after
restoring the compiler's eight-byte-aligned live return local, which generates
the native 31-byte frame and float store/reload without ASM or padding.
The original translation-unit/nominal class owners remain unknown.

## Distinct 0x4287A0 one-turn angle owner (2026-11-19)

The original 0x4287A0..0x428804 body comprises 101 bytes and three
`RET 8` exits, with a real caller at 0x428716 and no foreign interior
references. Native PE and direct Ghidra show the complete body is identical
to the independently proved 0x4195F0 and 0x435480 angle-difference owners.
A separate natural C++ function `SecondaryAngleDifference4287A0`
reconstructs both rounded correction paths plus the uncorrected difference.
Selected VC9 `/GL` full linked-PE cold replay covers 101/101 bytes and
independently binds the pi constant at +0x10 and tau at +0x23/+0x45:
**zero differences**. The target's nominal original class/TU remains unknown;
no ASM, executable patching or artificial byte filler was used.

## Independent 0x428850 viewport predicate (2026-11-19)

Direct Ghidra and complete PE review identify a distinct 93-byte
`0x428850..0x4288AC` function. Five real callsites occur in three primary
owners; there are two `RET 8` exits and no foreign interior references.
Its four ordered, NaN-preserving screen tests use the same native text as
the earlier exact 0x419920 and 0x435560 predicates, but it is independently
compiled as a natural C++ member on a three-float physical point view.
Selected pinned VC9 normal-COFF cold replay proves the **full 93/93-byte
owner**, including independently resolved -192/192/0/448 float constants
at offsets +0xE/+0x1D/+0x33/+0x43, with **zero differences**. This
establishes source codegen for this owner, not the original C++ class name,
translation-unit partition or `/GL` ownership. No ASM or padding is used.

## Math source and real VC9 overloads

Complete source is added for both math dependencies:

| Owner | Target bytes | Source bytes / masked differences |
| --- | ---: | --- |
| QuantizeSecondaryMotionPosition459A30 | 99 | Exact (99/99) |
| RotateSecondaryVector458F70 | 86 | 82 /73 |

Quantization multiplies by double100, rounds the input to float, calls floor,
rounds its result to float and divides by double100 for each position component.
Rotation rounds sin/cos to float before its two component expressions. The
actual VC9 math.h float overloads delegate through sinf/cosf/floorf to double
functions and return float; this explains the rounded return/spill boundaries.
Explicit double calls, direct expressions, float API spelling, const locals,
reversed products and float first multiplication do not close the owners.
Native quantization has64-byte frame alignment; rotation has8-byte alignment.
No artificial aligned local or replacement math ABI is introduced. The actual
FSINCOS SetPolar459AA0/30 remains separately source-open.

## Vendor floor identity and corrected inventory

The old automatic486590 span claimed3113 bytes through4871B8 and merged unrelated
runtime helpers. Independent vendor symbols and CodeView S_GPROC32 lengths split
out these complete procedures:

| Vendor procedure | Target range | Full bytes |
| --- | --- | ---: |
| _floor | 486590..4865CF | 64 |
| __floor_pentium4 | 4865D0..4866B0 | 225 |

The dispatcher checks SSE2/math control state and tail-transfers either to the
225-byte procedure or fallback4870E4. The latter and other intervening helpers
remain separate unresolved inventory, outside these two vendor procedures.
Read-only explicit-span review agrees with both lengths, real transfers,
neighbors and absence of foreign interior references. The complete contiguous
289-byte vendor text has zero differences after all ten COFF fields are replayed;
all80 constant bytes at498500 also agree. No text is cropped to obtain identity.

| Local witness | SHA-256 |
| --- | --- |
| libcmt.lib | `bd8fe9fa475deb84014af41870182b447bb969c91661d7012ae8d1b26bb6a86c` |
| _floor archive member | `29a9401686c990e8ea2f5fee0e5353421dc83b51f50a7312da10ed2f5f66b4de` |
| 80-byte constant pool | `74d6360aa933292bc01e981280e089e4138849b57953f5b535b3217b6578b4d0` |

The archive is bundled in the local VC9 tool tree, but its hash is an observed
witness, not a pre-existing tools.lock component pin. Vendor debug metadata names
CRT tran/i386/floor_pentium4.asm, MASM and compid95521E/build21022. Combined with
the complete replay, this establishes library origin without attributing the
game's wrapper source to the CRT.

| Text offset | Kind | Symbol | Target |
| ---: | --- | --- | --- |
| 2 | DIR32 | ___use_sse2_mathfcns | 4C9CC4 |
| 9 | REL32 | __floor_default | 4870E4 |
| 58 | REL32 | __floor_default | 4870E4 |
| 74 | DIR32 | _Bns | 498510 |
| 99 | DIR32 | _S | 498540 |
| 182 | REL32 | ___libm_error_support | 486E07 |
| 231 | DIR32 | _One | 498500 |
| 257 | DIR32 | _NegZero | 498530 |
| 266 | DIR32 | _NegZero | 498530 |
| 274 | DIR32 | _NegOne | 498520 |

All raw addends are zero. Both procedures are library exclusions, with no
reconstruction/exact credit. The previously uncertain486590 callee is now the
real double cdecl floor; this resolves dependency identity, not wrapper codegen.

## Pair-access proof history

The initial eight-unit acceptance group covered 130 bytes. Its timer reset
receives the pair in EAX and binds `g_AnimationTimeScale` at `4A7948`; including
the real body preserves the complete host's five no-push reset calls. Later
setters and the addition owner have their separate complete proofs above.
Current membership comes from the `SecondaryPairAccess.cpp` units in
`config/match-units.toml`, rather than that historical total.

The historical shared-input replay passed 27 units in six families after the
StageTween arithmetic correction. It is an earlier checkpoint, not a recurring
replay requirement. The vector/fog tween owners now have their own exact proofs
in [STAGE_TWEEN](STAGE_TWEEN.md); the pair step itself remains nonexact.

## Exact natural C++ cosine wrapper (0x419660)

The native 31-byte `SecondaryUnaryMathB` calls `__CIcos` at 0x486BA0,
rounds the x87 return to float and exits with `RET 4`. A plain expression
initially compiled to 20 bytes; removing frame-pointer omission produced
21 bytes and still missed the original. A real live
`__declspec(align(8)) float rounded` local restores VC9's aligned EBP
frame, float spill and reload in **31/31 bytes**, with no artificial padding
or injected instructions. Strict pinned VC9 `/GL` cold linked replay confirms
the complete single PDB owner and the sole independently reviewed `REL32`
call to `__CIcos` at +0x0D: **zero differences**. Evidence:
`.analysis/secondary-unary-cosine-strict-20261119.log`. The original
class/translation-unit attribution is still unknown.

## Four complete aligned geometry leaves (2026-12-03)

`SecondaryGeometryLeaves.cpp` now reproduces four complete native owners:

| Owner | Address | Bytes | Replayed fields |
| --- | --- | ---: | ---: |
| `SecondaryPointGeometryView::DistanceTo` | `419700` | 52 | 1 |
| `SecondaryPointGeometryView::Angle` | `419750` | 31 | 1 |
| `SecondaryMotionGeometryView::VelocityAngle` | `419770` | 32 | 1 |
| `SecondaryFloatAbsolute` | `4199E0` | 26 | 0 |

All four pass cold linked exact acceptance, including every byte and call field.
Distance stores its squared XY sum to float before `__CIsqrt`, then rounds the
result to float. The point/motion wrappers round `__CIatan2` results; motion
uses velocity at offsets `0x0C`/`0x10`. Absolute value uses one cdecl float
stack argument. Each native frame aligns ESP to eight. Distance and velocity
inputs are witnessed in the integer/float global readers; the other two have
no incoming references in the current Ghidra database.

A combined-only caller allowed LTCG to remove those leaf alignment guards and
reuse smaller temporaries, producing 43/24/25/16 bytes. Independent exported
tail callers restore an unknown incoming stack boundary and all four native
frames. Additionally exposing the absolute function's address has no further
effect, so that extra probe is not retained. The source uses the observed float
rounding and aligned locals; the point/motion views add no object storage.

Direct hash-attested full review:
`.analysis/secondary-geometry-leaves-full-review-20261202ii.txt`;
independent complete instruction/call/return/neighbor inventories:
`secondary-geometry-leaves-native-review-20261202ij.json`.
There are no branches, owned tables or foreign interior entries. Cold family:
`.analysis/secondary-geometry-leaves-final-cold-20261203il.log`.
Strict proofs: `.analysis/{secondary-point-distance,secondary-point-angle,secondary-motion-velocity-angle,secondary-float-absolute}-final-strict-20261203il.json`.
Every owner is one complete public primary-TU PDB contribution with a current
receipt and PE/MAP/PDB identity. The new source/header/probe select no existing
exact consumers: `secondary-geometry-leaves-existing-exact-consumers-20261203il.log`.
Private controls: `secondary-geometry-tail-context-controls-20261202ik.{py,log}`.
The global-reader family's older helper implementations remain a useful next
place to apply the recovered stack-boundary context.

## Complete interpreter random-angle helper (2026-12-03)

`SecondaryHostRandomAngle` at `419BD0..419C0E` now passes a complete cold
VC9 RTM `/GL` proof: 63 bytes, 19 instructions and six address fields, all
with zero differences. One local sign-correction branch and one plain return
cover the whole owner; one following CC byte precedes `419C10`. Direct Ghidra
finds no table or foreign interior reference. The four original calls at
`4149EF`, `414A10`, `414A42` and `414A4F` select launch angles in interpreter
opcodes `124`/`125`. Its source prototype already existed in
`SecondaryActorInstructions.hpp`; the definition now lives in
`SecondaryHostRandomAngle.cpp`.

The helper consumes `RandomNext32(&g_TextRandomState)` at `4C2F00`. Casting
that unsigned sample to float selects the native dword `2^32` correction
literal. It multiplies by double `2^-31`, subtracts double 1, stores/reloads
that centered unit as float, then multiplies by the double representation of
float-rounded pi and stores/reloads the final float. An initial explicit double
conversion instead emits a qword correction at `497EB0`, leaving exactly three
byte differences; the other instructions already agree. The maintained context
uses the real RNG source and its existing independent state probe, preserving
the native ESI RNG input. No new caller shim or header edit is required.

Direct complete review:
`.analysis/runtime-timing-neighbors-review-20261203iu.txt`.
Independent full PE/branch/field/constant review:
`.analysis/secondary-host-random-angle-native-review-20261203jr.json`.
Failed double-conversion and successful float-conversion diagnostics use the
`secondary-host-random-angle` prefixes `20261203jp` and
`float-correction-20261203jq`. Cold family:
`.analysis/secondary-host-random-angle-final-cold-20261203jr.log`.
Strict proof: `.analysis/secondary-host-random-angle-final-strict-20261203jr.json`.
Only this new unit consumes the new source file; prior exact contexts are
unchanged. This closes the complete helper, while the interpreter remains its
separate full-source frontier.

## 2026-12-11: fourteen retained motion accessors

The aligned bodies at 4197D0 through 4198B4 are absent from the initial
Ghidra function inventory. Mapped-text-attested explicit-span review and
independent PE decoding establish 14 complete bodies, totaling 109 code bytes
(excluding the intervening native CC bytes). There are no observed direct
entry calls/jumps or stored addresses, and no external interior references.
The shared motion layout identifies the tilt, ellipse ratio, radial velocity,
radius and speed getters, mode bit setters/clearers and XY velocity writes.
The two-component vector writer stores only offsets 0 and 4; its original
nominal owner is unknown. The tilt setter at 419810 calls NormalizeAngle
(458ED0) before publishing +28.

`SecondaryMotionAccess.cpp` uses ordinary typed C++ functions. One independent
variable-input diagnostic caller produces the observed private EAX/stack
conventions through VC9 /GL without register annotations. All 14 complete
public primary-TU contributions, including the sole reviewed REL32 at +9
in the tilt setter, pass strict cold comparison. The unused standalone
copies do not establish original C++ class or TU ownership. No new caller
is claimed to exist in the original binary. Evidence:
.analysis/gpt-web-20261211-motion-accessors/.

## 2026-12-11: exact motion field writes, vector copy and reset

The retained code island at 419A40..419B0D contains eleven complete
owners totaling 118 code bytes, separated by native CC padding. Direct
mapped-text-attested explicit span/entry reviews and independent PE
decode establish all extents; no incoming references were observed.
The existing physical motion and vector views identify radial velocity,
radius, speed, normalized angle, polar-mode read, independent XY
accessors, three-component velocity assignment, and the complete 0x34-byte
record reset. The setters preserve the native private EAX/stack ABI; the
velocity copy uses EAX source and ECX destination. NormalizeAngle and
memset are the two independently reviewed external call fields.
The ordinary C++ bodies extend SecondaryMotionAccess.cpp, with a separate
variable-input diagnostic caller to retain the standalone copies. All
11 complete primary-TU PDB contributions pass strict cold replay, and
all 14 previous accessors also pass. Original member class/TU identity
and authorship remain indeterminate. Evidence:
.analysis/gpt-web-20261211-motion-accessors2/.

## 2026-12-11: additional retained motion field accessors

The explicit Ghidra span and separate entry-reference reviews identify eleven
more retained owners at 419A40..419B0D (118 code bytes, no inter-owner padding).
Typed C++ sets radius, radial velocity, speed and normalized angle, reads
polar mode, accesses XY, copies the velocity vector and clears the complete
0x34-byte motion record. The original standalone copies have no observed
incoming references. Independent variable-input diagnostic contexts preserve
the native private register allocation. The 11 new owners and 14 previous
accessors all pass strict cold replay in two contexts, including the angle
normalization and memset bindings. Evidence: .analysis/gpt-web-20261211-motion-accessors2/.

## 2026-12-11: exact motion quantization

Align the actual float intermediate to 64 bytes in the existing quantization
calculation. Pinned VC9 produces the native 99-byte ESI-receiver owner,
including the three double-100 constant references and both floor calls.
The independently reviewed 486590 CRT floor target is unchanged.
The original combined math TU with this alignment changed thirteen other
exact owners. Isolate quantization in SecondaryMotionQuantize.cpp; keep
its independent primary proof /GL and compile it as normal COFF support
in the existing consumer contexts. This restores all forty affected exact
units across twenty cold contexts. The later dispatcher frontier also uses
the normal-COFF quantizer; exposing the 64-byte alignment to C2 across that
link prevents the native EBX receiver in other actor owners. The original
TU partition is still unknown. Evidence:
.analysis/gpt-web-20261211-motion-math-resume/split-primary-strict.json
and split-normal-affected.log.
