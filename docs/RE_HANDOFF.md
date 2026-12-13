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
- `ff70bf0` keeps one X input across the unflagged beam's elevation test.
  `1AD/1B2` is 510 bytes, with X loaded too early and two Y operand bytes
  still different. `1C0` recovers its five alignment bytes without a source
  change. Its full 75-byte window agrees after pairing four calls and four
  branches. The new cold owner also removes the three obsolete end-padding
  bytes. All 25 affected exact units passed in 21 cold contexts. See
  `dispatch31-packet-cold-reviewed.txt`, `dispatch31-cold-delta.log` and
  `dispatch31-cold-affected.log` in `.analysis/gpt-6.2-sol-dispatch/`.

### Arc-damage hook

`1BC` now uses the real two-cell table from `0x4A3D98`: null and
`SampleSecondaryHostArcDamage`. The cold comparison accounts for all 16,556
bytes with unchanged instructions and field roles. All four affected exact
units passed in three contexts. The wide sampler differs in the Z-add operands;
its independent 348-byte unit passed a separate scoped cold replay. See
`dispatch32-arc-table-xrefs.txt`, `dispatch32-cold-arc-*.log` and
`dispatch32-arc-sampler-canonical.log`.

The next table at `0x4A3DA0` is null and `SampleSecondaryHostArcCollision`.
That callback physically returns EAX=0, unlike the current void declaration
of `hook1638`. Resolve the hook type rather than casting the function pointer
into the table. The state-header selector reaches 483 exact units in 218
contexts, so keep that change separate from the update-table checkpoint.

### Spell initialization (`0x40C650`)

The selected source reuses a real four-byte `AnimationVmId` result slot, so
both cold contexts now have the native frame and all eleven factory calls.
The initializer is 1,800 of 1,808 bytes; the complete dispatcher contribution
is unchanged after field/edge comparison. All seven affected exact units
passed in six contexts. The initializer uses the shared ASCII manager,
difficulty and actor master. The master accounts for one slot-zero and 24
file reads. In the latest cold link all 101 field offsets stay fixed and
only the commuted score operands change after replay. The dispatcher is
unchanged; the seven affected exact units passed. See `spell41-cold-*.log`.
Using expired parameters for discarded `0x95`/overlay results reproduces the
native homes but perturbs the prologue or duplicates arms (`spell35-argument-result-homes.log`).

### Integer global reader (`0x416EE0`)

The cold reader has 1,204 bytes and 135 fields. All fields now pair by role,
but 24 offsets and 24 table destinations differ. The first-actor world-X arm
loads the master into EAX instead of EDX, one byte shorter than native; the
following instructions agree after that shift up to the final alignment.
The 1,272-byte virtual float reader is still exact in this context.
The local allocator's EAX→ECX→EDX cursor and the slot load's preassigned
EAX explain this pairing; see `global43-local-registers-observations.txt`
and [global reads](SECONDARY_GLOBALS.md).

### Actor state update (`0x411750`)

The wide cold updater pairs all 67 calls, including the real pair-tween
producer. The mesh copies the pre-reset origin, rereads the center after
reset, and preserves a separate writable displacement. The contribution is
4,125 of 4,230 bytes. Its full dispatcher caller is unchanged after field
and edge replay, and all 25 affected exact units pass in 21 contexts.
See `state62-cold-*.log` and [state update](SECONDARY_ACTOR_STATE.md).

### Next work

1. Resolve `190`'s stride-to-address lowering. Its extra byte shifts
   nearly all subsequent entries through `153`: 110 of 126 displaced fields
   have matching type and case-relative offset once the entry shift is
   accounted for. Direct typed clearing recovers the two-input `LEA` before
   allocation but takes an extra `MOV` into ECX and regresses `191`.
   Indexing the state as an array of records, byte arrays or word arrays
   leaves `190` at 160 bytes and changes other arms. See
   `record33-lea-regprefs-observations.txt` and `record35-array-address.log`.
2. Preserve the recovered `1C0` window while fixing `1AD/1B2`'s X/Y order.
   Branch-local X reinstates the duplicate load. The `dispatch32-*` controls
   on predicate, emitter result and record base did not preserve the good
   windows while improving their target. Other gaps are `100`'s EDI/ESI and
   X spill, the coupled tween homes, `133`'s offset register and `114`'s
   emitter staging.
3. In spell initialization, recover the late factory results in the dead
   duration and index homes, and separate the case-1 and shared-overlay tails.
   See [spell stage](SECONDARY_SPELL_STAGE.md). The actor factory, mesh and
   animation binder remain open: [actor creation](SECONDARY_ACTOR.md),
   [mesh](STAGE_MESH.md), [animation binder](RUNTIME_SURFACES.md).
4. Recover the updater's shared pair/VM result home. Native reuses pre-push
   `ESP+0x30` at all seven sites. The aligned-frame probes alone move too much
   dispatcher code. Keep the real call context and compare the complete body.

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
