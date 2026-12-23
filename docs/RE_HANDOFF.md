# TH11 reconstruction handoff

Last rewritten 2026-12-23. Goal: byte-exact reconstruction of the whole game,
one function at a time, large and hard functions first.

## Before you start

- Target: Japanese v1.00a `resources/th11.exe`; compiler: VC9 RTM 21022.
- Read [AGENTS.md](../AGENTS.md), [RE_WORKFLOW.md](RE_WORKFLOW.md) and
  [ORACLES.md](ORACLES.md). Query the target with `scripts/ghidra.py`, not REA.
- Commit often with plain messages: no model prefix, no trailers.
- The machine is shared with other reconstruction projects. Keep Ghidra and
  Wine jobs serialized and at `nice -n 10`; leave other projects' processes.
- There is no `build/` directory after the 2026-12-23 cleanup. Every tool
  cold-builds what it needs.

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

Sizes are candidate/native bytes.

| Function | State and next question |
| --- | --- |
| `ExecuteSecondaryActorInstruction` `0x412E30` | 16,556, **13** differ: register order in opcode `0x114` and seven operand bytes in `156`. [Notes](SECONDARY_HOST_DISPATCH.md). |
| `ExecuteAnimationVm` `0x44B4B0` | Tween context 12,056/12,056, about 9,900 differ; selector positions are not native. A diagnostic reached 68 differences with constructed tween return types that are not the maintained ABI (`.analysis/anm-resume/CONTINUE.md`). [Notes](ANIMATION_EXECUTION.md). |
| `RunSecondaryScript` `0x45B860` | 7,069/7,093, native block order; popped-integer register and VM in ESI instead of EDI. [Notes](SECONDARY_INTERPRETER_CODEGEN.md). |
| `RunSecondaryDialogue` `0x41D380` | 7,008/6,980, call sequence aligned (252 calls); block layout, registers and loop alignment remain. [Notes](SECONDARY_DIALOGUE.md). |
| `UpdateSecondaryHud` `0x41B380` | 4,716/4,716; register and stack-slot assignment. [Notes](SECONDARY_HUD.md). |
| `UpdateSecondaryActorState` `0x411750` | 4,260/4,230; tween result copied before the velocity subtraction, frame `0x6c` against `0x5c`. [Notes](SECONDARY_ACTOR_STATE.md). |
| `UpdatePauseMenu` `0x42C8D0` | 3,200/3,212, **775** differ after the alignment fix. Not re-profiled since; start here. [Notes](PAUSE_MENU.md). |
| `UpdatePauseContinueMenu` `0x42D9D0` / `GameOver` `0x42E6B0` | 3,188/3,192 and 3,184/3,208; call sequences aligned. |
| `UpdateSecondaryPlayerMovement` `0x430290` / `Controller` `0x431070` | 2,920/2,896 and 2,800/2,888. The controller's region loop uses one induction pointer where native uses two. |
| `ExecuteStageScript` `0x404470` | 2,736/2,736, 65 differ: the fog call's `push`/`add` order, and the low scalar slots 4 bytes below native. [Notes](STAGE_SCRIPT.md). |
| `UpdateMenuPage0A` `0x43E790` | 2,448/2,448, 1,016 differ; promising after the alignment fix. |
| `SpawnBulletFromRecord` `0x408F20` | 2,004/2,004, 928 differ: prologue ESI push against shrink-wrapping, manager load order. [Notes](BULLET.md). |
| `InitializeSecondarySpellStage` `0x40C650` | 1,808/1,808, 164 differ: first follower publication and position routing. [Notes](SECONDARY_SPELL_STAGE.md). |

Close to exact and smaller: `UpdateMenuPage01` (2 bytes, argument-move order
before `SelectMenuItem`), `UpdateBulletRecord` (42, operand order of the y/z
adds), `BuildBillboardAnimationVmQuad` (78, stack slots).

## Private material on this machine

`.analysis/` (ignored) keeps reviews, dumps and small helpers that are not part
of the repository contract: `quad_lib.py` (score source variants),
`instr.py`, `sdiff.py`, `block.py`, `chunks.py`, `calls.py`, `callers.py`,
`pages.py` (parameter passing of menu pages), `ctxtry.py` and `conv.py` (add or
drop support TUs temporarily), `refrontier.py` (re-record a residual),
`bullet/ctx3.py` (side-by-side disassembly) and `bullet/callee.py`.
Storage and restore notes are in [ARTIFACTS.md](ARTIFACTS.md).
