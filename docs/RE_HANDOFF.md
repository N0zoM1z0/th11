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

## Continue with `ExecuteAnimationVm` (`0x44B4B0`)

The native owner is **12,056 bytes**, including its 104-entry table. The current
cold primary/wide candidates are **11,976 / 11,540 bytes**, neither exact.
At `554ec0a5`, both 49-byte axis flips (61/62) match in both links. The primary
also preserves 67/83/84/101 and the 32-byte X scale update; the wide 67 cursor
reload remains one byte short. All **42 affected exact units** passed. Both
complete cold owners reproduce their warm controls, including all 415 field
roles and all 104 selectors. The cold context was
`$HOME/th11-animation-axis-aggregate-cold`. See
`resume/anm-axis-aggregate-{canonical,cold,cold-owner-audit,cold-windows}.log`.
The current cold primary keeps that extent and now calls the 389-byte sprite
binder directly in 3/102; only two of its 415 fields change. All 91 affected
exact units passed, with the three path-salted leaves rerun at the canonical
path. See `.analysis/anm-resume/binder-cold*.log`.

### Next: keep the matching math exits while recovering RNG and update order

Start from `child-subset-96-only` under `.analysis/anm-resume/trials/`.
The 12,056-byte owner has all 104 native selector offsets, 415 decoded
fields and 15 destination calls. Opcodes 17/27/45/46 match in full, including
the three shared entries. The complete-owner diagnostic has 142 differing
code bytes and no table differences. See [the composed child and update
windows](ANIMATION_EXECUTION.md#child-argument-lifetimes-cut-the-remaining-owner-differences-to-142).

- Preserve 41's independent 138-byte scope. The current text RNG receiver
  moves four bytes early and leaves result home `+0x14` instead of `+0x10`.
  Transferring the earlier exact 41 source folds its output into 46 and
  truncates it to 103 bytes. Four spill bytes remain in 29. Use
  `transfer-compose-axis-math-local-rng-receiver-aggregate-axis` for their
  jointly matching windows.
- The full update has eight reversed X-translation operand bytes left.
  The ring/seam/arc/timer setup and exits match, and the two strip bodies
  retain 20/27 differences. The signed layer snapshots give 92 and 96 just
  two register differences each. Keep `seam-role-vm-render-view` as the
  separate 1,333-byte update control.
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
| `ExecuteSecondaryActorInstruction` (`0x412E30`) | 16,556 bytes, 156 strict differences. Rebuild the dispatcher family from `$HOME/th11-dispatch-beam-y-cold` before using it as `DISPATCH_SUPPORT_BASE`. In `0x133`, keep the exact vector reset and recover the caller's ESI lifetime. [Compiler trace](KNOWLEDGE_BASE.md#case-133-keeps-its-reset-argument-in-eax-instead-of-preserving-it-in-esi). |
| `UpdateSecondaryActorState` (`0x411750`) | 4,151/4,230 bytes. The 4,208-byte mesh probe recovers falloff homes and guarded radius square. Resolve damage reloads and mesh scheduling next. [Notes](SECONDARY_ACTOR_STATE.md#put-the-zero-flash-count-first). |
| `InitializeSecondarySpellStage` (`0x40C650`) | 1,808 bytes, 308 strict differences after 101 fields. Keep the free binder and recover the early publication schedule. [Notes](SECONDARY_SPELL_STAGE.md#discard-the-late-animation-result); cold base `$HOME/th11-spell-scalar-cold`. |
| `ReadGlobalInt` (`0x416EE0`) | 1,204-byte candidate, 135 paired field roles. The first remote-X master load still uses EAX instead of EDX. [Notes](SECONDARY_GLOBALS.md). |
