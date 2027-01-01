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

`AppendReplayWriteSegment` (`0x437300`) is exact in `ReplayWriterMain`:
150 bytes, two REL32 fields. All eleven affected exact consumers passed cold
replay. The writer itself is still 1,860/1,856 bytes with 555 positioned
differences after diagnostic field replay. [Writer](REPLAY_WRITING.md#segment-allocator-0x437300)

The dialogue constructor (`0x41CFE0`) cold-compares at 697 bytes, 292 positioned
differences, and a contiguous 350-byte matching window. Nine field sites still
shift with the late EBX save. `ExecuteAnimationVm` is exact in
`animation-execution-tween-context` (12,056 bytes, 415 fields); its isolated
link is diagnostic. `DrawOutlinedSurfaceText` is exact (525 bytes, six import
fields); the texture variant is not. [Dialogue](SECONDARY_DIALOGUE.md#complete-dialogue-constructor-2026-12-02)
· [Outlined text](OUTLINED_TEXT.md)

## Where to resume

| Owner | Evidence and next useful check |
| --- | --- |
| `ExecuteSecondaryActorInstruction` (`0x412E30`) | `ExecuteSecondaryActorInstructionReduced`: 16,556 bytes, 770 fields, six strict differences at opcode `0x156`. Load length before `lea edx,[edi+0x20]` without changing opcode `0x100`'s frame or X/Y reader order. [Actor notes](SECONDARY_HOST_DISPATCH.md#keep-the-dispatch-abi-in-a-smaller-link) |
| `RunSecondaryScript` (`0x45B860`) | `RunSecondaryScriptWithPolar`: 7,093 bytes, 193 paired roles, 142 positioned differences. The warm trace control reaches 132. Trace/free sites in the cold body are five bytes early; inspect completion or arithmetic stack homes rather than retyping the trace buffer. [Interpreter](SECONDARY_INTERPRETER_CODEGEN.md) |
| `RunSecondaryDialogue` / `UpdateSecondaryHud` | The cold core links pair 457 and 106 roles, with 2,686 and 23 positioned differences. Dialogue's 669-byte stage-clear arm now matches in place after local replay. The private `dialogue-clear-composition-paired-recovered-rmw` control gives 719/23 with all 46 dialogue table destinations aligned, but puts the clear helper in the dialogue TU. Portrait stage 7 still hoists an operand above the mode branch. HUD's shifted renderer load remains `+0x9EF` instead of `+0x9F5`. [Dialogue](SECONDARY_DIALOGUE.md) · [HUD](SECONDARY_HUD.md) |
| `UpdateItemManager` / `ResetSecondaryPlayerEmitters` | Item: 2,544 bytes, 117 fields, 14 strict differences in the falling join, state-3 X operations and popup pushes. Emitter: 2,508 bytes, 79 roles, 1,252 positioned differences. Cases 2/3/5 already share the factory; the missing word is in the aim/final-result lifetimes. [Items](ITEM.md) · [Emitter reset](SECONDARY_EMITTER_RESET.md) |
| Replay initialization / stage transition | The cold initializer is 1,381/1,380 bytes; all 73 roles pair and only the playback cursor window differs after rebasing. The cold stage transition is 401/388 bytes with two extra stage-index reads. The private real-caller control restores the native frame and pairs all 23 roles at 387 bytes. See the control and its remaining gaps in [Replay lifecycle](SECONDARY_REPLAY_LIFECYCLE.md#stage-transition-control-with-the-real-gameplay-caller). |
| Controller / movement / projectiles | Controller and movement configured receipts are stale. Use their warm controls to find a lead before rebuilding. The controller's current warm extent is 2,884/2,888; movement's stage transitions are short. Projectile update has 895/896 bytes with all 25 roles and a one-word frame gap. [Controller](SECONDARY_PLAYER_CONTROLLER.md) · [Movement](SECONDARY_PLAYER_MOVEMENT.md) · [Projectiles](SECONDARY_PROJECTILES.md) |
| Near-exact draw and math owners | Menu `0F` (964 bytes, 50 fields, three strict register differences) needs ECX for the column remainder. Menu `0D` needs its first renderer load two bytes earlier. Line rectangle and infinite beam clears each have two x87 operand differences. The two 673-byte pair-tween twins have complementary X/Y operand mismatches. [Menu](MENU_CONTROLLER.md) · [Music room](MENU_MUSIC_ROOM.md) · [Lasers](LASER.md) · [Pair tween](SECONDARY_PAIR_MATH.md) |

Other owner leads are in [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md) and the subsystem
notes. Use `config/functions.csv` and `config/matches.csv` for status and
accepted proofs, `config/match-units.toml` for build recipes, and
`config/frontiers.toml` for masked baselines. `scripts/repo-python
scripts/report-exact-backlog.py --state authored` lists the remaining authored
owners. Global `build-match-unit.py --check` has pre-existing output-context
collisions; check that the selected recipes have identical build contracts
before intentionally sharing an output.
