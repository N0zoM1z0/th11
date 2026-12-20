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

### Next: close the shared math exits before composing render fixes

Start from `transfer-compose-axis-math-local-rng-receiver-aggregate-axis`
under `.analysis/anm-resume/trials/`. It keeps 12,056 bytes, 415 fields and all
15 destination calls, with full window matches for 29/41 as well as 27/45.
Its 17/46 are 112/93 bytes versus native 114/93. 27 and 45 enter `46+0x29`;
17 must enter `46+0x38` with EDI, not EAX. `compose-shared-right` has the
same 29/41 matches with the old 109/96-byte 17/46 layout. See
[the comparison and RNG evidence](ANIMATION_EXECUTION.md#the-compare-and-rng-arms-now-replay-together).
Keep `seam-role-vm-render-view` as the whole-owner layout control (97 native
selectors). Its 112/95 split restores the 1,333-byte update and the later
render setup and exits at native offsets. Check both math layouts and the
render windows together.

- `axis-math-local-rng-receiver-aggregate-axis` keeps three calls in 46, but
  gives 112/142/93 bytes in 17/41/46. `math-natural-suffix-separate-mod-output`
  matches both 27/45 entrances, keeps 41 at 138 bytes, and leaves only four
  bytes in 46 (reversed ESI/EDI argument setup). It grows 17 to 144 bytes by
  emitting a separate lookup. Keep that as a control, not the main seed.
- The encoded/selected-pointer variants either move the shared lookup into
  41 or grow 46; none recovered the 17 trampoline and the full 46 together.
  Opcode 29 is a useful spill check: the aggregate-axis link swaps its two
  native float homes. See `resume/anm-math-{natural-suffix-audit,natural-suffix-entries,output-pointer-audit,stack-home-coupling}.log`.
- `th10-math-whole-expressions` recovers the 114-byte 17 with its first
  `0x50` bytes matching, but its outgoing paths are reversed and the
  variable edge enters 41. Byte-reproduced VC9 traces locate the 18-to-14
  call reduction in final `FgDoLateFlowOpts`. Keep the 112/93-byte graph as
  the primary math control. See [the late-flow trace](ANIMATION_EXECUTION.md#vc9-folds-the-modulo-and-trigonometric-exits-into-the-rng-arm-late).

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
