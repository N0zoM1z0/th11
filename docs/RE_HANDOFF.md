# TH11 reconstruction handoff — 2026-12-04

Reconstruction is incomplete. [PROGRESS](PROGRESS.md) is generated from the
canonical ledgers; source-present counts and diagnostic matches are not exact
credit. Native product closure and runtime and portability comparisons are
separate work.

## Resume

Read [AGENTS](../AGENTS.md), [RE_WORKFLOW](RE_WORKFLOW.md), [ORACLES](ORACLES.md)
and [SHARED_TOOLS](SHARED_TOOLS.md). Inspect `git status --short --branch` and
`git diff` before touching the working tree. Verify the inputs once:

```bash
./scripts/repo-python scripts/verify-target.py
./scripts/repo-python scripts/verify-toolchain.py --check
```

Use only the original Japanese TH11 v1.00a `resources/th11.exe`, SHA-256
`2978b17f6184d100d249d4311348dd30c5c32ec75c014b667a525b797d3d8813`, and the
pinned VC9 RTM 21022 tools. Query direct `scripts/ghidra.py`. Keep Ghidra and
Wine/compiler jobs serialized with their existing resource limits. Cold-replay
only the unit being changed and exact consumers of changed inputs. Preserve the
private target, Wine prefix, analyzer project and receipts. See [ARTIFACTS](ARTIFACTS.md)
if a historical build path no longer exists.

## Preserved draft

`.analysis/handoff-drafts/ReplayFrameRate.cpp` is outside `src/` because
it has not been compiled or mapped. It covers the display at `436330` and
its `436D80` draw adapter. Native spans:
`.analysis/replay-owner-436330-span-20261204.txt` and
`.analysis/replay-frame-rate-callback-span-20261204.txt`. The adapter skips
drawing when game flag 2 is set, otherwise tail-transfers with EDX state.
Start a narrow link with the real `AsciiManagerPrint`, then compare the
private position/receiver registers and both full extents.

## Recent verified checkpoints

| Owner | Evidence |
| --- | --- |
| Stage layer draw `404190` | Exact 727-byte owner and 29 fields. The real VM draw caller mix restores EAX/ECX; scale and depth-state code matches. All four affected exact units passed. [Review](STAGE_CULLING.md#drawstagelayer-exact-linked-owner) |
| Player state reset `42FEC0` | Exact 304-byte owner and ten fields. The ID clear precedes fragment sampling. All eight affected units passed in seven contexts. [Review](SECONDARY_PLAYER_ANIMATION_RESET.md) |
| Ending text processor `40F4A0` | Exact 1,648-byte owner and all 91 fields, including 18 dispatch cells. A fresh scale read in the slow timer update fixes the last x87 operand pair. All eight affected units passed. [Review](ENDING_SEQUENCE.md#complete-message-processor-replacement-and-async-loading) |
| Startup input `4571A0` / `458170` | Exact legacy joystick probe and keyboard pressed-bit reset. The reset preserves the toggle bits despite its source name. [Review](INPUT_POLLING.md#legacy-joystick-initialization) |
| Chain teardown `456F30` / `4451B0` / `456B20` | Exact list drain, owner destructor, and sentinel destructor. The owner matches its EH address; the handler and unwind thunks are separate owners. [Review](CALLBACK_CHAIN.md#runtime-chain-owner-destructor) |
| Dialogue animation `456870` / `456740` / `4566D0` | All three remain exact in their narrow shared context with the real interpreter, lookup and binder. [Review](SECONDARY_DIALOGUE.md#exact-child-and-sprite-helpers) |
| Bullet-to-actor callback `418460` | Complete source, **non-exact**: 187/189 bytes, all five field identities. The real caller needs the spawn packet in EBX; current linked controls pass it on the stack. [Review](SECONDARY_HOST_BULLET_EFFECTS.md#actor-spawning-bullet-callback) |

## Useful next exact comparisons

- `ExecuteAnimationVm` (`44B4B0`): separate zero-vector copies recover the
  missing six address fields. Cold comparison covers 12,128 candidate bytes
  vs. 12,056 native and all 415 field slots. The next local target is the common
  child-translation tail at `44BC80`, shared by opcodes 88/91, 90/92, 96 and 97.
  [Interpreter notes](ANIMATION_EXECUTION.md#zero-vector-copies-2026-12-06)
- `StepAnimationFloatPairTween` (`44E910`) differs by two operand bytes in
  the complete 673-byte comparison; all four fields replay. Qualifying the
  Y read fixes operand order but changes the hidden result copy and spills.
  Keep the two-byte baseline.
  [Controls](ANIMATION_TWEEN_DISPATCH.md#current-pair-tween-checkpoint-2026-11-26)
- `AnimationDistanceRoot` (`4196E0`) matches in isolation with an aligned
  float result, but that variant changes the exact screen initializer and
  stage fog tween. It was not adopted. [Controls](ANIMATION_PROJECTED_QUAD.md#compiler-investigations-and-remaining-work)
- For larger owners, the scene cleanup `41FE10` had nine differing bytes in
  a 1,203-byte standalone comparison, and session initialization `4298C0`
  had 14 in 738 bytes. All four real callers restore the positioned factory's
  dynamic arguments but not its ECX preservation. Session initialization
  still needs update-registration context-store scheduling. See
  [scene cleanup](RUNTIME_GAME_CLEANUP.md) and
  [session initialization](RUNTIME_APPLICATION.md#complete-session-callback-registration).
- Replay writing (`436420`, 1,856 bytes) agrees through the first 633 bytes;
  serialization-loop reload scheduling is the first gap. Its 795-byte LZSS
  compressor now differs at 169 positions rather than 404 after all 27
  fields replay. [Replay notes](REPLAY_WRITING.md)
- Replay-save drawing (`440520`) now has the complete 964-byte extent and all
  50 fields. Only three operand bytes remain: the keyboard column uses EAX
  instead of ECX. The color exits and slot setup match.
  [Menu notes](MENU_CONTROLLER.md#complete-replay-save-page-draw)
- Stage script (`404470`) matches the full 2,736-byte extent and `0x98`
  frame; all ten affected exact units passed. Private constructed returns
  and scoped sine values leave 39 differences in the caller but change both
  exact tween helpers. Keep the shared declarations while closing those gaps.
  [Slot comparison](STAGE_SCRIPT.md#current-stack-slot-comparison)
- Stage update (`402AA0`) covers 1,677 bytes and all 53 field identities.
  Separate row lifetimes and the wave loop guard recover the radial vertex
  body; 87 differences remain around the loop heads and row latches.
  [Update notes](STAGE_UPDATE.md#current-linked-frontier)
- Stage culling (`403950`) reuses the first corner slot to recover the
  distance-vector copy. Strict replay covers 1,643 bytes and all 11 fields;
  46 differences remain around the first two Z writes (`403A5A..403A91`).
  [Culling notes](STAGE_CULLING.md#cullstageobject-current-code-generation)
- `WinMain` is still non-exact. The recovered startup input and chain
  teardown leaves are individually exact; connecting them to the real
  application link is separate work. [Application notes](RUNTIME_APPLICATION.md)
