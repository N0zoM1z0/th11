# TH11 reconstruction handoff — 2026-12-01

## Resume and checkpoint rules

Follow [AGENTS](../AGENTS.md), [RE_WORKFLOW](RE_WORKFLOW.md),
[ORACLES](ORACLES.md) and [SHARED_TOOLS](SHARED_TOOLS.md). Use only ignored
`resources/th11.exe`, original Japanese TH11 v1.00a, SHA-256
`2978b17f6184d100d249d4311348dd30c5c32ec75c014b667a525b797d3d8813`.
Compiler candidate: pinned VC9 RTM 21022. Preserve established `/GL` owners.
Use `scripts/repo-python` and direct `scripts/ghidra.py`, without REA.
Serialize compiler/Wine and Ghidra jobs; one CPU, nice 10, Ghidra heap 768 MiB.
Keep this game's prefix, analyzer project and caches isolated.

Inspect status/diff and verify target/toolchain once on resume. Preserve dirty
and ignored evidence. Commit with `gpt-6.1-sol: ` and push meaningful progress.
Use complete affected comparisons; private diagnostics grant no exact credit.
Progress comes from [PROGRESS](PROGRESS.md). Documentation needs diff review,
not compiler/analyzer/receipt refreshes. No compiler or Ghidra job is running.

## Current exact checkpoint

`ApplyPerspectiveCamera` at 0x42A970 matches all 361 bytes and 12 fields. A
const volatile target-X reference in only the cross-product Z expression
preserves native multiply operand order. All 10 affected exact units passed
five cold contexts in 51 seconds:
`.analysis/perspective-camera-canonical-cold-20261201.log`.
Strict proof: `.analysis/apply-perspective-camera-strict-20261201.json`.
Target review and source forms: [RENDER_CAMERA](RENDER_CAMERA.md#perspective-camera).
Bullet acceleration (274 bytes/six fields) and angular acceleration
(159 bytes/six fields) also remain exact; their motion-source checkpoint passed
12 units/four cold contexts in `.analysis/bullet-angular-stored-canonical-cold-20261201.log`.

## Current compiler frontier: spell-record checksum

The complete 80-byte checker at 0x40BB50 has four signed IDIVs and no address
fields. A const-reference divisor in a real inline quotient/remainder helper
narrows its actual-parent `/GL` candidate to 79 bytes. Native MOV/ADD versus LEA
and EDI versus ESI sum allocation remain. Production source is unchanged.
Best source/report: `.analysis/SecondarySpellRecordChecksum-divisor-reference-20261201.cpp`
and `.analysis/spell-record-divisor-reference-full-replay-20261201.json`.
Accumulation/mutable-pair forms retain the gap; scalar/value-divisor/size-profile
and standard-div forms are rejected. See [SECONDARY_SPELL_STAGE](SECONDARY_SPELL_STAGE.md#paired-division-narrows-the-complete-checksum-to-7980-bytes).
Next: resolve those complete-owner instruction and lifetime choices.

## Paired vector-value tween frontier

A real 12-byte vector class return plus member subtraction matches the complete
352-byte bullet caller at 0x40AC60 and all five fields. Both actual caller and
actual tween definition use that type. Normal base-copy construction preserves
the callee's integer copies: 883/883 bytes, four differences at
+0x166/+0x169/+0x170/+0x173, where mode 17 commutes the second control update's
Y/Z add operands. The canonical interface remains unchanged.

Best paired source: `.analysis/BulletMotionPatterns-base-copy-value-return-20261201.cpp`;
reports: `.analysis/bullet-tween-base-copy-value-return-{caller,callee,acceleration}-full-replay-20261201.json`.
A single actual algorithm in a private StageTween TU with an honest inline POD
conversion preserves these measurements. Its wrapper has no native binding.
Use the corrected `.analysis/bullet-tween-integrated-no-wrapper-diagnostic-20261201.py`:
its exclusion follows the final name fallback. The old diagnostic could rebind
the wrapper; complete receipt-verified rechecks leave all measurements unchanged.
The opposite conversion, from a POD return to a class at the caller, retains
extra copies and a 376-byte caller.

A class-typed previous value fixes all of mode 17, but moves the gap into
Hermite scheduling: 887/883 bytes, an early X load and extra FXCH. Preserve
that full epoch separately:
`.analysis/BulletMotionPatterns-typed-previous-value-return-20261201.cpp`.
Do not combine its mode 17 with another trial's Hermite tail.
Addition/read forms, helper return types, typed locals/state, method receivers,
coefficient factoring and explicit/named return construction have been tested.
They retain or move the gap. See [BULLET](BULLET.md#paired-value-return-boundaries-and-the-remaining-four-callee-bytes)
and its final sections before repeating a form. A direct StageScript.hpp
interface edit reaches 404 exact units/180 families; the private conversion
bridge avoids that edit. No production architecture has been chosen.

## Other complete bullet frontiers and storage

The interpreter at 0x409700 owns 2,796 bytes through 0x40A1EB including tables
and selectors; the spawner at 0x408F20 owns 2,004 bytes through 0x4096F3 including
both tables. Never use their sparse Ghidra code-only sizes. Input allocation,
emission local storage and spawner RNG/binding/exit layout remain open.
The polar setter at 0x40B9D0 still lacks a natural FSINCOS reconstruction.
Maintained motion frontiers are initial speed 121/120 bytes/five fields/119
differences and velocity tween 370/352/five/354. Current complete reports:
`.analysis/bullet-{initial-speed,tween}-stored-angle-source-full-replay-20261201.json`.
Other older graph measurements retain their source epochs; rebuild a relevant
frontier before treating it as current. Full reviews and failed forms: [BULLET](BULLET.md).

Other substantial frontiers have focused notes: [ITEM](ITEM.md),
[animation VM](ANIMATION_EXECUTION.md), [secondary script](SECONDARY_SCRIPT.md),
[dialogue](SECONDARY_DIALOGUE.md), [stage script](STAGE_SCRIPT.md),
[hint](HINT.md), [front/HUD](FRONT.md), [numeric popup](SMOLL_SCORE.md),
[emitter reset](SECONDARY_EMITTER_RESET.md) and [runtime surfaces](RUNTIME_SURFACES.md).
Three older exact claims remain withdrawn: secondary-actor-instruction-adapter,
draw-fan-animation-vm and animation-distance-root. Native product closure,
broad runtime comparisons and portability are later work.

Keep experiments/dumps/logs in `.analysis/`, builds in `build/`, private tools
in `.tools/`, mutable database in `ghidra-project/`. Never commit target/data,
compiler payloads, decompiler dumps or databases. Never edit historical receipts
to manufacture a pass. Old compressed manifest backups: [ARTIFACTS](ARTIFACTS.md).
