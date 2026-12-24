# TH11 reconstruction handoff

Last rewritten 2026-12-24. Goal: byte-exact reconstruction of the whole game,
one function at a time, large and hard functions first.

## Start here: one unfinished change

Branch `wip/interpreter-actor-forms` (pushed, not on `main`) holds source
changes for three large functions, with their notes:

| Function | `main` | On the branch |
| --- | --- | --- |
| `RunSecondaryScript` | 7,069/7,093, 5,071 differ | 7,093/7,093, **534** differ |
| `RunSecondaryDialogue` | 7,008/6,980, 4,022 differ | 7,008/6,980, 4,012 differ |
| `UpdateSecondaryActorState` | 4,184/4,230, 2,559 differ | 4,184/4,230, about 2,538 differ |

Its cold replay stopped when the machine ran short of memory: 20 of 41 link
contexts had passed with no failure, and 21 were not run. The frontier records
are also not updated. To finish, switch to the branch and run:

```bash
scripts/repo-python scripts/replay-exact-units.py --keep-going \
    --file src/SecondaryScript.cpp --file src/SecondaryScriptPolar.hpp \
    --file src/SecondaryDialogue.cpp --file src/SecondaryDialogueClear.inc \
    --file src/SecondaryActorUpdate.cpp
scripts/repo-python scripts/check-frontier.py run-secondary-script-frontier \
    run-secondary-dialogue-frontier update-secondary-actor-state-backlog
```

The replay covers 79 exact units and takes several hours. Run it detached with
a log file. If it passes, record the frontiers (`--update`, or
`.analysis/helpers/rerecord.py NAME` when a length changed) and merge.

## Before you start

- Target: Japanese v1.00a `resources/th11.exe`; compiler: VC9 RTM 21022.
- Read [AGENTS.md](../AGENTS.md), [RE_WORKFLOW.md](RE_WORKFLOW.md) and
  [ORACLES.md](ORACLES.md). Query the target with `scripts/ghidra.py`, not REA.
- Commit often with plain messages: no model prefix, no trailers.
- The machine is shared with other reconstruction projects. Keep Ghidra and
  Wine jobs serialized and at `nice -n 10`; leave other projects' processes.
- There is no `build/` directory. Every tool cold-builds what it needs;
  `probe-variant.py` needs the unit built once first (`check-frontier.py UNIT`).

## Where things stand

[PROGRESS.md](PROGRESS.md) holds the generated counts (1,475 exact functions).
`config/functions.csv` says what is exact; `config/frontiers.toml` records the
remaining byte differences for 234 builds of non-exact functions. Those
numbers are the last measurement and can lag behind later source or context
changes, so rerun a unit before relying on them. Older per-topic notes quote
historical measurements and paths; the ledgers win.

`scripts/report-exact-backlog.py` lists what is left. Only one authored
function has no unit: `SecondaryProgramBaseConstructor` (`0x40FFC0`, 38 bytes).

## Loop

```bash
scripts/repo-python scripts/check-frontier.py UNIT          # build and measure
scripts/repo-python scripts/check-frontier.py --show UNIT   # differing instructions
scripts/repo-python scripts/probe-variant.py --help         # try source variants
scripts/repo-python scripts/replay-exact-units.py --file PATH --keep-going
scripts/repo-python scripts/validate-tracking.py
scripts/repo-python scripts/progress.py
```

`check-frontier.py` prints `REGRESSED` whenever new offsets differ, even if the
total fell; judge by length and differ count. To make a unit exact, remove
`frontier = true`, declare its linkages, pass `compare-linked-function.py`,
then update `matches.csv`, `functions.csv` and drop the frontier record.

## Things that cost time

- **Link context decides code generation.** Callees that are only data anchors
  change aliasing, saved-register knowledge and calling conventions. Add the
  directly called implementations to `support_sources` and measure; adding
  everything can make a large interpreter much worse.
- **Look for leaf attributes that leak upward.** A stray
  `__declspec(align(8))` in `PollJoystickButtons` forced stack parameters on
  menu pages; removing it cut hundreds of bytes from five frontiers. See the
  end of [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md).
- **Never edit a source file while a replay that consumes it is running.** The
  replay fails with "linked inputs or tools changed during cold compilation".
  Temporary probe copies are safe.
- A replay of 25 or so units takes over an hour on this machine. Widely
  included headers select far more.

## Open large functions

Sizes are candidate/native bytes, measured on `main`.

| Function | State and next question |
| --- | --- |
| `ExecuteSecondaryActorInstruction` `0x412E30` | 16,556, **13** differ: register order in opcode `0x114` and seven operand bytes in `156`. [Notes](SECONDARY_HOST_DISPATCH.md). |
| `ExecuteAnimationVm` `0x44B4B0` | 12,056/12,056, 68 differ (tween context): the ring's last Z add, opcodes 13/41/47/56/57/78/90/92/96/97. [Notes](ANIMATION_EXECUTION.md). |
| `RunSecondaryScript` `0x45B860` | See the branch above. What remains there: stack-slot order, a few store/`lea` orders, prologue push order and how 0/1 are rematerialized after the trace loop. [Notes](SECONDARY_INTERPRETER_CODEGEN.md). |
| `RunSecondaryDialogue` `0x41D380` | Call sequence aligned (252 calls); block layout, registers and loop alignment remain. [Notes](SECONDARY_DIALOGUE.md). |
| `UpdateSecondaryHud` `0x41B380` | 4,852/4,716; a shared `-2` constant takes EDI from `self`. [Notes](SECONDARY_HUD.md). |
| `UpdateSecondaryActorState` `0x411750` | Second spell test reload, stack slots, script register and two callee conventions. [Notes](SECONDARY_ACTOR_STATE.md). |
| `UpdatePauseMenu` `0x42C8D0` | 3,200/3,212, **775** differ, about 29 instructions after normalizing registers and slots. Good next target. [Notes](PAUSE_MENU.md). |
| `UpdatePauseContinueMenu` `0x42D9D0` / `GameOver` `0x42E6B0` | 3,188/3,192 and 3,184/3,208; call sequences aligned. |
| `UpdateSecondaryPlayerMovement` `0x430290` / `Controller` `0x431070` | 2,920/2,896 and 2,800/2,888. The controller's region loop uses one induction pointer where native uses two. |
| `ExecuteStageScript` `0x404470` | 2,736/2,736, 65 differ: the fog call's `push`/`add` order, and the low scalar slots 4 bytes below native. [Notes](STAGE_SCRIPT.md). |
| `UpdateMenuPage0A` `0x43E790` | 2,448/2,448, 1,016 differ; promising after the alignment fix. |
| `SpawnBulletFromRecord` `0x408F20` | 2,004/2,004, 928 differ: prologue ESI push against shrink-wrapping, manager load order. [Notes](BULLET.md). |
| `InitializeSecondarySpellStage` `0x40C650` | 1,808/1,808, 164 differ: first follower publication and position routing. [Notes](SECONDARY_SPELL_STAGE.md). |

Close to exact and smaller: `UpdateMenuPage01` (2 bytes, argument-move order
before `SelectMenuItem`), `UpdateBulletRecord` (42, operand order of the y/z
adds), `BuildBillboardAnimationVmQuad` (78, stack slots).

## Prepared but not tried

- `UpdatePauseMenu`: write the keyboard left/right tests reversed
  (`remainder != 0`, `remainder != 12`); pass `TypeCharacter`'s character by
  `const char &`, since native loads it after the bounds check; read the replay
  header timestamp through a `ReplaySaveMetadata *&` (native `add esi,0x18`);
  compare the selection's previous and current through `&self->selection`.
  The first variants are in `.analysis/helpers/variants/pm1.py`.
- `ExecuteStageScript`: bind the fog view or the tween to a reference, pointer
  or result local before `StepStageFogTween`
  (`.analysis/helpers/variants/sx1.py`).

## Private material on this machine

`.analysis/` (ignored) keeps reviews, dumps and helpers that are not part of the
repository contract.

- `.analysis/helpers/`: `nd.py` (instruction diff with registers and stack
  slots normalized), `slots.py` (native to candidate stack-slot map), `swh.py`
  (run a variant file and count differing hunks), `sbs.py` (side-by-side
  ranges), `od.py` (disassemble the target), `users.py` (units that link a
  source), `rerecord.py`. `probe-variant.py` takes about 10 s per variant, so
  per-site sweeps are cheap.
- Top level: `quad_lib.py` (score source variants), `instr.py`, `sdiff.py`,
  `block.py`, `chunks.py`, `calls.py`, `callers.py`, `pages.py` (parameter
  passing of menu pages), `ctxtry.py` and `conv.py` (add or drop support TUs
  temporarily), `refrontier.py`, `bullet/ctx3.py` and `bullet/callee.py`.

Earlier experiment folders are archived; see [ARTIFACTS.md](ARTIFACTS.md).
