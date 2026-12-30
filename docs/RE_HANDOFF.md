# TH11 reconstruction handoff

The target is the original Japanese TH11 v1.00a, ignored `resources/th11.exe`.
The goal is whole-executable byte equality and a native product. Neither is
complete. [PROGRESS.md](PROGRESS.md) is generated from the canonical ledgers;
masked comparisons and field-role matches are not exact credit.

## Resume

1. Read [AGENTS.md](../AGENTS.md), [RE_WORKFLOW.md](RE_WORKFLOW.md) and
   [ORACLES.md](ORACLES.md). Check `git status --short --branch`, the diff and
   any running jobs before changing files.
2. Run `scripts/repo-python scripts/verify-target.py` and
   `scripts/repo-python scripts/verify-toolchain.py --check` once. The compiler
   is VC9 RTM 21022. Use direct `scripts/ghidra.py`, not REA, and the project's
   isolated shared [runtime](SHARED_TOOLS.md).
3. Reuse verified artifacts. Keep Wine and Ghidra jobs serialized and low
   priority. Cold-replay only affected exact units. Commit and push coherent
   checkpoints with plain messages, without prefixes or trailers.

## Current checkpoint: menu controller

`src/MenuController.cpp` now restores the native idle-demo jump at
`+0x20 -> +0xC5`. Cold and warm comparisons agree on the full 1,220-byte
candidate: all 101 field roles, 632 masked and 895 positioned differences
(native extent 1,224). The prefix matches until the branch displacement at
`+0xBA`. The [menu note](MENU_CONTROLLER.md#put-the-idle-demo-branch-after-the-dispatch-jump)
explains the input-width change and what remains.

The cold replay passed all 34 affected exact units in 23 contexts. Evidence:
`.analysis/menu-controller-next/native-idle-edge-affected-cold.log` and
`native-idle-edge-affected.exit`. No replay remains in progress. Do not rerun
that scope without a relevant change; `native-idle-edge-resume.md` in the same
directory has the comparison paths.

Next menu step: isolate the four `UpdateMenuPage01` calls. Native passes EAX;
the configured parent pushes the argument. The independently exact page-01
context uses EAX at its two surviving call sites but merges the others.
`primary-abi-context.py` in `.analysis/menu-controller-next/` is an unrun warm
comparison using the two verified support graphs. The parent still needs all
four call sites and all 16 table destinations.

## Other hard owners

| Owner | Useful evidence and next gap |
| --- | --- |
| `ExecuteSecondaryActorInstruction` `0x412E30` | Six differing bytes of 16,556 after all 770 fields. Recover the opcode `156` name address from EDI after the length load without disturbing opcode `100`'s registers and frame `0x310`. [Actor dispatcher](SECONDARY_HOST_DISPATCH.md#2026-12-27-later-one-instruction-left). |
| `RunSecondaryScript` `0x45B860` | The 7,093-byte warm control has 132 positioned differences. The second trace call is four bytes late; arithmetic homes and the virtual-call registers still differ. [Interpreter](SECONDARY_INTERPRETER_CODEGEN.md#an-inline-dispatch-wrapper-changes-arithmetic-not-dispatch). |
| `RunSecondaryDialogue` / `UpdateSecondaryHud` | The paired warm control has 719 and 23 positioned differences. Keep the speech tails separate and retain all 46 dialogue destinations while isolating stage 7 of opcode 14. For HUD the occupied-list renderer load is at `+0x9EF`, not `+0x9F5`. [Dialogue](SECONDARY_DIALOGUE.md#keep-the-speech-tails-separate-without-reloading-the-renderer) · [HUD](SECONDARY_HUD.md). |
| `UpdateSecondaryPlayerController` / movement / emitters | The wide controller restores the drop-call ABI. The movement frontier matches both direction tables; start with the two stop-mode layouts before tuning emitter setup. [Controller](SECONDARY_PLAYER_CONTROLLER.md#combine-the-native-drop-joins-and-region-cursors-without-a-forced-timer-spill) · [Movement](SECONDARY_PLAYER_MOVEMENT.md) · [Emitters](SECONDARY_EMITTER_RESET.md). |
| `UpdateMenuPage0D` `0x4408F0` | All 94 fields are now in the manifest. The saved 2,668-byte image has 29 positioned differences after rebasing the only shifted field, the row renderer load (`+0x279` vs `+0x277`). Its receipt predates the controller and music-stream changes. [Music room](MENU_MUSIC_ROOM.md#give-the-comment-countdown-and-y-step-separate-lifetimes). |

`ExecuteAnimationVm`, `UpdateSecondaryActorState`, and `UpdateMenuPage01`
are already exact in their canonical units. Obsolete isolated frontiers and
older notes about those names are not evidence of a current residual. For
more open functions use `scripts/repo-python scripts/report-exact-backlog.py --state authored`
and `config/frontiers.toml` rather than an old summary.

## Evidence and storage

- `config/functions.csv` records status, `config/match-units.toml` contains
  exact and diagnostic contexts, and `config/frontiers.toml` contains masked
  baselines. Use `check-frontier.py --no-build NAME` for a diagnostic with an
  applicable image; strict comparisons require a current receipt and full
  byte/field replay. Refresh tracking and generated progress at checkpoints.
- `.analysis/` holds logs and scripts; `build/probe-ltcg/vr/` holds private
  source variants. The retained warm links include
  `menu-controller/menu-idle-input-width-int`,
  `run-secondary-script-frontier/interpreter-default-inline-reference`, and
  `run-secondary-dialogue-frontier/portrait-stage-seven-current-paired-control`
  under `build/probe-ltcg/lk/`. These artifacts are not in a fresh clone.
- Preserve the target, Wine prefix, Ghidra project, cold proof families and
  useful controls. See [ARTIFACTS.md](ARTIFACTS.md) for cleanup boundaries and
  [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md) for reusable findings.
