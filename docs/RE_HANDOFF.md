# TH11 reconstruction handoff

Follow [AGENTS](../AGENTS.md), the [workflow](RE_WORKFLOW.md), and the
[Oracles](ORACLES.md). Use the original Japanese 1.00a `resources/th11.exe`,
VC9 RTM 21022, and direct `scripts/ghidra.py`. Serialize compiler and analyzer
jobs. Use [generated progress](PROGRESS.md) and `config/{functions,matches}.csv`
for exact status, not byte-window counts in these notes. Private caches and
selective restoration are documented in [ARTIFACTS](ARTIFACTS.md).

The dirty `src/SecondaryScript.cpp` is a separate reader experiment. Keep it
intact. Exact comparisons that compile that reader must use the committed
version. Private probe scripts and logs cited as `resume/...` below are under
`.analysis/gpt-6.2-sol-boss190/`; they are not in Git.

## Animation VM (`0x44B4B0`)

The opcode 56/59 changes preserve the surrounding instruction and field roles
in the maintained primary and wide graphs. The cold primary is **11,976 bytes
vs. 12,056 native**. Opcode 56 has 37 remaining differences in its 315-byte arm;
opcode 59 has ten stack-operand differences in 279 bytes. See the [opcode 56
comparison](ANIMATION_EXECUTION.md#assign-the-two-opcode-56-control-vectors-directly)
and [opcode 59 comparison](ANIMATION_EXECUTION.md#name-the-strip-base-to-preserve-both-loops-when-restoring-opcode-59).

- All 42 affected exact units passed for opcode 59: 39 in
  `$HOME/th11-animation-tween59-cold` and the three anonymous-namespace helpers
  in the canonical checkout. The two interpreter frontiers still fail the
  native extent check. See `resume/anm-tween59-{cold,cold-primary-window,canonical-namespace}.log`.
- The private 12,004-byte [constructed-return graph](ANIMATION_EXECUTION.md#the-native-frame-and-cursor-spill-can-coexist-in-the-primary-graph)
  combines frame `0xCC`, cursor `[esp+0x18]`, and 20/104 native selector offsets.
  Its best stage tween still differs at `+0x155/+0x158`; the maintained
  883-byte stage tween is exact. Don't trade an exact callee for a better caller.
  The private [opcode 41 arm](ANIMATION_EXECUTION.md#the-opcode-41-text-branch-needs-the-same-float-home-as-the-scene-branch)
  still has two text-rounding operands left. The pause block is still misplaced.
  For the frame work, compare actual homes after removing outgoing argument
  space; `resume/anm-strip-frame-slots-verified.txt` shows native `v`, not
  `angle`, reusing the cursor's `+0x18` slot.
- Rebase the cleanup/jump-tail layout experiment on the maintained opcode 59
  graph. The private `anm-layout-return.py` accepts
  `ANM_LAYOUT_GRAPH=rotation-tween59-shared-strip-named-base` and
  `ANM_LAYOUT_TAG_SUFFIX=-maintained59`; compare `cleanup-th10-first` and
  `jump-tail-in-39-cleanup-first`. The optional warm experiments were stopped
  before launch for handoff; their scripts are available, not their results.

## Actor dispatcher (`0x412E30`)

Maintained: **133 masked / 156 strict differences**, 16,556 bytes. The
relative-Y change repairs `+0x346C` and `+0x3472` without moving any of the 195
selectors or 770 fields. All 27 affected exact units passed in 23 contexts.
Use `DISPATCH_SUPPORT_BASE=$HOME/th11-dispatch-beam-y-cold/build/match-linked/ExecuteSecondaryActorInstructionFrontier`.
See `resume/dispatch-beam-y-cold.log`.

- **`0x133`:** Native keeps the offset in ESI across the 27-byte vector reset.
  An EAX-clobbering copy loop restores the caller lifetime but breaks the exact
  reset. Keep the exact leaf and investigate the caller's lifetime or compiler
  scratch-mask inference. [Register trace](KNOWLEDGE_BASE.md#case-133-keeps-its-reset-argument-in-eax-instead-of-preserving-it-in-esi).
- **`0x114`/`0x128`:** Keep the file-first snapshot in `0x114` until the script
  register is resolved. C2's factor keys control the Y-add in `0x128`; recheck
  the complete owner after changing nearby reader or field expressions.
- The `0x1AD`/`0x1B2` install probe replays a 510-byte, 15-field window. The
  private 195-selector composition regresses to 217 strict differences.
  Don't promote it from the selector count alone.
  [Install and branch-head evidence](KNOWLEDGE_BASE.md#unflagged-beam-get-the-same-leading-x-load-in-both-branches).

## Other open owners

| Owner | Next useful work |
| --- | --- |
| `UpdateSecondaryActorState` (`0x411750`) | 4,151/4,230 bytes. The 4,208-byte mesh probe recovers falloff homes and guarded radius square. Resolve damage reloads and mesh scheduling before adopting the flash or word-ID changes. [Notes](SECONDARY_ACTOR_STATE.md#put-the-zero-flash-count-first). |
| `InitializeSecondarySpellStage` (`0x40C650`) | 1,808 bytes, 308 strict differences after 101 fields. The private member-binder graph reaches 252 strict but changes callers. Keep the free binder and recover the early publication schedule first. [Evidence](SECONDARY_SPELL_STAGE.md#discard-the-late-animation-result); cold base `$HOME/th11-spell-scalar-cold`. |
| `ReadGlobalInt` (`0x416EE0`) | 1,204-byte candidate, 135 paired field roles. The first remote-X master load still uses EAX instead of EDX. [Notes](SECONDARY_GLOBALS.md). |
| `ReadSecondaryIntArgument` (`0x45D4B0`) | 146-byte draft, two differences at the stack decrement (`add esi,-4` vs. native `sub esi,4`). Keep the exact float reader and the underflow behavior. [Script notes](SECONDARY_SCRIPT.md). |
