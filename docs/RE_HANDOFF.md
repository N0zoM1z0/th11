# TH11 reconstruction handoff

Use the Japanese TH11 v1.00a `resources/th11.exe` and pinned VC9 RTM 21022.
Use direct `scripts/ghidra.py`, not REA, and serialize Ghidra and Wine jobs.
[AGENTS.md](../AGENTS.md), [RE_WORKFLOW.md](RE_WORKFLOW.md), and
[ORACLES.md](ORACLES.md) describe the scoped comparison workflow.
[PROGRESS.md](PROGRESS.md) is generated from the tracking ledgers.

## Starting points

The `src/SecondaryScript.cpp` float
reader rewrite left over from 2026-12-20 was measured and dropped on
2026-12-22: it grew the exact 175-byte `ReadSecondaryFloatArgument` to 177
bytes and left the integer reader's two-byte residual unchanged. The patch is
kept at `.analysis/handoff-20261220/independent-reader.patch`.

| Owner | Maintained evidence and next useful action |
| --- | --- |
| `BuildBillboardAnimationVmQuad` (`0x450700`) | 976/976 bytes, **78 differences**, all stack-slot assignment; the instruction sequence is native. See the floating-point model note at the end of [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md). |
| `SpawnBulletFromRecord` (`0x408F20`) | 2,004/2,004 bytes, 928 differences: native pushes ESI in the prologue where the candidate shrink-wraps, plus the manager load order. See [bullet notes](BULLET.md). |
| `UpdateBulletRecord` (`0x408900`) | 1,019/1,019 bytes, 42 differences in the operand order of the y/z position adds. |
| `ExecuteStageScript` (`0x404470`) | 2,736/2,736 bytes, 928 differences from one fog colour byte preload in case 9. See [stage script notes](STAGE_SCRIPT.md). |
| `ExecuteSecondaryActorInstruction` (`0x412E30`) | **13 strict differences** over 16,556 bytes, 195 selectors and 770 fields. Continue from `$HOME/th11-dispatch-slot-13-cold`. Opcode `114` has six post-factory register differences; `156` and its aliases have seven instruction-base operand differences. See `.analysis/dispatch-child/CONTINUE.md` and [dispatcher notes](SECONDARY_HOST_DISPATCH.md). |
| `RunSecondaryDialogue` (`0x41D380`) | `$HOME/th11-dialogue-replay-root-cold`: 7,008/6,980 bytes, 455 fields, seven native entries. `a0988e9f` binds the clear path to the replay state; all 30 affected exact units passed. Warm `dialogue-compose-panel-wait-event24` is 6,980 bytes with 15 native entries and matching opcode 2/24 windows, but changes four otherwise-native hidden result homes. Keep it as a diagnostic. The unscoped panel control has all 79 native result addresses; its HUD register and the late portrait file-load registers still differ. See `.analysis/dialogue-resume/CONTINUE.md` and [dialogue notes](SECONDARY_DIALOGUE.md). |
| `ExecuteAnimationVm` (`0x44B4B0`) | Maintained cold primary: 12,056 bytes and 415 fields, with non-native selector positions. `build/probe-ltcg/anm-resume/pair-compose-ring-first-base-other-x-direct` is the separate 68-difference diagnostic with 104 native selectors. Its constructed tween return types are not the maintained ABI. See `.analysis/anm-resume/CONTINUE.md` and [animation notes](ANIMATION_EXECUTION.md). |
| `RunSecondaryScript` (`0x45B860`) | 7,069/7,093 bytes with native block order. Open: popped-integer register in `54/56/58/84`, and the VM in ESI instead of EDI. See [interpreter notes](SECONDARY_INTERPRETER_CODEGEN.md#arm-shapes-confirmed-by-block-length-comparison-2026-12-22). |
| `InitializeSecondarySpellStage` (`0x40C650`) | `$HOME/th11-spell-typed-followers-cold`: **195 strict differences** over 1,808 bytes, seven entries and 101 fields. The four returned follower IDs have native homes. The first publication and position routing remain open; the binder load order accounts for 54 suffix bytes. See [spell notes](SECONDARY_SPELL_STAGE.md). |
| `UpdateSecondaryActorState` (`0x411750`) | 4,260/4,230 bytes with its direct callees linked. Open: the tween result is copied before the velocity subtraction, the frame is `0x6c` against native `0x5c`, and damage stays in ECX across the reference check. See [mesh notes](SECONDARY_ACTOR_STATE.md). |
| `UpdatePauseMenu` (`0x42C910`) | 3,168/3,212 bytes. Case order, switch tables, call sequence and the shared cancel tail are native; state 3 keeps the selection pointer in EBX where native uses EDI, so the child id is pushed instead of passed in EBX. |
| `UpdatePauseContinueMenu` / `UpdatePauseGameOverMenu` | 3,180/3,192 and 3,184/3,208 bytes. |
| `UpdateSecondaryPlayerController` (`0x431070`) | 2,800/2,888 bytes with its direct callees linked; the death-drop ladder matches the source, the region loop uses one induction pointer where native uses two. |
| `UpdateSecondaryHud` (`0x41B380`) | 4,716/4,716 bytes with its real callees linked; register and stack-slot assignment remain. |

Useful proof, private trial source, and active link inputs remain on disk.
[ARTIFACTS.md](ARTIFACTS.md) lists the new archive and retained roots. Older
receipts may refer to archived binaries; restore only the files needed for a
specific comparison. Do not rerun the full exact cohort just to resume work.
