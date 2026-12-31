# TH11 reconstruction handoff

The target is the original Japanese TH11 v1.00a at the ignored path
`resources/th11.exe`. [PROGRESS.md](PROGRESS.md) reports canonical function
proofs; there is no whole-executable byte comparison or complete native product.
[`config/build.toml`](../config/build.toml) is still a production-graph skeleton.
The input-slot CRT callback at `0x48ABF0` now matches all 274 bytes and
27 fields. Wiring the callback into the product's initializer table is
still open. [Input startup](INPUT_POLLING.md#default-bindings-at-crt-startup)
The adjacent dialogue-step wrapper at `0x41D360` matches all 32 bytes and both
calls. Use its EAX/stack/ESI boundaries when comparing the 6,980-byte dialogue
interpreter and HUD caller. [Dialogue step](SECONDARY_DIALOGUE.md#exact-elapsed-step-wrapper-at-0x41d360)

## Resume

1. Read [AGENTS.md](../AGENTS.md), [RE_WORKFLOW.md](RE_WORKFLOW.md), and
   [ORACLES.md](ORACLES.md). Check `git status --short --branch`, the diff, and
   running jobs. Avoid restarting an active replay or warm overlay batch.
2. Run `scripts/repo-python scripts/verify-target.py` and
   `scripts/repo-python scripts/verify-toolchain.py --check` once. Use VC9 RTM
   21022, direct `scripts/ghidra.py` (not REA), and the isolated [shared runtime](SHARED_TOOLS.md).
3. Try the saved link first. `scripts/repo-python scripts/compare-linked-function.py --unit NAME`
   checks the receipt and compares the complete owner. For a frontier with
   moved fields or a different extent, `scripts/repo-python scripts/check-frontier.py --no-build NAME`
   is only a diagnostic. If a cold rebuild is needed, build just the selected
   context. After a source change use `scripts/repo-python scripts/replay-exact-units.py --file PATH`
   for its exact consumers. Serialize Wine and Ghidra; do not run the whole cohort.

## Recommended next comparison

Start with `ExecuteSecondaryActorInstruction` (`0x412E30`, unit
`execute-secondary-actor-instruction-frontier`). The current cold comparison
still has **six differing bytes** at `+0x2D09..+0x2D0E` over 16,556 bytes after
all 770 fields replay. Opcode `0x156` must load its length through EAX before
`lea edx,[edi+0x20]`. Moving the source pointer initialization alone gets
that order but reallocates opcode `0x100` and changes the `0x310` frame.
Do not move Y's read ahead of the X reader to recover the frame. See the
[actor notes](SECONDARY_HOST_DISPATCH.md#2026-12-27-later-one-instruction-left)
and `.analysis/actor-last/rounded-controller-cold-strict.json`.

The latest spawn-operand and selector-consumer probes did not restore the
`0x310` frame with the native name-address order. Pivot to the interpreter's
trace completion before spending another batch on equivalent actor operands.
These large owners have distinct next steps:

| Owner | Baseline and next useful change |
| --- | --- |
| `RunSecondaryScript` `0x45B860` | Saved warm control: 7,093 bytes, 132 positioned differences after role replay. The second trace call is four bytes late; left arithmetic stack homes and virtual-call registers differ. `ReadSecondaryIntArgument` is a related 146-byte owner with two remaining stack-decrement bytes. [Interpreter](SECONDARY_INTERPRETER_CODEGEN.md) |
| `RunSecondaryDialogue` / `UpdateSecondaryHud` | Saved paired warm control: 719 / 23 positioned differences. Keep the speech tails separate and all 46 dialogue destinations aligned. Same-TU clear is a diagnostic; the maintained clear remains out of line. HUD's occupied-list renderer load is at `+0x9EF`, not native `+0x9F5`. [Dialogue](SECONDARY_DIALOGUE.md#keep-the-speech-tails-separate-without-reloading-the-renderer) · [HUD](SECONDARY_HUD.md) |
| `UpdateSecondaryPlayerController` / movement / emitters | The 2,884/2,888-byte cold controller pairs all 102 native roles. The aligned drop and respawn windows match after field replay, but their calls are `0xA0` and `0x14` late. Fix the tier branches and shared x87 `1.0`; keep the native call interfaces. The corrected `BeginSecondaryPlayerDeath` is 699/703 bytes with all 24 roles and its 246-byte emitter loop matches at native offsets. Its prologue, timer stores and gauge tail still differ. [Controller](SECONDARY_PLAYER_CONTROLLER.md#keep-the-native-drop-arguments-in-the-controller-link) · [Death](SECONDARY_EMITTER_MOTION.md#death-source-and-additional-reviews) · [Movement](SECONDARY_PLAYER_MOVEMENT.md) · [Emitters](SECONDARY_EMITTER_RESET.md) |
| `UpdateSecondaryProjectiles` `0x434440` | The 256-slot countdown now emits the complete 896-byte extent. All 25 native fields pair, but the auxiliary path reloads the renderer and three position constants. Work on their lifetimes and the signal call ABI. [Projectile update](SECONDARY_PROJECTILES.md#projectile-update) |
| `UpdateItemManager` `0x423550` | Current cold image: 2,544 bytes, 23 strict differences after 117 fields, all 16 table destinations match. Preserve the state-4 X addend order while fixing the state-1 edge into pickup and the two popup argument schedules. [Items](ITEM.md#preserve-the-falling-y-reads-and-the-attraction-scale-reference) |
| `UpdateMenuController` `0x4399B0` | Current cold image: 1,220/1,224 bytes, 632 masked differences. The idle-demo edge is restored. Linking the real `StartMenuAnimation` restores the EAX receiver but merges two of the four page-01 call sites. [Menu controller](MENU_CONTROLLER.md#put-the-idle-demo-branch-after-the-dispatch-jump) |
| `UpdateMenuPage0D` `0x4408F0` | Saved diagnostic: 2,668 bytes, 94 field roles, four table destinations, and 29 positioned differences. The row renderer load is at `+0x279` rather than native `+0x277`. Relinking the current menu controller and music stream ties this result. [Music room](MENU_MUSIC_ROOM.md#give-the-comment-countdown-and-y-step-separate-lifetimes) |
| `DrawAsciiManager` / `DrawPauseSession` | ASCII: 1,640/1,636 bytes; recover the memory X add at the glyph-loop join, then ESI for the row cursor. Pause: 1,189/1,193 bytes; recover the date argument's two `LEA`s before adjusting the table. [ASCII](ASCII_DRAWING.md#current-comparison) · [Pause](PAUSE_SESSION.md#keep-the-ranking-group-base-separate-from-the-row-offset) |
| `UpdateSecondaryProgramBrowser` `0x438AC0` | Current cold image: 940/934 bytes, 150 masked / 155 positioned differences, all 41 roles paired. All 12 exact consumers passed. Recover the two count-to-EAX copies and category literal-one setup; moving the file count capture before the stores did not improve the result. [Browser](SECONDARY_PROGRAM_BROWSER.md#keep-the-clamped-cursor-separate-from-the-selection-count) |

`ExecuteAnimationVm`, `TweenMenuMusicPosition`, `UpdateSecondaryActorState`,
and `UpdateMenuPage01` are already exact in their canonical units. The separate
`StepAnimationFloatPairTween` has two unresolved mode-17 Y operand bytes. Its
legacy standalone recipe has no matching artifact family in the current local
`AnimationTween` directory. Use the verified `animation-execution-tween-context`
image for float-pair diagnostics. That leaves `AnimationTween` available for its
current narrow family: `StepAnimationIntVectorTween` has 21 strict differences
in 768 bytes after 19 fields. [Tween notes](ANIMATION_TWEEN_DISPATCH.md#integer-xyz-value-and-actual-color-consumers)

## Which saved evidence to reuse

- The movement frontier's saved 2,896-byte comparison predates the projectile
  countdown change. Rebuild that selected context before using it as a current
  cold baseline. The actor frontier shares a current receipt with the exact
  host-vector helper.
  Receipts for `run-secondary-script-frontier`, `run-secondary-dialogue-frontier`,
  `update-secondary-hud-backlog`, `menu-music-room`, and `draw-menu-page0f`
  are also stale in this checkout. Treat
  their saved differences as historical unless you build again. For targeted
  warm work, the interpreter controls use `update-secondary-scripts` support;
  the dialogue/HUD controls replace the drifted movement object from
  `add-secondary-integer-pair`. The refreshed dialogue control reproduces
  2,852/23 positioned differences. Keep the exact elapsed-step caller out of
  this diagnostic graph: adding it grows the interpreter to 7,228 bytes. For page `0F`, the relink with current ASCII
  support leaves three positioned differences after 50 fields; see
  `.analysis/replay-save-draw-next/keyboard-palette-with-current-ascii.log`.
  These relinks do not establish new cold receipts.
- Kept warm controls under `build/probe-ltcg/lk/` include
  `run-secondary-script-frontier/interpreter-default-inline-reference`,
  `run-secondary-dialogue-frontier/portrait-stage-seven-current-paired-control`,
  `menu-controller/idle-primary-slice-start`, and `menu-music-room/fresh-menu-and-stream`.
  They and `.analysis/` are local ignored artifacts, not part of a fresh clone.
- Use `config/functions.csv` and `config/matches.csv` for status and proof,
  `config/match-units.toml` for recipes, and `config/frontiers.toml` for masked
  baselines. Find more open owners with
  `scripts/repo-python scripts/report-exact-backlog.py --state authored`.
  [ARTIFACTS.md](ARTIFACTS.md) explains what can be regenerated;
  [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md) indexes the target and compiler findings.
