# TH11 reconstruction handoff — 2026-12-02

## Current checkpoint

LaserLineInf slot0 command processing425370 now has complete source and a
reviewed1,236-byte extent (1,197 code, alignment and dispatch/selector data).
Canonical frontier `laser-line-commands`: source1,220/all27 diagnostic fields,
1,007 differences. Direct pattern fields/per-case advancement/tag reference
recover the prefix; remaining gaps are constant-one sharing, temporary registers,
tail merging and float store scheduling. Preserve the ordered speed predicates:
100 accepts zero;10/20/40 use >-999 with NaN fallback. All43 existing exact
Laser.hpp consumers pass five scoped cold contexts. Evidence and next work:
[laser command processor](LASER.md#complete-line-command-processor-2026-12-02).


Dialogue-side animation pause41A0F0 is primary exact over287 bytes/all2 fields.
Its implementation fills the existing `MarkSecondaryDialoguePlayerClear`
declaration called by opcode21 at41EB1C; signals event3 across eight ID pairs,
sets player flags8 and clears8BC8. No shared exact inputs changed. Cold:
`.analysis/secondary-player-animation-pause-caller-cold-20261202g.log`; proof:
`.analysis/secondary-player-animation-pause-caller-strict-20261202g.json`.
[Native role and evidence](SECONDARY_PLAYER_ANIMATION_RESET.md#exact-dialogue-side-animation-pause-2026-12-02).


The complete global float reader at4174B0 is primary exact: **1,272 bytes**,
117 fields, including its69-entry dispatch table. Integer reader416EE0 now has
complete source and a reviewed1,204-byte extent; source1,188,134 diagnostic fields,
645 differences. Its world-X arm merges into the first-actor conversion because
pointer registers differ. Numeric case sorting worsens ordering. Preserve the
independent random-state caller: without it LTCG specializes the helpers and
changes the float owner's ESI saves. Next: integer pointer allocation/tail merging
and the remaining motion/distance helper frames. The destination methods are
now also primary exact:4173A0/270 bytes/all21 fields and4179B0/278/all19, with
complete dispatch/selector data. Their isolated cold family:
`.analysis/secondary-global-destinations-cold-20261202f.log`; strict reports:
`.analysis/secondary-global-{int,float}-destination-strict-20261202f.json`.
Local variable grouping, named master counter/actor fields, default-first and
local/widened float conversion leave the integer reader unchanged. Reader cold:
`.analysis/secondary-global-reads-checkpoint-cold-20261202f.log`; exact proof:
`.analysis/secondary-global-float-read-checkpoint-strict-20261202f.json`.
[Reference semantics and complete evidence](SECONDARY_GLOBALS.md).


Dialogue replacement/cleanup now have complete source and canonical frontiers:
`start-secondary-dialogue` at 41D2A0,188/181 bytes, 10 diagnostic fields/149 diffs;
`clear-secondary-dialogue-actors` at 412880,121/125 bytes, 4 fields/120 diffs.
The real caller/callee graph leaves the 697-byte constructor at 334 differences;
the existing 101-byte destroy body still matches completely as support. Next:
startup's early EBP index/argument-slot reuse/shared EDI zero, cleanup's 8-byte
frame and EDI save extent, and constructor ID-result interference. Cold build:
`.analysis/secondary-dialogue-lifetime-two-contexts-cold-20261202e.log`;
full diagnostics: `.analysis/UNIT-cold-20261202e-full-replay-20261201.json`.
[Details and controls](SECONDARY_DIALOGUE.md#complete-replacement-and-actor-cleanup-paths-2026-12-02).


The complete 697-byte dialogue constructor at 41CFE0 now has natural source and
canonical frontier `secondary-dialogue-initialization`: 697-byte primary owner,
24 diagnostic fields, 334 differences. An ID-reference lookup restores native
argument registers. C2 tracing finds an extra ID-return slot at -16; native puts
all four results in the script argument home. The actual allocating caller is
now present; the ID-slot gap persists. Constructor cold build:
`.analysis/secondary-dialogue-init-checkpoint-cold-20261202d.log`; full diagnostic:
`.analysis/secondary-dialogue-init-checkpoint-cold-20261202d-full-replay-20261201.json`.
[Scope and controls](SECONDARY_DIALOGUE.md#complete-dialogue-constructor-2026-12-02).


Replay playback is primary exact: `PlayReplayInputFrame` at436190/345 bytes,
all13 fields, and its actual `ReplayPlaybackUpdate` callback at436D30/10, one
field. Natural C++ plus the real callback restores the private ESI receiver.
One cold family: `.analysis/replay-frame-playback-two-owners-cold-20261202c.log`;
proofs: `.analysis/{replay-frame-playback,replay-playback-update-callback}-strict-20261202c.json`.
[Playback semantics and field roles](REPLAY_INPUT_RECORDING.md#exact-complete-playback-and-its-chain-callback-2026-12-02).


The adjacent 417-byte recorder now has a focused canonical frontier,
`replay-frame-recording`: full 418 bytes, all 23 fields diagnostically resolved.
Only paired hold-count checks select different instructions: native loads the
first count into ECX; source shares constant 5, adding one byte. Other instructions,
x87 byte conversion and append ABI agree. Snapshots/getters/predicates leave it;
`/Os` introduces `__ftol2`. Read-only C2 tracing locates constant sharing in
`Globregs`/`GrgRewriteImmedAsReg` (RVA 0x74530); both operands receive the same
temporary. Next inspect immediate-register eligibility/cost. Trace:
`.analysis/compiler-vc9/replay-recording-immediate-20261202d.txt`. Cold build:
`.analysis/replay-frame-recording-focused-cold-20261202c.log`; full diagnostic:
`.analysis/replay-frame-recording-focused-cold-20261202c-full-replay-20261201.json`.

Complete circular sampling/collision source covers417EF0/348,418050/284 and
432520/680. Current cold contributions are362/284/683 bytes. The284-byte owner
passes all12 strict fields and differs in six bytes (Y-add operand order):
`.analysis/sample-secondary-host-arc-collision-extent-strict-20261202b.json`.
A two-component height/width extent recovers all 11 stack-displacement bytes;
read-only C2 tracing confirms the retained eight-byte extent.
Other complete diagnostics: `.analysis/UNIT-full-replay-20261201.json` with
canonical names in [circular sampling](SECONDARY_HOST_BULLET_EFFECTS.md#complete-circular-sampling-and-oriented-collision-source).
The real680-byte dependency restores its EAX-point/three-stack-float ABI.
Next: vector Y-add operand order, damage span store/reloads and helper FPU lifetimes.
Affected cold build: `.analysis/secondary-circular-extent-affected-cold-20261202b.log`.

Three missed master-list callbacks are primary exact: marked-host damage at
418170/132 bytes, activation at418200/54 and release at418240/67. Each has one
DIR32 field; all complete owners pass one cold context. The release body owns
four loop-alignment bytes. Reports:
`.analysis/secondary-marked-host-{damage,activation,release}-strict-20261202.json`;
build: `.analysis/secondary-marked-host-first-cold-20261202.log`.
[Details](SECONDARY_HOST_BULLET_EFFECTS.md#exact-marked-host-master-list-actions).

UpdateSecondaryBulletRadialConversion at4189D0 is primary exact: **800 bytes**,
including both five-entry switch tables,34 fields and zero differences.
It remains exact after the angular source and two missed callbacks are added.
The affected family cold-replays in16 seconds:
`.analysis/secondary-host-bullet-angular-vm-affected-cold-20261202.log`;
strict proof: `.analysis/secondary-host-bullet-radial-angular-vm-strict-20261202.json`.
The existing dynamic sound probe prevents LTCG's constant24 specialization and
restores native registers. A float distance helper and early size snapshot
close the remaining product/flag/VM-argument scheduling.

UpdateSecondaryBulletRelayField at4188C0 is primary exact: complete227-byte,
56-instruction owner with all four fields and zero differences. The450-byte
reversal callback remains exact in the same affected cold family (18 seconds):
`.analysis/secondary-host-bullet-relay-affected-cold-20261202.log`.
Strict reports: `.analysis/secondary-host-bullet-relay-field-strict-20261202.json`
and `.analysis/secondary-host-bullet-reversal-relay-strict-20261202.json`.
The beam remains875/921 bytes,30 fields/717 differences after this change:
`.analysis/secondary-host-bullet-beam-relay-family-cold-20261202-full-replay-20261201.json`.
The host record/scale view fixes load scheduling; a bullet Z/state/type tail
view restores the second pointer and counter initialization order.

The complete angular owner at418D20 is now **1,220 bytes**, including four
five-entry tables omitted by Ghidra's initial1,139-byte body. All60 fields pass
strict replay; only16 stack-displacement bytes differ:
`.analysis/secondary-host-bullet-angular-complete-strict-20261202.json`.
Native scalar/host/count slots at loop ESP are14/18/1C; source slots are1C/14/18.
Frame, classification, flags, argument registers and all tables otherwise agree.
Loop/count variants and magnitude value/reference/output/predicate controls
leave this permutation. C2 tracing shows three unsorted colors allocated in
reverse creation order; a natural member-entry control retains all 16 differences.
Next investigate stack-home creation, not color weights. Evidence:
`.analysis/compiler-vc9/angular-conversion-stack-20261202.txt`.
Preserve the unsigned subtype/integer classification,
explicit double fabs, collision snapshots and type28-before-subtype0 stores.
The21-byte event3 callback at4189B0 is also primary exact:
`.analysis/secondary-host-bullet-vm-event3-strict-20261202.json`.
The33-byte event2/execute callback at418CF0 remains26/33 bytes because its VM
pointer reload is eliminated. These two missed owners are now in the ledgers.
[Details](SECONDARY_HOST_BULLET_EFFECTS.md#complete-radial-and-angular-conversion-callbacks).

UpdateSecondaryBulletReversalField at418290 is primary exact: complete
450-byte/119-instruction callback, all eight fields replayed with zero differences.
It remains exact after adding the complete 921-byte beam callback at418520.
The affected family cold-replays in 23 seconds:
`.analysis/secondary-host-bullet-beam-affected-cold-20261202.log`.
Beam source is 875/921 bytes, 30 resolved fields and 717 diagnostic differences:
`.analysis/secondary-host-bullet-beam-cold-20261202-full-replay-20261201.json`.
Its full owner includes seven alignment bytes omitted by Ghidra's sparse body.
The current source already has the native 0x30 frame. Next: temporary slots,
per-branch length/trig rounding and float-184 comparison. Tested math wrappers
and fp-fast/strict controls do not close those gaps. [Details](SECONDARY_HOST_BULLET_EFFECTS.md).

The complete ending message processor has a cold 1,648-byte owner, including
its 72-byte/eighteen-entry switch table. Strict replay now accepts all 91 fields
and leaves 22 differing bytes, down from 109:
`.analysis/ending-script-five-owners-processor-strict-20261202.json`.
Reading the initial frame through the script header preserves the loop's pointer
reload and fixes the case-3 entry; duplicated page-wait exits restore native
block order. Remaining differences are text-line/color/index registers and the
case-5 timer argument/skip registers (40F571..40F679). Keep the typed cursor,
four VM creation sites and out-of-line `/GL` StageTimerSet.cpp.
See [message processing](ENDING_SEQUENCE.md#complete-message-processor-replacement-and-async-loading).

Five more complete owners are primary exact: update callback 10 bytes/1 field,
draw callback 6/0, text update wrapper 32/2, receiver-based loader 68/3 and
transition completion 27/2. The inline load/update helpers retain native bodies.
ReplaceEndingMessage (105/6) and LoadEndingAnimationFile (74/4) remain exact.
Seven strict comparisons share one cold family:
`.analysis/ending-five-owners-seven-strict-20261202.log`;
individual reports: `.analysis/UNIT-strict-20261202.json`.
See [wrappers and loading completion](ENDING_SEQUENCE.md#ending-update-wrappers-and-loading-completion).

All seven header consumers pass three cold contexts in 78 seconds:
`.analysis/ending-script-header-affected-cold-20261202.log`.
UpdateEndingSequence has complete source but remains 114/116 bytes with 48
diagnostic differences in its return block and scene-selection register:
`.analysis/ending-script-five-owners-update-cold-20261202-full-replay-20261201.json`.

Ending lifetime now has four new complete primary exact owners: text destructor
(178 bytes/4 fields), scene destructor (405/36), factory (96/5) and singleton
delete (27/3). The existing 687-byte/18-field text constructor also remains
exact in its changed cold family. The scene releases renderer file slots28..31;
a concrete local removes DeleteEnding's extra ESI copy. Current strict reports
use `.analysis/UNIT-strict-20261202.json`; the constructor uses
`.analysis/ending-text-player-constructor-lifetime-strict-20261202.json`.
Scene cold proof: `.analysis/ending-sequence-lifetime-three-cold-20261202.log`.
See [ending lifetimes](ENDING_SEQUENCE.md#complete-ending-lifetime-owners).

InitializeEndingSequence (0x40EC90,559 bytes) remains seven bytes different
with all27 fields replayed after its header-affected cold build:
`.analysis/ending-script-initialize-affected-strict-20261202.json`.
Next: six positioned-VM argument-preparation bytes and one SIB byte at40EDD2.
The file-member variant leaves five bytes and its own151/153 factory gap.
See [ending initialization](ENDING_SEQUENCE.md#complete-source-for-the-559-byte-ending-initializer).

DestroyRuntimeGameScene is now a complete cold 1,203-byte primary candidate
with all 120 fields replayed and only nine differing bytes, at the positioned-
VM call/result setup (0x41FF35..0x41FF51). Its first 294 and final 881 bytes agree. The
primary /EHs/free contract, concrete destruction locals and separate scene4/16
tests to one label restore its other control flow and deletion sequences.
Proof: `.analysis/runtime-cleanup-nine-primary-cold-20261202-full-replay-20261201.json`.
Three exact player consumers pass one affected context in 36 seconds:
`.analysis/runtime-cleanup-nine-affected-cold-20261202.log`.
See [scene cleanup](RUNTIME_GAME_CLEANUP.md#current-compiler-and-source-requirements).
Next: restore native file/hidden-result stack roles and temporary registers
without disturbing the matched body. The file-member factory remains 151/153;
its missing ECX stack pair and register-save placement are open. A uniform
24-TU explicit-ID-copy experiment leaves the 151-byte member body unchanged:
`.analysis/runtime-vm-id-copy-semantics-20261202.log`. Real allocator/overlay
source and a live returned-ID probe also leave the gap unchanged.

Recent resource exact owners and their focused proofs are recorded in
[Pbg resource lookup](PBG_RESOURCE_LOOKUP.md), [low-level file](PBG_LOW_LEVEL_FILE.md),
[directory loader](PBG_DIRECTORY_LOADER.md) and [session lifetime](PBG_RESOURCE_SESSION.md).
Earlier startup work is in [application](RUNTIME_APPLICATION.md) and
[camera](RENDER_CAMERA.md). Totals come from the canonical ledgers in [PROGRESS](PROGRESS.md).

## Open gaps and next useful work

- WinMain, 0x445510: target 2,193 bytes; candidate 2,176, 209 fields and
  1,194 differences. Its 0x12C frame/RET16 agree. Preserve the normal CRT-entry
  producer, untyped allocations and real log body. Fix chain-head scheduling
  and window-size registers. `.analysis/runtime-main-owned-stream-20261202-full-replay-20261201.json`.
- ReleaseRuntimeSession, 0x429650: full 431 bytes/35 fields; twelve entry
  differences because saves move below the sound-drain loop. Every subsequent
  byte agrees. Empty do/for, explicit nonzero comparison and backward goto
  retain this gap: `.analysis/runtime-release-entry-loop-trials-20261202.log`.
  /Zi and /EHa also leave it unchanged; /Os changes other calls and gives 352 bytes:
  `.analysis/runtime-release-prologue-profile-trials-20261202.log`.
  Full comparison: `.analysis/runtime-release-owned-stream-20261202-full-replay-20261201.json`.
- InitializeRuntimeSession, 0x4298C0: full 738 bytes/40 fields, 150 differences
  from nine context stores moving earlier. Context last instead caches the
  runtime pointer in EBP and gives 713 bytes. Preserve native EBP flags3 while
  fixing scheduling. Real resource/camera bodies leave the gap unchanged:
  `.analysis/runtime-session-initialize-real-resources-20261202-full-replay-20261201.json`.
- Larger frontiers: [scene cleanup](RUNTIME_GAME_CLEANUP.md),
  [bullet value returns](BULLET.md#paired-value-return-boundaries-and-the-remaining-four-callee-bytes)
  and [spell initialization](SECONDARY_SPELL_STAGE.md).

## Resume rules

Read [AGENTS](../AGENTS.md), [RE_WORKFLOW](RE_WORKFLOW.md), [ORACLES](ORACLES.md)
and [SHARED_TOOLS](SHARED_TOOLS.md). Inspect status/diff; verify target/toolchain
once on resume. Use only original Japanese TH11 v1.00a, resources/th11.exe,
SHA-256 `2978b17f6184d100d249d4311348dd30c5c32ec75c014b667a525b797d3d8813`.
Use scripts/repo-python and direct scripts/ghidra.py, without REA. Keep VC9
RTM21022 and established /GL owners. Serialize Wine/compiler and Ghidra jobs;
retain one CPU affinity, nice 10 and 768 MiB Java heap. No jobs remain.

Replay changed exact units and actual consumers only. Prose needs diff review,
not compilation or receipt refresh. Commit with `gpt-6.1-sol: ` and push.
Keep private artifacts in ignored locations; consult [ARTIFACTS](ARTIFACTS.md)
before restoring archived experiments. Native product closure, broad runtime
comparisons and portability remain later work.
