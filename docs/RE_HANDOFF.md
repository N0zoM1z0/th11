# TH11 reconstruction handoff — 2026-12-03

Infinite-laser slot-6 rectangle clearing/splitting `427730` now has complete
source in `LaserInfiniteRectangleClearing.cpp`. Native: 1,226 bytes/26 fields;
current: 1,212 bytes/all 26 resolved/1,000 differences. A common return recovers
the single GS exit and native `340h` frame. Entry saves, EBP/EDI owner/hit
allocation, vector slots and the drop point/kind convention remain. Unlike the
line variant, leading removal sets length to zero, every later retained run
becomes a line fragment, and state/clearing/origin stay unchanged. Cold full
comparison and strict rejection use `laser-infinite-rectangle-final-20261203jm`.
New source/header/probe select no existing exact consumers.
[Full review, packet fields and next action](LASER.md#complete-infinite-rectangle-clearing-and-splitting-source-2026-12-03).

The frame-rate display `419EA0` is newly exact over all 168 bytes/ten fields.
Natural source retains the double `fps+0.05` formatting argument and the
double-30/float-40 color thresholds. The new isolated source selects no prior
exact consumers. Cold strict proof:
`.analysis/runtime-frame-rate-final-strict-20261203iy.json`.
Timing-chain registration `419C30`/86 bytes, factory `419CF0`/90 and the
registered adapter `419F50`/7 are now also exact, with all ten fields passing
one cold family. The full `8C`-byte allocation reuses the existing destructor
prefix. Strict proofs use `.analysis/UNIT-final-strict-20261203ja.json`;
the three canonical names and complete reviews are linked below. Their new
source/header/probe select no existing exact consumers.
[Full review and evidence](RUNTIME_PRESENT.md#complete-frame-rate-display-2026-12-03).

Reconstruction is active. Four geometry leaves are newly exact: distance
`419700`/52 bytes, point angle `419750`/31, velocity angle `419770`/32 and
absolute `4199E0`/26. All three fields and all 141 bytes pass one cold family.
Independent exported tail callers restore the native eight-byte alignment
boundaries lost with the combined caller alone. Strict proofs:
`.analysis/UNIT-final-strict-20261203il.json`; unit names and full target review
are in [the geometry note](SECONDARY_PAIR_MATH.md#four-complete-aligned-geometry-leaves-2026-12-03).
New source/header/probe select no existing exact consumers. The actual global
reader's distance/velocity helpers now also match all 52/32 bytes after aligning
their consumed float-rounding locals; tail callers alone did not fix that
context. Its sole exact consumer passes a 14-second cold replay, while the
integer frontier stays 1,188/1,204 bytes with 645 differences.
[Evidence](SECONDARY_GLOBALS.md).

Laser/player collision `432070` now has its aligned 52-byte frame and native
vector lifetimes: 637/639 bytes, seven resolved fields, 147 differences
(previously 640/639 and 627). Independent tail forwarding restores alignment;
the pure overlap sibling supplies the scale/inner-bound objects and ordered
double Y accumulation. Its early Y load remains. The actual transition takes
EDI instead of native EAX, so the caller uses EDI instead of ESI and omits
`MOV EAX,ESI`. An independent transition tail root leaves that gap unchanged.
Both exact Update consumers pass two related cold contexts in 35 seconds.
[Final cold/strict diagnostics and next action](LASER.md#restored-collision-boundary-and-shared-vector-lifetimes-2026-12-03).

The game-state progress setter `0x419790` is also
exact over all sixteen bytes, with no address fields. Native always publishes
progress and clears dialogue count only on change; source stores in both
branches let VC9 hoist the common MOV between CMP and JZ. Cold strict proof:
`.analysis/secondary-stage-progress-final-strict-20261202ih.json`.
The new source/header/probe select no existing exact consumers.
[Details](SECONDARY_DIALOGUE.md#complete-game-state-progress-setter-2026-12-02).

Line-radius clearing/splitting `0x4267E0` now has
complete source in `LaserRadiusClearing.cpp`: 1,574/1,540 bytes, all 40 fields
resolved, 1,393 differing positions. Native's ordered greater-than rejection
retains unordered hits, unlike Ghidra's `<=`. The frame is eight bytes too
large; protected exit and private callee registers remain. Final cold/strict:
`.analysis/laser-radius-sentinel-final-20261202hu-{cold,strict}.log`.
The real RNG support body matches all 153 bytes/eight fields and restores ESI
at its calls. The live hit-counter spill comes from the projectile callee
using EBX for its owner; native uses a stack owner. Read-only C2 tracing
shows the initial-vector alignment gap as well.
[Review, controls and next action](LASER.md#complete-line-radius-clearing-and-splitting-source-2026-12-02).

The complete projectile spawn `0x433F90` now has canonical primary frontier
`spawn-secondary-projectile`. Nested angle/index gates remove a nonnative upper
comparison: 843/853 bytes, 26 fields, 818 differences (previously 860/825).
All 29 actual exact consumers pass thirteen cold contexts in 1,046 seconds:
`.analysis/secondary-projectile-sentinel-affected-cold-20261202hr.log`.
Both related frontiers are cold-rechecked under `*-sentinel-final-20261202hu`.
The descriptor's consumed stack word is reused as RNG scratch, explaining the
four-byte callee-frame reduction; native's EAX descriptor needs a local word.
Real frame/fixed/scene bodies with or without the generic spawn probe preserve
both owner diagnostics; keep those controls closed.
The angular converter remains canonical 1,220 bytes/60 fields/sixteen differences.
A private host/count record narrows it to two host-spill displacements; C2
propagates its host member to the input parameter and retains the record for
its counter. Next resolve that storage identity without adopting the unused
member storage as a fix. [Trace and controls](SECONDARY_HOST_BULLET_EFFECTS.md#angular-host-spill-isolated-by-a-traversal-state-control-2026-12-02).
[Evidence and current caller gaps](SECONDARY_PATTERN.md#complete-spawn-primary-frontier-2026-12-02).

Circular damage sampling `0x417EF0` remains exact over all
348 bytes/12 fields. Proof:
`.analysis/sample-secondary-host-arc-damage-span-final-strict-20261202fn.json`.
[Details](SECONDARY_HOST_BULLET_EFFECTS.md#complete-circular-sampling-and-oriented-collision-source).

Scene-owner release `0x429830` now has complete source in `RuntimeSceneOwners.cpp`:
139/141 bytes, all 16 fields resolved, 118 differing positions. The call
sequence agrees; native saves EBX and a scratch word at entry, while source
saves/restores EBX only around the ending block. Ordinary deletes,
profile/debug controls and actual thread/caller contexts do not close it.
[Evidence and next compiler question](RUNTIME_APPLICATION.md#complete-scene-owner-release-source-2026-12-02).

The shared drop allocator's NaN clamp and native file/counter lifetimes are
corrected. Its complete 851-byte frontier has 22 fields/429 differences.
Line/infinite clearing retain 13/17 differences over 469/626 bytes, and item
conversion has 48. Its 16 affected exact owners passed related cold replay.

## Resume

Read [AGENTS](../AGENTS.md), [RE_WORKFLOW](RE_WORKFLOW.md), [ORACLES](ORACLES.md)
and [SHARED_TOOLS](SHARED_TOOLS.md). Inspect status/diff and verify target and
compiler once. Only original Japanese TH11 v1.00a is allowed: ignored
`resources/th11.exe`, SHA-256
`2978b17f6184d100d249d4311348dd30c5c32ec75c014b667a525b797d3d8813`.

Use `scripts/repo-python`, direct `scripts/ghidra.py` and VC9 RTM21022. Preserve
established `/GL` owners. Serialize compiler/Wine and Ghidra jobs; retain the
one-CPU, nice 10, 768 MiB Java defaults. Replay changed exact units and actual
shared-input consumers only. Commit with `gpt-6.1-sol: ` and push. Counts come
from [PROGRESS](PROGRESS.md).

## Current laser work

Slot-6 rectangle clearing/splitting at `0x426230` has complete source in
`LaserRectangleClearing.cpp`. Native: 1,443 bytes/27 fields; source: 1,438
bytes/27 resolved fields, 1,359 differing positions. The aligned frame is eight
bytes too large (`354h` versus `34Ch`); guard, scalar slots and FPU lifetimes
remain. Cold/strict evidence:
`.analysis/laser-rectangle-clear-viewport-final-{cold,strict}-20261202gl.log`.
Keep the real embedded VM constructor, generic drop/VM caller probe and
viewport body (its complete 93 bytes/four fields still match). Cache
the laser manager before fragments and refresh it after child initialization.
Output-pointer vector helpers remove two temporary gaps; the C2 local endpoint
moves -864 to -848, while the total emitted frame shrinks only eight bytes.
Point reuse, returned output pointers and structured postprocessing did not
close it. A forced inline global publisher restores the native frame but loses one
manager field, so it remains private. Kind-first fastcall also fails; do not
repeat the ABI spelling trial. Next inspect scalar groups and the protected exit.
[Target review, traces and controls](LASER.md#complete-line-rectangle-clearing-and-splitting-source-2026-12-02).

The new clear methods at `0x426DF0`/`0x428270` are complete source frontiers in
`LaserClearing.cpp`. Line includes its six-byte loop-alignment LEA; do not use
Ghidra's sparse 463-byte count. Both return sampled-point counts, including
invisible infinite samples; zero-sample exits still set state 1. Protection
gates and separate 16-/32-unit viewport predicates are in [LASER](LASER.md#complete-slot-5-clearing-source-2026-12-02).

Cold full reports: `.analysis/laser-{line,infinite}-clear-checkpoint-20261202fi-full-replay-20261201.json`.
Line strict mismatch: `laser-line-clear-final-strict-20261202fi.log`;
infinite strict field-inventory rejection: `laser-infinite-clear-final-strict-20261202fi.log`.
The new files selected no existing exact consumers. Their member views reuse
existing layouts without shared-header edits. Value-returning initial sums
recover the native load order; self-add doubles the step. Keep the polar
callee as the reviewed external boundary until its source matches. Including its current implementation
adds a stack manager at the drop call. The remaining allocator register mapping
is also the item-conversion gap; read [ITEM](ITEM.md) before repeating its trials.
All three point coordinates must use the scalar reference add in the current
infinite candidate; Y alone retains the old 608-byte layout. Current gap:
drop-call register setup, its angle constant one byte off the native field
slot, and two Y-add operand bytes. Do not alter the target field manifest to
fit that offset. Operand reversals, compound addition and a float Y local do
not improve it. The allocator update restores the manager to EDX; kind and
position remain swapped. Its full native review, useful failed controls and final replay are
in [SECONDARY_PLAYER_CONTROLLER](SECONDARY_PLAYER_CONTROLLER.md#drop-allocator-ordered-clamps-and-file-lifetime-2026-12-02).
Affected exact replay: `.analysis/drop-allocator-affected-exact-cold-20261202fh.log`
(16 owners, seven contexts). Controls are linked from LASER.

Both radius queries at `0x426FD0`/`0x4284F0` are exact over all 278 bytes and
three fields each. Proofs: `.analysis/laser-{line,infinite}-bounds-query-final-strict-20261202dv.json`.
Their new member views preserve ECX this and stack point/radius without a shared
header edit; no existing exact consumer was selected. Double-radius vector
helpers narrowed to float recover the aligned 36-byte frame. Storing X before
a double `X*sin; += Y*cos` accumulator closes the final four x87 operand bytes.
The corresponding Y-first accumulator narrows the pure overlap sibling to
27 differences; its early relative-Y load remains the next codegen gap.
[Details and useful controls](LASER.md#complete-slot-9-radius-queries-2026-12-02).

Line Update `0x425CC0` remains exact over all 1,175 bytes/34 fields:
`.analysis/laser-line-update-final-strict-20261202by.json`. Its interpreter/factory
context and useful scalar/vector reference patterns are in [LASER](LASER.md#complete-line-update-2026-12-02).

The waiting-laser aim callback at `0x428610` is now exact over all 390 bytes
and 11 fields: `.analysis/laser-waiting-aim-ordered-accumulation-final-strict-20261202ea.json`.
Its ECX input has an angle step at `+0x134`; the original class is unknown.
It adjusts kind-1/state-3 beams, warns on geometric hit 1 or the final 60 delay
frames, and otherwise steers by full small delta or 0.1 of larger/unordered delta.
Keep the float difference and bind its double advance after the comparison;
early binding adds `FXCH` and widens a short jump. Reference helpers preserve
angle field stores/reloads. The latest shared overlap edit cold-replayed its
one exact consumer in one context: `.analysis/laser-overlap-ordered-accumulation-affected-cold-20261202ea.log`.

Earlier laser initializer, Update/Draw and traversal proofs are linked from
[LASER](LASER.md). The last shared-header checkpoint is
`.analysis/laser-infinite-header-affected-cold-20261202bq.log` (51 selected owners).

Next, resolve clearing's shared drop allocator register mapping and the
infinite Y-add operand order, or the pure overlap sibling's early Y load.
A private `manager, kind, position` argument order reduces clearing to 2/4
differences by fixing scheduling, while EAX/ECX stay swapped; do not repeat
that permutation sweep. Search-shape controls also fail. [Evidence and next
callee boundary](SECONDARY_PLAYER_CONTROLLER.md#drop-search-and-argument-order-controls-2026-12-02).
Preserve the infinite collision formula (denominator 3) and graze-array offset 20.

| Complete source frontier | Current gap | Next useful action |
| --- | --- | --- |
| Line clear `0x426DF0`, 469 bytes | Source 469; 16 fields; 13 differences | All differences are the three drop-call setup instructions; EAX/ECX position-kind swap remains. |
| Infinite clear `0x428270`, 626 bytes | Source 626; 20 fields resolved; 17 differences | Cleanup placement recovered. Drop setup/angle-field position and two Y-add operand bytes remain. |
| Shared collision `0x432070`, 639 bytes | Source 640; 7 fields; 627 differences in reduced context | Restore the callee alignment boundary after the line caller became exact, then resolve vector slots/FPU order. |
| Pure overlap `0x4322F0`, 555 bytes | Source 555; 5 fields replayed; 27 differences | Slots agree; differences are rotation offsets 95..127. Resolve early Y load and x87 order; final 152 instructions agree. |
| Infinite initializer `0x4270F0`, 455 bytes | Source 457; 12 fields; 115 differences | Resolve tail ESI zero sharing and one parameter-pointer/FPU load order; first 340 bytes equal. |
| Reflection `0x425850`, 639 bytes | Source 641; 19 fields; 459 differences | Inspect spawn callee parameter optimization for EDI request/stack kind. |
| Commands `0x425370`, 1,236 bytes | Source 1,220; 27 fields; 1,007 differences | Constant-one sharing, integer temporaries, tail merging and float stores. |

The new overlap sibling has no damage-state gates. Its current full report is
`.analysis/laser-player-overlap-ordered-accumulation-20261202eb-full-replay-20261201.json`;
strict byte mismatch is `laser-player-overlap-ordered-accumulation-final-strict-20261202eb.log`.
Keep separate scale outputs and actual-stage vectors; the float-input form
has all slots correct but adds an `FXCH` (557 bytes). A widened relative Y
recovers 555 bytes; a `Y*cos; += X*sin` accumulator reduces 30 differences to
27. Its early load remains. Coordinate arrays and coefficient aggregates do
not improve the float-input form. Equivalent products, double-result
staging and vector constructor controls did not close it.
Both laser-region `+0x644` writes are now reviewed: initialization and continued
steering. Neither establishes a stronger field type. New collision boundary/
vector controls (`20261202ca` through `ce`) and initializer zero/size controls
(`cf` through `cj`) did not close those frontiers; details are in [LASER](LASER.md#waiting-infinite-laser-aim-callback-and-geometric-sibling-2026-12-02).

The infinite initializer's current full replay is
`.analysis/laser-infinite-initialize-final-20261202br-full-replay-20261201.json`;
strict extent rejection is `laser-infinite-initialize-final-strict-20261202br.log`.

The collision target has a 52-byte aligned frame. The reduced collision context
now emits 640 bytes without that alignment after its line caller changed. Its
previous 643-byte aligned candidate used three-dimensional output helpers;
recover the call boundary before revisiting those vector-slot choices. C2
traces and complete failed controls are linked from
[LASER](LASER.md#shared-laserplayer-collision-and-the-recovered-point-interface-2026-12-02).

Preserve ordered outside rejection in collision, the positive Update growth
predicate, and ordered-zero secondary-VM execution. The decompiler's positive
collision gates and inverted growth condition mishandle unordered inputs.
Keep the two VM binders and spawn/command sound fields distinct. Command tag
`0x100` accepts zero; tags `0x10/0x20/0x40` require `>-999.0` with NaN fallback.

The full ECL caller and same-TU factory/reflection controls did not recover
spawn's EDI request parameter. Logs are
`.analysis/laser-spawn-real-ecl-20261202p.log` and
`.analysis/laser-spawn-same-tu-20261202t.log`; do not repeat those unchanged.
The infinite initializer tail remains open; its Update and Draw are now exact.

## Other useful frontiers

| Scope | Remaining gap | Evidence |
| --- | --- | --- |
| Integer reader `0x416EE0` | Source 1,188/target 1,204; world-X merge and pointer registers | [SECONDARY_GLOBALS](SECONDARY_GLOBALS.md); retain the independent random-state caller |
| Dialogue constructor/replacement/cleanup | Result slot, index/zero registers, frame/save placement | [SECONDARY_DIALOGUE](SECONDARY_DIALOGUE.md) |
| Replay recorder `0x435FE0` | Source 418/target 417; constant 5 sharing | [REPLAY_INPUT_RECORDING](REPLAY_INPUT_RECORDING.md) |
| Angular conversion `0x418D20` | 16 stack-displacement bytes in complete 1,220-byte owner | [SECONDARY_HOST_BULLET_EFFECTS](SECONDARY_HOST_BULLET_EFFECTS.md) |
| Arc collision `0x418050` | Six operand-order bytes in complete 284-byte owner | [circular sampling](SECONDARY_HOST_BULLET_EFFECTS.md#complete-circular-sampling-and-oriented-collision-source) |
| Ending `0x40F4A0` | 22 bytes in complete 1,648-byte owner | [ENDING_SEQUENCE](ENDING_SEQUENCE.md) |
| Scene cleanup `0x41FE10` | Nine call/result bytes in complete 1,203-byte owner | [RUNTIME_GAME_CLEANUP](RUNTIME_GAME_CLEANUP.md) |

The publisher `0x4556E0` and allocator `0x4569C0` are already exact. Positioned
factories `0x455A70`/`0x455B10` remain separate 153-/171-byte targets.
Preserve original input, tools, Wine prefix, Ghidra DB and useful private
artifacts. Consult [ARTIFACTS](ARTIFACTS.md) before using an old cache path;
restore only the needed family. Native product closure/runtime/portability are
later work.
