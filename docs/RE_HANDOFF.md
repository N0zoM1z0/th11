# TH11 reconstruction handoff — 2026-12-01

## Resume

Latest reconstruction checkpoint adds six adjacent scene/record leaves (87 bytes)
after `de291d9`, the full-byte updater gap review.
Current totals come from [PROGRESS](PROGRESS.md). There are no pending C++ edits,
compiler jobs or Ghidra jobs. [ARTIFACTS](ARTIFACTS.md) records the private archive and restore commands.

Read [AGENTS](../AGENTS.md), [RE_WORKFLOW](RE_WORKFLOW.md), [ORACLES](ORACLES.md)
and [SHARED_TOOLS](SHARED_TOOLS.md). Inspect Git status/diff and verify target
and toolchain once on resume. Preserve existing work and private evidence.
Use only ignored `resources/th11.exe`, original Japanese TH11 v1.00a, SHA-256
`2978b17f6184d100d249d4311348dd30c5c32ec75c014b667a525b797d3d8813`.
The compiler candidate is pinned VC9 RTM 21022; preserve established `/GL` owners.
Use `scripts/repo-python` and direct `scripts/ghidra.py`, without REA.
Serialize compiler/Wine and Ghidra jobs: one CPU, nice 10, Ghidra heap 768 MiB.
Keep this game's prefix, project and caches isolated. Commit with
`gpt-6.1-sol: ` and push meaningful progress. Replay only affected exact units.
Documentation needs diff review, not compiler/analyzer/receipt refreshes.

## Latest accepted owners

Six scene/record leaves at 0x40BBE0..0x40BC54 match their complete owners and
four total DIR32 fields. One cold context passed all six units in three seconds:
`.analysis/spell-scene-accessors-canonical-cold-20261201.log`. This isolated new
source changes no existing compilation context. Boundaries/fields and the three
remaining adjacent entries are documented in [SECONDARY_SPELL_STAGE](SECONDARY_SPELL_STAGE.md).

`CheckSecondarySpellRecordCode` at 0x40BB50 matches all 80 bytes, 33 instructions
and zero address fields. A caller-owned quotient/remainder pair with a
const-reference divisor resolves the returned-pair form's 79-byte gap. Its real
time-settlement/frame-clock context is retained. Only the new unit needed cold
replay; no previous exact context included the changed source. Evidence:

- `.analysis/spell-record-checksum-canonical-cold-20261201.log`: one context, 10 seconds.
- `.analysis/check-secondary-spell-record-code-strict-20261201.json`.
- [SECONDARY_SPELL_STAGE](SECONDARY_SPELL_STAGE.md#complete-checksum-through-caller-owned-quotientremainder-pairs).

`ApplyPerspectiveCamera` at 0x42A970 matches all 361 bytes and 12 fields. A const
volatile target-X reference in the cross-product Z expression preserves native
multiply operand order. All 10 affected units passed five cold contexts in
51 seconds. Evidence: `.analysis/perspective-camera-canonical-cold-20261201.log`
and `.analysis/apply-perspective-camera-strict-20261201.json`; [RENDER_CAMERA](RENDER_CAMERA.md).
Bullet acceleration (274 bytes/six fields) and angular acceleration
(159 bytes/six fields) remain exact; their 12-unit/four-context cold checkpoint
is `.analysis/bullet-angular-stored-canonical-cold-20261201.log`.

## Open paired vector-value tween

A real 12-byte vector class return plus member subtraction reproduces the
complete 352-byte bullet caller at 0x40AC60 and all five fields. Both actual
caller and callee definitions use that type. Normal base copying preserves the
callee's integer copies: 883/883 bytes, four differences at
+0x166/+0x169/+0x170/+0x173, where mode 17 commutes the Y/Z control-add operands.
This remains a private experiment; the canonical return interface is unchanged.

Best paired source: `.analysis/BulletMotionPatterns-base-copy-value-return-20261201.cpp`.
Reports: `.analysis/bullet-tween-base-copy-value-return-{caller,callee,acceleration}-full-replay-20261201.json`.
A single actual algorithm in a private StageTween TU plus an ordinary inline
POD conversion preserves these measurements. Use
`.analysis/bullet-tween-integrated-no-wrapper-diagnostic-20261201.py`: it excludes
the compatibility wrapper after the final name fallback. The older diagnostic
could rebind it. Corrected full rechecks retain the same measurements.

A class-typed previous local fixes mode 17 but changes Hermite scheduling:
887/883 bytes, an early X load and extra FXCH. Preserve
`.analysis/BulletMotionPatterns-typed-previous-value-return-20261201.cpp` separately;
never combine its branch with another trial's tail. Output-vector addition
helpers also fail: both keep 883 bytes but leave 43 differences. Their caches
are archived; sources, recipes and reports remain in `.analysis/`.

Other arithmetic/read/helper/type/return forms have been tested. Search
[BULLET](BULLET.md#paired-value-return-boundaries-and-the-remaining-four-callee-bytes)
and its later notes before repeating a form. Resolve the complete callee before
adopting the interface. A shared-header edit has a broad include closure;
inspect the current affected contexts rather than reusing an old scope count.
The four best paired build families remain unpacked; see [ARTIFACTS](ARTIFACTS.md).

## Current updater frontier

The complete 624-byte `UpdateSecondarySpellStageState` has 12 differences after
all 16 fields are replayed. In addition to the known Z-add order, its frame is
8 bytes too large and its scaled-vector slots are 8 bytes too high. The old
normalized comparison hid those hexadecimal operands. Direct Ghidra reconfirmed
the complete owner and no external interior entries. Z volatile-reference forms
retain the gap; a separately sequenced read adds a spill, and removing the
explicit delta alignment changes the wider frame/register schedule. Canonical
source is unchanged. See the latest section of [SECONDARY_SPELL_STAGE](SECONDARY_SPELL_STAGE.md).

## Next target review and other frontiers

The adjacent 0x40BBA0..0x40BC6F region was inspected through direct Ghidra.
It contains nine possible RET-terminated bodies, including the code setter,
scene-pointer accessors and record counters. No source or build family was
created and no ledger credit added. Per-owner boundaries, fields and origins
still need independent review. The entry table and evidence are in
[SECONDARY_SPELL_STAGE](SECONDARY_SPELL_STAGE.md#adjacent-code-inspected-before-handoff).

The bullet interpreter at 0x409700 owns 2,796 bytes including tables/selectors;
the spawner at 0x408F20 owns 2,004 bytes including both tables. Never use their
sparse Ghidra sizes. Input allocation, emission local storage and spawner
RNG/binding/exit layout remain open. Motion frontiers are initial speed
121/120 bytes/five fields/119 differences and velocity tween 370/352/five/354;
current reports use `.analysis/bullet-{initial-speed,tween}-stored-angle-source-full-replay-20261201.json`.
The polar setter at 0x40B9D0 still lacks a natural FSINCOS reconstruction.
Other older graph measurements retain their source epochs. Reviews: [BULLET](BULLET.md).

The [knowledge index](KNOWLEDGE_BASE.md#topic-index) links other substantial
frontiers. Three older claims remain withdrawn: secondary-actor-instruction-adapter,
draw-fan-animation-vm and animation-distance-root. Native product closure,
broad runtime comparisons and portability are later work.

Keep sources/logs/reviews in `.analysis/`, builds in `build/`, tools in `.tools/`
and the mutable database in `ghidra-project/`. Never commit private payloads or
edit historical receipts to manufacture a pass. Restore an archived family
before reusing its old artifact paths; rebuild only the needed context if its
executable inputs changed.
