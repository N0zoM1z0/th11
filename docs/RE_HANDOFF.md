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
| `RunSecondaryScript` `0x45B860` | 134 masked of 7,093 tracked; warm 128 masked / 132 positioned with an inline dispatch wrapper | The wrapper changes arithmetic SIBs, not the virtual call. Recover the arithmetic stack homes and default virtual dispatch without moving the trace exit. [Notes](SECONDARY_INTERPRETER_CODEGEN.md#an-inline-dispatch-wrapper-changes-arithmetic-not-dispatch). |
| `RunSecondaryDialogue` `0x41D380` | Cold 2,852 positioned; warm 705 in the full dialogue control or 719 in the HUD pair | Both warm links span 6,980 bytes and keep all 46 switch destinations. Opcode 14 accounts for 528 differing bytes. Recover native reset order in both speech arms without merging their tails. [Notes](SECONDARY_DIALOGUE.md#keep-the-speech-tails-separate-without-reloading-the-renderer). |
| `UpdateSecondaryHud` `0x41B380` | Cold 19 masked / 23 positioned after pairing 106 fields | Recover EDX for the initial registry and ECX for the old tail; keep the empty-list tail store and reload the renderer after both occupied-list link stores. [Notes](SECONDARY_HUD.md#keep-the-near-native-dialogue-and-hud-in-one-image). |
| `DrawAsciiManager` `0x401670` | 810 masked / 889 positioned in 1,636 bytes | Keep the row and glyph snapshots and recover the ESI row cursor across the camera flush and glyph loop. [Notes](ASCII_DRAWING.md#current-comparison). |
| `UpdateSecondaryPlayerMovement` `0x430290` | Cold 1,679 masked / 1,841 positioned in 2,896 bytes after replay of 71 fields | Both direction tables match. Recover the 13-byte transition-layout gap and the ECX focus-ID push, then the emitter renderer lifetime. [Notes](SECONDARY_PLAYER_MOVEMENT.md#keep-the-focus-reloads-with-ordinary-references). |
| `UpdateSecondaryPlayerController` `0x431070` | Cold 2,852/2,888 with 2,144 masked; wide warm 1,724 masked at the full extent | Native drop joins and the gauge reference are now in source. Recover the scaled x87 step without changing FP policy elsewhere, and use the independent drop caller to verify the manager operand. [Notes](SECONDARY_PLAYER_CONTROLLER.md#combine-the-native-drop-joins-and-region-cursors-without-a-forced-timer-spill). |
| `UpdateSecondaryPlayerHorizontalWrap` `0x430E50` | 68 of 540 after replay of seven fields | The shared exits and counter reset recover the extent and all seven field offsets. The HUD/zero registers and negative adjustment still differ. [Notes](SECONDARY_PLAYER_WRAP_ITEMS.md#share-the-wrap-exits-and-preserve-the-counter-reset). |
| `UpdateItemManager` `0x423550` | Cold strict mismatch: 27 of 2,544 after replay of 117 fields | State-1 Y, state-3/4 X, the pickup branch target and two popup schedules remain. [Notes](ITEM.md#preserve-the-falling-y-reads-and-the-attraction-scale-reference). |
| `ProcessSoundQueue` `0x44A340` | 1,472/1,460 bytes, 1,045 masked | [Reset](MUSIC_STREAM.md#share-the-reset-failures-before-the-restoration-call) is exact with an independent EDI controller input, but that graph grows the queue. Recover the per-phase controller reads and keep the [near-native volume lane](SOUND_QUEUE.md#isolate-the-effect-volume-lane-from-the-queue-layout). |
| `UpdateMenuPage0D` `0x4408F0` | Cold 25 masked / 29 positioned in 2,668 bytes, 94 fields | The native stack homes, `FIADD` and all four switch entries now match. Recover the footer registers, first parser setup and opening row ID publication. [Notes](MENU_MUSIC_ROOM.md#give-the-comment-countdown-and-y-step-separate-lifetimes). |
| `ResetSecondaryPlayerEmitters` `0x432CC0` | Cold 1,187 masked / 1,318 positioned in 2,508 bytes; all 79 field roles | The four primary factory calls are present. Recover the `offsets[0].y` cursor and publish both coordinates before reading the old VM ID. [Notes](SECONDARY_EMITTER_RESET.md#make-the-unfocused-offset-the-alternate-branch). |
| `WritePauseMenuReplay` `0x436420` | Cold 1,860/1,856 bytes, 427 masked / 555 positioned, 93 fields | The event-copy offset matches. Recover the raw-buffer and stream stack homes, then the secondary-copy destination `ADD` instead of `LEA`. [Notes](REPLAY_WRITING.md#the-stage-return-changes-the-serialization-loop-layout). |
| `UpdateMenuController` `0x4399B0` | Cold 1,216/1,224 bytes, 723 masked / 1,063 positioned, 101 fields | The real replay and title-load calls are in place. Recover the native idle-demo edge after the dispatch jump, then align the switch destinations. [Notes](MENU_CONTROLLER.md#compiler-findings-and-comparison). |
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
