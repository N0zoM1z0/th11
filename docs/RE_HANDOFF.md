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

### Worktree at handoff

The only uncommitted source change stages the encoded pointer and decoder key
before reading the length in `156/15C/165/166/167`. The cold delta changes only
11 bytes in the setup, placing the length spill after the key/step setup as in
native. The dispatcher is still 16,560 bytes; the decoder window is 220 bytes
versus 221 native. A length copy gave the same local gain but changed other
packet arms and was rejected.

The scoped replay was started before handoff. Inspect
`.analysis/gpt-6.2-sol-dispatch/spell28-applied-affected.{log,exit}` and
`spell28-applied-{cold,delta,strict,fields}.log` in the same directory. The
cold build and full candidate-to-candidate delta check passed, and the
field scan is diagnostic. Strict comparison still rejects the extent. Wait
for the 25 affected exact units in 21 contexts before committing the source
change. Do not restart an active run. If the worktree diff is absent, check
whether the change already landed before applying the local patch at
`.analysis/handoff-drafts/secondary-dispatch-decoder-setup.patch`.

### Next work

1. After that replay, check the three prepared `packet28-*` private source
   variants. They were not launched. Use `probe-stage-mesh22.py` in the same
   directory with one variant path at a time, under `verify.lock`. They test
   whether eliminating the duplicated X load restores `1C0` loop placement
   while preserving `191`, ranked readers and both laser packets. See the
   [dispatcher evidence](SECONDARY_HOST_DISPATCH.md) and the
   `packet28-loop-placement.txt` / `packet28-effect-prefix.txt` reviews.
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
