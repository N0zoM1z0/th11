# TH11 reconstruction handoff

Last updated 2026-12-28. Goal: byte-exact reconstruction of the whole game,
one function at a time, large and hard functions first.

## Before you start

- Target: Japanese v1.00a `resources/th11.exe`; compiler: VC9 RTM 21022.
- Read [AGENTS.md](../AGENTS.md), [RE_WORKFLOW.md](RE_WORKFLOW.md) and
  [ORACLES.md](ORACLES.md). Query the target with `scripts/ghidra.py`, not REA.
- Commit often with plain messages: no model prefix, no trailers. Push to `main`.
- The machine is shared and busy. Keep Ghidra and Wine jobs serialized and at
  low priority, replay only what a change affects, and leave other projects'
  processes alone.
- `build/` is disposable and may be missing. Every tool cold-builds what it
  needs; `probe-variant.py` needs its unit built once first.

## Where things stand

[PROGRESS.md](PROGRESS.md) has the generated counts. `config/functions.csv` says
what is exact. `config/frontiers.toml` records the remaining byte offsets of the
non-exact functions; an entry is the last measurement and can lag behind a later
source or context change, so rerun a unit before relying on it. Older topic notes
quote historical numbers and paths; the ledgers win.

`scripts/report-exact-backlog.py` lists what is left. Only one authored function
has no unit: `SecondaryProgramBaseConstructor` (`0x40FFC0`, 38 bytes).

`ExecuteAnimationVm` is exact across 12,056 bytes and 415 linked fields.
[Final strip change](ANIMATION_EXECUTION.md#finish-the-two-strip-loops).
`EnterSecondaryScriptFrame` is exact across 584 bytes and five linked fields.
[Frame notes](SECONDARY_SCRIPT.md#frame-entry-and-thread-start-2026-12-27).

## Open large functions

| Function | Differs | What is left |
| --- | --- | --- |
| `ExecuteSecondaryActorInstruction` `0x412E30` | 6 of 16,556 | One `lea` in opcode `156`, tied to a register-priority tie in opcode `100`. [Notes](SECONDARY_HOST_DISPATCH.md#2026-12-27-later-one-instruction-left). |
| `RunSecondaryScript` `0x45B860` | 134 of 7,093 | Stack homes in `54/56/58`, operand order of stack reads, and float negate. [Notes](SECONDARY_INTERPRETER_CODEGEN.md#keep-the-popped-value-across-the-type-read). |
| `RunSecondaryDialogue` `0x41D380` | 3,242 of 6,980 (6,980 emitted) | All four table bases and all 457 field roles recovered. Speech x87 reloads, portrait entry registers, and ID homes remain. [Notes](SECONDARY_DIALOGUE.md#restore-the-four-switch-table-bases). |
| `UpdateSecondaryHud` `0x41B380` | 624 of 4,716 | The native extent, stage table, and final 1,506 bytes are recovered in the linked comparison. Badge publication and the first dialogue release account for most of the remaining differences. [Notes](SECONDARY_HUD.md#restore-the-badge-layout-and-dialogue-release-registers). |
| `UpdateSecondaryPlayerMovement` `0x430290`, `UpdateSecondaryPlayerController` `0x431070` | 2,920/2,896 and 2,800/2,888 bytes | The controller now bases its loop on `motion.velocity` like native; the second radius pointer, timer x87 path and compose ABI remain. [Notes](SECONDARY_PLAYER_CONTROLLER.md#bind-the-region-motion-subobject-before-advancing-its-timer). |
| `UpdateItemManager` `0x423550` | 1,017 of 2,544 (2,552 emitted) | Power-item labels and the conversion call ABI are corrected. The frame, shared gauge tails and attraction branches remain. [Notes](ITEM.md#restore-the-power-item-switch-destinations). |

Next in size: `UpdateMenuPage0D`, `ResetSecondaryPlayerEmitters`, `WinMain`, `WritePauseMenuReplay`,
`DrawAsciiManager`, `ProcessSoundQueue`.

Within a few bytes: `InitializeEndingSequence` (1),
`LaserLineRectangleClearView::ClearRectangle` (2), `StepAnimationFloatPairTween`
(2), `ReadSecondaryIntArgument` (2), `DrawMenuPage0F` (3),
`InitializeD3DDevice` (13), `LaserInfiniteClearView::ClearBeam` (13),
`UpdateSecondarySpecialMode5` (19), `BuildBillboardAnimationVmQuad` (78, stack
slots only).

## Loop

```bash
scripts/repo-python scripts/check-frontier.py UNIT          # build and measure
scripts/repo-python scripts/check-frontier.py --show UNIT   # differing instructions
scripts/repo-python scripts/probe-variant.py --help         # try source variants
scripts/repo-python scripts/replay-exact-units.py --unit UNIT --keep-going
scripts/repo-python scripts/validate-tracking.py
scripts/repo-python scripts/progress.py
```

`check-frontier.py` prints `REGRESSED` whenever new offsets differ, even if the
total fell; judge by length and differ count. To make a unit exact, remove
`frontier = true`, declare its linkages, pass `compare-linked-function.py`, then
update `matches.csv`, `functions.csv` and drop the frontier record.

## What usually closes a gap

Details are in [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md), mostly in its last third.

- **Fix the callees first.** Private `/GL` conventions flow upward. Correcting
  `EnterSecondaryScriptFrame` moved the VM of `RunSecondaryScript` from ESI to
  EDI and removed 326 differing bytes there without touching that function.
- **Link context decides code generation.** Callees that are only data anchors
  change aliasing, saved registers and conventions. Add the directly called
  implementations to `support_sources` and measure; adding everything can make
  a large interpreter worse. An existing unit's graph can often be borrowed.
- **Inlined helpers leave traces.** Right-to-left evaluation of reader calls
  means an inlined setter; a value merged in a register across a conditional
  call means an inlined reader that returns it; a list head computed once means
  an inlined insert that takes the head by pointer.
- **Small callees may belong in a header.** If native callers never rely on the
  ECX or EDX a leaf preserves, define it `inline`.
- **Register choices are sums.** C2 priorities, constant candidates and operand
  sorting are described under "How C2 orders operands and reloads".
- **An unused bottom frame word is alignment padding**, and a prologue with
  `and esp, -8` needs a probe with exactly one call outside a loop. Still open
  with that shape: `UpdateRuntimeHintManager`, `UpdateItemManager`,
  `ResetSecondaryPlayerEmitters`, `UpdateMenuPage0D`.

## Things that cost time

- `replay-exact-units.py --file` can select far more than the change needs:
  `StageTween.cpp` alone selects about 960 units. When only some symbols
  change, replay the units that own, call or share a primary TU with them.
- Do not edit a source while a replay that consumes it is running, and do not
  wrap `build-match-unit.py` in `flock .tools/heavy-tool.lock` (the Wine runner
  takes the same lock).
- Do not chain a commit after `check | tail`; the pipe hides a failure.

## Private helpers on this machine

`.analysis/helpers/` (ignored by Git) has a usage line at the top of most
scripts. The useful core:

| Script | Use |
| --- | --- |
| `lk.py UNIT TAG [--diff N]` | relink a unit with an object cache and list differing instructions |
| `vrc.py FILE --own [--diff N]` | sweep source variants of one unit, about 10 s each |
| `side.py UNIT TAG LO HI` | side-by-side disassembly of a range |
| `c2trace.py`, `c2const.py` | C2 register priorities and constant candidates |
| `replay.sh UNIT[:OTHER,...]` | one cold build per context, strict compare of each unit |
| `mkexact.sh UNIT` | cold build, compare and record a finished unit |
| `rerecord.py FRONTIER` | refresh a frontier record from a cold build |
| `users.py SOURCE`, `changed.py` | exact units that link a source, or a changed one |
| `commit.sh "message"` | validate, commit `config src probes docs`, push |

`.analysis/s26/` keeps the variant scripts of the two open interpreters:
`zl.py` (dispatcher base; run it through `vrc.py`), `tp.sh` (priority sum) and
`shw.py` (print hunks); `fin.py`, `base.py` and `rnd5.py` (animation strip
variants), with their results in `rnd*.txt`. Everything else is archived; see
[ARTIFACTS.md](ARTIFACTS.md).
