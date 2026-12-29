# TH11 reconstruction handoff

Updated 2026-12-29. This repository reconstructs the original Japanese TH11
v1.00a executable, function by function. The whole executable is not yet exact.

## Resume

- Read [AGENTS.md](../AGENTS.md), [RE_WORKFLOW.md](RE_WORKFLOW.md) and
  [ORACLES.md](ORACLES.md). Check the worktree and any running TH11 jobs before
  changing files. Preserve local work and use `scripts/repo-python`.
- Verify ignored `resources/th11.exe` against the target SHA-256 in `AGENTS.md`
  and run `scripts/repo-python scripts/verify-toolchain.py --check`. The pinned
  compiler is VC9 RTM 21022. Query the target with `scripts/ghidra.py`, not REA.
- Keep Ghidra and Wine jobs serialized and low priority. Reuse verified images
  and cold-replay only affected exact units. Use plain commit messages without
  prefixes or trailers.

## Checkout and proof state

[PROGRESS.md](PROGRESS.md) is generated from the ledgers. `config/functions.csv`
records canonical exactness, while `config/frontiers.toml` records the last
masked comparison in each frontier's own context. Neither source presence nor
a masked match grants exact credit. Use `scripts/report-exact-backlog.py` to
regenerate the queue. Its only authored function without a unit is
`SecondaryProgramBaseConstructor` (`0x40FFC0`, 38 bytes).

`ExecuteAnimationVm` is exact across 12,056 bytes and 415 fields; see the
[strip-loop notes](ANIMATION_EXECUTION.md#finish-the-two-strip-loops).
`EnterSecondaryScriptFrame` is exact across 584 bytes and five fields; see the
[frame-entry notes](SECONDARY_SCRIPT.md#frame-entry-and-thread-start-2026-12-27).
`UpdateBulletRecord` is exact across 1,019 bytes and 35 fields; the
[half-speed notes](BULLET.md#keep-full--and-half-speed-addition-operands-separate)
explain why states 2 and 3 need separate source forms. The startup checkpoints
`de935ddd` ([WinMain](RUNTIME_APPLICATION.md#recover-the-window-metric-cache-and-chain-owner),
2,193 bytes/208 fields) and `1698e5bc` ([InitializeMainWindow](STARTUP_WINDOW.md#main-window-creation),
577 bytes/43 fields) remain exact. `TweenMenuMusicPosition` now matches all
223 bytes and seven fields in the [line-reader context](MENU_MUSIC_ROOM.md#exact-position-tween).
`DrawMenuPage0B` matches all 1,183 bytes and 52 fields; see the
[pointer slots and direct variadic calls](MENU_CONTROLLER.md#exact-replay-selection-draw-pointer-slots-and-direct-variadic-calls).
`RefillMusicBuffer` and `PlayMusicStream` match 570/133 bytes and eight/five
fields after [separating the decoder's memory bounds](MUSIC_STREAM.md#snapshot-the-memory-read-bounds-to-close-refill-and-playback).
The restored refill boundary also closes [the 119-byte sound base constructor](MUSIC_FACTORIES.md#base-and-streaming-constructiondestruction).

## Open owners

[DrawAsciiManager](ASCII_DRAWING.md#current-comparison) spans the full 1,636
bytes with 810 masked differences; replay of its 53 fields leaves 889
positioned differences. The row and glyph snapshots and the default style
branch are now in source. Recover the ESI row cursor across the camera flush
and glyph loop next.

| Open function | Last diagnostic | Next concrete gap |
| --- | --- | --- |
| `ExecuteSecondaryActorInstruction` `0x412E30` | 6 of 16,556 after field replay | Opcode `156` needs the name address formed from EDI after the length load, without changing `100`'s register allocation or frame `0x310`. [Notes](SECONDARY_HOST_DISPATCH.md#2026-12-27-later-one-instruction-left). |
| `RunSecondaryScript` `0x45B860` | 134 masked of 7,093 | Stack homes in `54/56/58` and `85` and stack-read operand order. Testing `percent && cursor` restores the late zero/one setup and saves six positioned bytes in a private link; the scratch load is still early. [Notes](SECONDARY_INTERPRETER_CODEGEN.md#let-the-trace-loop-carry-the-search-result). |
| `RunSecondaryDialogue` `0x41D380` | 2,877 after replay of 457 fields | Opcode 17 pushes the text ID too late. The grouped lookup and portrait argument permutations leave the residual unchanged; try a different ID lifetime or recover the speech reload independently. [Notes](SECONDARY_DIALOGUE.md#the-first-plain-text-lookup-needs-more-than-a-call-boundary-change). |
| `BuildBillboardAnimationVmQuad` `0x450700` | 78 of 976 after replay of 20 fields | The instruction positions already match. Native shares one slot between squared distance, half-scale and center X; C2 shares it with height instead. Split height without losing the center copy. [Notes](ANIMATION_PROJECTED_QUAD.md#the-remaining-78-differences-are-stack-displacements). |
| `UpdateSecondaryHud` `0x41B380` | 695 after replay of 106 fields | A private renderer-value accessor plus shared title signal recovers the 4,716-byte HUD with 23 differences, all in badge publication. The same accessor regresses dialogue to 3,684, so keep both tracked sources. [Notes](SECONDARY_HUD.md#pass-the-renderer-value-through-an-accessor). |
| `UpdateSecondaryPlayerMovement` `0x430290` | 2,055 after replay of 71 fields | The real wrap/sound graph restores all selection reads and all eight focused table cells with the native `0x18` frame. Recover the unfocus ID reread and dispatch, then the focus position and emitter store schedules. [Notes](SECONDARY_PLAYER_MOVEMENT.md#compile-movement-with-its-real-wrap-and-sound-callees). |
| `UpdateSecondaryPlayerController` `0x431070` | 2,800/2,888 bytes, 2,228 masked | Both special guards now read gameplay input. The `0x44` frame is stable; the real factory closure restores the movement stack call, while the x87 region step and state dispatch still differ. [Notes](SECONDARY_PLAYER_CONTROLLER.md#bind-both-special-request-guards-to-gameplay-input). |
| `UpdateSecondaryPlayerHorizontalWrap` `0x430E50` | 68 of 540 after replay of seven fields | The shared exits and counter reset recover the extent and all seven field offsets. The HUD/zero registers and negative adjustment still differ. [Notes](SECONDARY_PLAYER_WRAP_ITEMS.md#share-the-wrap-exits-and-preserve-the-counter-reset). |
| `UpdateItemManager` `0x423550` | 32 after replay of 117 fields | State-2 Z now uses the native addend order. The two falling Y sums, state-3 X, one pickup branch target and two popup schedules remain. [Notes](ITEM.md#preserve-the-falling-y-reads-and-the-attraction-scale-reference). |
| `ProcessSoundQueue` `0x44A340` | 1,472/1,460 bytes, 1,045 masked | The exact refill callee restores the EBX receiver. Assigning the loop flag in the refill argument restores push/store/push in a 1,484-byte trial; the EBX lifetime and early save set still differ. [Notes](SOUND_QUEUE.md#publish-the-loop-flag-during-refill-argument-setup). |
| `UpdateMenuPage0D` `0x4408F0` | 2,406 after replay of 94 fields at 2,660/2,668 bytes | A private parser guard recovers the loop entry and drops the residual to 2,217 at 2,676 bytes. The frame and count-pointer register remain open; changing the copier's parameter order did not free EDI. [Notes](MENU_MUSIC_ROOM.md#put-the-record-guard-before-the-row-pointers). |
| `ResetSecondaryPlayerEmitters` `0x432CC0` | 1,404 after replay of 80 fields | A private focus branch folds the correct factory call and leaves 1,321 after replay of all 79 native fields. Recover the `offsets[0].y` cursor and the pushes on each incoming edge before changing the shared TU. [Notes](SECONDARY_EMITTER_RESET.md#make-the-unfocused-offset-the-alternate-branch). |

## Verification loop

```bash
scripts/repo-python scripts/check-frontier.py --no-build UNIT  # reuse an applicable image
scripts/repo-python scripts/check-frontier.py --show UNIT      # build and show the diff
scripts/repo-python scripts/replay-exact-units.py --unit EXACT_UNIT --keep-going
scripts/repo-python scripts/validate-tracking.py
scripts/repo-python scripts/progress.py --check
```

`REGRESSED` can mean that residual offsets moved, even if fewer bytes differ.
For exact acceptance use the complete owner, reviewed linkage semantics and
zero differences in the strict oracle. An identical output path is not proof
that two link graphs are the same. For a shared source change, select the
actual owners and consumers; `--file` can be much broader than the change.
Do not wrap builds in `flock .tools/heavy-tool.lock`; the Wine runner owns it.

## Local evidence

The workstation keeps the focused logs and overlays in `.analysis/`:

- `hud-next/dialogue-lvalue-hud-fields.log` isolates the dialogue dependency.
  `hud-next/title-snapshot-cold-fields.log` records the recovered HUD extent
  and field roles with the current inputs.
- `actor-last/`: the current six-byte residual and the rejected bound/index
  controls. Keep the native `0x310` frame when changing opcode `156`.
- `dialogue-next/renderer-lvalue-cold-homes.log` lists the six remaining
  hidden-result home mismatches. `interpreter-last/`, `emitter-next/`, and
  `menu-room-next/` hold the focused controls for those owners.
- `helpers/lk.py`, `helpers/vrc.py`, `helpers/side.py` and `helpers/c2trace.py`:
  focused relink, source variants, byte windows, and C2 priority tracing.

See [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md) for reusable codegen findings and
[ARTIFACTS.md](ARTIFACTS.md) for what to preserve or rebuild.
