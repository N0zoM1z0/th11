# TH11 reconstruction handoff

Last updated 2026-12-26. Goal: byte-exact reconstruction of the whole game,
one function at a time, large and hard functions first.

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

[PROGRESS.md](PROGRESS.md) holds the generated counts for exact functions.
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
- **An unused bottom frame word is alignment padding.** Use a self-recursive
  probe caller and an aligned `ExecuteAnimationVm`; see "The dead bottom frame
  word" in [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md).
- **Look for leaf attributes that leak upward.** A stray
  `__declspec(align(8))` in `PollJoystickButtons` forced stack parameters on
  menu pages; removing it cut hundreds of bytes from five frontiers. See the
  end of [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md).
- **A file-based replay selection can be far wider than the change.** Sources
  such as `StageTween.cpp` are support TUs almost everywhere (960 units). When
  only particular symbols or call sites change, replay the units that own,
  call or share a primary TU with them, and say so in the commit.
- **Never chain a commit after `check | tail`.** The pipe hides a failed
  validation.
- **Never wrap `build-match-unit.py` in `flock .tools/heavy-tool.lock`.** The
  Wine runner takes the same lock and deadlocks.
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
| `RunSecondaryScript` `0x45B860` | 7,093/7,093, **534** differ: stack-slot order, a few store/`lea` orders, prologue push order and how 0/1 are rematerialized after the trace loop. [Notes](SECONDARY_INTERPRETER_CODEGEN.md). |
| `RunSecondaryDialogue` `0x41D380` | 7,008/6,980, 4,012 differ. Call sequence aligned (252 calls); block layout, registers and loop alignment remain. [Notes](SECONDARY_DIALOGUE.md). |
| `UpdateSecondaryHud` `0x41B380` | 4,852/4,716; a shared `-2` constant takes EDI from `self`. [Notes](SECONDARY_HUD.md). |
| `UpdateSecondaryPlayerMovement` `0x430290` / `Controller` `0x431070` | 2,920/2,896 and 2,800/2,888. The controller's region loop uses one induction pointer where native uses two. |
| `LaserLineRectangleClearView::ClearRectangle` `0x426230` | 1,443/1,443, **2** differ: one commutative product in the first offset scale. See "Operand order in the laser clears" in [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md). |

Close to exact and smaller: `InitializeD3DDevice` (13), `DrawMenuPage0F` (3),
`CreateSecondaryHostActor` (23), `DrawMenuPage0B` (63), `DrawStageOverlay` (25),
`BuildBillboardAnimationVmQuad` (78, stack slots only).

## Ideas worth trying next

- **One straight call.** A function whose native prologue is `and esp, -8` needs
  a probe with exactly one call outside a loop. Six functions became exact
  after switching, and then `SampleSecondaryActorDamage`; still open are
  `UpdateRuntimeHintManager`, `UpdateAnimationRenderer`,
  `UpdateOtherAnimationRenderer`, `UpdateItemManager`,
  `ResetSecondaryPlayerEmitters` and `UpdateMenuPage0D`.
- **Borrowed contexts.** Scan existing link outputs for open functions that
  already have the native shape, then reuse that unit's support graph. See
  "Borrowed link contexts" in the knowledge base.
- **Header functions.** If native callers never use the ECX or EDX that a small
  callee preserves, define the callee `inline` in a header. This made page 01
  exact and opened up `UpdateSecondaryActorState`, now exact as well.
- **Member functions.** A `push` before a register-argument `add`/`lea` in
  native suggests the callee is a member. This made `ExecuteStageScript` exact.
- **Declared parameter order** of `/GL` callees decides the order of register
  moves. This made `UpdatePauseMenu` exact.
- **Derived object types** reorder SIB operands of inline copies, and **how a
  callee names its storage** decides whether callers reload globals. Together
  they made both 3.2 KB follow-up pause menus exact.

## Private material on this machine

`.analysis/` (ignored) keeps reviews, dumps and helpers that are not part of the
repository contract.

- `.analysis/helpers/`: `nd.py` (instruction diff with registers and stack
  slots normalized), `slots.py` (native to candidate stack-slot map), `swh.py`
  (run a variant file and count differing hunks), `sbs.py` (side-by-side
  ranges), `od.py` (disassemble the target), `users.py` (units that link a
  source), `rerecord.py`, `affected.py` (units a file selects for replay),
  `shadow.py` (relink with private copies under `.analysis/shadow/`, for trials
  while a replay uses `src/`), `cmpfn.py` (compare one linked function),
  `extra.py` (relink with extra support TUs). `probe-variant.py` takes about 10 s per variant, so
  per-site sweeps are cheap.
- Top level: `quad_lib.py` (score source variants), `instr.py`, `sdiff.py`,
  `block.py`, `chunks.py`, `calls.py`, `callers.py`, `pages.py` (parameter
  passing of menu pages), `ctxtry.py` and `conv.py` (add or drop support TUs
  temporarily), `refrontier.py`, `bullet/ctx3.py` and `bullet/callee.py`.

- Also in `helpers/`: `ipa.py` (which callers use the scratch registers a callee
  preserves), `vr.py` (variant sweep with an object cache), `mkexact.sh` (cold
  build, compare and record a finished unit), `replay.sh` (cold build a context
  and compare the named units).

Earlier experiment folders are archived; see [ARTIFACTS.md](ARTIFACTS.md).
