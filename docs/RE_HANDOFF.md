# TH11 reconstruction handoff

Start with [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md) and
[Oracles](ORACLES.md). [PROGRESS](PROGRESS.md) is generated from the ledgers;
this project is not yet byte-exact. Use only the original Japanese 1.00a
`resources/th11.exe`, pinned VC9 RTM 21022, and direct `scripts/ghidra.py`.
Keep compilation and Ghidra jobs serialized. See [ARTIFACTS](ARTIFACTS.md) for
private evidence and restore commands.

## Active owner: `ExecuteSecondaryActorInstruction` (`0x412E30`)

`src/SecondaryActorInstructions.cpp` and `src/SecondaryActorInstructionCases.inc`
cover all 154 handled opcodes. The target owner has 16,556 bytes (15,780 code
and 776 dispatch data), 4,003 instructions, 467 calls and 135 ordered entries.
The cold frontier now matches that extent and retains the native ECX receiver,
`0x310` frame, instruction and call totals, entry order and 195 selector bytes.
The strict comparator passes the extent/owner gate but rejects the undeclared
fields. Case operands and field offsets still differ.

- `9fa16aa` restored the order of two radial-mode stores in `121/123`. All
  four changed bytes are in those stores. The 25 affected exact units passed
  in 21 contexts. The `121/123` and `12D/12F` windows still differ
  at 14 and 20 stack-operand bytes, respectively.
- `422e9d0` changed only the frontier link. The real effect chain and `/GL`
  marker scanner restore `149`, `1B9`, `14B` and `14C` across 279 bytes with
  16 paired fields. The exact normal-COFF marker unit did not change.
- `dbcf6c2` stages the encoded pointer and byte-key state before the length
  read. The decoder is still 220 bytes versus 221 native.
- The unflagged beam now keeps one X input across the elevation test.
  `1AD/1B2` is 510 bytes, with X loaded too early and two Y operand bytes
  still different. `1C0` recovers its five alignment bytes without a source
  change. Its full 75-byte window agrees after pairing four calls and four
  branches. The new cold owner also removes the three obsolete end-padding
  bytes. All 25 affected exact units passed in 21 cold contexts. See
  `dispatch31-packet-cold-reviewed.txt`, `dispatch31-cold-delta.log` and
  `dispatch31-cold-affected.log` in `.analysis/gpt-6.2-sol-dispatch/`.

### Next work

1. Resolve `190`'s stride-to-address lowering. Its extra byte shifts
   nearly all subsequent entries through `153`: 110 of 126 displaced fields
   have matching type and case-relative offset once the entry shift is
   accounted for. See the [dispatcher evidence](SECONDARY_HOST_DISPATCH.md).
2. Preserve the recovered `1C0` window while fixing `1AD/1B2`'s X/Y order.
   Branch-local X, predicate and emitter-result follow-ups are in the
   `dispatch32-*` private probes. Other hard gaps are `100`'s EDI/ESI and X
   spill, the coupled tween homes, `133`'s offset register and `114`'s emitter
   staging.
3. Separate direct helper questions from caller proof. The actor factory is
   613/621 bytes; the 389-byte mesh trial still has 12 register-operand
   differences; the wide spell initializer is 1,828/1,808; the animation
   binder is 191/204. See [actor creation](SECONDARY_ACTOR.md),
   [mesh](STAGE_MESH.md), [spell stage](SECONDARY_SPELL_STAGE.md), and
   [animation binder](RUNTIME_SURFACES.md). None is a strict match.

Build and compare the full dispatcher contribution with:

```bash
scripts/repo-python scripts/build-match-unit.py --unit execute-secondary-actor-instruction-frontier
scripts/repo-python scripts/compare-linked-function.py --unit execute-secondary-actor-instruction-frontier
```

The build writes `build/match-linked/ExecuteSecondaryActorInstructionFrontier/`.
Replay only changed exact closures. The accepted scope requires cold receipts,
complete primary PDB ownership, all field bindings and zero byte differences.

## Earlier work

The previous handoff is recoverable with `git show 73e59b2:docs/RE_HANDOFF.md`.
Use [ASCII drawing](ASCII_DRAWING.md), [animation execution](ANIMATION_EXECUTION.md),
and the [knowledge index](KNOWLEDGE_BASE.md) for the earlier frontiers and
compiler investigations; their old worktree instructions no longer apply.
