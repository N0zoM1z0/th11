# TH11 reconstruction handoff

Updated 2026-12-28. This repository reconstructs the original Japanese TH11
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

## HUD checkpoint

The gauge mask register and dialogue timer operand order now match. The cold
HUD owner remains 4,716 bytes: 21 masked differences, or 25 after replaying all
106 fields. All 30 affected exact units passed in 26 cold contexts. The actor
frontier in that replay's actor image still has all 770 fields and the same
six byte differences at `+0x2D09..+0x2D0E`.

See `.analysis/hud-next/gauge-tick-cold-affected.log` and
`.analysis/actor-last/post-gauge-strict.json`. Reuse those results for this
checkpoint rather than repeating the compilation.

## Current exact state and open owners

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
explain why states 2 and 3 need separate source forms.

| Open function | Last diagnostic | Next concrete gap |
| --- | --- | --- |
| `ExecuteSecondaryActorInstruction` `0x412E30` | 6 of 16,556 after field replay | Opcode `156` needs the name address formed from EDI after the length load, without changing `100`'s register allocation or frame `0x310`. [Notes](SECONDARY_HOST_DISPATCH.md#2026-12-27-later-one-instruction-left). |
| `RunSecondaryScript` `0x45B860` | 134 masked of 7,093 | Stack homes in `54/56/58` and `85`, stack-read operand order, and the trace tail. Moving the three cursor advances into the trace reader only fixes two unrelated address operands in a warm link. [Notes](SECONDARY_INTERPRETER_CODEGEN.md#track-stack-homes-separately-from-the-trace-tail). |
| `RunSecondaryDialogue` `0x41D380` | 3,242 masked of 6,980 | Four table bases and all 457 field roles are recovered. The current graph still needs the speech x87 reloads, portrait allocation, and four of 79 hidden-result homes. [Notes](SECONDARY_DIALOGUE.md#restore-the-four-switch-table-bases). |
| `UpdateSecondaryHud` `0x41B380` | 25 after field replay of 4,716 | Restore the badge-list register roles and renderer load at `+0x9F5` without merging the empty-list tail store. The other gap is the tracked-VM zero comparison. [Notes](SECONDARY_HUD.md). |
| `UpdateSecondaryPlayerMovement` `0x430290` and `UpdateSecondaryPlayerController` `0x431070` | 2,920/2,896 and 2,800/2,888 emitted/native bytes | The controller's `motion.velocity` induction base is recovered. Its second radius pointer, timer x87 path and compose ABI remain open. [Notes](SECONDARY_PLAYER_CONTROLLER.md#bind-the-region-motion-subobject-before-advancing-its-timer). |
| `UpdateItemManager` `0x423550` | 89 after replay of 117 fields | The complete 2,544-byte extent, frame and table destinations match. The pickup position and score locals use EBX/ESI instead of ESI/EBX; the focus mask and player base are also reversed. [Notes](ITEM.md#bind-the-pickup-bounds-and-the-attraction-stores). |
| `UpdateMenuPage0D` `0x4408F0` | 2,660/2,668 bytes, 94 fields in the strongest existing sibling links | Carrying the count inside the copy helper recovers its width and ECX cursor, but makes the caller longer. Compare the caller's count and output-pointer lifetimes next. [Notes](MENU_MUSIC_ROOM.md#current-link-controls). |
| `ResetSecondaryPlayerEmitters` `0x432CC0` | 1,965 masked; 2,428/2,508 emitted/native bytes in the frontier | A private 2,524-byte control keeps frame `0x40` and restores the slot reads when `NormalizeAngle` is opaque. Its main cursor is still eight bytes early. [Notes](SECONDARY_EMITTER_RESET.md#keep-the-slot-read-on-both-sides-of-angle-normalization). |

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

- `hud-next/gauge-tick-cold-{build,binding-review,windows,affected}.log`.
  The badge splice and paired list-header trials did not improve the reload
  or register split; see `badge-append-method.log` and `gauge-tick-list-header.log`.
- `actor-last/` and `dialogue-next/`: codegen comparisons and private variants. `dialogue-next/post-gauge-result-home-control.log` distinguishes
  the current four home mismatches from the older all-79 control.
- `interpreter-last/`, `emitter-next/`, and `menu-room-next/`: current control
  evidence and the prepared cursor/parser experiments.
- `helpers/lk.py`, `helpers/vrc.py`, `helpers/side.py` and `helpers/c2trace.py`:
  focused relink, source variants, byte windows, and C2 priority tracing.

See [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md) for reusable codegen findings and
[ARTIFACTS.md](ARTIFACTS.md) for what to preserve or rebuild.
