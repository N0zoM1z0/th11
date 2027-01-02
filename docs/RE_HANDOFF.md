# TH11 reconstruction handoff

The target is original Japanese TH11 v1.00a at the ignored path
`resources/th11.exe`. [PROGRESS.md](PROGRESS.md) is generated from the ledgers:
it counts function proofs, not a byte-identical executable. The production
link in [`config/build.toml`](../config/build.toml) is still open.

## In-flight dialogue checkpoint

The worktree contains an uncommitted `src/SecondaryDialogue.cpp` change and
its frontier, field, ledger and documentation updates. Retain them on resume.
Typed VM IDs bring `RunSecondaryDialogue` from 719 to **667** differences in
its 6,980-byte cold owner after replaying all 457 fields. All 46 table targets
align, and opcodes 23–25 match in place. `ClearSecondaryProjectileHit` passes
its exact 70-byte comparison in `RunSecondaryDialogueCore`. The HUD in the
same image still has 23 differences. [Evidence and source detail](SECONDARY_DIALOGUE.md#use-the-stored-animation-ids-for-text-offsets-and-positioning).

A single low-priority serial run was started for the other exact consumers.
Check `.analysis/dialogue-next/typed-position-affected.log` and its `.pid` and
`.status` siblings before starting another compiler job. The `.units` file
lists the selected consumers; `.input` records the source hash. A missing
`.status` is not a pass. If the run stops, replay only failed or unrun units.
Commit the dialogue change once those comparisons pass. Do not rerun the
already verified core just to check status. The private backup patch is
`.analysis/dialogue-next/handoff-typed-position.patch`; apply it only in a
checkout that does not already have the change.

## Resume the reconstruction

Read [AGENTS.md](../AGENTS.md), [RE_WORKFLOW.md](RE_WORKFLOW.md) and
[ORACLES.md](ORACLES.md). Inspect the worktree and running jobs, then verify
identity once with `scripts/repo-python scripts/verify-target.py` and
`scripts/repo-python scripts/verify-toolchain.py --check`. Use VC9 RTM 21022
and direct `scripts/ghidra.py` with the isolated [shared runtime](SHARED_TOOLS.md).
Serialize Ghidra and Wine/compiler jobs.

Check the saved artifact with `compare-linked-function.py --unit NAME` or
measure its masked frontier with `check-frontier.py --no-build NAME` before
rebuilding. Use `replay-exact-units.py --file PATH` for affected exact
consumers only. Some recipes share an output path but have different build
contracts; use the selected unit's receipt, not a global `--check` as a
handoff gate. Keep the target, runtime, configured outputs and useful controls
listed in [ARTIFACTS.md](ARTIFACTS.md).

| Large owner | Last measured result and next check |
| --- | --- |
| `ExecuteSecondaryActorInstruction` | 16,556 bytes, 770 fields, six differences at `+0x2D09..+0x2D0E`. Keep the reduced graph. The wide-X control fixes the spell entry and spawn count register but duplicates float argument packing. An unrun targeted probe is `.analysis/actor-last/spell-record-and-coordinate-view.py`. [Actor](SECONDARY_HOST_DISPATCH.md#keep-the-dispatch-abi-in-a-smaller-link) |
| `RunSecondaryScript` | 7,093 bytes, 193 fields, 43 positioned differences in the dedicated polar link. The trace call is four bytes late. Copying predicate words improves the local SIB encodings but disrupts trace width or dispatch entry. [Interpreter](SECONDARY_INTERPRETER_CODEGEN.md#keep-the-unconverted-negation-word-live) |
| `RunSecondaryDialogue` / `UpdateSecondaryHud` | Opcode 14 accounts for 528 of dialogue's 667 differences; focus on the stage-seven operand placement and the late master loads. For HUD use the fresh `RunSecondaryDialogueCore` image first. The dedicated HUD receipt is stale; the occupied-list reload still sits at `+0x9EF`, not `+0x9F5`. [HUD](SECONDARY_HUD.md) |
| Player movement / controller | Movement has 734 differences in 2,896 bytes; offset rows 2–8 match. Look at the first row, refresh factory, and collapse loop. The controller's last cold comparison has 980 differences in 2,888 bytes; mode 2 tier/menu layout and the region receiver are open. [Movement](SECONDARY_PLAYER_MOVEMENT.md) · [Controller](SECONDARY_PLAYER_CONTROLLER.md) |
| Item manager / emitter reset | Item has 14 differences around the falling join, state-3 X operations and popup pushes. In emitter reset, retain both aim/result control links: the separate-result variant aligns cases 3 and 4 but puts the next twelve conversions one byte late. [Items](ITEM.md) · [Emitter reset](SECONDARY_EMITTER_RESET.md#publish-the-pending-position-as-a-pair-in-case-4) |
| Replay writer / lifecycle | The writer has 251 differences in 1,856 bytes. The 35-difference private variant breaks the filename argument ABI in the exact pause caller; keep the maintained writer. The initializer still has a playback cursor mismatch, and the stage-transition control is one byte short in its real-caller graph. [Writer](REPLAY_WRITING.md) · [Lifecycle](SECONDARY_REPLAY_LIFECYCLE.md) |

Use `config/functions.csv` and `config/matches.csv` for accepted proof status,
`config/match-units.toml` for recipes, and `config/frontiers.toml` for masked
baselines. `scripts/repo-python scripts/report-exact-backlog.py --state authored`
lists other authored owners. Historical experiments belong in the subsystem
notes and [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md), not in this resume note.
