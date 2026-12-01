# TH11 reconstruction handoff — 2026-12-01

## Resume rules

Follow [AGENTS](../AGENTS.md), [RE_WORKFLOW](RE_WORKFLOW.md) and
[ORACLES](ORACLES.md). Use only the original Japanese TH11 v1.00a at
`resources/th11.exe`, SHA-256
`2978b17f6184d100d249d4311348dd30c5c32ec75c014b667a525b797d3d8813`.
The compiler candidate is VC9 RTM 21022. Preserve established `/GL` owners.
Use `scripts/repo-python` and direct `scripts/ghidra.py`, without REA.
Ghidra and compiler jobs stay serialized, at one CPU and nice 10; Ghidra's
Java heap limit is 768 MiB. Shared runtime details are in [SHARED_TOOLS](SHARED_TOOLS.md).

Inspect Git status and the current diff, then verify target/toolchain identity
once on resume. Commit with `gpt-6.1-sol: ` and push meaningful checkpoints.
Current totals come from [PROGRESS](PROGRESS.md), generated from the ledgers.
No compiler or Ghidra job is running.

## Current motion work

`UpdateBulletAcceleration` is **exact at 274 bytes/six fields**. Stored-velocity
reads and an ordinary volatile float work value reproduce native float rounding
and reloads. Explicitly aligning that work value leaves seven differences from
an extra eight-byte stack gap; the final source needs no annotation or flag change.

All ten existing affected exact owners pass four cold contexts in 237 seconds;
the new acceleration owner then passes strict comparison of that same cold image.
Evidence is `.analysis/bullet-acceleration-rounded-canonical-cold-20261201.log`
and `.analysis/update-bullet-acceleration-rounded-strict-20261201.json`.
Full review, failed forms and bindings are linked in
[BULLET](BULLET.md#exact-acceleration-through-stored-float-velocity-and-a-rounded-work-result).

Three complete motion frontiers remain: initial speed 121/120 bytes/five fields/
119 differences, angular acceleration 161/159/six/78, and velocity tween
370/352/five/354. Their current reports use
`.analysis/bullet-{initial-speed,angular-acceleration,tween}-rounded-source-full-replay-20261201.json`.
The tween still has extra returned-vector copying, frame and saved-register gaps.
The isolated rounded-tween trial keeps acceleration exact but emits 376/352
bytes, five fields and 207 differences, with a 0x3C rather than 0x2C frame.
It retains the extra result copy and is not adopted. Evidence is
`.analysis/bullet-motion-rounded-tween-velocity-tween-full-replay-20261201.json`.
The next lead is now a real class-valued return: an isolated implementation
and caller both use a 12-byte vector class, and the complete352-byte caller plus
all five fields match. Base-copy construction preserves integer copies in the
callee and restores883 bytes, leaving four mode17 Y/Z operand bytes. Acceleration
remains exact. The shared interface is unchanged and no new exact credit is
claimed. Source, full comparisons, failed operand helpers and the scope plan
(404 exact header consumers /180 families) are linked in
[BULLET](BULLET.md#a-class-valued-tween-result-reproduces-the-complete-bullet-caller).
A single-algorithm arrangement in a private StageTween TU, with a genuine inline
value conversion for the existing API, preserves the352-byte caller match and
the same883-byte/four-difference callee. It does not require a shared header edit
for the experiment. Its wrapper is deliberately not bound to the native target.
A class-typed previous value instead makes all of mode17 agree (first128 complete
instructions), but changes Hermite scheduling and produces887 bytes. Neither
form is adopted. Their complete epochs and other failed constructor/operand/
receiver forms are linked in
[BULLET](BULLET.md#paired-value-return-boundaries-and-the-remaining-four-callee-bytes).
All private jobs have finished. Focus next on preserving mode17 and Hermite
scheduling together; do not repeat the rejected addition-spelling, scalar-ref,
member-view, typed-result, method-receiver or coefficient-helper trials.

## Current work: complete bullet command graph

`BulletCommands.cpp` now implements the complete 0x409700 interpreter.
Its reviewed owner is **2,796 bytes through 0x40A1EB**: 2,670 code bytes,
two alignment bytes, three five-entry tables and 64 selector bytes. All fifteen
apparent external code entries originate in those owned tables. Four CC bytes
precede the separate 0x40A1F0 emission loop. Do not use Ghidra's default
2,670-byte extent as the comparison size.

Canonical `execute-bullet-pattern-commands` is a **nonexact frontier**:
2,692/2,796 bytes, all 67 fields replayed and 2,541 differing positions.
The provisional `/O2 /Ob1 /EHsc /GL /GS-` profile matches the target's lack
of a cookie and its aligned 0x220-byte frame; the default-GS draft adds a
cookie and uses 0x228 bytes. The original flags and record declaration remain
unknown. Support contexts override only this new TU with `/GS-`.

`BulletEmission.cpp` implements the existing `EmitSecondaryHostRecord`
declaration at 0x40A1F0, using the existing 0x214-byte record layout. Its
separate frontier is 132/136 bytes with four fields and 133 differing positions.
TEST-zero/CMP-one handling agrees; native local storage is eight bytes versus
the candidate's four. The underlying spawner now has complete source.
Record-member form and outer-scope status/counter declarations all retain
132/136 bytes with four fields and 133 differences. Their private sources and
comparisons are linked in [BULLET](BULLET.md#exact-unlisted-xy-squared-length-owner);
do not repeat those forms as a frame fix. A double aim local instead emits
144 bytes with a 16-byte frame, qword storage and an extra float conversion;
that form is rejected too. The float-division RNG form also retains the
spawner's 2,000 bytes, 59 fields and 1,549 differences; neither experiment is adopted.

`BulletSpawn.cpp` implements **2,004 owned bytes at 0x408F20..0x4096F3**:
1,945 code bounding bytes (including six bytes omitted by Ghidra's sparse
body), three alignment bytes and 9/5-entry jump tables. Twelve CC bytes precede
the interpreter. Its canonical frontier is **2,000/2,004 bytes**, all 59 fields
replayed and 1,549 differences. Natural source reproduces fivefold pool-search
unrolling and preserves all nine firing modes, player rejection before
activation, timer/VM/command initialization and cursor wrap. The type table's
+0xC8 field is now named `drawLayer`.

Remaining spawner gaps include ESI save placement, the RNG conversion's
float-versus-double 2^32 constant, binding loads and exit layout. An early
kind-load trial changed native read order and was rejected. An actual VM-body
support trial did not change spawner/emitter sizes, so it remains private.
The affected update and sprite callbacks pass two cold contexts in 105 seconds.

`BulletSpriteTransform.cpp` maps the previously uninventoried 0x40B7D0
callback and is **exact across 59 bytes and two fields**. VM ECX supplies the
bullet closure; sprite EDX is preserved for negative first entries, otherwise
type/subtype select `sprites[sprite + 3 * subtype]`. The new callback and the
affected update callback pass two cold contexts in 43 seconds.

Current complete update frontiers after adding the real command graph:

| Owner | Candidate / target bytes | Fields | Differences |
| --- | ---: | ---: | ---: |
| BulletUpdateManagerView::Update | 258 / 256 | 6 | 160 |
| UpdateBulletRecord | 1,026 / 1,019 | 35 | 742 |

The record now receives EAX and saves EBX, where native receives EBX directly;
this adds a manager-side move. The interpreter receives EBX where native
receives ECX and retains the record in EBP. The earlier twelve-pattern context
had a 256/256 manager with only two differences at offsets 200/202, from
reversed fraction/scale floating-add operands. Keep that narrower diagnostic
as an ABI reference, rather than treating it as the current complete graph.

Next useful work:

1. Resolve the interpreter's input/register allocation. Complete comparison
   shows that VC9 already duplicates the post-switch event store into the
   native appearance-case exits; no source duplication is needed there.
   A member implementation retains EBX and all canonical measurements; an
   indexed do/while form grows to 2,696 bytes. Both failed trials are recorded in
   [BULLET](BULLET.md#interpreter-input-and-indexed-loop-trials).
2. Explain the emitter's eight-byte native local frame through real source
   structure and its spawner boundary. Do not add unused storage.
3. Close the spawner's concrete gaps above and recover the 0x40B9D0 polar
   setter's register preservation. Its FSINCOS body remains open to natural C++.

Current full comparisons are
`.analysis/bullet-{commands,emission}-spawn-full-replay-20261201.json` and
`.analysis/bullet-{manager,record}-spawn-full-replay-20261201.json`.
Current affected cold log and spawner diagnostic are
`.analysis/bullet-spawn-affected-cold-20261201.log` and
`.analysis/bullet-spawn-canonical-full-replay-20261201.json`.
Sprite callback proof is
`.analysis/transform-bullet-sprite-strict-20261201.json`.
Target/table reviews, command semantics, source trials and recipes are in
[BULLET](BULLET.md#complete-command-interpreter-emission-loop-and-exact-sprite-callback).

Nearby exact work remains intact: reset162, update callback40, draw150/callback44,
five viewport/reflection methods, six exact motion owners and
wall bounce/two wraps totaling 609 bytes. Their complete fields and cold proofs
are linked in [BULLET](BULLET.md). Three other motion bodies remain complete
frontiers; velocity tween uses record +0x8C0, and position drift resets its
timer on every call and clears mask 0xA at expiry.
Motion expression trials (const result reference, returned vectors, double
math arguments, component writes and member heading) remain private. They do
not recover native aligned frames and memory reloads; explicit double math
also removes the native float return round-trip. See
[BULLET](BULLET.md#motion-expression-trials-retain-the-aligned-frame-gap).

`BulletPlaneMath.cpp` now exactly maps the omitted 0x40B810..0x40B825
XY squared-length owner: 22 bytes, no address fields. The generic probe keeps
its input variable; original caller/class/TU and authorship remain unknown.
Target review and cold proof are linked in
[BULLET](BULLET.md#exact-unlisted-xy-squared-length-owner).

`BulletProximity.cpp` now maps the previously unlisted weighted query at
0x40B630..0x40B7C6 exactly: **407 bytes and five fields**. Its complete owner
includes tails after RET4. Preserved corners followed by in-place Y adjustment
recover the native float sequence. Only its new two-TU context was cold-built
(41 seconds); the strict proof is
`.analysis/count-nearby-bullet-weight-strict-20261201.json`.
The inclusive radius boundary, sprite weights, source trials and complete
review are linked in [BULLET](BULLET.md#exact-407-byte-weighted-proximity-query).

`BulletInlineLeaves.cpp` also maps five previously unlisted VM/vector leaves
in 0x40B950..0x40B9CA: **92 exact bytes**, no address fields. All five pass
one new cold context in seven seconds. The void event assignment naturally
leaves EAX2; keep original return/class/TU identity separate. Complete spans,
source and proof links are in
[BULLET](BULLET.md#five-exact-vm-and-vector-leaves-in-the-bullet-neighborhood).

## Other substantial frontiers and storage

[ItemUpdate.cpp](../src/ItemUpdate.cpp) remains 2,512/2,544 bytes, 111 fields
and 2,271 differences. Its complete target includes both trailing tables.
The linked emitter reset still takes EDI rather than native EBX; script binding
uses ECX rather than native EBX and remains 197/204 bytes. An address-returning
execution probe restores both call conventions but worsens whole-owner codegen.
Vector bounds/scaling preserve twelve-byte spacing, but frame/spill positions
and the final conversion call remain open. The separate conversion owner is
308/308 bytes with 52 differences at four drop-spawn setups. Current evidence
is `.analysis/item-update-sound-order-*`; see [ITEM](ITEM.md),
[SECONDARY_EMITTER_RESET](SECONDARY_EMITTER_RESET.md) and
[RUNTIME_SURFACES](RUNTIME_SURFACES.md) for failed trials and factory proofs.

Other substantial frontiers have focused notes:
[animation VM](ANIMATION_EXECUTION.md), [secondary script](SECONDARY_SCRIPT.md),
[dialogue](SECONDARY_DIALOGUE.md), [stage script](STAGE_SCRIPT.md),
[hint](HINT.md), [front/HUD](FRONT.md) and [numeric popup](SMOLL_SCORE.md).
Rebuild an old frontier before quoting its measurements. Three older claims
remain withdrawn: `secondary-actor-instruction-adapter`, `draw-fan-animation-vm`
and `animation-distance-root`; they are frontier units with no exact rows.

All useful sources/logs, configured build families, target/toolchain, game Wine
prefix and Ghidra project are retained. Historical trial receipts retain their
source epochs and may need rebuilding. Old full-manifest backups are compressed;
see [ARTIFACTS](ARTIFACTS.md) for extraction. Use affected exact replays, not the
full cohort. Prose edits need diff review without compiler/analyzer runs or
historical receipt refreshes.
