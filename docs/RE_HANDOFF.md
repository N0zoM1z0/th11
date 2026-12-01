# TH11 reconstruction handoff — 2026-12-01

## Resume and checkpoint rules

Follow [AGENTS](../AGENTS.md), [RE_WORKFLOW](RE_WORKFLOW.md),
[ORACLES](ORACLES.md) and [SHARED_TOOLS](SHARED_TOOLS.md). Use only the original
Japanese TH11 v1.00a, ignored `resources/th11.exe`, SHA-256
`2978b17f6184d100d249d4311348dd30c5c32ec75c014b667a525b797d3d8813`.
Compiler candidate: pinned VC9 RTM 21022. Preserve established `/GL` owners.
Use `scripts/repo-python` and direct `scripts/ghidra.py`, without REA.
Serialize compiler/Wine and Ghidra jobs; one CPU, nice 10, Ghidra heap 768 MiB.
Keep this game's prefix, project and caches isolated.

Inspect status/diff and verify target/toolchain once on resume. Preserve dirty
and ignored evidence. Commit with `gpt-6.1-sol: ` and push meaningful progress.
Use affected exact comparisons; source presence or private diagnostic matches
grant no exact credit. Progress comes from [PROGRESS](PROGRESS.md).
Documentation needs diff review, not compiler/analyzer/receipt refreshes.
No compiler or Ghidra job is running.

## Current exact checkpoint

`ApplyPerspectiveCamera` at 0x42A970 now matches its complete 361-byte owner
and all 12 fields. A const volatile target-X reference in only the cross-product
Z expression preserves native multiply operand order. All 10 affected exact
units passed five cold contexts in 51 seconds:
`.analysis/perspective-camera-canonical-cold-20261201.log`.
Strict new-owner proof: `.analysis/apply-perspective-camera-strict-20261201.json`.
Target review and rejected/positive forms are in [RENDER_CAMERA](RENDER_CAMERA.md#perspective-camera).

## Current work: the vector-value return boundary

Bullet acceleration (274 bytes/six fields) and angular acceleration
(159 bytes/six fields) remain exact. Their current motion-source checkpoint
passed all 12 affected exact units across four cold contexts:
`.analysis/bullet-angular-stored-canonical-cold-20261201.log`.
The shared velocity helper is unchanged.

The next lead is a real 12-byte vector value class, not a member view over a POD
return. Both actual caller and actual tween implementation were compiled with
the class return type. The complete bullet caller at 0x40AC60 matches 352 bytes and
all five fields; acceleration remains exact. Normal base-copy construction
preserves native integer copies in the callee. The best complete callee is
883/883 bytes with four differences: +0x166/+0x169/+0x170/+0x173, where mode 17's
second control update commutes its Y/Z add operands.

Best paired evidence:

- `.analysis/BulletMotionPatterns-base-copy-value-return-20261201.cpp`
- `.analysis/bullet-tween-base-copy-value-return-{caller,callee,acceleration}-full-replay-20261201.json`
- `.analysis/bullet-tween-base-copy-value-return-trial-20261201.log`

A single-algorithm arrangement in a private StageTween TU and a genuine inline
C++ conversion for the existing POD-view API preserves those same measurements.
Its compatibility wrapper has no native target binding in the diagnostic.
Evidence: `.analysis/bullet-tween-integrated-value-trial-20261201.log` and
`.analysis/bullet-tween-integrated-value-{caller,callee,acceleration}-full-replay-20261201.json`.
The real source interface has not changed and no new exact credit is claimed.
The opposite inline conversion, from the existing POD callee to a class value
at the caller, retains a 376-byte caller and extra copy; it cannot narrow this
change. See [BULLET](BULLET.md#an-inline-conversion-cannot-forward-the-pod-tween-result).

A class-typed previous value fixes all of mode 17 (first 128 complete instructions),
but adds an early X load and FXCH in Hermite evaluation: 887/883 bytes and 262
full differences. Preserve this whole epoch separately:
`.analysis/BulletMotionPatterns-typed-previous-value-return-20261201.cpp` and
`.analysis/bullet-tween-typed-previous-value-return-callee-full-replay-20261201.json`.
The next question is how to preserve both schedules in one complete owner.
Explicit base-copy construction of the class itself retains the four-byte gap;
class-valued addition through a POD intermediate leaves 52 differences.
Explicit value construction at every return retains the four-byte gap, while
a named mode-17 return value leaves 77 differences. A volatile aim also leaves
the emission-loop frame gap unchanged.

Addition spelling, compound/promoted arithmetic, member views, volatile operand
helpers, typed result/state objects, method receivers, scalar-reference/helper
order and coefficient-helper factoring have already been tested. They retain
or relocate the gap, or change other instructions/slots. Do not repeat them as
unmeasured guesses. Detailed paired sources and failures are in
[BULLET](BULLET.md#a-class-valued-tween-result-reproduces-the-complete-bullet-caller)
and [paired boundaries](BULLET.md#paired-value-return-boundaries-and-the-remaining-four-callee-bytes).
A direct StageScript.hpp return-interface edit reaches 404 exact units / 180 output
families; the isolated conversion bridge avoids that edit in the experiment.
Private scope plan: `.analysis/bullet-value-interface-affected-plan-20261201.txt`.
Original nominal class, qualifiers and TU remain unknown. Later in-place,
consistent previous-value locals and reduced volatile-view experiments also
retain or enlarge the gap; see
[BULLET](BULLET.md#exact-angular-acceleration-through-a-stored-angle-read).

## Other complete bullet frontiers

The command graph has complete natural source. The interpreter at 0x409700 owns 2,796
bytes through 0x40A1EB, including all three tables/selectors; the spawner at 0x408F20
owns 2,004 bytes through 0x4096F3, including both tables. Never use their sparse
Ghidra code-only sizes. Their full source and field reviews are in
[BULLET](BULLET.md#complete-command-interpreter-emission-loop-and-exact-sprite-callback)
and [spawner](BULLET.md#complete-2004-byte-bullet-spawner).

Interpreter input/register allocation, emission-loop local storage and spawner
RNG/binding/exit layout remain open. Member/indexed-loop, double-aim and
float-division RNG trials failed. The polar setter at 0x40B9D0 still lacks a natural
FSINCOS reconstruction. Useful exact motion, bounce/wrap, viewport, callbacks,
sprite transform, weighted proximity and VM/vector leaves are also in BULLET.

Two motion owners remain nonexact in the maintained source: initial speed
121/120 bytes/five fields/119 differences and velocity tween 370/352/five/354.
Their current complete reports use
`.analysis/bullet-{initial-speed,tween}-stored-angle-source-full-replay-20261201.json`.
Other command/update/spawn measurements in older reports retain their source
epochs; rebuild the relevant frontier before treating them as current.

## Other work and storage

Substantial existing frontiers have focused notes: [ITEM](ITEM.md),
[animation VM](ANIMATION_EXECUTION.md), [secondary script](SECONDARY_SCRIPT.md),
[dialogue](SECONDARY_DIALOGUE.md), [stage script](STAGE_SCRIPT.md),
[hint](HINT.md), [front/HUD](FRONT.md), [numeric popup](SMOLL_SCORE.md),
[emitter reset](SECONDARY_EMITTER_RESET.md) and [runtime surfaces](RUNTIME_SURFACES.md).
Three older exact claims remain withdrawn: secondary-actor-instruction-adapter,
draw-fan-animation-vm and animation-distance-root. Native product closure,
broad runtime comparisons and portability are later work.

Keep experiments/dumps/logs in `.analysis/`, builds in `build/`, private tools
in `.tools/`, mutable database in `ghidra-project/`. Do not commit target/data,
compiler payloads, decompiler dumps or databases. Historical trial receipts
retain their source epochs; never edit them to manufacture a pass. Old full
manifest backups are compressed; extraction is documented in [ARTIFACTS](ARTIFACTS.md).
