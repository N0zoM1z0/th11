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
explain why states 2 and 3 need separate source forms. The most recent source
checkpoints are `de935ddd` ([WinMain](RUNTIME_APPLICATION.md#recover-the-window-metric-cache-and-chain-owner),
2,193 bytes/208 fields) and `1698e5bc` ([InitializeMainWindow](STARTUP_WINDOW.md#main-window-creation),
577 bytes/43 fields). Their affected-only cold replays passed 10 and 8 exact
units respectively. No compiler replay was left running at handoff.

## Prepared experiment: DrawAsciiManager

The tracked drawing owner is 1,616/1,636 bytes with 1,218 masked differences.
The unadopted [row and glyph snapshot candidate](ASCII_DRAWING.md#current-comparison)
restores the full extent and has 821 masked differences; replay of its 53
linked fields leaves 900 positioned differences. The patch is
`.analysis/ascii-next/row-and-glyph-snapshots.patch` (checked with `git apply --check`).
The winning warm PE/MAP/PDB and the baseline cold receipt were retained.
If adopting this candidate, cold-compare the complete owner and replay only
the exact consumers of `src/AsciiDrawing.cpp`; then update the frontier.

## Other open owners

| Open function | Last diagnostic | Next concrete gap |
| --- | --- | --- |
| `ExecuteSecondaryActorInstruction` `0x412E30` | 6 of 16,556 after field replay | Opcode `156` needs the name address formed from EDI after the length load, without changing `100`'s register allocation or frame `0x310`. [Notes](SECONDARY_HOST_DISPATCH.md#2026-12-27-later-one-instruction-left). |
| `RunSecondaryScript` `0x45B860` | 134 masked of 7,093 | Stack homes in `54/56/58` and `85`, stack-read operand order, and the trace tail. Moving the three cursor advances into the trace reader only fixes two unrelated address operands in a warm link. [Notes](SECONDARY_INTERPRETER_CODEGEN.md#track-stack-homes-separately-from-the-trace-tail). |
| `RunSecondaryDialogue` `0x41D380` | 2,877 after replay of 457 fields | The renderer lvalue restores opcode 11. Fix opcode 17's ten first-line differences, then carry the private speech reload control into the native layout and recover the portrait registers. [Notes](SECONDARY_DIALOGUE.md#pass-the-renderer-slot-by-reference). |
| `UpdateSecondaryHud` `0x41B380` | 695 after replay of 106 fields | The dialogue renderer change grew this owner to 4,860 bytes. The title snapshots restore 4,716 bytes; the title registers and separate empty-list tail store still differ. The old dialogue link reproduces 23 differences. [Notes](SECONDARY_HUD.md#restore-the-title-loops-with-the-current-dialogue-input). |
| `UpdateSecondaryPlayerMovement` `0x430290` | 2,055 after replay of 71 fields | The real wrap/sound graph restores all selection reads and all eight focused table cells with the native `0x18` frame. Recover the unfocus ID reread and dispatch, then the focus position and emitter store schedules. [Notes](SECONDARY_PLAYER_MOVEMENT.md#compile-movement-with-its-real-wrap-and-sound-callees). |
| `UpdateSecondaryPlayerController` `0x431070` | 2,800/2,888 bytes, 2,228 masked | Both special guards now read gameplay input. The `0x44` frame is stable; the real factory closure restores the movement stack call, while the x87 region step and state dispatch still differ. [Notes](SECONDARY_PLAYER_CONTROLLER.md#bind-both-special-request-guards-to-gameplay-input). |
| `UpdateSecondaryPlayerHorizontalWrap` `0x430E50` | 68 of 540 after replay of seven fields | The shared exits and counter reset recover the extent and all seven field offsets. The HUD/zero registers and negative adjustment still differ. [Notes](SECONDARY_PLAYER_WRAP_ITEMS.md#share-the-wrap-exits-and-preserve-the-counter-reset). |
| `UpdateItemManager` `0x423550` | 32 after replay of 117 fields | State-2 Z now uses the native addend order. The two falling Y sums, state-3 X, one pickup branch target and two popup schedules remain. [Notes](ITEM.md#preserve-the-falling-y-reads-and-the-attraction-scale-reference). |
| `UpdateMenuPage0D` `0x4408F0` | 2,660/2,668 bytes, 94 fields in the strongest existing sibling links | Carrying the count inside the copy helper recovers its width and ECX cursor, but makes the caller longer. Compare the caller's count and output-pointer lifetimes next. [Notes](MENU_MUSIC_ROOM.md#current-link-controls). |
| `ResetSecondaryPlayerEmitters` `0x432CC0` | 1,404 after replay of 80 fields | The 2,508-byte extent, `0x40` frame and both table bases match. Restore the main cursor at `offsets[0].y` and fold case 3's extra factory call without losing its result home. [Notes](SECONDARY_EMITTER_RESET.md#share-only-the-aim-and-final-placement-paths). |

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
