# TH11 reconstruction handoff

Start with [AGENTS.md](../AGENTS.md), [the workflow](RE_WORKFLOW.md) and
[the Oracles](ORACLES.md). Use the original Japanese v1.00a
`resources/th11.exe`, pinned VC9 RTM 21022, and direct `scripts/ghidra.py`.
Serialize Wine/compiler and Ghidra jobs. Replay only exact units affected by a
source change. For exact status, use [generated progress](PROGRESS.md) and
`config/{functions,matches}.csv`, not diagnostic byte-window counts.

`src/SecondaryScript.cpp` contains a separate uncommitted reader experiment.
Preserve it; use the committed reader in exact comparisons. Private logs
cited as `resume/...` are under `.analysis/gpt-6.2-sol-boss190/`. During the
pause, generated binaries were removed from both this checkout and the cold
snapshots named below. Those paths identify the historical contexts; rebuild
only the family you need. See [ARTIFACTS](ARTIFACTS.md) for the retained private
inputs and how to restore them.

## Current owner: `ExecuteSecondaryActorInstruction` (`0x412E30`)

The cold and warm dispatcher agree at 128 strict differences across all
16,556 bytes, 195 native selectors and 770 replayed fields. The `156` group
now sets its counter's active bit before loading the value, restoring nine
bytes without moving any fields. The measured frontier has 108 masked
differences. All 27 affected exact units passed cold replay in
`$HOME/th11-dispatch-spell-counter-cold`. See `.analysis/dispatch-child/CONTINUE.md`
and [the counter change](KNOWLEDGE_BASE.md#read-the-spell-counter-value-from-the-actor-after-setting-its-active-bit).

`133` accounts for 77 of the remaining bytes. Keep the exact 27-byte vector
reset and find a caller lifetime that holds its destination in ESI across
the call. The line/flagged projection now reaches 124 differences in the
cold primary, with `19C`, `19D` and `1AC` matching together; its scoped replay
is in progress. The 116-byte unflagged diagnostic still regresses the Y add
in `128`.

## Animation VM checkpoint: `ExecuteAnimationVm` (`0x44B4B0`)

The native owner and maintained cold primary are both **12,056 bytes**,
including the 104-entry table. The maintained build reproduces the warm
RNG donor over the complete extent and all 415 field roles; its selector
positions still differ from native. Opcode 41 has the native extent and
branches, with two text-bound spill differences. All 42 affected exact
units passed, three at the canonical path. See [the maintained RNG change](ANIMATION_EXECUTION.md#the-maintained-rng-arm-reaches-its-native-138-bytes)
and `.analysis/anm-resume/rng-cold*.log`.

### Next: keep the matching math exits while recovering RNG and update order

Start from `pair-compose-ring-first-base-other-x-direct` under
`.analysis/anm-resume/trials/`. The 12,056-byte owner has all 104 native
selector offsets, 415 decoded fields and 15 destination calls. Opcodes
17/27/29/45/46 and 95 match in full. The complete-owner diagnostic has
68 differing code bytes and no table differences. See [the composed
render windows](ANIMATION_EXECUTION.md#writing-out-the-ring-loop-leaves-one-reversed-strip-addition).

- Preserve 41's independent 138-byte scope and both input roundings. The
  scene bound and the final result spill at `+0x14` instead of `+0x10`.
  A separate result local can fold 41's destination into 46.
- The full 1,212-byte update and ring/seam/arc/timer setup and exits match.
  The arc strip matches all 450 bytes. The ring has just the reversed Z
  displacement add (nine bytes). The signed layer snapshots leave 92 and
  96 two register differences each.
- `StepAnimationIntScalarTween` now has the native 332-byte extent and
  complete Hermite arm; five register bytes remain around the factor call.
  All 45 affected exact units passed. The 768-byte integer vector tween
  still differs by 21 bytes in its first conversion schedule. Keep both the
  real caller and the constructed-return control. [Tween evidence](ANIMATION_TWEEN_DISPATCH.md#a-progress-reference-recovers-the-integer-hermite-block).
- Whole-expression controls can lose calls in final `FgDoLateFlowOpts`.
  The explicit modulo destination selection keeps the native variable
  trampoline and literal-store order. See [the late-flow trace](ANIMATION_EXECUTION.md#vc9-folds-the-modulo-and-trigonometric-exits-into-the-rng-arm-late).

### Keep these complementary controls

| Control | What to preserve |
| --- | --- |
| `seam-role-vm-render-view` | Keeps all 415 fields and 15 destination calls. The 1,333-byte update, 62-byte seam, 142-byte arc setup and 143-byte timer tail match at native offsets. Keep `bind-direct-math-strip` for the tighter 28/20 strip operands. [Composed evidence](ANIMATION_EXECUTION.md#the-native-1333-byte-update-composes-with-the-math-windows-and-render-exits). |
| `event-restore-publish-th10-order-phase-once-render` | Exact event arms 63/81, 139-byte pause/X window and 1,333-byte update through ring setup. The owner is 12 bytes long. |
| `translation-join-original-reset` | Exact 1,212-byte update with 24 fields and 35 branch roles. Keeps the fan fix, but 83 reverses its X/Z clears. Reverse-chain and paired clears fix 83 and bring back the eight Y-translation add differences. Both UV-wrap products match. |
| `retained-renderer-lookup-axis-independent-aggregate-masked-reference` | The real renderer caller restores the 21-byte clear and 79-byte lookup without changing the normalized VM, including the child-arm schedules. Keep the actual caller while investigating the separate layer register differences. |

See [animation evidence](ANIMATION_EXECUTION.md) for the compiler and target
traces. The maintained primary's 93/94 still spill at `+0x14` rather than
`+0x10` (two bytes each); 56 and 59 retain 37 and ten differences in their
315/279-byte windows. Keep the real tween callees bound; the private
constructed-return graph is not the maintained ABI.

## Other difficult owners

| Owner | Next useful work |
| --- | --- |
| `UpdateSecondaryActorState` (`0x411750`) | 4,151/4,230 bytes. The 4,208-byte mesh probe recovers falloff homes and guarded radius square. Resolve damage reloads and mesh scheduling next. [Notes](SECONDARY_ACTOR_STATE.md#put-the-zero-flash-count-first). |
| `InitializeSecondarySpellStage` (`0x40C650`) | 1,808 bytes, 301 strict differences after 101 fields. Cold narrow and wide agree; all eight affected exact units passed. Next: recover the follower result setup and publication. [Notes](SECONDARY_SPELL_STAGE.md#keep-the-destination-returned-by-the-record-name-copy). |
| `ReadGlobalInt` (`0x416EE0`) | 1,204-byte candidate, 135 paired field roles. The first remote-X master load still uses EAX instead of EDX. [Notes](SECONDARY_GLOBALS.md). |
