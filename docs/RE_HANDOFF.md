# TH11 reconstruction handoff — 2026-12-02

## Resume

The complete player storage lifetime now has three exact public primary-TU
owners: constructor 0x42F760/272 bytes/10 fields, destructor 0x430010/415
bytes/32 fields and compiler-generated iterator 0x4021A0/33 bytes/no fields.
Real VM/timer/array members preserve the native unwind states. The emitter
timer at +0xB8 removes a cached array pointer and count spill, restoring
EDI owner/EBP count. C++ pair arrays emit the iterator directly; the manual
replacement is removed. Factory calls the constructor/destructor members.

The final constructor/iterator/destructor family passes one cold context
in 37 seconds: `.analysis/player-storage-final-lifetime-cold-20261201.log`.
Both debug owners retain their unaffected passes from
`.analysis/player-storage-complete-members-small-cold-20261201.log`.
All six affected wide exact units pass five cold contexts in 905 seconds:
`.analysis/player-storage-final-members-wide-cold-20261201.log`.
Strict proofs: `.analysis/secondary-player-storage-constructor-strict-20261201.json`,
`.analysis/secondary-player-element-iterator-strict-20261201.json` and
`.analysis/secondary-player-storage-destructor-complete-members-strict-20261201.json`.
[Player lifetime](SECONDARY_PLAYER_INITIALIZATION.md#complete-member-constructor-and-generated-iterator-2026-12-01)
records the physical layout and useful failed controls. Next inspect the
factory frame gap: direct ownership is 150/152 bytes, with a four-byte
local frame versus native eight bytes. The actual initializer does not
repair it. Then continue the large cleanup owner below. No compiler or
Ghidra jobs remain.

`DestroyRuntimeGameScene` remains a substantial frontier. Its complete
support contribution in the destructor's cold family is 1,207/1,203 bytes
with all 120 fields replayed and 972 differences. The player call now has
the native stack boundary; transition ordering, positioned-VM hidden result
layout and other delete receiver copies remain different. The restored
104-byte resume region is retained. See [scene cleanup](RUNTIME_GAME_CLEANUP.md)
and `.analysis/runtime-cleanup-final-player-lifetime-support-full-replay-20261201.json`.

`InitializeRuntimeGameScene` at 0x41F8F0 now matches all 1,292 bytes,
343 instructions and 122 fields. Read both statistics-record fields directly;
a local record pointer changes EAX/ECX allocation and leaves 75 differences.
Preserve the separated player-value calculations and inline double setters.
The initializer and both existing setters pass one cold context (three units,
27 seconds). Proof: `.analysis/initialize-runtime-game-scene-strict-20261201.json`;
log: `.analysis/runtime-scene-direct-fields-canonical-cold-20261201.log`.
[Scene initialization](RUNTIME_GAME_SCENE_INITIALIZATION.md) records the
compiler trace and useful failed controls. The region-upload frame gap below
also remains open.

`FixAnimationTextureTransparentPixels` at 0x4534C0 now matches its complete
1,427-byte public primary-TU owner and all six local address fields. Actual
packed alpha/RGB reads in the two inline helpers recover the last neighbor
address instructions; both 45-byte out-of-line bodies remain exact. Keep the
chain clearing and real texture/chunk/sprite/resource context. The owned
alignment and switch tables are included. Proof:
`.analysis/fix-animation-texture-transparent-pixels-strict-20261201.json`.
All fifteen affected existing exact units pass ten cold contexts in 1,578
seconds: `.analysis/transparent-pixels-bitfield-affected-cold-20261201.log`.
See [pixel processing](ANIMATION_TRANSPARENT_PIXELS.md#packed-field-reads-close-the-complete-owner).

`LoadAnimationTextureFile` at 0x453A60 was missing from the initial inventory
and now matches its complete 237-byte owner, 76 instructions and thirteen
fields. Real resource/pixel support preserves its native ESI texture/ECX
format and two stack inputs. Only its new isolated family required cold
compilation. Proof: `.analysis/load-animation-texture-file-strict-20261201.json`;
context and reviews: [ANIMATION_TEXTURES](ANIMATION_TEXTURES.md#missing-entry-file-loader-is-complete-linked-exact).
Current totals come from [PROGRESS](PROGRESS.md). [ARTIFACTS](ARTIFACTS.md) records the private archive and restore commands.

`UpdateAnimationTextureData` at 0x453B50 now matches its complete 252-byte
owner, 79 instructions and all eight fields. Direct embedded-header field
access recovers the native LEA and ECX/EDX allocation; use the inline reference
accessor and form pixel data from the original byte base/chunk offset/header
size. One isolated cold context passes in 46 seconds. Proof:
`.analysis/update-animation-texture-data-strict-20261201.json`; log:
`.analysis/texture-upload-direct-fields-canonical-cold-20261201.log`.

`UpdateAnimationTextureRegion` at 0x453C50 remains 319/319 bytes with 33
differences after all eight fields replay. Its frame is 0x40 versus native
0x38. `MdmFixFrameAlignment` adds eight bytes after 56 bytes of four-byte-aligned
locals are packed. Call-graph alignment is 8; the collector's score is
4+2+2+2 for description/rectangle addresses. Direct header fields, equivalent
header/API storage types, definition order, caller count and `/Os` do not
recover it. Current full diagnostic:
`.analysis/animation-texture-upload-after-direct-fields-region-full-replay-20261201.json`.
[ANIMATION_TEXTURES](ANIMATION_TEXTURES.md#direct-embedded-header-fields-close-the-252-byte-data-upload)
records the accepted data owner and remaining region gap.

Popup draw's alignment flags are now traced upstream to
`CgNewDoubleAlignDecision`: its own bit 0x80000 and renderer-propagated
0x100000. Four `_frnd` calls still differ from native inline FRNDINT; VC9
rejects an `_frnd` intrinsic declaration. See
[SMOLL_SCORE](SMOLL_SCORE.md#draw-alignment-is-imposed-during-final-frame-initialization).
The 729-byte HUD destructor was cold-refreshed and remains nonexact;
unregister/operation/deletion controls stay private.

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

`CreateAnimationFileTexture` at 0x453D90 matches 484 bytes, 177 instructions
and eleven fields. Move destination surface into function scope to restore
all native local slots and the 0x4C frame. All ten selected units in seven
related cold contexts passed, 716 seconds. Proof:
`.analysis/create-animation-file-texture-strict-20261201.json`; log:
`.analysis/animation-file-texture-affected-canonical-cold-20261201.log`.
See [ANIMATION_TEXTURES](ANIMATION_TEXTURES.md#function-scope-destination-restores-every-file-constructor-local-slot).

`StageResourceDestructor` at 0x402740 matches 603 bytes, 145 instructions and
all 47 fields. Real document cleanup restores EBP/EDI; mixed signed/unsigned
bounds retain both branches, and a post-cleanup `void *` allocation snapshot
restores the last EAX/EDX choices. All 117 selected units in 52 affected cold
contexts passed. Proof: `.analysis/stage-resource-destructor-strict-20261201.json`;
log: `.analysis/stage-destructor-affected-canonical-cold-20261201.log`.
See [STAGE_LIFECYCLE](STAGE_LIFECYCLE.md#complete-destructor-with-mixed-bounds-and-untyped-deallocation-storage).

`StageResourceConstructor` at 0x4023F0 matches 180 bytes, 48 instructions and
nine fields. Its unchanged member arrays and constructor body retain the
real VM constructor/destructor callbacks and both EH vector-iterator calls.
Its updated shared-source context also passes. Current proof:
`.analysis/stage-resource-constructor-after-stage-cleanup-strict-20261201.json`; evidence:
[STAGE_LIFECYCLE](STAGE_LIFECYCLE.md#complete-constructor-with-the-real-member-array-lifetime).

`AsciiManagerDestructor` at 0x401210 matches 475 bytes, 117 instructions and
all 40 fields. Adding real `AnimationDocumentDestructor.cpp` removes the two
argument pushes and restores EBX as the ASCII object. Its owner-named EH
field is authenticated. Its updated support-source context also passes.
Current proof: `.analysis/ascii-manager-destructor-after-stage-cleanup-strict-20261201.json`;
affected replay: `.analysis/stage-destructor-affected-canonical-cold-20261201.log`.
See [ASCII_LIFECYCLE](ASCII_LIFECYCLE.md#real-document-cleanup-closes-the-475-byte-destructor).

`SettleSecondarySpellStageTime` at 0x40C310 matches all 368 bytes, 94
instructions and 16 fields. Call the small table/record receiver methods
directly in each mode branch; caching their table pointer retains the old
40-byte tail gap. The settlement and its checksum consumer passed two cold
contexts in 31 seconds: `.analysis/spell-settlement-receiver-canonical-cold-20261201.log`.
Strict proof: `.analysis/settle-secondary-spell-stage-time-strict-20261201.json`.

`UpdateSecondarySpellStageState` at 0x40C0A0 matches all 624 bytes, 167
instructions and 16 fields. Group the actual difference/scaled vectors to
restore frame/slots; double observations preserve Y/Z x87 order. The old
unused-context lookup adapter is removed: real `StageMesh.cpp` lookup and a
caller with independent renderer/ID inputs preserve the match. Both old
callbacks and the updater passed three cold contexts in 104 seconds:
`.analysis/spell-state-real-lookup-canonical-cold-20261201.log`; strict proof
`.analysis/update-secondary-spell-stage-state-strict-20261201.json`.

`DrawSecondarySpellStage` at 0x40C4A0 matches all 370 bytes, 89 instructions and
24 fields. Real print/append/lookup/renderer callees recover native private
arguments; independent renderer inputs keep LTCG from deleting three singleton
loads. Re-read `g_AsciiManager` at the third print. All seven affected units
passed seven cold contexts in 107 seconds:
`.analysis/spell-draw-affected-canonical-cold-20261201.log`; strict proof
`.analysis/draw-secondary-spell-stage-strict-20261201.json`. See the latest
[SECONDARY_SPELL_STAGE](SECONDARY_SPELL_STAGE.md) note.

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

## Next target review and other frontiers

The initializer's complete owner is now reviewed as **1,808 bytes**, not the
old 1,777-byte code span. It includes three alignment bytes and its seven-cell
switch table through 0x40CD5F. The sole table reference is the indexed JMP at
0x40C9C1; all cells point into its code, and the next function starts 0x40CD60.
The maintained frontier now uses `SecondarySpellStageInitializationCallees`
with real VM/text/sound sources and independent compile-only inputs. Intrinsic
name copying restores EAX/RET8; explicit switch paths/per-call file reads
restore eleven factory sites. Physical 0x90-byte records with count +0x84
and ordered selector observations recover the count-update sequence.
Current complete comparison: 1,828/1,808 bytes, 101 fields, 1,202 differences.
The main gap is the 0x3C-byte local frame versus native four bytes: the first
four hidden VM return buffers do not reuse one slot. Whole-ID assignments,
an inline scalar-ID wrapper and an isolated empty ID destructor do not fix it.
The empty-destructor control leaves all 1,828 fully replayed owner bytes unchanged. String-copy cursors and later
register scheduling also differ. Next resolve the return-object lifetimes;
keep the full switch table in every comparison. No existing exact context
consumes this source, and the final affected selection is empty.
Evidence: `.analysis/spell-init-owner-review-20261201.txt`,
`.analysis/spell-init-independent-owner-review-20261201.txt`,
`.analysis/spell-init-canonical-record-members-build-20261201.log` and
`.analysis/secondary-spell-stage-init-frontier-full-replay-20261201.json`.
See [the current initializer finding](SECONDARY_SPELL_STAGE.md#real-initialization-callees-restore-the-name-abi-and-record-accesses).

All nine entries from the inspected 0x40BBA0..0x40BC6F neighborhood now have
complete exact units. The final three are `SetSecondarySpellRecordCode`
(47 bytes), `SecondaryActorWorldPosition` (6) and `SecondarySpellStatisticsGroup`
(11). They pass one isolated three-unit cold context; no previous exact unit
consumes the new source/header. Proofs and complete boundary/field reviews:
[SECONDARY_SPELL_STAGE](SECONDARY_SPELL_STAGE.md#remaining-adjacent-record-operations-match-complete-owners).

The other close large owner is the 1,292-byte gameplay scene initializer:
122 fields, 75 remaining differences in its difficulty/statistics prefix.
Observed record reads restore the initial EAX choice but introduce a reload
or change entry scheduling; captured score/lives reorder native loads.
Keep its source unchanged. The next form must retain difficulty through both
record reads and both defaults tables without a volatile barrier. Evidence:
[RUNTIME_GAME_SCENE_INITIALIZATION](RUNTIME_GAME_SCENE_INITIALIZATION.md#the-difficulty-value-must-survive-both-record-reads).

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
