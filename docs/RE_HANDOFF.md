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
577 bytes/43 fields) remain exact. `TweenMenuMusicPosition` matches all
223 bytes and seven fields in the [line-reader context](MENU_MUSIC_ROOM.md#exact-position-tween).
`CopyMenuMusicLine` matches all 89 bytes in the
[real controller and loader context](MENU_MUSIC_ROOM.md#exact-line-copy).
`DrawMenuPage0B` matches all 1,183 bytes and 52 fields; see the
[pointer slots and direct variadic calls](MENU_CONTROLLER.md#exact-replay-selection-draw-pointer-slots-and-direct-variadic-calls).
`RefillMusicBuffer` and `PlayMusicStream` match 570/133 bytes and eight/five
fields after [separating the decoder's memory bounds](MUSIC_STREAM.md#snapshot-the-memory-read-bounds-to-close-refill-and-playback).
The restored refill boundary also closes [the 119-byte sound base constructor](MUSIC_FACTORIES.md#base-and-streaming-constructiondestruction).
`BuildBillboardAnimationVmQuad` matches all 976 bytes and 20 fields after
[reusing the projection scratch word](ANIMATION_PROJECTED_QUAD.md#exact-billboard-projection-scratch).

## Open owners

[DrawAsciiManager](ASCII_DRAWING.md#current-comparison) spans the full 1,636
bytes with 810 masked differences; replay of its 53 fields leaves 889
positioned differences. The row and glyph snapshots and the default style
branch are now in source. Recover the ESI row cursor across the camera flush
and glyph loop next.

| Open function | Last diagnostic | Next concrete gap |
| --- | --- | --- |
| `ExecuteSecondaryActorInstruction` `0x412E30` | 6 of 16,556 after field replay | Opcode `156` needs the name address formed from EDI after the length load, without changing `100`'s register allocation or frame `0x310`. [Notes](SECONDARY_HOST_DISPATCH.md#2026-12-27-later-one-instruction-left). |
| `RunSecondaryScript` `0x45B860` | 134 masked of 7,093; 130 in a private link | Combining the trace exit and cursor advance saves eight positioned differences. The arithmetic homes still differ; expanding divide and remainder instead grows the two trace type reads, not the arithmetic arms. [Notes](SECONDARY_INTERPRETER_CODEGEN.md#let-the-trace-loop-carry-the-search-result). |
| `RunSecondaryDialogue` `0x41D380` | 2,877 tracked; 705 in a full 6,980-byte warm link after replay of 457 fields | All 46 switch destinations align. Opcode 8 has its own tail with two reset stores reversed; 528 residual bytes are in opcode 14's portrait setup. [Notes](SECONDARY_DIALOGUE.md#keep-the-speech-tails-separate-without-reloading-the-renderer). |
| `UpdateSecondaryHud` `0x41B380` | 695 tracked; 23 in the same warm image as a 719-difference dialogue | Passing the dialogue renderer by value and keeping the wait arm at its native width preserves all switch destinations. Recover the two registry registers and final renderer reload in the badge splice. [Notes](SECONDARY_HUD.md#keep-the-near-native-dialogue-and-hud-in-one-image). |
| `UpdateSecondaryPlayerMovement` `0x430290` | 2,055 tracked, 1,841 in a warm link after replay of 71 fields | The 128-byte focus window is two bytes off. A separate emitter control matches 51 publication bytes and 55 blend-arithmetic bytes locally; it still needs the native renderer lifetime and loop layout. [Notes](SECONDARY_PLAYER_MOVEMENT.md#use-the-stored-emitter-ids-and-snapshot-the-blend-factor). |
| `UpdateSecondaryPlayerController` `0x431070` | 2,800/2,888 tracked; 1,724 masked in a full 2,888-byte warm link | A shared region origin restores the two-cursor setup and radius reload, but changes stack homes. Restore the lower-tier spawn joins and keep the x87 unit step live across inactive regions. [Notes](SECONDARY_PLAYER_CONTROLLER.md#start-the-region-cursors-at-the-same-record). |
| `UpdateSecondaryPlayerHorizontalWrap` `0x430E50` | 68 of 540 after replay of seven fields | The shared exits and counter reset recover the extent and all seven field offsets. The HUD/zero registers and negative adjustment still differ. [Notes](SECONDARY_PLAYER_WRAP_ITEMS.md#share-the-wrap-exits-and-preserve-the-counter-reset). |
| `UpdateItemManager` `0x423550` | 32 after replay of 117 fields | State-2 Z now uses the native addend order. The two falling Y sums, state-3 X, one pickup branch target and two popup schedules remain. [Notes](ITEM.md#preserve-the-falling-y-reads-and-the-attraction-scale-reference). |
| `ProcessSoundQueue` `0x44A340` | 1,472/1,460 bytes, 1,045 masked | The exact refill callee restores the EBX receiver. Assigning the loop flag in the refill argument restores push/store/push in a 1,484-byte trial; the EBX lifetime and early save set still differ. [Notes](SOUND_QUEUE.md#publish-the-loop-flag-during-refill-argument-setup). |
| `UpdateMenuPage0D` `0x4408F0` | 29 after replay of 94 fields in the full 2,668-byte warm control | Reusing the byte count as the opening row index restores the selection and cursor homes. The footer, parser argument setup, and row ID publication are the remaining mismatches. [Notes](MENU_MUSIC_ROOM.md#keep-the-parser-count-in-the-opening-rows-home). |
| `ResetSecondaryPlayerEmitters` `0x432CC0` | 1,404 tracked; 1,318 after replay of 79 fields in a warm link | Recover the `offsets[0].y` cursor and publish both coordinates before reading the old VM ID. [Notes](SECONDARY_EMITTER_RESET.md#make-the-unfocused-offset-the-alternate-branch). |
| `DrawPauseSession` `0x42C150` | Warm: 1,193/1,193 bytes, 265 after replay of 70 fields | The date path uses one group multiply and the switch table aligns. Recover the `0x10` frame and the selected row at `[esp+0x24]` without repeating the group calculation. [Notes](PAUSE_SESSION.md#recover-the-full-ranking-layout-without-repeating-the-group-multiply). |
| `InitializeSecondaryReplay` `0x4356E0` | Warm: 1,381/1,380 bytes, 73 field roles | All residual instructions are in the 29-byte playback cursor window. Keep both copies indexed, then form the selected link for the stage read and reset. [Notes](SECONDARY_REPLAY_LIFECYCLE.md#recover-the-recording-and-playback-rng-store-order). |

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
