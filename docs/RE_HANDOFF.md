# TH11 reconstruction handoff

Updated 2026-12-30 for handoff. The target is the original Japanese TH11
v1.00a executable. Whole-executable exactness and native product closure are
still open.

## Resume

- Read [AGENTS.md](../AGENTS.md), [RE_WORKFLOW.md](RE_WORKFLOW.md) and
  [ORACLES.md](ORACLES.md). Check the worktree and any running TH11 jobs before
  changing files. Preserve local work and use `scripts/repo-python`.
- Run `scripts/repo-python scripts/verify-target.py` and
  `scripts/repo-python scripts/verify-toolchain.py --check` once on resume.
  The ignored input is `resources/th11.exe` and the pinned compiler is VC9 RTM
  21022. Query the target with `scripts/ghidra.py`, not REA.
- Keep Ghidra and Wine jobs serialized and low priority. Reuse verified images
  and cold-replay only affected exact units. Use plain commit messages without
  prefixes or trailers.

## Checkout and proof state

[PROGRESS.md](PROGRESS.md) is generated from the ledgers. `config/functions.csv`
records canonical exactness. `config/match-units.toml` specifies the proof
contexts; `config/frontiers.toml` records accepted masked baselines for open
owners, not necessarily the latest private result. Use
`scripts/repo-python scripts/report-exact-backlog.py --state authored` to
regenerate the queue. The only authored mapping without a unit at handoff is
`SecondaryProgramBaseConstructor` (`0x40FFC0`, 38 bytes).

The [ending initializer](ENDING_SEQUENCE.md#index-the-first-seen-byte-by-its-displacement)
passed its complete cold comparison after folding the seen-field offset into
the index. HUD/dialogue, pause draw, controller and replay-initializer
checkpoints remain diagnostic. Use the generated progress
and exact ledgers for accepted results. For useful prior examples see the
[animation strip loops](ANIMATION_EXECUTION.md#finish-the-two-strip-loops),
[interpreter frame entry](SECONDARY_SCRIPT.md#frame-entry-and-thread-start-2026-12-27),
[refill/playback context](MUSIC_STREAM.md#snapshot-the-memory-read-bounds-to-close-refill-and-playback)
and [menu line-reader context](MENU_MUSIC_ROOM.md#exact-line-copy).

## Open owners

The [death transition overlay](SECONDARY_EMITTER_MOTION.md#death-source-and-additional-reviews)
restores the global bindings and the full emitter loop. The tracked controller
now uses [the replay-state root and real animation executor](SECONDARY_PLAYER_CONTROLLER.md#use-the-replay-state-at-the-exhausted-lives-branch).
The 2,888-byte warm control also has the corrected death body and its EAX
argument; that integration is still private. For the largest near-match,
keep the actor dispatcher's native frame and full field replay while isolating
opcode `156`.

| Open function | Last diagnostic | Next concrete gap |
| --- | --- | --- |
| `ExecuteSecondaryActorInstruction` `0x412E30` | 6 of 16,556 after field replay | Opcode `156` needs the name address formed from EDI after the length load, without changing `100`'s register allocation or frame `0x310`. [Notes](SECONDARY_HOST_DISPATCH.md#2026-12-27-later-one-instruction-left). |
| `RunSecondaryScript` `0x45B860` | 134 masked of 7,093 tracked; best warm 130 masked / 134 positioned | Keep the trace exit and cursor advance; recover the arithmetic stack homes and default virtual dispatch. [Notes](SECONDARY_INTERPRETER_CODEGEN.md#let-the-trace-loop-carry-the-search-result). |
| `RunSecondaryDialogue` `0x41D380` | 2,877 positioned tracked; warm 705 in the dialogue control or 719 in the HUD pair | Both warm links span 6,980 bytes and keep all 46 switch destinations. Opcode 14 accounts for 528 differing bytes. Recover native reset order in both speech arms without merging their tails. [Notes](SECONDARY_DIALOGUE.md#keep-the-speech-tails-separate-without-reloading-the-renderer). |
| `UpdateSecondaryHud` `0x41B380` | 637 masked / 695 positioned tracked; 23 positioned in the paired warm image | Recover the occupied badge splice's register and reload order without merging the empty-list tail store. The HUD-only graph changes the dialogue stage-clear arm; use the paired dialogue-frontier image when comparing both owners. [Notes](SECONDARY_HUD.md#keep-the-near-native-dialogue-and-hud-in-one-image). |
| `DrawAsciiManager` `0x401670` | 810 masked / 889 positioned in 1,636 bytes | Keep the row and glyph snapshots and recover the ESI row cursor across the camera flush and glyph loop. [Notes](ASCII_DRAWING.md#current-comparison). |
| `UpdateSecondaryPlayerMovement` `0x430290` | 2,055 tracked, 1,841 in a warm link after replay of 71 fields | The 128-byte focus window is two bytes off. A separate emitter control matches 51 publication bytes and 55 blend-arithmetic bytes locally; it still needs the native renderer lifetime and loop layout. [Notes](SECONDARY_PLAYER_MOVEMENT.md#use-the-stored-emitter-ids-and-snapshot-the-blend-factor). |
| `UpdateSecondaryPlayerController` `0x431070` | 2,800/2,888 tracked; 1,724 masked in a full 2,888-byte warm link with the native death-call ABI and real animation executor | Keep the HUD receiver across both gates without changing either compare. Recover the lower-tier spawn joins and x87 region step. [Notes](SECONDARY_PLAYER_CONTROLLER.md#use-the-replay-state-at-the-exhausted-lives-branch). |
| `UpdateSecondaryPlayerHorizontalWrap` `0x430E50` | 68 of 540 after replay of seven fields | The shared exits and counter reset recover the extent and all seven field offsets. The HUD/zero registers and negative adjustment still differ. [Notes](SECONDARY_PLAYER_WRAP_ITEMS.md#share-the-wrap-exits-and-preserve-the-counter-reset). |
| `UpdateItemManager` `0x423550` | 32 after replay of 117 fields | State-2 Z now uses the native addend order. The two falling Y sums, state-3 X, one pickup branch target and two popup schedules remain. [Notes](ITEM.md#preserve-the-falling-y-reads-and-the-attraction-scale-reference). |
| `ProcessSoundQueue` `0x44A340` | 1,472/1,460 bytes, 1,045 masked | The exact refill callee restores the EBX receiver. Assigning the loop flag in the refill argument restores push/store/push in a 1,484-byte trial; the EBX lifetime and early save set still differ. [Notes](SOUND_QUEUE.md#publish-the-loop-flag-during-refill-argument-setup). |
| `UpdateMenuPage0D` `0x4408F0` | 29 after replay of 94 fields in the full 2,668-byte warm control | Reusing the byte count as the opening row index restores the selection and cursor homes. The footer, parser argument setup, and row ID publication are the remaining mismatches. [Notes](MENU_MUSIC_ROOM.md#keep-the-parser-count-in-the-opening-rows-home). |
| `ResetSecondaryPlayerEmitters` `0x432CC0` | 1,404 tracked; 1,318 after replay of 79 fields in a warm link | Recover the `offsets[0].y` cursor and publish both coordinates before reading the old VM ID. [Notes](SECONDARY_EMITTER_RESET.md#make-the-unfocused-offset-the-alternate-branch). |
| `DrawPauseSession` `0x42C150` | Cold: 1,177/1,193 and 309 masked; warm: 1,193/1,193 and 265 after field-role replay | Keep the selected row in the dead incoming argument slot `[esp+0x24]` without repeating the group calculation. [Notes](PAUSE_SESSION.md#recover-the-full-ranking-layout-without-repeating-the-group-multiply). |
| `InitializeSecondaryReplay` `0x4356E0` | Cold: 1,381/1,380 bytes, 73 paired fields | After alignment, all differences lie in the 29-byte playback cursor window. Keep both copies indexed, then form the selected link for the stage read and reset. [Notes](SECONDARY_REPLAY_LIFECYCLE.md#recover-the-recording-and-playback-rng-store-order). |

## Verification loop

```bash
scripts/repo-python scripts/check-frontier.py --no-build UNIT  # reuse an applicable image
scripts/repo-python scripts/check-frontier.py --show UNIT      # build and show the diff
scripts/repo-python scripts/replay-exact-units.py --unit EXACT_UNIT --keep-going
scripts/repo-python scripts/validate-tracking.py
scripts/repo-python scripts/progress.py --check
```

`--no-build` needs the configured image on disk and does not refresh a
receipt. If the image is missing, reuse a documented warm comparison or
rebuild only the required context. `REGRESSED` can mean that residual offsets
moved even if fewer bytes differ. Exact acceptance still requires a complete
owner, exhaustive field replay and zero differences. For a shared source
change use `--file PATH` to select affected exact contexts. Do not wrap builds
in `flock .tools/heavy-tool.lock`; the Wine runner owns it.

## Local evidence

Local logs and probe scripts live under `.analysis/`. Private source overlays
are in `build/probe-ltcg/vr/`, and the kept warm PE/MAP/PDB families are in
`build/probe-ltcg/lk/<unit>/`. These paths are ignored by Git; a fresh clone
has the tracked source and notes, not the private evidence.

| Comparison | Kept image under `build/probe-ltcg/lk/` | Local evidence under `.analysis/` |
| --- | --- | --- |
| Dialogue/HUD pair | `run-secondary-dialogue-frontier/hud-aligned-wait-literal-one-entry` | `hud-next/paired-literal-one-{roles,arms}.log` |
| Pause ranking | `draw-pause-session-backlog/vc-pause-rank-home-date-words-selection-live-read` | `pause-draw-next/ranking-selection-home-complete-roles.log` |
| Replay initializer | `secondary-replay-initialization/capture-seed-helper` | `replay-init-next/capture-seed-helper-fields.log` |
| Player controller and death | `update-secondary-player-controller-backlog/controller-region-execute-animation-and-death-callees`; `begin-secondary-player-death-backlog/death-value-debit-in-place` | `player-controller-next/{controller-animation-and-death-fields,death-fields-current}.log` |

`actor-last/`, `interpreter-last/`, `emitter-next/` and `menu-room-next/` hold
other focused controls. Reuse `helpers/lk.py`, `helpers/vrc.py`,
`helpers/side.py` and `helpers/c2trace.py` for scoped relinks, variants, byte
windows and read-only compiler traces.

See [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md) for reusable codegen findings and
[ARTIFACTS.md](ARTIFACTS.md) for what to preserve or rebuild.
