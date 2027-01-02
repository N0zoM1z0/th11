# TH11 reconstruction handoff

The target is original Japanese TH11 v1.00a (`resources/th11.exe`, ignored).
[PROGRESS.md](PROGRESS.md) is generated from the canonical ledgers. It counts
function proofs, not a byte-identical executable. [`config/build.toml`](../config/build.toml)
is still a production-build skeleton.

## Resume

- Read [AGENTS.md](../AGENTS.md), [RE_WORKFLOW.md](RE_WORKFLOW.md) and
  [ORACLES.md](ORACLES.md). Check the worktree and running jobs before changing
  anything. Verify target and toolchain with `scripts/repo-python scripts/verify-target.py`
  and `scripts/repo-python scripts/verify-toolchain.py --check`.
- Use VC9 RTM 21022 and direct `scripts/ghidra.py` with the isolated
  [shared runtime](SHARED_TOOLS.md). Run Ghidra and Wine/compiler jobs serially.
- Check the saved proof first: `scripts/repo-python scripts/compare-linked-function.py --unit NAME`.
  Warm links and `check-frontier.py --no-build` help locate differences;
  only a current cold receipt and strict full-owner comparison earn exact
  credit. Use `replay-exact-units.py --file PATH` for affected exact consumers,
  not the full cohort.
- Private paths below are local to this checkout. Preserve the target, runtime,
  configured outputs, and useful controls; see [ARTIFACTS.md](ARTIFACTS.md).

## Last verified checkpoints

`ClearSecondaryProjectileHit` remains exact in `RunSecondaryDialogueCore`
(70 bytes, two fields). The shared definition reduces the dialogue frontier
from 2,686 to 719 positioned differences and leaves the HUD at 23. All 85
affected exact units passed in 60 cold contexts.
[Dialogue](SECONDARY_DIALOGUE.md#put-the-clear-event-definition-in-a-shared-header)

The dialogue constructor (`0x41CFE0`, 697 bytes and 24 fields) and
`StartSecondaryDialogue` (`0x41D2A0`, 181 bytes and ten fields) are exact
as primary owners in separate cold links of the actor caller graph. The
constructor needs directly constructed position values; startup needs the
table offset on the left of the address addition.
[Dialogue](SECONDARY_DIALOGUE.md#read-the-script-table-offset-before-forming-the-address)

The controller's two constructed bounds reduce the cold comparison to 980
positioned differences in 2,888 bytes, with all 102 field roles paired.
All 29 affected exact units passed in 20 cold contexts. Focus next on
mode 2's tier/menu layout and the region composer's receiver.
[Controller](SECONDARY_PLAYER_CONTROLLER.md#construct-the-two-extent-based-maximum-bounds)

The interpreter's raw time-word copy and explicit host receiver bring the
cold comparison from 53 to 43 positioned differences (39 masked). All 85
affected exact units passed in 47 cold contexts. The interpreter itself
remains non-exact. [Interpreter](SECONDARY_INTERPRETER_CODEGEN.md#keep-the-unconverted-negation-word-live)

`AppendReplayWriteSegment` (`0x437300`) remains exact in `ReplayWriterMain`:
150 bytes, two REL32 fields. Capturing the Rank label reduces the cold
writer to 251 positioned differences in 1,856 bytes with 93 paired fields.
The last 376 bytes match. All 12 affected exact units passed in 11 cold
contexts. A separate 35-difference writer control restores all field
and branch sites, but changes the filename argument to stack input in the
pause-menu link. Keep the maintained writer until that caller's 3,212-byte
exact proof also passes.
[Writer](REPLAY_WRITING.md#the-stage-return-changes-the-serialization-loop-layout)

## Where to resume

Use the cold polar interpreter link for the trace cleanup experiments.
The scoped replay of the current source is recorded in
`.analysis/interpreter-last/time-owner-affected-goal80.log`; no new cold
replay is needed just to compare a warm variant.

The emitter reset's case-4 pending-position pair recovers 17 bytes in the
cold slot-wrapper link without introducing differences. All 35 affected exact
units passed in 21 cold contexts. The private record-receiver control
restores ESI across the focused conversions. The separate-result variant
adds the native count home and aligns cases 3 and 4; its case-4 first Y
store shifts the next twelve conversion calls by one byte. Keep both
controls and the inactive loop.

The portrait, plain-line and real-math overlays did not improve the complete
dialogue owner. The second plain-line lookup is a matching control for the
first; the shorter stage-seven probe isolates the remaining mode-2 register
and width tradeoff. The movement patch restores all five transition bind
sites and keeps the native 2,896-byte extent. Its cold comparison leaves
1,056 positioned differences after replaying 71 fields. All 91 affected
exact units passed in 52 cold contexts
(`.analysis/movement-next/distinct-selection-cold-scope-goal192.log`).
A warm shared-blend variant retains the extent and improves to 735
positioned differences; focus on its first offset record and the remaining
collapse/refresh layout before another cold sweep.

| Owner | Evidence and next useful check |
| --- | --- |
| `ExecuteSecondaryActorInstruction` (`0x412E30`) | `ExecuteSecondaryActorInstructionReduced`: 16,556 bytes, 770 fields, six strict differences at opcode `0x156`. The wide X-operand control gets the native `0x156` and `0x100` frame/count registers but duplicates float argument packing after `+0xD0`. Recover the shared packing without moving the first read. [Actor notes](SECONDARY_HOST_DISPATCH.md#keep-the-dispatch-abi-in-a-smaller-link) |
| `RunSecondaryScript` (`0x45B860`) | `RunSecondaryScriptWithPolar`: 7,093 bytes, 193 paired fields, 43 positioned differences in the cold comparison. The trace call remains four bytes late; predicate word copies help locally but lengthen the trace. [Interpreter](SECONDARY_INTERPRETER_CODEGEN.md) |
| `RunSecondaryDialogue` / `UpdateSecondaryHud` | The cold shared-clear link pairs 457 and 106 roles, with 719 and 23 positioned differences and all 46 dialogue destinations aligned. Opcode 14 accounts for 528 differences; in portrait stage 7 the first operand still moves above the mode branch. HUD's shifted renderer load remains `+0x9EF` instead of `+0x9F5`. [Dialogue](SECONDARY_DIALOGUE.md) · [HUD](SECONDARY_HUD.md) |
| `UpdateItemManager` / `ResetSecondaryPlayerEmitters` | Item: 2,544 bytes, 117 fields, 14 strict differences in the falling join, state-3 X operations and popup pushes. Emitter: 2,508 bytes, 79 roles, 1,235 positioned differences. Cases 2/3/5 already share the factory; the missing word is in the aim/final-result lifetimes. [Items](ITEM.md) · [Emitter reset](SECONDARY_EMITTER_RESET.md) |
| Replay initialization / stage transition | The cold initializer is 1,381/1,380 bytes; all 73 roles pair and only the playback cursor window differs after rebasing. The cold stage transition is 401/388 bytes with two extra stage-index reads. The private real-caller control restores the native frame and pairs all 23 roles at 387 bytes. See the control and its remaining gaps in [Replay lifecycle](SECONDARY_REPLAY_LIFECYCLE.md#stage-transition-control-with-the-real-gameplay-caller). |
| Controller / movement / projectiles | Controller: cold 2,888 bytes, 102 paired fields and 980 positioned differences; focus on the death-drop tiers and region/status countdown ordering. Movement: the direction transitions and accelerated movement are largely aligned; the remaining differences concentrate in the emitter offset copies and the final loop. Projectile update is 895/896 bytes with all 25 roles and a one-word frame gap. [Controller](SECONDARY_PLAYER_CONTROLLER.md#select-the-countdown-step-before-subtracting) · [Movement](SECONDARY_PLAYER_MOVEMENT.md) · [Projectiles](SECONDARY_PROJECTILES.md) |
| Near-exact draw and math owners | Menu `0F` (964 bytes, 50 fields, three strict register differences) needs ECX for the column remainder. Menu `0D` needs its first renderer load two bytes earlier. Line rectangle and infinite beam clears each have two x87 operand differences. The two 673-byte pair-tween twins have complementary X/Y operand mismatches. [Menu](MENU_CONTROLLER.md) · [Music room](MENU_MUSIC_ROOM.md) · [Lasers](LASER.md) · [Pair tween](SECONDARY_PAIR_MATH.md) |

Other owner leads are in [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md) and the subsystem
notes. Use `config/functions.csv` and `config/matches.csv` for status and
accepted proofs, `config/match-units.toml` for build recipes, and
`config/frontiers.toml` for masked baselines. `scripts/repo-python
scripts/report-exact-backlog.py --state authored` lists the remaining authored
owners. Global `build-match-unit.py --check` has pre-existing output-context
collisions; check that the selected recipes have identical build contracts
before intentionally sharing an output.
