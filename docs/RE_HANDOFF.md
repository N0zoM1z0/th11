# TH11 reconstruction handoff

The only target is the original Japanese TH11 v1.00a, ignored
`resources/th11.exe`. Whole-executable equality and native product closure
remain unverified. Use [PROGRESS.md](PROGRESS.md) for the generated totals;
masked comparisons and rebased fields are diagnostic, not exact credit.

## Resume

1. Read [AGENTS.md](../AGENTS.md), [RE_WORKFLOW.md](RE_WORKFLOW.md), and
   [ORACLES.md](ORACLES.md). Check the branch, worktree, diff, and running jobs.
2. Run `scripts/repo-python scripts/verify-target.py` and
   `scripts/repo-python scripts/verify-toolchain.py --check` once. Use VC9 RTM
   21022, direct `scripts/ghidra.py`, and the isolated [shared runtime](SHARED_TOOLS.md).
3. Verify the selected receipt before reusing a link. Serialize Wine and Ghidra
   work and replay only affected exact units after executable-input changes.
   No build, replay, or analyzer job needs resuming from this handoff.

## Where to start

| Owner | Verified state and next comparison |
| --- | --- |
| `UpdateMenuController` `0x4399B0` | The configured link restores the idle-demo edge `+0x20 -> +0xC5`: 1,220/1,224 bytes, 101 field roles, 632 masked and 895 positioned differences. All 34 affected exact units passed after this source change. The four page-01 calls pass the menu on the stack; adding only the real `StartMenuAnimation` restores EAX but merges two calls and shrinks the body to 1,176 bytes. Keep all four sites and the late demo edge while recovering EAX. [Menu notes](MENU_CONTROLLER.md#put-the-idle-demo-branch-after-the-dispatch-jump). |
| `ExecuteSecondaryActorInstruction` `0x412E30` | Six bytes at `+0x2D09..+0x2D0E` differ in the complete 16,556-byte extent after 770 fields replay. Recover the opcode `156` name address after the length load without changing opcode `100` or the `0x310` frame. [Actor notes](SECONDARY_HOST_DISPATCH.md#2026-12-27-later-one-instruction-left). |
| `RunSecondaryScript` `0x45B860` | The 7,093-byte warm control has 132 positioned differences. The second trace call is four bytes late; arithmetic homes and virtual-call registers still differ. Its helper `ReadSecondaryIntArgument` is a separate, tighter comparison: 146 bytes, one linked field, and two differing bytes in the second stack decrement. [Interpreter notes](SECONDARY_INTERPRETER_CODEGEN.md). |
| `RunSecondaryDialogue` / `UpdateSecondaryHud` | The paired warm control has 719 and 23 positioned differences. Keep the speech tails separate and all 46 dialogue destinations in place while isolating opcode 14's stage-7 path. The HUD's occupied-list renderer load is at `+0x9EF`, not `+0x9F5`. [Dialogue](SECONDARY_DIALOGUE.md#keep-the-speech-tails-separate-without-reloading-the-renderer) · [HUD](SECONDARY_HUD.md). |
| `UpdateSecondaryPlayerController` / movement / emitters | The configured 2,868/2,888-byte controller now retains the drop-manager load and all four native radius-call sites. It pairs all 102 native field roles; recover the death-drop tier layout and the two countdowns. The movement frontier matches both direction tables. [Controller](SECONDARY_PLAYER_CONTROLLER.md#keep-independent-radius-and-drop-inputs-live) · [Movement](SECONDARY_PLAYER_MOVEMENT.md) · [Emitters](SECONDARY_EMITTER_RESET.md). |
| `UpdateMenuPage0D` `0x4408F0` | The saved 2,668-byte link has all 94 field roles and four table destinations, with 29 positioned differences after rebasing the row renderer load (`+0x279` vs `+0x277`). Its configured receipt is historical. A warm relink with the current controller and music-stream objects ties that result; adding replay/title-record support regresses it. [Music room](MENU_MUSIC_ROOM.md#give-the-comment-countdown-and-y-step-separate-lifetimes). |
| `UpdateItemManager` `0x423550` | Reading the rounded state-4 X step first brings the 2,544-byte cold owner to 23 strict differences after 117 fields. Next compare the state-1 edge into pickup and the two popup argument schedules. [Item notes](ITEM.md#preserve-the-falling-y-reads-and-the-attraction-scale-reference). |
| `DrawAsciiManager` `0x401670` | The glyph advance and manager-relative color changes give 1,640/1,636 bytes and 727 positioned differences after pairing all 53 fields. Recover the memory X add instead of the x87 load and shuffle at the character-loop join, then recover ESI for the row cursor across the renderer flush. [ASCII notes](ASCII_DRAWING.md#current-comparison). |
| `DrawPauseSession` `0x42C150` | Selector references restore the ranking load order. The cold image is 1,189/1,193 bytes with 260 positioned differences after pairing all 70 fields. Recover the date argument's two `LEA`s; the shorter address calculation leaves the table four bytes early. [Pause drawing](PAUSE_SESSION.md#keep-the-ranking-group-base-separate-from-the-row-offset). |
| `UpdateSecondaryProgramBrowser` `0x438AC0` | The cold image is 940/934 bytes and pairs all 41 fields. The file selector now clamps the enumeration count directly. Recover the literal-one setup and the file/subroutine cursor register lifetimes in the state-0 tail. [Browser notes](SECONDARY_PROGRAM_BROWSER.md#keep-the-clamped-cursor-separate-from-the-selection-count). |

`ExecuteAnimationVm`, `TweenMenuMusicPosition`, `UpdateSecondaryActorState`,
and `UpdateMenuPage01` are already exact in their canonical units. The first
is not `StepAnimationFloatPairTween`: that separate 673-byte support function
still has two mode-17 x87 operand bytes to resolve. Use the verified interpreter
support image for the pair: the standalone `AnimationTween` directory now
holds the narrow cold family, including `StepAnimationIntVectorTween` (768
bytes, 19 fields, 21 strict differences in the ordinary path). See the
[animation tween notes](ANIMATION_TWEEN_DISPATCH.md#integer-xyz-value-and-actual-color-consumers).
For more open functions, run `scripts/repo-python scripts/report-exact-backlog.py --state authored`.

## Evidence and storage

- `config/functions.csv` and `config/matches.csv` record status and exact
  evidence. `config/match-units.toml` names the contexts, and
  `config/frontiers.toml` records masked baselines. `check-frontier.py --no-build NAME`
  needs the matching local image. Use `compare-linked-function.py --unit NAME`
  for strict comparison of a complete contribution with its receipt.
- The menu proof and support slices are in `.analysis/menu-controller-next/`:
  `native-idle-edge-affected-cold.log`, `primary-abi-support-slices.log`, and
  `primary-page-real-start-edges.log`. The music-room relink is recorded in
  `.analysis/menu-room-next/relink-current-menu-and-stream.log`.
- Kept warm controls under `build/probe-ltcg/lk/`: the menu controller's
  `idle-primary-slice-start` and `menu-primary-entry-zero-count-first`, the
  music room's `fresh-menu-and-stream`, the interpreter's
  `interpreter-default-inline-reference`, and dialogue's
  `portrait-stage-seven-current-paired-control`. A fresh clone has none of
  these ignored links, private overlays, or `.analysis/` evidence.
- Keep the target, Wine prefix, Ghidra project, cold proof families, and useful
  overlays. See [ARTIFACTS.md](ARTIFACTS.md) for cleanup boundaries and
  [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md) for reusable findings.
