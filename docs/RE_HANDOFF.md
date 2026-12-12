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
The committed frontier has 16,560 bytes, with the native ECX receiver, `0x310`
frame, instruction and call totals, primary entry order and 195 selector bytes.
Strict comparison rejects its extent. Same-size probes and independently paired
case windows do not establish full-owner equality.

- `9fa16aa` restored the order of two radial-mode stores in `121/123`. All
  four changed bytes are in those stores. The 25 affected exact units passed
  in 21 contexts. The `121/123` and `12D/12F` windows still differ
  at 14 and 20 stack-operand bytes, respectively.
- `422e9d0` changed only the frontier link. The real effect chain and `/GL`
  marker scanner restore `149`, `1B9`, `14B` and `14C` across 279 bytes with
  16 paired fields. The exact normal-COFF marker unit did not change.
- `73e59b2` explains `1C0`: four direct calls, three branches and one indirect
  call agree. Only native loop alignment is missing. The preceding
  `1AD/1B2` packet duplicates one six-byte X load, moving the loop off its
  native alignment site.

### Decoder setup

The encoded pointer and byte-key state in `156/15C/165/166/167` now precede
the length read in source. The complete cold delta changes only 11 bytes,
placing the length spill after key and step initialization as in native.
The dispatcher remains 16,560 bytes and its strict extent check still fails.
The decoder window is 220 bytes versus 221 native. Evidence:
`.analysis/gpt-6.2-sol-dispatch/spell28-applied-{cold,delta,strict,fields,affected}.log`.
Cold replay passed all 25 affected exact units in 21 contexts.

### Next work

1. Check `packet29-serial-probes.log` in the same private directory. The
   queued probes vary the packet position lifetime, split XY publication at
   the branch join, and test `100`'s indexed payload lifetime. They run one
   at a time after the affected replay and leave the canonical source alone.
   Review the whole dispatcher delta before adopting a result. The six-byte
   excess in `1AD/1B2` and five missing alignment bytes in `1C0` also explain
   the four-byte owner extent gap; see the
   [dispatcher evidence](SECONDARY_HOST_DISPATCH.md).
2. Keep working on this owner. The remaining large gaps include `100`'s
   EDI/ESI lifetime and X spill, `133`'s offset register, the coupled tween
   stack slots, `114`'s emitter staging and x87 packet operand order. The
   `tween26-*`, `spawn28-*` and `emitter27-*` controls did not preserve the
   good windows. Their sources and logs are in `.analysis/gpt-6.2-sol-dispatch/`.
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
