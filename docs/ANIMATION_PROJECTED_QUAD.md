# Projected quads and software fog

The projected draw paths have natural source in `AnimationProjectedQuad.cpp`,
`AnimationBillboardQuad.cpp`, `AnimationVmRendererOwner.cpp` and the interpreter's
mode helper. The billboard builder, projected-coordinate builder, software-fog
submission and mode helper all have canonical exact proofs.
Fourteen additional boundary/origin reviews cover nine engine/math owners and
five independently identified D3DX import thunks. The nine engine/math origins
remain indeterminate; the five import thunks are exclusions.

| Owner | Address | Target bytes | State |
| --- | --- | ---: | --- |
| AnimationDistanceRoot | 4196E0 | 31 | Exact |
| DrawAdaptiveUnroundedAnimationVm | 450690 | 111 | Exact |
| BuildBillboardAnimationVmQuad | 450700 | 976 | Exact; 20 fields |
| DrawBillboardAnimationVm | 450AD0 | 33 | Exact |
| DrawFoggedBillboardAnimationVm | 450B00 | 794 | Exact |
| BuildProjectedAnimationVmQuad | 450E20 | 792 | Exact |
| DrawProjectedAnimationVm | 451140 | 46 | Exact |
| ImmediateVmView::DrawByMode | 451EF0 | 276 | Exact |
| BuildAnimationVmModeQuad | 452010 | 108 | Exact (`build-animation-vm-mode-quad`) |

The mode helper's complete 108-byte public primary-TU cold comparison covers
all eight fields, alignment and four table cells. Its maintained implementation
is `BuildModeQuad` in `AnimationExecution.cpp`; see
[the current proof](ANIMATION_EXECUTION.md#complete-quad-helper-exact-proof-2026-11-26).

## Matrix cache and projection

The VM retains a base matrix at+2B4 and a transformed matrix at+2F4. Unless
flag4000 inhibits rebuilding, flags8/4 trigger a base copy, scaling of only
_11/_22, clearing8, ordered X/Y/Z rotation multiplications and clearing4.
Each rotation runs for nonzero or unordered angles; negative zero skips it.
These calls use the actual D3DX interfaces, including in-place multiplication.

The working world matrix is copied from the cache. X/Y translation add
offset+position+extraOffset to the cached _41/_42; Z replaces _43 with that
sum. Adding the old Z translation would change the original behavior.

Independent PE reads establish sprite-space constants -128/+128/-256/+256,
not unit-quad constants. Center anchors use -128/+128; the two aligned anchors
use0/+256 and-256/0. Selector3 leaves that local axis unwritten. Every corner Z
is zero. Four D3DXVec3Project calls re-read the active camera at runtime+54C,
use its view+4C/projection+8C/viewport+CC, and write the shared scratch corners.
The final world matrix is published at renderer+435140.

The46-byte draw wrapper builds, submits flag0, then resets all four RHW cells
to1 even when submission culled. The33-byte billboard wrapper returns-1 on
construction failure and otherwise returns submission's status. Adaptive
unrounded drawing chooses the unrounded builder for either zero angle and the
actual rotated boundary for nonzero/NaN, then always submits flag0. The108-byte
coordinate query instead selects solely by mode:0 floor,1 rotated,2/3 unrounded,
and no writes for other modes.

## Software fog

The794-byte owner first calls the actual976-byte billboard builder; failed
construction returns-1. It snapshots the active camera's fog-start minus
fog-end, selects primary/alternate VM color, and computes camera distance.
Position calculation has distinct float stores for offset+position, then
extraOffset addition, then camera subtraction. Collapsing these into one
extended expression would remove native rounding points. The square sum is
rounded to float before the31-byte square-root adapter; that adapter uses the
existing x87 sqrt intrinsic and rounds the returned value to float.

Tint scales red/green/blue/alpha in that order with unsigned product>>7 and
saturation at255. This owner inlines the algebra; the separate submission
owner calls the already recovered channel helper. If distance is ordered
greater than runtime fog-start at+300, the factor becomes
`(fogStart - distance) / (cameraFogStart - cameraFogEnd)`. Ordered factor>=1
returns-1. Unordered comparisons preserve the native paths; no clamping or
zero-range fallback is added.

Blue, green and red first truncate their fog float channels to signed int,
then subtract the truncated scaled channel difference. Alpha truncates
`alpha * (1 - factor)`. Final byte stores preserve wrapping. Each output byte
is written separately into the first scratch color, then the complete color
is copied to corners1/2/3 in order. Submission flag2 preserves these colors.

Physical views retain unknown storage and assert the observed matrix, flag,
fog, camera and renderer offsets. They do not claim original class layouts.

## Boundaries and origin evidence

All code portions independently decode through their recorded terminal
instructions; owned alignment and table data are reconciled separately. Ghidra
queries attest the complete mapped target text. The976-byte
owner has295 instructions: an explicit full-span query supplements the
default250-instruction review limit. It ends immediately before450AD0.

The complete dispatcher owns276=217 code+3 alignment+14 cells/56 bytes through
452003; modes9/C/D share one destination and modeA shares the default. The
complete query owns108=89 code/39 instructions+3 alignment+4 cells/16 bytes
through45207B, with modes2/3 sharing a destination. These tables explain all14/
four apparent foreign DATA references. Three-byte no-op LEAs precede both tables;
twelve/four following CC bytes precede452010/452080. Full mapped-text-attested
Ghidra references and independent PE CFG/table/padding/neighbor review supersede
the former code-only217/89 boundaries. Code, alignment and table bytes remain
separate counts within each full owner. The 108-byte query has since passed
its canonical exact comparison; the 276-byte dispatcher remains non-exact.

| Six-byte import thunk | IAT slot | Original PE import name |
| --- | --- | --- |
| 45F9CE | 48B2E0 | d3dx9_37.dll!D3DXVec3Project |
| 45F9EC | 48B2CC | d3dx9_37.dll!D3DXMatrixRotationX |
| 45F9F2 | 48B2C8 | d3dx9_37.dll!D3DXMatrixMultiply |
| 45F9F8 | 48B2C4 | d3dx9_37.dll!D3DXMatrixRotationY |
| 45F9FE | 48B2C0 | d3dx9_37.dll!D3DXMatrixRotationZ |

Each full thunk is one JMP [IAT]. Independent original-PE import-descriptor
decoding verifies DLL and symbol names; full Ghidra review verifies the body,
references and adjacent separate entries. These exclusions cover the thunks,
not the external DLL implementations, and grant no maintained-source credit.
Custom engine utility roles and a math/header-adapter role are insufficient
to establish authored origins for the other nine owners.

## Compiler investigations and remaining work

Private probes cold-compile all seven source owners with pinned VC9 /GL,
the real quad/submission/batch support and independent renderer/VM/output,
distance and flag inputs. A baseline, inline tint, dynamic-flag context,
frame-pointer profile and distance-lifetime variants were compared over full
PDB contributions. No diagnostic comparison grants exact credit.

A live eight-byte-aligned float result reproduces the entire 31-byte
`AnimationDistanceRoot` body and its one `__CIsqrt` call. The maintained
return expression instead emits 20 bytes. The aligned variant is not adopted:
it changes the private chain-registration ABI seen by the screen-effect
initializer (1,304 instead of 1,168 bytes) and grows the stage fog tween from
737 to 748 bytes. Splitting the aligned helper into its own `/GL` object
leaves both regressions; relinking with the original projected-quad object
restores both matches. See `.analysis/screen-effect-chain-context-controls-20261204.log`
and `.analysis/wide-fog-context-isolation-20261204.log`.
Projected construction differs in frame allocation and cached-register use;
fog retains billboard private-ABI, distance-expression and scheduling gaps.
Remaining wrappers also depend on the opaque rotated/billboard callees.
The maintained source uses the ordinary /O2 /Ob1 /GL diagnostic profile.

| Initial projected-context contribution | Candidate bytes / diagnostic differences |
| --- | ---: |
| AnimationDistanceRoot | 20 /26 |
| DrawAdaptiveUnroundedAnimationVm | 115 /67 |
| DrawBillboardAnimationVm | 38 /30 |
| DrawFoggedBillboardAnimationVm | 795 /666 |
| BuildProjectedAnimationVmQuad | 779 /666 |
| DrawProjectedAnimationVm | 48 /24 |
| BuildAnimationVmModeQuad | 124 /90; historical code-only comparison |

These positional byte differences include shifts from different entry
sequences. The query row used its former89-byte code boundary and is superseded
by the108-byte full owner.

The976-byte billboard and571-byte rotated bodies use paired FSINCOS with float
result stores. VC9 /O2 /Oi probes of float/double sin/cos calls invoke CRT
intrinsics under precise mode; /fp:fast emits separate FSIN/FCOS. Neither
recovers FSINCOS, so those bodies remain open. The billboard owner also has an
initial pair of operations whose outputs are overwritten by a later pair;
their floating-point side effects are not assumed removable.

For the1,112-byte submission body, a direct `#pragma intrinsic(_frnd)` probe
produces VC9 warning C4163 and retains the real CRT call. This does not resolve
its inline FRNDINT gap. No target instruction bytes or replacement trigonometric
approximations were introduced.

At the initial projected checkpoint no existing canonical family changed, so
no old exact unit or full cohort was cold-replayed. Its seven mappings were
non-exact and exact state remained78 functions/14,988 bytes.

The subsequent [immediate-mode checkpoint](ANIMATION_IMMEDIATE_DRAW.md) adds
dispatcher source, corrects its topology labels to strip/fan and establishes
int status returns for four wrappers, including adaptive unrounded drawing.
Its ten-unit cold proof refreshes the affected prior families; the projected
diagnostic snapshot above predates this return-type correction.

## Billboard construction

`src/AnimationBillboardQuad.cpp` implements the complete reviewed
`BuildBillboardAnimationVmQuad` native algorithm at `0x450700..0x450ACF`.
The VM contributes a summed translation, sprite dimensions, XY scaling,
angle and two independent two-bit anchor selectors. The function constructs
an identity world matrix with that translation, projects the origin through
the active camera, and rejects depths below zero or above one. The native
x87 parity tests do not reject unordered depths. It then projects the
camera-right vector through the same
world/projection/view matrices and computes the screen-space displacement
length. Half that distance, VM width/height and scale control the local
billboard rectangle. X/Y anchors 0/1/2 choose centered, positive-edge or
negative-edge coordinates; selector 3 leaves that axis unset. Rotation and
translation publish all four screen corners with the projected center Z.

An early pinned VC9 build gave **939 bytes** under normal `/O2`, with 287
instructions and separate CRT `sin`/`cos` calls. The first `/GL` link through
`DrawBillboardAnimationVm` and `DrawFoggedBillboardAnimationVm` gave **927
bytes** against the target's **976 bytes**. The target uses two paired x87
`FSINCOS` operations instead of separate calls. The early build evidence is in
`.analysis/try-billboard-real-producer-20261111.py` and
`build/probe-ltcg/AnimationBillboardRealProducer/`.

### Before the fix: 78 stack-displacement differences

The earlier cold `build-billboard-animation-vm-quad` owner had all 976 bytes
and the same 295 instruction positions. After replaying all 20 fields
(two camera reads, two projections, the distance helper, three references
to `0.5`, and twelve quad stores), 78 stack-displacement bytes differed.
Native gives the first two stack slots to the corner arrays, reusing them
for the origin and difference vectors. Normalize ESP after the saved ESI:
the squared distance at `[esp+0x28]` is written with one argument already
pushed. The root helper at `0x4196E0` ends in `ret 4`, so the half-scale at
`[esp+0x24]` after the call uses that **same** slot. The projected center X
later reuses it, while height has its own slot at `+0x30`. The VC9 candidate
also shares distance and half-scale, but puts height in their slot and
allocates center X separately. The two corner arrays move up a word as a
result.

Grouping the camera vectors and moving the corner declarations does not
change any bytes. Combining sine and cosine into one object increases the
residual to 88 without moving the instructions. Making each float stage
volatile changes the instruction sequence; binding it by reference either
had no effect or eliminated the center copy.

Evidence: `.analysis/billboard-next/{root-and-builder-call.txt,full-cold.json,native-vs-cold.log,c2-colors,stack-lifetimes.log,paired-trig-and-projection.log,materialized-float-stages.log}`.

### Exact billboard projection scratch

Reuse one float for the squared distance, half scale, and horizontal center.
Both dimensions consume the scale before the projected center is copied.
This separates the height from the scale's slot and restores both corner arrays'
positions without adding any instructions. Giving only width and height named
output slots had left their old placement unchanged.

Cold `build-billboard-animation-vm-quad` matches the complete 976-byte,
295-instruction primary-TU contribution, including all 20 reviewed fields:
the camera loads, projection and square-root calls, three `0.5` constants and
all twelve quad stores. See
`.analysis/billboard-next/{projected-x-scratch.log,projection-scratch-strict.json,projection-scratch-cold.log}`.
