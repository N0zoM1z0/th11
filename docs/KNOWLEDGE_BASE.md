# TH11 working knowledge

Use [RE_HANDOFF](RE_HANDOFF.md) for the next action and [PROGRESS](PROGRESS.md)
for generated ledger counts. Topic notes below retain the target findings,
compiler observations and useful failed approaches.

## Evidence and recovery

- Only original Japanese TH11v1.00a, SHA256
  `2978b17f6184d100d249d4311348dd30c5c32ec75c014b667a525b797d3d8813`.
- TH11-local PE/Rich evidence selects VC9 RTM21022/SDK6.0A. TH10/VC7.1 bytes or
  compiler choices do not establish TH11 facts. Original TU partition is open.
- Use direct `scripts/ghidra.py`; preserve full code, layout, tables and late
  blocks. Ghidra bounding spans and sparse bodies are not reviewed extents.
- Source presence, diagnostic equality, canonical exactness and runtime/product
  closure are separate. A support function replaying zero adds no exact credit.
- /GL stays with established owners. Public primary-TU acceptance requires cold
  receipts, full PE/MAP/PDB contribution identity, exhaustive fields and zero
  complete differences. Do not encode private registers or add inert storage.
- Rebuild affected exact contexts through `config/match-units.toml`. `build/` is
  disposable, and older build paths named in these notes no longer exist;
  [ARTIFACTS](ARTIFACTS.md) says where earlier experiment files are archived.
- **Updated 2026-11-17:** linked field replay authenticates
  `eh_static = true` for the owner-named compiler CIL EH handler.
  The spell-stage factory (206 B), spell-stage destructor (317 B),
  and HUD constructor/factory (208/150 B) have separate exact
  function-body proofs. The EH handler code is independently owned
  and is **not** made exact by an accepted address field. Historical
  notes below saying EH acceptance was still unimplemented describe
  earlier tool revisions; see [LINKED_ORACLE](LINKED_ORACLE.md).

## A masked frontier match still needs every field reviewed (2026-12-14)

Masking link fields hides which symbol a field binds. `ResumePauseMenu`
(42C880) matched all 72 masked bytes while it passed `""` instead of the
native `"UnPause"` literal at 494268; only the field list showed it. The
private-data lane closes a related gap. VC9 `/GL` gives function-local
statics and their guards no public or static MAP symbol, so `0x4208B0`
could not bind them before. PDB section contributions prove the storage
belongs to the primary object, and one shared delta proves its layout.
`ReadAnimationInteger` (44B2A0) was recorded as blocked by its trailing
selector bytes. The bounded tail-selector decoder now covers them, and the
owner is exact. Re-check old "Oracle cannot" notes against the current
comparator. See [workflow](RE_WORKFLOW.md#backlog-and-frontier-triage) and
[LINKED_ORACLE](LINKED_ORACLE.md).

## An explicitly reused VM ID restores the spell initializer's local frame (2026-12-12)

With TH11's VC9 RTM `/O2 /Ob1 /EHsc /GL`, placement initialization can elide
`CreateAnimationVmId` into caller-owned storage where assigning its return
still creates a distinct temporary. Pointer placement through `<new>` added
exception handling in the spell initializer. A typed placement overload with
no matching deallocation function keeps the four-byte slot without adding an
exception frame. The factory still has its real by-value ABI and all eleven
physical calls. Separate scoped placement objects instead use `0x14` bytes.
See [spell initialization](SECONDARY_SPELL_STAGE.md#real-initialization-callees-restore-the-name-abi-and-record-accesses)
and `spell33-{return-slots,typed-placement,named-slot}.log` in
`.analysis/gpt-6.2-sol-dispatch/`.

## Dispatcher ellipse selection and temporary lifetimes (2026-12-12)

In TH11 `412E30`, the `12D/12F` branch independently compares opcode `12D`
four times: motion, angular tween, radial tween and ellipse tween. In the
current VC9 RTM `/GL` context, replacing the final inverted `12F` test with
the native `12D` test retains all four selections and recovers its immediate
and branch direction. The owner remains 16,532 bytes, with 4,016 instructions,
467 calls and frame `310`; the complete function is still nonexact.

Keep separate fallback-result scalars before constructing each target vector.
Assigning the X fallbacks back into angle/radius/tilt changes native `FCOM`
and explicit pops into `FCOMP/FCOMPP`, reducing the frame to `308`. Updating
all six arguments also changes the x87 sequence. Changing the entry opcode
local to a 32-bit integer reduces four instructions elsewhere but changes
the saved opcode to a signed value; it does not restore the native entry.
These smaller candidates were rejected.

The native entry saves self at `ESP+1C`; the current candidate has no self
home and keeps EBX live through the tween resets. In `12D/12F`, native uses
EBX for mode and reloads self before updating position; the candidate spills
mode and preserves self. Resolve these lifetimes together with the real
factory and motion-recomposition ABIs. Evidence: direct Ghidra query
`.analysis/gpt-6.1-sol-20261212-ellipse-native.txt`, target/current disassembly
`.analysis/current-12d-resume-20261212.txt`, and bounded compiler controls in
`.analysis/gpt-6.1-sol-20261212-tweens/` (`trials.log`, `dispatch-type.log`).

## Bounded-angle branches and the actor-factory ABI (2026-12-12)

In dispatcher cases `124/125`, use independent motion and tween pointer
selections. Lay out each lower-bound test with `world.position` on the
left of a strict `<`, then test the upper bound in an `else if`. VC9 RTM
`/GL` emits the native `FSUB ST(2)` and `TEST AH,41` for both axes. The
separate X branches also reproduce the two float roundings before the
shared `NormalizeAngle` call. This grows the case interval from 442 to
451 bytes with the same 123 instruction mnemonics in order; reader staging
and stack slots still differ. An explicit jump to the normalization join
instead merges the arithmetic too early and emits 437 bytes.

The current dispatcher family contains all seven native callers of
`4108F0`. It also emits the unused out-of-line `SpawnActor` inline helper.
Replacing the two uses with direct calls does not restore EBX/RET4;
neither does making the factory eligible for inlining. Reintroducing the
historical state reference in the current family still emits RET8 and
grows the factory from 621 to 629 bytes. The linked bullet caller keeps
its loop cursor in EBX across
the call; the original keeps it in EBP, leaving EBX available for the
request. Match the real caller lifetimes and callee together rather than
altering the ABI declaration.

The baseline and target agree on all 135 selector groups. Ten group
positions differ: four each in normal and mirrored spawn, and the two
count cases `1A9/1AA`. Reversing spawn source order alone restores those
positions but moves the trailing value readers into `101/105`; duplicating
the tails instead adds calls. Keep the original call ownership while
working on physical order. Evidence: `.analysis/gpt-6.2-sol-dispatch/`
(`124-world-first/cases.txt`, `factory-ghidra.txt`, `factory-callers.txt`,
`probes*.log`).

## The dispatcher reloads the exposed rank field after the first store (2026-12-12)

The state layout at `4A56E0` exposes the address of the field at `4A5744`.
The VC9 `/GL` probe had exposed only its replay name, `g_ReplayStageFlags`.
Exposing the dispatcher's `g_SecondaryControllerGauge` name as well prevents
C2 from reusing the first load across the first record-field store. `1A8`
then recovers both `FILD` loads and the native x87 arithmetic sequence;
`1AB` recovers the second integer load and keeps the fourth operand in ECX.
Their complete case intervals now have the native 203/171 bytes and 54/46
instruction mnemonics in order. Stack homes and the first case's VM-reader
staging still differ. The changed code uses ordinary arithmetic; no volatile
loads or artificial barriers are needed. Evidence:
`.analysis/gpt-6.2-sol-dispatch/rank-native-ghidra.txt` and
`bounds-and-rank-diagnostic.txt`.

The same link's 195 selector bytes are identical to the native dispatcher,
and all 135 primary table cells select the same opcode groups. Both nested
tables also preserve their target spacing. The pointer values still depend on
recovering the code layout, including the ten misplaced groups noted above.
Evidence: `.analysis/gpt-6.2-sol-dispatch/bounds-and-rank-table.txt`.

## Explicit alignments can disable EBX parameter passing throughout a VC9 link (2026-12-12)

In the dispatcher family, both `4108F0` and `459670` reach C2's
`MdmFlexParams` with their incoming values already staged in EBX. They
are eligible for private register arguments. The pass nevertheless rejects
EBX: `CgBottomUpOrder` sets the link-wide `FHasMustAlign` flag for the
explicitly aligned locals in the motion quantizer, bullet-to-actor callback,
and script atan2 helper. The EBX reservation comes from this flag, not from
`MdmWillUseEbxConservative` or `noinline`. A read-only trace produced the
same owner bytes as the ordinary link. Evidence: `.analysis/gpt-6.2-sol-dispatch/`
(`flex-observations.txt`, `flex-align-writers.log`, `c2-must-align-writers.txt`).

Leaving any one of those explicit alignments in the LTCG inputs keeps the
stack arguments. A control with all three alignment annotations removed
recovers EBX/RET4 at the factory and EBX/RET at motion recomposition.
It also exposes why `111` needs to jump back to the shared `115` angle
publication: without the jump this context duplicates a float reader.
Removing the alignments from the actual owners is not the fix; the native
quantizer and atan2 frames are aligned, and those owners already have
independent exact proofs.

A second control links the real aligned quantizer and atan2 as normal-COFF
support, leaves both primary proofs `/GL`, and uses ordinary packet storage
in the `/GL` bullet callback. With the shared angle jump the dispatcher has
the native 4,003 instructions and all 467 calls. `12A/12B` restores the EDI
motion pointer and the self reload after the EBX call. `12A/12B`, `12C/12E`,
and `12D/12F` now match the native 128/369/790-byte intervals and their
mnemonic sequences; their operands and stack homes still differ. The
whole dispatcher has a 0x308 frame and is 36 bytes short. Quantization's
nested receiver is on the stack rather than native ESI, so keep this as
a diagnostic family while resolving those differences.
Evidence: `independent-aligned-support/cases.txt` and
`independent-aligned-entry.txt` in the same private directory.

## The actor factory assigns zero and one to different registers

With the native EBX request and `RET4` restored, `4108F0` is 613 of
621 bytes. After the packet copy, native keeps zero in EDI and one in ESI;
VC9 assigns the constants the other way round in the current link. In the
nonempty list path, the native `next` pointer replaces ESI, so native
reloads one with `MOV ESI,1` before the two counter updates. The candidate
still has one in EDI. That five-byte instruction accounts for the entire
code-size gap (545 versus 540 bytes); native also has three alignment
bytes before the five jump cells. The cell order and all 53 selector
bytes agree. The current work is to recover the constant lifetimes,
not to add padding or change the render switch.

Using the real timer's `SetFrame`, giving the render fields a typed
view, and copying the packet with `memcpy` leave this allocation intact.
See `factory25-tail-size-proof.txt`, `factory-ghidra.txt`, and
`factory13-publish-controls.log` in `.analysis/gpt-6.2-sol-dispatch/`.

A read-only trace follows both immediates through `GrgRewriteImmedAsReg`:
when the one reaches register selection, EDI is its only candidate.
Capturing the next node in the branch, using a common return, and moving
this factory into the dispatcher's or constructor's TU do not change
that assignment. Publishing the timer flag first reaches 621 bytes by
splitting the zero into two definitions, not by recovering the native
list tail. See `factory21-immediates-observations.txt`,
`factory21-{list-exit,timer-initialization}.log`, and `factory22-partition.log`
in the same evidence directory.

## The `111` emitter case shares its angle read with `115` (2026-12-12)

In the real dispatcher family, an explicit jump to the `115` angle update
places the shared reader in `111` instead. Writing the publication in both
cases and passing each captured manager's current VM to the float reader lets
VC9 fold it back into `115`, as the native image does. Capture the world
position separately in each factory branch: this restores the duplicate LEA
without inserting extra work on either path.

The `bind-angle-per-arm-world` trial in `.analysis/gpt-6.2-sol-dispatch/`
matches `111`'s 60 instruction mnemonics. Its two hidden result addresses use
`ESP+0x7C` and `ESP+0x78` at their call sites rather than native `0x84` and
`0x88`. This accounts for the entire six-byte size gap in that case, but the
remaining stack offsets, operands and whole-dispatcher layout still differ.

## Shared spawn tails can keep the native switch order (2026-12-12)

In `spawn-both-native-duplicated`, write the `100/101` and `104/105`
submission tails in both cases, in native case order. For the normal pair,
base both argument reads on `SpawnPayload(instruction) + words`, including
argument 5. For the mirrored pair, keep the shared script-name local and the
same indexed payload expression in both copies. VC9 folds the submission
and trailing readers back into `100` and `104` without duplicating calls.

Compared with the linked frontier, this puts eight more switch entries in
their native physical order. Only the `1A9/1AA` swap remains among the 135
entry groups, and the combined angle/spawn trial has the native per-case
reader counts. The primary addresses and full body still differ. Evidence:
`.analysis/gpt-6.2-sol-dispatch/spawn-both-native-duplicated/table-layout.txt`.

## A retained camera index restores the dispatcher's entry frame (2026-12-12)

The projected `100` path is the only native caller of `401EA0` (Ghidra
`camera-select-native-xrefs.txt`). It still clears EBX for the zero index
and reloads the dispatcher receiver after the call. The narrow frontier
specializes the index out, so EBX can keep the receiver there.

Adding the existing variable-index camera probe to the shared-spawn trial
restores the selector's 62-byte ESI/EBX body and the projected path's EBX
use. That one changed input also restores the dispatcher's `0x310` frame and
all three entry stack homes (`0x18` opcode, `0x1C` self, `0x20` instruction).
The dispatcher still emits an extra zero-extension and orders the stores
differently. No extra native xref is implied. Evidence:
`.analysis/gpt-6.2-sol-dispatch/spawn-dynamic-camera/{entry,cases}.txt`.
The indexed normal-payload variant gets closer within `100` and `111` but
moves two entry homes; keep the captured-payload variant as the frame baseline.

In the later indexed-reader build, C2 assigns the decoded name-word index
first. Both ESI and EDI have zero preference weight at that choice, so it
selects ESI and leaves EDI for the instruction. The camera call needs ESI,
so the candidate spills and reloads the index. Native keeps the index in
EDI and reloads the original instruction into ESI instead. A distinct
block-local index and two inline readers do not reverse the assignment.
`spawn15-regprefs-observations.txt` pairs the lowered `SAR` result with
C2's register candidate; the read-only trace reproduces the ordinary link.

The later cold `100` window is 392 bytes on both sides, with all 11 calls,
seven data operands, and three branches paired. The nominal 79-byte
case diagnostic includes 30 address bytes: the decorated D3DX import
and five immediate operands rooted in the renderer and scratch matrix.
After checking those fields, 49 native bytes remain out of alignment,
principally the index/instruction register roles and the X spill at
`ESP+14` versus `ESP+18`. Sharing the decoded index with `101`, or giving
the scene and mirrored cases their own indexes, does not change `100`.
See `.analysis/gpt-6.2-sol-dispatch/spawn20-field-reviewed.txt` and
`spawn20-index-ownership.log`.

The 2026-12-15 layout candidate reproduces the same register decision. A
pinned final-link C2 trace of `ExecuteInstruction` completed its color pass;
the traced and ordinary links agree across all 16,556 dispatcher bytes.
The candidate `_words` ranges can use ESI or EDI at equal cost, and C2 chooses
ESI first. Interfering `_instruction` ranges then have only EDI left. Naming
an earlier script pointer did not invert that allocation: it changed the
owner extent and branch layout. See `c2-dispatcher.trace` and `series-h.log`
in `.analysis/gpt-6.2-sol-boss190/`.

Declaring `156`'s loop index before its length and stream operands changes
that earlier allocation. The `100` word index now stays in EDI, and the
instruction reload uses ESI as in native. All four remaining `100` differences
are the offsets of the saved instruction and receiver. The decoder also
recovers its original loop entry. The cold candidate keeps all 195 selector
destinations aligned, with 359 masked differences and 396 after draft replay
of all 770 fields. Some motion cases gain new stack-home differences. See
`spell-index-first-cold-draft-strict.log`,
`spell-index-first-structural-delta.txt`, `spell-index-first-regression-map.txt`,
and `c2-spellindexcolor.trace` in the same directory.

## The `154` table drift starts before the blocking tests (2026-12-15)

Adding `/Z7` to the primary dispatcher TU gives a PDB line map without
changing any of its 16,556 linked bytes. The read-only C2 trace identifies
four consecutive scratch choices: the `14E` frame-limit reload (`ECX`), the
`155` owner load (`EDX`), the `153` HUD pointer (`EAX`), and the `154` master
pointer (`ECX`). Native uses `EDX`, `ECX`, `EDX`, and `EAX` respectively.
The last two choices trade a five-byte `A1` load for a six-byte `MOV`, then
trade it back, displacing the `154` entry by one byte without moving the
next case. The target selector cell at `+0x3E8C` therefore cannot pass strict
replay yet.

Testing the installed life threshold through a named slot reference removes
one rotating choice from C2. It recovers the `EDX` reload and the `155`, `153`,
and `154` instruction shapes. But it materializes the slot address with a
separate `ADD`, lengthening `14E` from 85 to 86 bytes and putting the next cases
one byte late. The useful next test is to keep the recovered scratch sequence
with the original indexed store. Slot-setter member forms and hoisting the
script pointer did not change that sequence. Moving the dispatcher object to
the end of the link or moving the motion support object first also leaves the
masked body and every field position unchanged.

Putting the script after the frame limit in the slot setter's source signature
recovers the 85-byte window without changing the physical call ABI. In the
450-byte-residual control and the reordered build, the indexed address still
consumes the same scratch choice. At the following frame-limit reload, both
traces start their search at EAX, but the reordered call skips ECX as well and
takes EDX. The next three choices then match native. The 30-byte setter,
including `RET 4`, matches in the wide link and in its independent cold slot
context. The three exact slot units passed that scoped replay.

All 195 selector destinations now align. The prospective replay resolves all
770 fields and compares all 16,556 bytes, with 462 differences remaining
(417 before field replay). See `slot-name-last-c2-review.txt`,
`slot-abi-name-last-draft-strict.log`, and `slot-name-last-cold-slot-contexts.log`
in `.analysis/gpt-6.2-sol-boss190/`. The earlier failed controls are in
`blocking-register-review.txt`, `c2-slotreads.trace`, and `link-layout-reviewed.txt`.

## The `168` HUD reload and the `155` script snapshot restore layout together (2026-12-15)

Reading the `168` integer before loading the HUD recovers the complete `168`
and `16E` instruction sequences, but changes earlier code. C2 shares an X
load across both projection arms in `1AC`, shortening that case by six bytes.
The `1C0` loop then loses its five-byte alignment sequence. Swapping vector
add operands in `1AC` alone does not reverse the sharing.

Capture the owner and inline script pointer separately at `155`. This change
also shortens the preceding laser and loop code on its own, but in combination
with the late HUD read it restores the 462-byte `1AC` and 75-byte `1C0`
windows. Both `168` and `16E` now match every byte after pairing their four
fields. The combined incremental candidate with the mutable `147` index,
branch-local spawn operands, and the named motion constants retains the full
16,556-byte body with 450 masked differences and 756 of 770 aligned field
positions/types. The `154` table cell still points one byte early.

See `hud-remote-coupling.txt`, `hud-global-allocation.log`,
`operand-hud-slot-combined.log`, and `hud-slot-window-review.txt` in
`.analysis/gpt-6.2-sol-boss190/`.

## Dispatcher stack homes and the VC9 literal pool (2026-12-15)

The same 16,556-byte candidate enters `QSortColors` with 22 stack colors. The
traced link reproduces the complete ordinary owner, including its fields and
tables. The 4-byte groups at live `ESP+0x44` and `ESP+0x48` have weights 21 and
20. Several native tween values need the other home, but the candidate group
at `+0x18` also contains values whose native homes differ from one another.
Changing only sort order cannot fix that grouping. The 417-residual trace
shows a two-use `100` word-index spill in the weight-21 group. The early
`156` index removes it, leaving weight 19 and actually exchanging `+0x44`
and `+0x48`. The saved instruction gains three uses, taking its group from
40 to 43 while the receiver group stays at 40. Those two entry homes exchange
as well. That explains why the `100` spill disappears but `ESP+0x1C` and
`ESP+0x20` are wrong. The name-tagged and traced links reproduce the entire
ordinary 359-residual body. See `c2-slotstack.trace`, `c2-spellindexstack.trace`,
and `c2-spellindexnamed.trace` in `.analysis/gpt-6.2-sol-boss190/`.

The wide link pools the missing-operand sentinel and rounded half-pi, pi and
full-turn doubles at addresses with neither MAP names nor PDB contributions.
TH11's original xrefs and eight-byte values identify all four literals. A
separate normal-COFF data object with four named constants gives the 25 reads
unique MAP bindings without changing the dispatcher layout or masked residual.
Giving the same definitions external linkage under `/GL` is insufficient:
the linker publishes pi and full-turn symbols but the actual reads still go
to anonymous duplicates. See `native-shared-literals.txt`, `pool-variants.log`
and `pool-peer.log` in the same directory.

## Case `114` needs a temporary factory result, not a directly initialized ID object (2026-12-12)

The native `114` reset extracts a 32-bit ID from the factory's returned pointer.
Initializing a named `AnimationVmId` instead lets VC9 construct directly into a
low reusable slot. Reading `.value` into an unsigned word leaves the actual
factory result in a seventh high temporary. This restores the frame-relative
result homes for `103`, `106`, `10D`, `112`, `114`, and both arms of `111`:
`0x70` through `0x88` in four-byte steps, before caller pushes. It also moves
the radial tween and spell decoder locals into their native slots.

In the current diagnostic family, `111` now has the native 233 bytes and 60
mnemonics. Its separate lookup ID still uses `ESP+0x14` instead of `0x18`.
Evidence: `.analysis/gpt-6.2-sol-dispatch/reset114-capture-file-then-result/cases.txt`
and `reset114-exact-deltas.txt` in the same directory.

## Naming the current owner changes VC9's dispatcher reloads (2026-12-12)

The large switch's flattened `self->owner->current` readers often use an
extra register to load the manager. Binding the manager to a named pointer,
then passing `manager->current` to the same VM readers, recovers the native
register staging in many cases. Naming the VM pointer as an additional local
instead does not have the same effect. The correct change is local to the
dispatcher so it need not change shared animation headers.

The combined `dispatch-reader-direct-111` trial keeps frame `0x310`, all
three entry stack homes, and all per-case reader counts. `124/125` has the
same 451-byte instruction shape and all 11 internal branch offsets; its
external calls, constants, and runtime references were also reviewed in
`next-bounds124-field-review.txt`. `12D/12F` retains the native 790-byte
wide ellipse body, with its remaining differences restricted to three
stack homes. The complete owner is still smaller and not exact. Evidence:
`.analysis/gpt-6.2-sol-dispatch/dispatcher-reader-scope-controls.log` and
`dispatch-reader-direct-111/case-bytes.txt` in the same directory.

## Separate kind arms recover the laser factory's EDI request (2026-12-12)

In `CreateSecondaryHostObject` (`424DF0`), publish, initialize and return
inside each allocation arm. VC9 merges the duplicated tails but now passes
only kind on the stack and keeps the request in EDI. Sharing the tail in
source, reversing the parameters, and changing request constness all retain
the nonnative stack request. The per-kind source needs no ABI annotation.

The private cold primary-TU build passes all 171 bytes and five fields in
the existing narrow laser-manager context (`laser6-primary-narrow.log`).
The same source recovers the four dispatcher call sites' EDI argument and
`RET 4` in the wide context. There, `1AD/1B2` can use the local packet for
position stores and creation again without merging away a call site; the
reset and destination lookup still precede the operand reads. See
`.analysis/gpt-6.2-sol-dispatch/laser6-next-per-kind-publish/` and
`laser6-packet-direct-both/`. The maintained source and ledger still need
scoped cold replay after the current dispatcher replay finishes.

The `laser6-record-spawn` control also indexes case `101`'s payload from its
original instruction, which restores the full 133-byte window after checking
its five calls and the shared-tail jump. Keeping the world reference outside
`191`'s conditional and selecting the record coordinates inside each arm
restores its float loads and stores; the two scaled address calculations
remain late. Using the same indexed payload in `100` instead changes frame
allocation throughout the switch. These are diagnostics within `412E30`,
not separate exact owners.

## The infinite-laser sound fields use the packet base after the push (2026-12-12)

`1AD/1B2` and `19D/1B0` both copy record values `+204/+208` to request
`+40/+44`. At native `416419/416420`, `push 1` has already moved ESP and
`lea edi,[esp+90h]` is the request base. The `+D0/+D4` stores therefore
land at `+40/+44`, not `+44/+48`. The latter would omit the spawn sound and
overwrite the optional ID. `19D/1B0` stores before the push and uses raw
`ESP+CC/D0`, the same two fields relative to its request.

Correcting only those members preserves all four factory call sites and
eliminates the two nonnative displacements in the `1AD/1B2` tail. The
remaining local instruction differences are in the position calculation.
Private evidence: `.analysis/gpt-6.2-sol-dispatch/laser7-packet-tail-comparison.txt`
and `packet7-sound-offsets/case-bytes.txt` in the same directory. Apply and
cold-replay the change after the in-flight factory bundle is verified.

## Ranked-count entry order is set before C2's final flow pass (2026-12-12)

A read-only trace of the pinned VC9 backend shows `1AA,1A9` already in the
current source order at `PRE_LOWER`, with +600/−600 before +512/−512. The
reversed source control reaches the same stage with +512/−512 first and
keeps that order through `PRE_ENCODE`. In that control C2 places the two
lowest-band reads with `1AA`, so native order alone does not fix the window.
Duplicated independent lower arms can instead leave both reads in `1A9`,
but then the medium branch or the shared second read remains duplicated.

The ordinary and traced owner bytes agree in both controls. Evidence:
`.analysis/gpt-6.2-sol-dispatch/` (`rank7-{phase,reverse}-observations.txt`,
`rank7-late-share-store-only/cases.txt`, and
`laser6-late-rank-common-lower/cases.txt`). Change the count arm structure,
not the final jump-table emission.

## Advance the bullet cursor before decrementing the callback count (2026-12-12)

`SpawnSecondaryActorsFromBullets` (`418460`, general callback slot 6) advances
by `0x910` first, then decrements the remaining count and branches on its
flags. The reversed source iteration emits `DEC; ADD; TEST` instead of
`ADD; SUB; JNZ`. Swapping the two for-loop increments recovers the complete
189-byte function. The normal packet local already gives the native 8-byte
stack alignment in the current caller context; an explicit alignment can
reserve EBX and break the actor-factory call.

The private cold primary-TU build in the existing callback probe context
matches five fields with zero differences (`bullet8-primary-narrow.log`).
The actual dispatcher table also produces the matching support body and
retains the ECX callback and EBX factory packet (`bullet8-field-check.txt`).
Both are under `.analysis/gpt-6.2-sol-dispatch/`.

## One opcode word serves both switch views (2026-12-12)

The dispatcher captures one 16-bit opcode. The switch indexes with its
signed view; three packet tests use the same captured bits. In VC9, giving
one union both views avoids the redundant `MOVZX` and restores the native
save order and all three low entry homes. Two separately named values, even
with casts from the same instruction word, do not reproduce the entry.

The `entry8-refine-offset-first-motion` control matches the 129-byte entry
with five absolute fields and its default branch paired diagnostically. The
EH operand targets the owner-named MAP handler, the two GS references bind
the same cookie, and both dispatch tables are present; the 195 selector bytes
match literally. The overall extent matches, but the body, including the
ranked count layout, is still different. See
`.analysis/gpt-6.2-sol-dispatch/entry8-selected-prefix-review.txt`.

## Inlining the low count bands restores dispatcher case order (2026-12-12)

`1A9` and `1AA` select the same two low argument pairs at different
thresholds. Give each case the same inline low-band branch and store the
count pair through the common record stride. In the VC9 `/GL` control this
recovers the physical order of all 135 dispatcher entries, the 7/4 split
of integer reads, and `1AA`'s backward transfer to the shared `JL` in
`1A9`. Taking the low branch first preserves the entry order but reverses
the two low blocks. The earlier cross-case `goto` formulation reversed
the entries themselves.

Use the record index in the two direct typed member stores rather than
passing a precomputed byte-stride base to the inline helper. This replaces
the early `ADD` and register move with the native `LEA ESI, [EAX+EBX]` after
the first comparison. The complete 165- and 118-byte case intervals now
agree except for their linked addresses: all 11 reader calls, two gauge
operands and 12 branches were paired, including the shared store and
low-band transfers. The full owner still differs. See
`.analysis/gpt-6.2-sol-dispatch/rank9-typed-selected-review.txt`.

## The preceding record reset changes projection codegen (2026-12-12)

In the VC9 `/GL` dispatcher, keep `190`'s state-plus-record-stride base
separate from the member offset. A byte-relative accessor expresses that
base once, and chaining the two initial count assignments in the opposite
order restores the native order of the emitted stores. `190` still has a
nine-byte difference in how it forms the base: a copy, multiply and add
instead of the native multiply and `LEA`.

With that change in `190`, the unchanged `191` source hoists both stride
computations before the projection test and uses the native x87 operand
and address order. Its complete 244-byte interval agrees after pairing
three absolute operands, two calls and the exit branch; both internal
branch displacements already agree. This also preserves the reviewed
`1A9/1AA` windows. Evidence: `.analysis/gpt-6.2-sol-dispatch/reset10-selected-record-review.txt`
and `reset10-selected/case-bytes.txt` in the same directory.

A read-only C2 trace of the later ranked-reader build shows that `190`'s
stride multiply and state addition already share one destructive result
before register allocation. The allocator ties ESI and EDI for the live
base and selects ESI, then assigns EDI to the index. Changing register
preferences alone would not produce the native EAX multiply and separate
LEA. Signed stride and integer-address controls retain that lowering, and
binding the pinned `memset.obj` in place of the unresolved alias does not
change the local shape. See `.analysis/gpt-6.2-sol-dispatch/`:
`record19-regprefs-observations.txt`, `record19-stride-view.log`, and
`record19-crt-binding.log`. Passing the indexed record directly to
`memset` can separate the multiply and LEA, but uses ECX for the stride
and changes the later stores; it does not recover the native window
(`record19-initialize-identity.log`).

## Ranked speeds fold through the unranked speed case (2026-12-12)

The dispatcher places the common speed stores and the lowest argument
pair inside `195`. `1A6` and `1A7` jump back into that tail, and `1A7`
also enters `1A6` after setting the flags for its lower threshold. Express
the two reads as an inline indexed store pair and reload `self->owner`
between them. Call that helper from all three cases and let VC9 fold the
tails. With explicit cross-case labels, VC9 put the lower comparison
before the owner load and omitted the second stride calculation.

The private `speed11-typed-store` link matches the complete 74-, 112- and
136-byte `195/1A6/1A7` intervals after pairing nine calls, two gauge loads
and eleven branches. Using a precomputed record pointer or byte stride
instead changes the physical windows. The earlier ranked count and record
projection windows still agree. See
`.analysis/gpt-6.2-sol-dispatch/speed11-selected-review.txt`.

The difficulty-based `1B3/1B4` pair needs the opposite owner lifetime:
keep the owner load inside each inlined `Real`/`Integer` arm, rather than
capture it before the ternary. VC9 still folds each set of four calls into
one, but now selects the operand before loading the manager, as native.
Using `self->owner->current` directly instead leaves extra physical calls;
selecting an operand first and then spelling a single call changes the
branch shape. With the inline readers, the complete 160- and 139-byte
windows agree after pairing 34 fields.

In `1AE`, keep X's read and rounding in its own statement, and form Y as
an argument of the angle call. VC9 writes X to the argument stack before
reading Y, then writes Y to the next slot. Two named deltas defer both
argument stores. The former matches the full 108-byte window with all six
fields paired, without relying on the evaluation order of two reader calls.
See `.analysis/gpt-6.2-sol-dispatch/rank17-selected-reviewed.txt` and
`rank17-{arguments,readers}.log` in the same directory.

## Read the spell counter value from the actor after setting its active bit

In `156`/`15C`/`165`–`167`, use the counter reference for the flag and scaled
stores, but read the unscaled value from `self->counter.value`. VC9 then sets
the active bit before fetching the value, as native does. The final nine
strict differences in the 221-byte arm disappear; its seven earlier bytes
are unchanged. Both this form and using the actor for the flag store give
the same normalized 16,556-byte owner: 128 strict differences, down from 137,
with all 195 native selectors and 770 fields replayed. See
`.analysis/dispatch-child/spell-counter-replay-128.log`.

## Case `133` keeps its reset argument in EAX instead of preserving it in ESI

In the current dispatcher, `ResetSecondaryHostVector` receives its
position in EAX and leaves EAX unchanged, matching the native 27-byte
callee. The caller then reuses EAX for the offset motion flags, where
native keeps the position in ESI and frees EAX for the zero-vector loads
and masks. Comparing the same primary object against the register and stack
versions of the reset callee identifies the actual pointer group: selection
89, priority 90. In the ordinary link, a one-unit physical affinity favors
EAX over the available ESI and EDI. In the stack-call control, EAX is not
eligible, ESI wins, and the two mask temporaries switch from ECX to EAX.
These are the only three changed register choices out of 494. The similarly
named `_offset$72391` retains its separate three-unit EAX affinity in both
links; it is not the group responsible for this case.

Both copies read the zero vector at addends `0, 4, 8` in the same order.
The full 201-byte windows pair those six fields, the reset call and the
shared exit. The earlier apparent addend mismatch came from pairing loads
by their destination register. The missing two-byte `MOV EAX,ESI` is
balanced by two longer absolute loads into other registers, so the
matching extent hides the register-lifetime gap. The traced register-call
link reproduces all 16,556 bytes of the ordinary 162-residual candidate.
The `nothrow`, `__cdecl`, and `__fastcall` controls preserve the 27-byte
callee and its EAX pointer. Taking its address, even as a template argument,
keeps the direct call but drops the private register ABI: the caller pushes
ESI and the callee uses `RET 4`. Passing an inline policy that calls the reset
instead preserves the register ABI and the original mismatch. See
`front162-c2-choice-delta.txt`, `front162-reset-address-taken-shape.txt`,
and `front162-133-inline-policy.log` in `.analysis/gpt-6.2-sol-boss190/`.

Nonvirtual reset members on either `CameraVector` or the enclosing motion
record also emit the same 27-byte EAX/RET callee. Even returning the motion
reference leaves the dispatcher byte-identical after field normalization.
The free-function spelling is not the cause of the EAX affinity. Joining
`SecondaryHostMotion.cpp` to the dispatcher TU, or placing the neighboring
actor updater before or after it in the same TU, changes their MAP/PDB
object ownership but not the normalized code of any of those owners. On the 137-byte frontier,
combining eleven real actor/motion sources before or after the dispatcher
likewise preserves all 16,556 bytes after replay. Adding the real global
reader methods to that family does change codegen: the body grows by
140 bytes and no selector stays at its native offset, while `133` still
uses EAX. See `resume/actor-tu-context.log` and
`resume/tu-and-trace-strict.log`.

With the maintained 170-masked dispatcher, passing the offset as a separate
inline merge parameter or passing the zero preset as a second, `const`
reference argument to the reset leaves the whole dispatcher unchanged. In the
second control VC9 propagates the preset address out of the private call:
the reset still takes only EAX and its complete 27 bytes agree after replaying
the three preset loads. Both dispatcher links replay all 770 fields and have
the same 196 strict differences and digest as the cold baseline. Splitting
the merge into position and reset phases instead changes two selector
positions without recovering the ESI lifetime. On the 128-byte graph, the
pointer and reference forms of the preset still specialize to the same
27-byte reset, with or without the truthful `noalias` annotation on the
two-parameter copy. All four links preserve the 128-difference caller after
field replay. See
`resume/case133-caller-split.log` and
`.analysis/dispatch-child/merge-reset-preset-128.log`.

On the 124-difference packet graph, a range-copy control that returns
its one-past destination makes VC9 keep the destination in ESI. The first
57 bytes of `133` now match, including the call setup, and both flag
masks use their native registers. The six velocity loads still rotate
through ECX/EDX/EAX rather than EAX/ECX/EDX. Replaying their reviewed fields
leaves 42 differences in `133` and 89 in the dispatcher. The reset itself
grows to 30 bytes to advance EAX, so this does not replace the exact reset.
An in-place preset constructor reproduces the 27-byte reset but still
uses EAX for the caller's live pointer. Returns of the unchanged
motion pointer, reference, or `memcpy` destination also retain the old
caller. See `.analysis/dispatch-child/merge-reset-124-clobber-fields.log`,
`merge-reset-ctor-124.log`, and `merge-reset-124-motion-return.log`.

The 30-byte clobber was not necessary. Defining the reset `inline` while
retaining `__declspec(noinline)` restores the same ESI lifetime without
changing the 27-byte body or the EAX input. The free function preserves
its existing decorated symbol and has a complete public PDB contribution
in the dispatcher's TU. A method defined in its class does the same;
moving the identical method body out of line restores the old caller.
The debugger reproduces both complete callers and reset bodies. The
out-of-line definition publishes an ECX/EDX-only scratch mask. The inline
definition does not publish that summary for this call, so its caller
uses the default EAX/ECX/EDX scratch set and keeps the offset in ESI.
The aligned dispatcher replays all 770 fields at 89 differences, with
only the two velocity copies left in `133`. Their relocated words are
right, but they still rotate ECX/EDX/EAX. See
`.analysis/dispatch-child/inline-reset-scratch-trace.log`,
`.analysis/dispatch-child/merge-reset-inline-free-124.log`,
`merge-reset-static-member-124.log`, and `merge-velocity-89.log`.

The velocity rotation is not a call-liveness conflict. At each of the
first three copy loads, EAX/ECX/EDX are all free in C2's local register
map and the temporary has no register hint. The allocator starts at its
rotating search cursor. The last cursor write before `133` comes from
the `112` factory-result load through EAX, leaving ECX next; `113`'s ID
load into EDI does not advance that cursor. This ties the velocity order
to those earlier delivery instructions, not the spelling of `memcpy`.
See `.analysis/dispatch-child/merge-velocity-local-hint-89.log` and
`merge-velocity-history-tuples-89.log` (both debugger links reproduced the
entire dispatcher).

The retained artifacts confirm the two deliveries are distinct problems.
In 746 dispatcher links with a recognizable `112` result load and `113`
ID push, none loads the factory result into native ECX. A typed ID reference
in `113` does break the EDI reuse: it loads ECX, and the velocity copies in
`133` then start with EDX instead of ECX. The latter change is visible even
though both arm lengths remain native. The full owner loses eight bytes and
75 selector offsets, so the typed reference is a diagnostic, not a source
fix. Native `113` pushes EDX and is followed by EAX-first copies. See
`.analysis/dispatch-child/slot-retained-shapes.log` and
`merge-89-event-slot-colors.log`.

Pair the typed `113` read with a named `AnimationVmId` factory result in
`112`. The new `112` load uses ECX from a stack slot instead of native
`[EAX]`; `113` now loads EDX and both velocity copies start with EAX.
Replaying ten linked fields and both jumps to the shared exit gives all
250 bytes of `113` and `133` in two variants. Both selectors are one byte
early: naming the result reduces `112` from 119 to 118 bytes and changes
its file/script preparation and stack homes. The complete owner is
16,548 bytes, so retain the 16,556-byte baseline and work on `112`'s launch
and result storage next. See the direct Ghidra spans and
`slot-publication-window-replay.log` in `.analysis/dispatch-child/`.

Binding the selected file-table entry by const reference gives a different
route to the native `112` suffix. The read through EAX after pushing the
script advances C2's local search to ECX; `112` then loads its result from
`[EAX]` into ECX and `113` reads its ID into EDX. The debugger reproduces
the full linked body and shows all three picks. In the eager-file baseline,
there is no late file-value pick and the result uses EAX.

Keeping a separate offset-position reference restores the initial X add
in `133` without undoing that rotation. After replaying 12 linked fields
and three shared exits, the 33-byte `112` suffix and the complete 49- and
201-byte `113`/`133` windows match. The file reference still splits the
native indexed load into a LEA and a later load: `112` is two bytes long
and the complete 16,552-byte owner has only 81 native selector positions.
See `.analysis/dispatch-child/slot-publication-{cursor-trace,late-file-composed-replay}.log`.

A fixed-index array view of the four
contiguous motion records also leaves
`133` unchanged. Turning the paired motion selectors into array subscripts
instead adds 32 bytes and moves every selector entry. Out-of-line position
constructors with no argument or a specialized preset reference also reproduce
the 27-byte callee after replaying its three loads, yet both leave the caller
using EAX and shorten `133` by four bytes. See `front162-same-tu-normalized.txt`,
`front152-motion-bank-retry.log`, and `front151-133-constructor-native-delta.txt`.

Four reset implementations (whole-vector intrinsic copy, a value snapshot,
three component copies, and a destination reference) preserve the same
27-byte reset and the entire normalized dispatcher. Scalar float stores
do change the reset by 12 normalized bytes, but not the caller's register
choice. Keep the existing aggregate assignment; changing how the callee
copies the three words did not remove the caller's EAX affinity. See
`front141-reset-dataflow-delta.txt`.

A fixed offset pointer shared with even one other motion arm does make
VC9 preserve the pointer while copying it to EAX. However, VC9 assigns it
EDI in the switch preamble and then reuses it throughout the surrounding
motion arms. The dispatcher loses 64 bytes and no selector stays at its
native offset. Sharing only the variable, with separate assignments per
case, keeps EAX in `133`. The needed change is a separate value within
`133`, not a live pointer across the switch. See
`front141-motion-fixed-alias.log` and `front141-dispatch-motion-scope.log`.

The 27-byte reset is also consistent with a `CameraVector` return buffer
in EAX: a noinline by-value return of the preset emits the same body
after replaying the three loads. But VC9 calls it with `ESP+0x24` for
both ordinary assignment and placement initialization, then copies all
three words into the actor. The case grows from 201 to 235 bytes. An
out-of-line copy operator instead passes the preset in ECX and still
keeps the offset in EAX across the call. Neither spelling produces the
native `MOV EAX,ESI` with the actor position as the destination. A
non-POD position result does elide the copy into the actor for both pointer
and typed placement, but still uses EAX across the call. Its 27-byte callee
schedules the three loads and stores differently (17 strict differences),
and the dispatcher grows by four bytes. See `resume/reset-result.log`,
`resume-133-rvo-placement.txt`, and `resume/dispatch-reset-class-return.log`
under `.analysis/gpt-6.2-sol-boss190/`.

A destination-terminated three-word copy isolates register preservation
from argument placement. Its linked reset still takes EAX, but advances it
as a cursor. The caller now emits the native `LEA ESI`, `MOV EAX,ESI`,
ESI-based Y/Z loads, and EAX mode masks, with all 195 selector offsets
unchanged. The copy itself is a 30-byte loop rather than the original
27-byte straight-line body, and the caller still orders the zero-vector
scratch registers differently. Counting three words instead unrolls to
the exact reset body and reproduces the old EAX lifetime in the caller.
This control isolates a callee-clobber effect without changing the incoming
register, unlike the earlier stack-argument control. See
`resume/reset-copy-forms.log` and `resume-133-reset-to-end.txt`.

At the current 158-difference dispatcher, `MscRecordInterProcRegInfo`
(RVA `0xBCC30`) publishes the callee mask after switch lowering and just
before emission. `LoAddCallScratchRegs` consumes it for the actual reset
call at RVA `0x1E3DDD`: the 27-byte reset adds ECX and EDX as scratch,
not EAX. Returning the destination pointer and discarding it gives the
same scratch set, the same 27-byte body, and the same full dispatcher
replay. Advancing the destination in the 30-byte loop adds EAX to the
call's scratch set and recovers the ESI lifetime. Its dispatcher has
123 strict differences with all 770 fields and 195 selectors, but the
reset itself no longer matches. The debugger links reproduce both owners.
See `resume/dispatch-slot-reset-call-scratch.log`,
`resume/dispatch-slot-reset-discard-call-scratch-verified.log`, and
`resume/dispatch-slot-reset-scratch-strict.txt`. Keep the exact leaf and
change the caller's lifetime rather than its return annotation.

A reset that returns the destination record can keep the 27-byte body
while separating the input and result in the caller. Using the return
value for one mode clear and the original record for the other restores
`MOV EAX,ESI`, but leaves one clear using EAX as its base and changes the
owner layout. Discarding the return value restores the old EAX lifetime.
The extra live value explains the improvement; it is not a source form
of the native mask sequence. See `resume/reset-dual-values.log` and
`resume/reset-discard-values.log`.

Reading 35 retained links with the real 27-byte reset recovered only two
normalized merge windows: 201 bytes in the full dispatcher/position family,
and 197 in narrower contexts including `SecondaryHostVectorReset` and
`BulletEmission`. In the latter the X add loads local X first and reads offset
X through EAX. Making the reset the primary object still leaves its destination
live in EAX rather than ESI. The useful discriminator is the call's register
lifetime, not link order or the four-byte X-add difference. See
`resume/dispatch-merge-context-inventory.log` and
`resume/dispatch-merge-context-window.txt`.

In the 170 packet graph, an explicit two-motion layout gives the same
201-byte merge as binding separate references to the existing local and
offset fields. Both retain EAX in `133`, preserve the exact `128` and `191`
windows, and exchange six bytes between `19D` and `1AC`. A nonaliasing
position-only helper shortens the merge to 197 bytes without freeing EAX;
reloading Y/Z through the actor instead lengthens it to 203. None explains
the split destination lifetime. See `resume/dispatch-merge-pair-layout.log`.

## `112`'s file lookup changes the later record and packet schedules

Load the animation file after decoding the offset but before adding the
base script. That reduces the 119-byte `112` window from 19 to two masked
operand differences: the native ID load and store use ECX, not EAX. A
straight named file lookup also changes `191` and `156` by −5 and +5 bytes,
respectively, shifting every intervening entry despite the unchanged full
extent.

An indexed member view on the master keeps all 195 destinations fixed.
It produces the same complete normalized body as a scalar factory result
paired with a shared `191` position and named component assignments.
Neither version improves the full owner: `191` and `19C` absorb the savings,
leaving 186 masked differences versus 162. Keep the lookup ordering as a
lead, but compare the relocated record and packet windows before merging
it. See `front162-112-file-before-script-controlled.txt`,
`front162-typed-animation-bank.log`, and `front162-reset-and-file-normalized.txt`.

Using an output-reference sum in `191`'s relative branch and separate
component assignments in its world branch keeps the typed-master version
of `112` and restores both the `191` window and the remote `118` X sum.
`19C` gives back eight bytes, but the whole owner improves to 152 masked
and 179 after all 770 fields are replayed. All 195 selectors agree. Only
two `114` register operands (`+0xA0A`, `+0xA10`) are new against the tracked
ratchet. See `front152-whole-owner-delta.txt` and `front152-draft-strict.log`.

In `156`, keep the indexed input but advance a separate decoded-output
pointer. VC9 still uses the same machine loop and restores the single SIB
byte at `+0x2D3D`. The full diagnostic is now 151 masked and 178 strict
bytes away, with no new offsets relative to 152. The entry instruction
reload and the post-call counter load still differ. See
`front151-normalized-delta.txt` and `front151-draft-strict.log`.

TH10's `EnemyGameStateView::StartSpell` actually declares an unused fourth
operand. Giving the TH11 initializer that signature in a warm VC9 link
keeps argument 2's reader call, but LTCG omits the value at the call boundary.
The initializer keeps its `RET 8`, 1,800-byte body, and all 101 field offsets,
symbol/addend roles and non-field bytes from the three-operand build. This
explains how the read can survive without affecting the callee. It does not
resolve the TH11 source spelling: in the 170 dispatcher graph, putting both
reads in the call and retaining the output cursor still moves six bytes
from the line arm to the flagged arm. See
`resume/dispatch-spell-unused-operand-initializer-audit.txt` and
`resume/dispatch-spell-argument-cursor-packet-x.txt`.

Passing the two flag words by reference to one inline mask helper in `133`
then recovers eight bytes in the remote line-packet window `19C`, without
changing `133`. The full residual is 143 masked and 170 after strict field
replay. The eight `19C` bytes are the only normalized changes; field positions
and selector destinations are unchanged. See `front143-normalized-delta.txt`
and `front143-draft-strict.log`.

An inline time-subtraction helper taking the manager in `170` lets VC9
reuse EBX for the manager load and the following current-VM load. Those
are the only two changed normalized bytes: the 123-byte arm now agrees,
and the full diagnostic is 141 masked / 168 strict (`front141-normalized-delta.txt`).
The helper also combines with the earlier mask/counter pair on the tracked
210-byte baseline. This version (`front202-170-time-helper`) repairs the
eight `19C` bytes and the two `170` bytes with no newly differing offsets:
200 masked, 233 strict, all 195 selector destinations, and the unmodified
770-field canonical manifest. The receipted cold primary link reproduces
those numbers, and its entire normalized body is identical to both the
warm candidate and the warm relink with the reconstructed position updater.
That updater retains all 309 bytes and two fields. See
`front200-cold-confirm.txt`, `front200-cold-oracle.json`, and
`position-front200-primary-diagnostic.log`.

On the 200 baseline, the typed `112` lookup plus the `191` component
assignments still shorten `191` by five bytes. VC9 loads world X first
and folds the indexed local X into the already calculated pointer. Take
local X before binding the local vector, and read world X directly from
`self->world.position.x` while keeping the world reference for Y and Z.
This restores the complete 244-byte `191` arm and all 195 selector
positions without changing `114`. The `112` arm recovers 17 bytes, but
`128` flips six Y-add bytes and `19C` gives back eight. The paired mask
helper in `133` recovers those `19C` bytes without changing `133`, for
190 masked / 220 strict. Only `+0xD00..+0xD05` in `128` are new against
the tracked ratchet. This is a route to keeping the `112` improvement
without first solving the `114` scratch registers. See
`front190-normalized-delta.txt` and `front190-draft-strict.log`.

The `128` reversal comes from `FactCanonSort` during the post-global
`OptFuncExpr` pass, before machine lowering. Both candidates initially
read the position Y first. The field's key is `0x28025` in both links.
The reader temporary is symbol 830 in the 200 candidate (key `0x267DD`),
but symbol 1056 in the 190 candidate (key `0x2841D`). Descending sort
therefore moves the reader value ahead of the field only in the latter.
`Lower`, register allocation, and x87 stack mapping retain that order.
Both instrumented links reproduce their full normalized owners. See
`front200-190-fact-hash-proof.txt` and `front200-190-lower-stage-proof.txt`.

The same reversal in the 137-byte beam/merge candidate comes from a
Y key of `0x28025` against reader key `0x2843D` (symbol 1057). The
nearby 144-byte candidate keeps the identical reader symbols for X/Y/Z,
but changes the Y field key to `0x20025` and Z from `0x24025` to
`0x2C025`; both Y and Z then differ. The field keys can move as well as
the reader keys, so a change in temporary numbering is not required to
reverse an add. The read-only traces reproduce the ordinary linked
bytes after field replay. See `c2-beam137facts.trace`,
`c2-beam144facts.trace`, and `resume/tu-and-trace-strict.log`.

On the tracked 174 / 200 source, changing just `114` to use a typed first
animation slot and scalar result yields 138 masked / 161 strict, with all
195 selectors and 770 fields. It introduces the same eight new strict
offsets as the 137 / 160 recombination, including `128`'s Y-add. The merge
and output cursor are therefore not required to reproduce that regression.
The simpler `resume-dispatch-combo-01000` is a useful control for C2 traces;
see `resume/dispatch-factorial.log` under `.analysis/gpt-6.2-sol-boss190/`.

Replacing the byte-backed animation selection with its three actual 32-bit
members leaves the 170 packet candidate byte-identical. With typed `114`
publication it gives 134 masked / 157 strict (script first) or 135 / 158
(file first). Both still reverse the `128` Y sum. File first fixes
`+0xA10`, but the returned ID still lands in EAX and introduces `+0xA0A`.
Binding the factory result by reference and loading its word after the
snapshots instead moves later selectors. In the reproduced 170 and 135
links, C2 gives the Y field the same ID (`0x906`), but its factor key drops
from `0x2E025` to `0x20025` while the reader's rises from `0x2843D` to
`0x2845D`. `FactCanonSort` then moves the reader ahead of the field only
in 135. The nested field node hashes its base-address symbol, not its
member ID. For this node shape, the 16-bit key is the local-symbol hash
shifted by eight, plus the field opcode bias (`8`); the assignment proxy
adds `0x1D`. The base changes from symbol `0x33F` to `0x420`, so the shift
truncates the latter hash to zero. This predicts both the X and Y keys
in the read-only trace. The component references, axis array view, and
captured opcode tried in the same graph do not clear the whole-owner
regression. See `resume/trace-displacement-factor-key-audit.txt`,
`resume/trace-displacement-tree-digests.txt`, and
`resume/dispatch-displacement-base-lifetimes.log`.

Bind the Y-component pointer before the three displacement reads in
`128`, then use the ordinary world-component assignments in `191`.
Together these restore both arms and keep the paired-mask gain in `19C`,
without touching `114`. The 184 masked / 214 strict candidate repairs 16
more offsets than the cold 200 baseline and introduces none. All 195
selectors stay fixed; of the 770 fields, only the `112` master load moves
(`+0xACA` to `+0xAC0`, same symbol and target). Keep the file accessor
on a private dispatcher view of `SecondaryMasterView`. The equivalent
free accessor flips eight X-add bytes in `118`; the private member
preserves the 184 result and leaves the shared state header unchanged.
See `front184-normalized-delta.txt` and `front184-local-initializer-strict.log`.

The typed `114` slot can now reproduce the best 141 masked / 168 strict
body without the shared-header change. On the private-view 184 baseline,
combining the typed slot with the early Y pointer leaves six `128`
differences. Revert that pointer and advance the decoded-output cursor in
`156` together: either change alone shifts other entries, but the pair
restores every selector and the whole normalized 141 body. Strict replay
repairs 48 offsets against 184 and introduces only `+0xA0A` and `+0xA10`,
both in `114`. See `front148-motion-decoder-recombine.log` and
`front141-local-strict-sets.txt`.

Read-only C2 traces reproduce both the 143-residual link and its `114`
file-first variant. All 494 choices and physical costs are identical,
including the `133` EAX preference. The reordered snapshots exchange the
values assigned the ECX and EDX choices without changing the allocator's
choice sequence. That restores the saved-file store but not the saved-script
store. See `front143-144-c2-reproduction.txt` and
`front143-144-c2-choice-differences.txt`.

TH10's corresponding animation-set arms use a file-object factory. In a
TH11 diagnostic, moving the real factory body into an `AnimationFileView`
member, declared either `__thiscall` or `__stdcall`, preserved the native
112-byte normalized body, 11 field positions and `RET 0xC`. Calling that
member from `103`, `10D`, `112` and `114` left all 16,556 normalized caller
bytes unchanged, including argument setup and the saved-ID stores. The
receiver spelling alone does not explain these schedules. See
`front141-emitter-receiver-delta.txt`.

## Naming the layer base recovers the full `103` window

After the second script read, resolve the animation file first and save
`self->enabled` as `layerBase`. Add six in the factory argument. Naming
the final layer instead leaves part of the wrong argument setup. With
the `137` beam/slot source, the separate X form in `133` and indexed
output in `156` retain all 195 selector offsets. All 232 bytes of `103`
agree after replay within the 770-field dispatcher comparison.

That diagnostic is 148 masked / 168 strict. It reverses the X-add in
`128` and the world Y/Z adds in `191`, where the staged result stores
also move. The Y/Z load order already differs before `Color`; `X87Map`
does not introduce the reversal. Tracing reproduces both complete
normalized bodies. See `resume/front148-layer-strict.log`,
`resume/record191-trace-reproduction.log`, and `c2-record191-{137,148}.trace`
under `.analysis/gpt-6.2-sol-boss190/`.

The current cold dispatcher still has 156 strict differences after all
770 fields replay. In that context the same named layer base gets `103`
back to 232 matching bytes, but `19D` grows by six bytes and `1AC` shrinks
by six: the two arms exchange their shared X load. Using the unflagged
beam position helper in `19D` restores all 195 selector positions, but
moves the threshold field and regresses the packet bytes. Keep those
changes as separate controls.

Removing `128`'s separate Y pointer on top of the named layer base also
restores all 195 selectors, and leaves `19D` and `1AC` matching in full.
The complete replay now has 163 differences with one reviewed field move:
the master address in `103` is back at `+0x5DE`. The new loss is in `191`:
its world-path Y/Z add operands reverse and the Y store moves after the
Z spill (26 bytes). Other coordinate spellings did not fix that world
path without shifting the packet arms again. Debugger relinks reproduce both
complete dispatchers. At `Color` exit the maintained link reads local Y/Z
before world Y/Z, while the composition reads world first; `X87Map`
keeps that order. Anchoring the two additions on the unique
`EmitSecondaryHostRecord` call places the reversal earlier, in
`FactCanonSort`. For Y, the decisive local/world keys are
`0x0103FFF6`/`0x0103FF76` in the maintained graph and
`0x01030016`/`0x0103FF96` in the composition. Both low words increased by
`0x20`, which wraps the local key. Z does the same.

Inlining the single-use destination read in `19B` preserves the source
read before it and does not change that arm's bytes. In the composed
`103`/`128` graph it restores all of `191`, including the two field adds
and the Y store. The warm owner has 137 strict differences with 195 native
selectors and all 770 fields replayed. The seven remaining `128` differences
are in X, where the old graph had six in Y. In byte-identical relinks,
the X field/delta keys change from `0x2E025`/`0x2843D` to
`0x22025`/`0x2805D`. The later factor sort therefore selects the delta
first in the new graph. Reversing the written add cannot fix this; a
useful change must alter the field or delta's key while keeping the Y
schedule. See `.analysis/dispatch-child/` logs `record-emit-anchor`,
`record-key-scope`, `record-key-137-replay`, and
`motion-rebase-key-summary`.

On the 137-byte graph, reading the line packet's offset Y directly from
`recordOffset[index]` restores that add in `19C`. The rewritten aggregate
also splits `19D`'s shared local X load into one load per branch, adding
six bytes. A `double` X snapshot in `19D` shares the load again and restores
all selector offsets, but puts the load before the depth comparison instead
of after `FNSTSW`. That is also the remaining scheduling error in `1AD`.
See `.analysis/dispatch-child/packet-19c-{aggregate-19d-window,19d-x-double-window}.log`.

On the 128-byte counter graph, passing `self->recordLocal[index]` directly to
`AddPacketPosition` restores the whole 471-byte `19C` instruction window
under field masking. The six-byte X head merge moves from `19D` to `1AC`.
Tracing the four packet creation calls in byte-identical relinks shows why:
by Lower, `19D`'s shared local X has moved from first to second in both
adds, while `1AC`'s local X now leads both. The corresponding factor keys
move from `0x2E225` to `0x20225` and from `0x2C325` to `0x2E325`.
Reading the flagged packet's indexed local X directly repairs its relative
branch but leaves world X first in the absolute arm. The useful next target
is that remaining branch head, not another double snapshot. See
`.analysis/dispatch-child/packet-128-{exact-line-3019,exact-line-3243,x-source-good,x-source-split}.log`.

In the flagged world branch, return the sum through `AddPacketPosition`
with direct local-record and world-position arguments. Together with the
indexed relative X read, this makes both branches start with the same local
X load after lowering. VC9 merges the load late in `19D` and leaves `1AC`'s
heads split. The 471-byte `19C` window now matches after field replay, and
`19D` and `1AC` still match. The complete warm dispatcher drops from 128 to
124 strict differences, with all 195 selectors and 770 fields unchanged.
The debugger reproduces all 16,556 bytes. See
`.analysis/dispatch-child/packet-124-{clean-owner,x-source}.log`.

Applying the same world sum to the unflagged beam and naming the `133` X
sum before binding the offset record recovers all four packet windows,
including the full 510 bytes of `1AD`. Replaying the entire dispatcher
moves only the unflagged threshold field from `+0x3455` to `+0x344F` and
leaves 116 strict differences. This is a diagnostic: `128` gives back six
Y-add bytes. The Y delta keeps key `0x2807D`, but the selected position Y
falls from `0x2C025` to `0x28025`; the factor sort now puts the delta first.
See `.analysis/dispatch-child/unflagged-116-{review,128-delta}.log` and
`motion-rebase-{124,116}-trace.log`.

Reading the saved script first in `114` brings the dispatcher to 155
strict differences, but exchanges two wrong operand bytes for a new
wrong register at `+0xA10`. The script/file load order is native in that
control; the ID, script and file registers still need to rotate together.
Keep the 156-byte-difference maintained baseline rather than relaxing the
frontier guard for that trade. See
`.analysis/dispatch-child/{primary-residual-by-arm,install-primary-residual,install-frontier-guard}.log`.

## Separate the two beam-position lifetimes

In `19D`, fill a branch-owned vector through component assignments and copy
it to the flagged packet. Read local X inside each arm instead of binding
it before the threshold test. VC9 shares the X load between the arms and
places it after `FNSTSW`, as in the target. The 554-byte arm now differs
only in the two operand bytes of the relative Z sum. The threshold field
moves from `+0x305B` to the native `+0x3055`; its target is unchanged.

Keep `1AD` on its existing helper. Giving it the same branch-owned result
adds instructions and moves selector destinations. On the local 184
baseline the flagged-only change gives 174 masked / 200 strict, fixing 14
strict offsets with none new. All 195 selectors and 770 bindings replay;
the warm primary relink also retains the 309-byte exact position updater.
See `front174-beam-strict-sets.txt`, `front174-beam-scalar-ownership.log`,
and `position-front174-primary-diagnostic.log`.

For the relative Z sum, access the two record arrays directly instead of
reusing the vector references from the threshold and X/Y expressions.
This restores both the flagged `19D`/`1B0` arm and the line `1AC`/`1B1`
arm. Keep the line calculation separate from `19C`: changing their shared
helper shifts the following selector by six bytes. Reversing the sum or
splitting it into an assignment and `+=` did not change the flagged arm.
The clean combined build at `$HOME/th11-d170` replays the full 554-byte
flagged arm and 462-byte line arm (17 and 11 fields). Across the entire
owner it fixes `+0x3082`, `+0x3088`, `+0x32AF`, and `+0x32B5` with no
new strict differences: 170 masked / 196 strict, all 195 selectors and
770 fields. See `resume/dispatch-record-z-cold-audit.txt` and
`resume/dispatch-record-z-cold-oracle.json`.

The beam fix initially shortened `133` by four bytes on the 141-byte
baseline: VC9 loaded local X first and used `[EAX]` for the add. Compute the
sum in a named float before binding the offset motion record. This restores
the original 201-byte window and, with the `156` output cursor retained,
recovers every selector offset. The new diagnostic is **137 masked / 160
strict**, with all 770 fields replayed. Against cold 174 it fixes 48 strict
offsets and adds eight: two saved-register stores in `114` and the six-byte
Y-add reversal in `128`. The EAX-versus-ESI allocation in `133` is unchanged.
See `resume/recombine-beam-strict.log` and `resume/front137-strict-offsets.txt`
under `.analysis/gpt-6.2-sol-boss190/`.

## Unflagged beam: get the same leading X load in both branches

In `1AD`/`1B2`, the native `FLD [actor+0x1414]` sits between `FNSTSW`
and `TEST AH`. The maintained double snapshot puts it before the Z load
and compare. `X87MapGFxToSTx` already sees the shared X move before the
compare; the final `Schedule` pass does not move it. Naming the elevation
alone leaves the whole dispatcher unchanged. Naming the boolean before X
instead emits a separate boolean and grows the dispatcher by eight bytes.

The exact flagged `19D`/`1B0` window supplies a control. The second
`FgDoLateFlowOpts` call (VC9 RTM C2 RVA `0x48BD0`, return site
`0x125408`) moves the shared X load between `FNSTSW` and `TEST`.
`LoFinishFinalLower` leaves it inside the branches; `FgCodeMotion` and the
scheduler receive it already merged. A data watchpoint on the first X
load's predecessor records `FgTryHeadMerge` calling `FgDoHeadMerge`
(`0x4B2F0`); its write at `0x4B394` changes the predecessor from the
conditional jump to `FNSTSW`. The other X load disappears. Use the general
head-merge path as the control. This is not the separate
`FgTryCommonHeadMerge` path.

Removing the double snapshot in `1AD` starts the relative branch with
offset X and the absolute branch with world X. Direct record-field reads
restore the relative X and Y operand order. The absolute arm still loads
world X first, even with the TH10-style scalar constructor, a two-vector
constructor, or first-coordinate pointer views. With separate X loads the
whole owner is 16,560 bytes. Debugger links reproduced the maintained and
branch-local bodies.

Retain the shared X snapshot and read just the relative local Y through
`self->recordLocal[index]`. This restores the native Y load/add operands
at `+0x346C` and `+0x3472`. The cold dispatcher comparison changes only
those two bytes; all 195 selectors and 770 bindings are unchanged:
**133 masked / 156 strict**. All 27 affected exact units passed in 23
contexts in `$HOME/th11-dispatch-beam-y-cold`. See `resume/dispatch-beam-y-cold-audit.log`,
`resume/dispatch-beam-value-construction.log`,
`resume/dispatch-beam-field-origin.log`, and `c2-beam-x-predecessor.trace`
under `.analysis/gpt-6.2-sol-boss190/`.

The wider install graph can recover the X schedule. In `0x10D`, name the
master before clearing the slot, then snapshot the script and resolve the
file through the master. With branch-local X/Y record reads in `1AD`, this
changes the absolute arm's first load to local X, so C2 merges it after
`FNSTSW`. The 510-byte `1AD`/`1B2` window matches after pairing all 15 fields,
including the threshold moving to its native offset. The whole dispatcher
is still 16,556 bytes but matches only 160 selectors. `19D` now has separate
X loads (+6 bytes) while `1AC` acquires a shared one (−6); `191` loses five
bytes that reappear in `156`. Swapping the flagged and line position
helpers restores the line's length but leaves the flagged arm long and
shifts `1AD` six bytes late. The `0x103` named-layer control also merges
`1AD` X, but leaves ten bytes in that window and shifts two selectors.
See `resume/dispatch-beam-layer-window-audit.log`,
`resume/dispatch-beam-layer-graph.log`, and
`resume/dispatch-beam-neighbor-heads.log` in the same private directory.

Read world-branch X through the indexed local record in `191`, before
using the vector reference for Y and Z. The install graph gets back
191's five bytes, and `156` loses its five-byte drift. This gives
193 native selectors and keeps `1AD` at zero differences across 510
bytes and 15 fields. The two remaining displaced selectors come from
the shared X load moving between `19D` and `1AC`.

A second composition uses separate references to the local and offset
arrays in `1AD` and branch-local position values in `19D`. It recovers
all three packet extents but initially places them 16 bytes early. Name
the `133` X **sum** before binding the offset motion. That restores four
bytes in `133` and brings back the native six- and two-byte loop alignment
regions in `142` and `143`. C2 also restores the `191` and `156` extents. All 195 selectors
and 770 fields now replay in a 16,556-byte diagnostic. The line arm
replays all 462 bytes; `1AD` has only two relative-Y operand differences.
The whole owner still has 217 strict differences: the new offsets come
from X/Y/Z add schedules in `118`, `128`, `191`, `19C` and `19D`.
See `resume/dispatch-beam-record-index-x-audit.log` and
`resume/dispatch-beam-align-with-motion.log`. Keep the 156-difference
cold source until those schedules can coexist.

## Inlining the `133` merge changes the neighboring `128` body (2026-12-15)

Moving `133`'s position merge and motion reset into a force-inlined helper
leaves `133`'s bytes unchanged. It does change the X-add operand order in
`128/129`, recovering that 119-byte window and removing seven byte differences
without moving any selector or linked field. The full incremental candidate
has 410 masked differences and 455 after the 770-field replay.

Using the existing vector-add helper to refresh world position in `118/11A`
recovers its 181-byte window. That control also undoes the `128` gain and
changes the first two pattern-store addresses in `199`, so keep it separate.
See `motion-merge-raw-delta.txt`, `motion-merge-inline-self-draft-strict.log`,
and `motion-world-remote-deltas.txt` in `.analysis/gpt-6.2-sol-boss190/`.

## The dispatcher supplies `UpdateSecondaryActorPosition`'s private ESI entry

The isolated lifetime probe produces a 310-byte position updater. Linking
its real dispatcher callers instead gives the native 309-byte extent,
ESI receiver and EBX world-position base. In that context the original
source differs at 70 masked bytes, all in the vector arithmetic and copies.
Name the world motion for the vector reads and X clamp, but keep the Y
clamp and velocity destination on the actor. Writing the summed position
and final local displacement through output references recovers the native
x87 order and the reused `ESP+0x10` vector home. Returning both vectors by
value instead can reproduce the instruction order but leaves eight extra
stack bytes and shifts the two sets of home operands.

Promoting the lifetime object to primary in a warm link with the tracked
417-residual dispatcher matches all 309 bytes after replaying the call to
`ComposeSecondaryMotion` and the `0.5` load. The dispatcher keeps the same
extent, destinations and residual offsets. See `front162-position-two-windows.log`
and `position-tracked-primary-diagnostic.log` in
`.analysis/gpt-6.2-sol-boss190/`. The cold primary-TU comparison with the 210
source also matches all 309 bytes and two fields (`position-cold-exact.json`).
The lifetime TU's four existing exact owners also pass in its narrow cold
context. The tracked 174 dispatcher retains the exact position body in the
combined cold family; all affected units passed (`resume/combined-affected.log`).

## `11D`'s selected speed restores the tween stack homes (2026-12-15)

The TH10-style ternary selects a separate angle result rather than rewriting
its operand. That fixes both exchanged entry homes in the TH11 dispatcher,
but the first build was short in `11D`: the normal-speed arm lacked the native
float store/reload. Naming its selected speed restores the full 509-byte case.
`100`, `121`, `124`, and `12D` also have no byte differences after field replay
in the resulting layout. Those cases use the same reallocated stack homes;
no change to their motion operands was needed.

The first matching `11D` layout still shortened `191` by five bytes: VC9
loaded world X before forming the indexed record-local address. Sharing the
position temporary across both `191` branches and using the vector sum helper
restores the indexed X load and all 195 selector destinations. The same
helper in `118` restores that case. Retaining a typed factory result and the
post-call selection values in `114` then fixes `128` and part of `1AC`, while
leaving `114` unchanged. The incremental build has 232 masked differences and
265 after replaying all 770 fields. Using ordinary vector assignment in the
beam and line packet helpers instead of `memcpy` then restores the two `199`
indexed addresses without changing the packet bodies. This candidate has
210 masked differences, all at offsets already recorded by the 502-byte
frontier. Draft replay leaves 243 differences. See
`spell-11d-short-branch-deltas.txt`, `spell-247-strict-partition.txt`, and
`spell-210-packet-copy-raw-delta.txt` in
`.analysis/gpt-6.2-sol-boss190/`.

## `114`'s factory result and snapshots compete for three registers (2026-12-15)

Reading and clearing the installed slot through `AnimationVmId`, then
snapshotting the script and file after creation, recovers `114`'s setup and
load order. Its full 111-byte window has six register-operand differences:
VC9 assigns the new ID, script and file to EAX/ECX/EDX; native uses
EDX/EAX/ECX. The read-only C2 trace shows priority 28 for all three. The
new ID prefers EAX by one cost unit, then interference removes EAX from
the script and file candidates. The name-tagged and traced links reproduce
all 16,556 bytes of the ordinary diagnostic build.

That source first shortened `133` and displaced several subsequent loop
entries. Naming the counter record after the spell factory call in `156`
restores all 195 selectors and brings the decoder back to its shape in the
210-residual control. The resulting candidate has 174 masked differences
and 204 after replaying the 770 fields. The only normalized byte changes
against the 210-residual control are in `114` and `128`; the latter's Y
addition regresses by six bytes. See `c2-front212animation.trace`,
`front174-case-shapes.txt`, and `front174-strict-partition.txt` in
`.analysis/gpt-6.2-sol-boss190/`.

Binding `114`'s flag word through a reference restores all six `128` bytes
but reverses one `191` sum, adding two bytes there. Naming the two bit masks
in `133` then removes eight differences in `19C` and changes no normalized
bytes in `133` itself. The resulting incremental owner has 162 masked and
192 strict differences with all 195 selectors and 770 fields replayed.
Four offsets are new against the tracked frontier: two in `114` and two in
`191`. See `front170-residual-map.txt` and `front162-normalized-delta.txt`
in the same evidence directory.

On the 137-residual beam/merge diagnostic, loading the file snapshot
before the script gives the file ECX and gets its store at `+0xA10` back.
The remaining newly differing offsets are `+0xA0A` and the six `128`
Y-add bytes. The complete comparison has 161 strict differences across
16,556 bytes, with 195 selectors and 770 fields rechecked. Using `memcpy`
for the two snapshots or naming a default-constructed result gives the
same linked body. It still loses an instruction byte in `114` and is not a
replacement for the tracked source. Volatile reads of either snapshot or
Y operand change the dispatcher as a whole, including two extra linked
fields; do not use them to reverse a local addition. See
`resume/strict-selection-recombine.log` and
`resume/dispatcher-register-y-bank.log`.

On the scalar-spell baseline, typing only the first `114` slot reproduces
the file-first body without changing the shared actor header. In the cold
`$HOME/th11-dispatch-slot-cold` link, `114` falls from 51 to seven strict
differences in its 111 bytes. The only moved linkage is the master load,
from `+0x9BF` to the native `+0x9B9`. The dispatcher moves from 196 to 158
strict differences with all 195 selectors and 770 fields; the seven new
offsets are the saved-script store at `+0xA0A` and six bytes of `128`'s Y
sum. The 1,808-byte spell body has the same replayed digest. Naming
`103`'s layer base and using ordinary Y access fixes all of `103` in the
warm link, but reverses the X sum and reschedules `191`, so keep it private.
See `resume/dispatch-slot-cold.log` and
`resume/dispatch-scalar-publication-combine.log`.

The `19C` improvement also works without the new `114` source. Starting at
the cold 210-residual candidate, add the named masks and bind `156`'s counter
through a reference. The masks alone shrink the owner by eight bytes; the
counter reference alone leaves every normalized byte unchanged. Together
they change only eight bytes, all in `19C`, retaining all 195 selectors
and the identical 770-field manifest. The incremental result is 202 masked
and 235 after field replay, with no new masked offsets. See
`front210-mask-counter-normalized-delta.txt` and
`front210-masks-and-counter-draft-strict.log`.

## Taking the VM reader's index address changes the dispatcher ABI

At `45D550`, the native float reader saves the incoming ECX value with
`PUSH ECX`, then uses that slot for the typed pop result. Underflow
returns the original bits. The wide VC9 link currently has a separate
store of ECX and is 179 bytes against 175. Passing the actual index
parameter's address to the pop removes eligibility for the private
register argument: the reader returns with `RET 4`, and all dispatcher
call sites change. Passing a copy through an inline helper preserves the
plain `RET` but still materializes an explicit store. Keep the maintained
reader until a source shape recovers both the slot and the ABI. Evidence:
`.analysis/gpt-6.2-sol-dispatch/reader19-{fallback-slot,popped-value}.log`.

## The mesh-start and progress-set cases already match their complete windows

In the ranked-reader cold dispatcher, `1B8` and `158` have no literal
differences. Their 172- and 26-byte intervals pair all 16 address fields,
including the mesh constructor and allocation calls and the progress
receiver address. The ordinary case diagnostic flags the constructor
and progress method because their native and linked names differ. The
mesh constructor body itself remains open. See
`.analysis/gpt-6.2-sol-dispatch/case20-mesh-progress-reviewed.txt`.

## The laser manager keeps an explicit traversal cursor (2026-12-02)

The complete 16-/29-byte helpers at `0x424910`/`0x424920` identify manager
`+0x478` as a cursor: begin copies `head.next`; next advances along node `+8`
and returns zero when already exhausted. Both have complete natural source and
strict normal-COFF equality, including their sole global pointer fields.
The positive main branch in next preserves the native out-of-line null return;
an early null return emits 27 bytes instead of 29. See
[traversal helpers](LASER.md#traversal-cursor-and-complete-iterator-helpers-2026-12-02)
for the full boundary and compiler evidence. Original TU partition remains open.

## The real collision body restores EAX point passing at the laser caller (2026-12-02)

The complete 639-byte helper at `0x432070` now has natural C++ source shared by
the line and infinite laser callers. Its ordinary `__stdcall` declaration plus
the real definition lets VC9 choose point in EAX and three stacked floats with
RET12; no ABI declaration change is needed. The maintained Update context now
uses that definition. Ordered outside rejection preserves unordered overlap
through both outer/graze and inner/hit tests.

Three-dimensional output-vector operations recover the helper's 52-byte local
area; two-dimensional value helpers used 28 bytes and three-dimensional value
returns used 60. The helper remains 643 bytes against 639, with seven resolved
fields and 481 differences. A read-only C2 trace exposes the initial candidate's
stack-color merging, and debugger/ordinary links have identical 6,246-byte text.
See [shared laser collision](LASER.md#shared-laserplayer-collision-and-the-recovered-point-interface-2026-12-02)
for target evidence, controls and the remaining stack/register/FPU gap.

## The line update's positive growth predicate preserves unordered behavior (2026-12-02)

At `0x425DF1`, the target grows length only when request `+0x10` is strictly
greater than current length. Unordered inputs take the moving path. Ghidra's
inverted `<=` hypothesis would instead grow on unordered inputs; retain the
positive source condition. The complete 1,175-byte update also confirms that
the viewport return needs both endpoints outside, collision starts at one tenth
of the line with tested length `4/5`, and second-VM execution requires ordered
equality of travel offset to zero.

The full source currently generates 1,174 bytes with 34 resolved fields; stack
and helper-interface differences remain. The external collision helper receives
its point in EAX, while slot 6 takes two real pointer arguments plus two flags.
See [complete line update](LASER.md#complete-line-update-2026-12-02) for full
target evidence, predicates and bounded compiler controls.

## An independent renderer caller restores the laser draw interface (2026-12-02)

The 181-byte line draw at `0x426160` needs both its real renderer-owner body
and a caller with a dynamic renderer. With only the laser's global renderer,
VC9 RTM `/O2 /Ob1 /GL` specializes that input away and emits 169 bytes. A
generic caller restores both native ECX loads and complete 181-byte/12-field
equality. The second VM draws on ordered equality to zero, including either
signed zero; NaN skips. See [line draw](LASER.md#complete-line-draw-and-the-renderer-input-2026-12-02).

The separate spawn gap survives adding the complete real ECL instruction
processor: its request remains on the stack and the source callee retains
RET8. Inspect callee parameter optimization next; another generic/local request
caller has not helped.
Putting factory and reflection into one TU in either definition order also
retains the same 641-byte/19-field/459-difference reflection result. These
bounded controls leave source signatures unchanged; see the topic note for logs.

## Laser initialization uses two different VM binding paths (2026-12-02)

The complete 636-byte line initializer installs the sprite callback and owner
before calling `BindAnimationFileScript` (`0x44ADA0`), which preserves them.
Its second VM instead uses `BindAnimationScript` (`0x44ACD0`), which resets the
VM again. Both then receive event 2 and an explicit execution call. Substituting
one binder for the other changes the first VM's callback state.

The shared 59-byte callback at `0x425330` reads signed type/color at laser
`+0x43C/+0x43E`, preserving the incoming sprite if the type's first sprite is
negative and otherwise indexing `sprite + 3 * color`. The request's spawn sound
at `+0x1DC` is separate from the command sound at `+0x1E0`. Direct Ghidra and
independent complete PE review are linked in [LASER](LASER.md#line-initialization-and-shared-sprite-callback-2026-12-02).
The callback is canonical exact under a complete cold linked proof with both
table fields replayed; all 43 existing exact header consumers also pass.
The initializer remains nonexact; its first VC9 RTM `/O2 /Ob1 /GL` contribution
is 600 bytes against the reviewed 636-byte target. Direct embedded-VM member
accesses advance it to 618 bytes and preserve the native separate flag stores;
a cached VM pointer combines them. Frame/register and float-selection gaps remain.

## Real timer and sound bodies recover the laser angular-step interfaces (2026-12-02)

The complete 248-byte line-laser slot at `0x425AD0` reproduces every byte and
all four fields with direct pattern accesses, a local duration, and the real
`StageTimer.cpp` / `MeshEffects.cpp` supports. Their natural declarations let
VC9 RTM `/O2 /Ob1 /GL` choose the observed ESI timer/sound inputs. Ghidra's
apparent integer return belongs to the final timer call; the vtable slot is void.
The canonical complete-owner proof and all 45 affected exact replays pass;
see the linked topic note for the final proofs.

The neighboring 639-byte reflection owner is a separate gap. Its spawn needs
EDI request plus stack kind, while the current source callee retains two stack
arguments. A real `StageEmbeddedVm` constructor removes the extra spawn EH frame
but does not recover that interface. The outer test includes the field boundary;
the four reflection tests are strict and independent. See
[angular stepping and reflection](LASER.md#angular-stepping-and-boundary-reflection-2026-12-02)
for complete target review, compiler controls and the next action.

## A real log caller preserves whole-file arguments and the CRT boundary (2026-12-02)

With VC9 RTM `/O2 /Ob1 /MT /GL`, configuration-only calls specialize
WriteWholeFile's filename and constant length away. The real 98-byte log
flush supplies `./log.txt` and `strlen`, restoring native EDI filename/EBX
length and WinMain's final loop registers. The complete log owner and all
13 fields cold-replay exactly; its generic utility role leaves origin
indeterminate. An ordinary-COFF probe also preserves the CRT's four-argument
WinMain call: a direct `/GL` probe had allowed RET4 despite the correct
four-argument declaration. See [application boundaries](RUNTIME_APPLICATION.md#log-output-and-the-four-argument-entry-boundary).

The log end/error fields at +0x2000/+0x2004 exceed the diagnostic anchor's
four-KiB storage and can coincide with unrelated anchor names. Resolve the
observed source member rather than treating that public label as data
ownership evidence. The strict log unit explicitly binds both member addends.

## The real application caller closes all three frame bodies (2026-12-02)

Under VC9 RTM `/O2 /Ob1 /MT /GL`, the actual WinMain call graph restores
the complete 358/418/307-byte frame owners. RunFrame's fourteen remaining
differences were early status assignments moving across three register pops;
arithmetic/assigned returns and `/EHsc` did not change them. Connecting the
real application, logs, input, renderer and whole-file boundaries closes all
three public primary-TU contributions and their 91 address fields. Keep an
independent chain receiver in the probe: singleton-only calls erase its
argument. Two cold contexts pass in 50 seconds. See [the frame proofs](FRAME_LOOP.md#complete-frame-closure-through-winmain-2026-12-02).

The application also establishes the shared frame root at MainRuntime+0xB08,
its flag field at +0xB40 and the CreateMutexA HANDLE at 0x4C9898. Direct
application-field receivers remove a cached root pointer and restore the
0x12C WinMain frame, while the complete application owner remains nonexact.
See [application state](RUNTIME_APPLICATION.md#shared-frame-state-and-compiler-findings).

## Observed dispatcher locals restore register allocation (2026-12-02)

In TH11's 352-byte update-chain owner, the count and next-node snapshot are
both stored on the stack. Preserving those local accesses with volatile
declarations lets VC9 RTM `/O2 /Ob1 /MT /GL` choose native EBX for the manager
and EBP for the cached EnterCriticalSection pointer. The complete public
primary-TU contribution, including its nine-entry table and all 26 fields,
then cold-replays with zero differences. Next-node alone leaves 312 bytes;
the count's storage matters as well. See [the update dispatch closure](CALLBACK_CHAIN.md#observed-count-and-next-node-snapshot-close-update-dispatch-2026-12-02).

## Frame scheduling has separate update-admission and presentation paths (2026-12-02)

Native TH11 0x446080 and 0x446420 own complete 358/418-byte frame loops.
The former optionally advances a 60 Hz deadline before every update and uses
adaptive presentation. The latter samples time, handles rollback, sleeps
when ahead and admits updates only after the deadline falls behind; its
idle path leaves elapsed time unchanged. Both have stack receivers and RET4.
Direct-call VC9 `/GL` probes specialize that receiver into a register;
smaller bodies in that context do not establish the native boundary. The
maintained generic-address context retains RET4 but still has stack-alignment
and receiver-register gaps after closing the update-manager boundary.
See [the complete frame-mode findings](FRAME_LOOP.md#complete-frame-closure-through-winmain-2026-12-02).

## An observed vector input can fix operands while changing temporary slots (2026-12-02)

In the VC9 RTM `/O2 /Ob1 /EHsc /GL` value-return tween experiment, making
the second control addition's left vector a const volatile reference fixes
all four remaining operand bytes and preserves Hermite scheduling. The
complete 883-byte owner then differs at six stack displacements instead:
its temporary uses ESP+14/18/1C rather than ESP+20/24/28. Operand agreement
and temporary-slot agreement need separate inspection even at equal length.
The two full-owner comparisons and failed copy controls are linked in
[the bullet findings](BULLET.md#observed-control-operands-preserve-hermite-but-move-the-temporary-2026-12-02).

## Compare stack operands before reporting a codegen frontier (2026-12-01)

A normalized instruction comparison that replaces all hexadecimal operands
also hides stack offsets and frame sizes. The 624-byte spell updater's older
165/167 instruction alignment concealed an 8-byte larger frame and shifted
vector slots. Full field replay exposes 12 differing bytes. Use complete byte
comparison to describe the remaining gap; normalized alignment only locates
candidate regions. See the latest [spell updater review](SECONDARY_SPELL_STAGE.md#full-byte-updater-replay-exposes-the-stack-layout-gap-2026-12-01).

## Real document cleanup restores an ASCII destructor's receiver lifetime (2026-12-01)

For TH11 v1.00a with VC9 RTM `/O2 /Ob1 /EHsc /GL`, adding the actual document
destructor TU to the ASCII lifecycle context removes two argument pushes and
keeps the ASCII object in EBX across unregister operations. The unchanged
source then matches its complete 475-byte public owner and all forty fields,
including the owner-named EH handler address. The narrow context was
477 bytes/162 differences. Keep this separate family so existing lifecycle
receipts remain valid. See the [complete destructor proof](ASCII_LIFECYCLE.md#real-document-cleanup-closes-the-475-byte-destructor).

## Observed record reads do not preserve a later difficulty index (2026-12-01)

In TH11's 1,292-byte scene initializer under VC9 RTM `/O2 /Ob1 /EHsc /GL`,
an observed score read recovers the initial EAX difficulty choice but also
ends that value's lifetime before two later table accesses. The extra reload
and changed record addressing still leave the complete owner nonexact. A plain captured index
still leaves the old 75 differences; combining it with the observed read
changes entry scheduling. Preserve the current source and keep EAX live
through both record reads when testing the next form. See the
[scene-initializer evidence](RUNTIME_GAME_SCENE_INITIALIZATION.md).

## Real clock callers restore timing-settlement stack layout (2026-12-01)

The 368-byte spell settlement needs the actual presentation caller in its VC9
LTCG context. An isolated checksum probe gives a 380-byte body with 64-byte
stack realignment; `PresentRuntimeDevice` removes that prologue. Native also
stores both raw elapsed and elapsed-minus-residue to the packed stage field.
Retaining those stores and capturing the record-table root restores 368 bytes,
with the first 247 bytes agreeing after full field replay. Forty tail bytes
still differ, so the owner remains a frontier. See the latest
[settlement finding](SECONDARY_SPELL_STAGE.md#timing-settlement-restores-the-full-extent-and-floating-prefix-2026-12-01).

## Singleton-only callers can erase native LTCG arguments (2026-12-01)

The spell HUD's actual ASCII/lookup/renderer callees recover its private call
registers, but a family that always passes `g_RenderBatch` lets VC9 remove
three renderer loads. Its 352-byte body then lacks exactly those 18 bytes of
the 370-byte target. Keeping independent renderer/VM/ID inputs in an ordinary
compile-only probe restores all three loads and a complete zero-difference
owner with 24 address fields. Also reload the manager at the third print as
the native does; caching it changes EDI lifetime. See the latest
[spell HUD finding](SECONDARY_SPELL_STAGE.md#complete-370-byte-hud-through-real-callees-and-independent-renderer-inputs).

## Contiguous vector intermediates restore the spell updater frame (2026-12-01)

A pair of real three-float interpolation values restores the 624-byte updater's
native frame size and vector slots. Separate aligned locals left an eight-byte
gap. A double observation of stored Y and rounded scaled Z then preserves the
native x87 operand order without extra instructions. The full owner matches
all 624 bytes and sixteen fields. Replacing the unused-context lookup adapter
with the actual two-input `FindAnimationVmById` source preserves that result
when the compile-only caller keeps renderer/ID inputs independent. See the
[complete updater finding](SECONDARY_SPELL_STAGE.md#complete-624-byte-updater-with-contiguous-interpolation-values).

## Direct record receivers close the timing-settlement tail (2026-12-01)

Use the record table as a receiver directly in each live/replay branch rather
than caching its pointer before the mode test. With ordinary inline record
and code accessors, VC9 restores the delayed game load, table load after CMP
and EAX/ECX replay registers. The complete 368-byte owner then matches all
94 instructions and sixteen address fields; caching the typed receiver still
leaves forty differences. See the [settlement closure](SECONDARY_SPELL_STAGE.md#complete-timing-settlement-through-direct-record-receivers).

## Keep the initialization switch cells after the last RET (2026-12-01)

The initializer's 1,777-byte code span omits three alignment bytes and seven
owned switch cells. Full ownership is 1,808 bytes through 0x40CD5F. Ghidra's
seven external-to-code table references all originate inside that complete
owner; the next function starts at 0x40CD60. The fresh compiler contribution
also includes its own trailing table. Compare both full contributions; the
old instruction to exclude the target table was wrong. See the
[ownership review](SECONDARY_SPELL_STAGE.md#the-initialization-owner-includes-its-switch-table).

## Spell-name intrinsic and physical records restore initializer codegen (2026-12-01)

With the actual VM/text/sound callees under VC9 RTM `/O2 /Ob1 /EHsc /GL`,
intrinsic `strcpy` restores the initializer's EAX name argument and RET8.
Explicit switch-path overlay calls and per-call event-file reads recover
all eleven factory sites. A 0x90-byte record with its count at +0x84,
plus separately observed selector rereads, restores the native count-update
receiver and fifteen consecutive instructions. The full 1,808-byte owner
still differs: candidate 1,828 bytes, 101 fields, 1,202 differences and a
0x3C-byte local frame instead of four bytes. Whole-ID assignment and an
inline scalar-ID wrapper do not fix return-slot reuse. See the
[initializer codegen finding](SECONDARY_SPELL_STAGE.md#real-initialization-callees-restore-the-name-abi-and-record-accesses).

## Relocation targets must match the named symbol (2026-11-22)

Both comparators bind the candidate side of a relocation through the MAP
symbol, but take the original side from the manifest's `target`. A source
call to the wrong function therefore passes if its target is set to the
original callee. This happened once: `DrawSecondaryProgramBrowser`
(0x438E70) called `AsciiManagerPrint` (0x4015A0) nine times while every native
call goes to `AsciiManagerPrintSmall` (0x401600). A second, harmless case
reused the `InputAcquireHook` symbol (0x459BC0) for the distinct one-byte RET at
0x41F6E0. Both sources were corrected and both owner units pass strict cold
replay with the native callee symbols.

`validate-tracking.py` now rejects the pattern for exact units: a symbol owned
by an exact unit must target that unit's address, one symbol may name only one
target, and an exact row's size must equal its `functions.csv` extent.
Symbols that resolve to diagnostic link anchors still rely on manual target
review, so check the callee's identity in the target, not only its address.

## Lessons from TH09 that apply to TH11 (2026-11-22)

TH09 (VC7.1 13.10.3077, no `/GL`) reached 1,036 exact functions mostly by
changing compile context rather than flags. The applicable lessons, with the
TH09 commit that demonstrated each:

- Hand-merged tails in one switch handler can move registers in other
  handlers of the same interpreter. Plain per-handler statements let the
  compiler do the merging (RunEcl, `5fc16212`). This is the first thing to
  test for `ExecuteAnimationVm`'s EBX-versus-EDI VM pointer: isolate handler
  groups in scratch to find which ones decide the allocation.
- A visible callee body changes caller scheduling and register choice far
  from the call, even when it is not inlined (`352d8577`, `e2c63478`,
  `eeab4cf1`). Under TH11's `/GL`, "visible" means compiled as `/GL` code in
  the same link. Opaque diagnostic anchors behave like declaration-only
  callees.
- Block-scoped locals, not function-wide temporaries, restored a native frame
  size and input registers (`c309298a`). Relevant to the 0xCC interpreter
  frame.
- Real headers and types beat locally invented helper views (`81b307f0`,
  `5be571a8`).
- A destructor's initial EH state of 1 rather than 0 usually means one more
  member or base with a non-trivial destructor. Decode the native FuncInfo and
  unwind map before editing the body (TH09 EH comparison, `33eb1939`).
  Confirmed for TH11 VC9: `~SecondaryEclDebugOwner` (0x40D320) became exact
  once the +0x2C8 `StageEmbeddedVm` from unwind state 1 was declared; its
  inline destructor was already visible as the body's final free/clear of
  +0x6C8, so that explicit cleanup had to go
  ([SECONDARY_DEBUG_LIFECYCLE](SECONDARY_DEBUG_LIFECYCLE.md)).

VC7.1 backend addresses, its allocator heuristics and `/Gr` defaults do not
transfer. TH09 traced `c2.dll` in a debugger to explain ties; for TH11's
LTCG, code generation runs in the linker-loaded `c2.dll`, which would need a
separate investigation.

## The target names its source files and classes (2026-11-28)

**Source-file markers give the TU link order.** `.rdata` keeps 110 strings of
the form `.\src\game\laser.cpp:115 LaserInf` (allocation/assert tags whose
code use compiled away). No code references them, but each stays in its own
TU's `.rdata` contribution, so their order is the link order: `game/` files
alphabetically (ascii, background, bomb, bomb_ma, bomb_rc, bullet, card,
eclview, effect, ending, enemy, fps, front, game, hint, item, laser, loading,
mother, pause, player, replay, score, smollscore, spttest, title), then
`pack/` (_ArcMngr, File, LzssUtil, ResFile), `core/` (main, screen, sound,
sprtanim, sprtfunc, sprtlib, zunlib, zwave) and `script/` (sptcmd, sptlib).
Files without tags (stage, ecl, ...) are absent from this list. The marker
spans run 0x4938A0..0x497E48; the pooled `__real@` float constants start at
0x497E48 and the CRT data follows near 0x498500.

`.text` follows the same order. Attributing each function's direct `.rdata`
operands to the marker spans gives a mostly monotone partition: ascii from
0x401000, card around 0x40C4A0, eclview 0x40D600, enemy 0x40FF10..0x418460,
fps 0x419EA0, game 0x420390, hint 0x421BD0, laser 0x424830, loading
0x4294B0, mother 0x429650, pause 0x42BFE0, replay 0x436330, title around
0x43AAD0, then pack 0x4415C0.., core main 0x445510, sound 0x449140,
sprtlib 0x454360, zunlib 0x4571A0, zwave 0x45A450. Span edges are approximate:
a TU's other string literals can precede its marker (`bullet.anm` at 0x493ABC
lies between the bomb_rc and bullet markers and is used by bullet, laser and
stage code), and pooled literals sit with the first TU that defines them.
Single-function outliers usually reference another TU's data, so treat one
vote as weak and a run as strong. This is TU evidence for grouping new source files, not an
exact claim; the reconstruction's own file split predates it.
Tools: `.analysis/claude-srcfile-map.py` (string list),
`.analysis/claude-tu-partition.py [--functions]`; outputs in
`.analysis/claude-tu-partition*.txt` and `claude-srcfile-strings.txt`.

**RTTI is present for virtual classes.** `.analysis/claude-rtti.py --slots`
lists every complete object locator with its vtable and slots
(`.analysis/claude-rtti.txt`). Game classes: `AsciiInf` and `TitleInf`
(both derive from `TaskInf`), `SptResourceInf`, `SptInf`, `EnemyInf : SptInf`,
`EclResourceInf : SptResourceInf`, `LaserDataInf` with `LaserLineInf` and
`LaserInfiniteInf`, `Pbg::IFile`, `Pbg::File`, `Pbg::MemFile`,
`Pbg::ResFile`, `ThreadInf`, `D3DThreadInf`, `CSound` and
`CStreamingSound`. Use these names for new source. Existing "Secondary*" views
often describe the same objects: `g_SecondaryClearManager` (0x4A8E94) is the
laser manager and `SecondaryClearObjectView` is `LaserDataInf`; see
[LASER](LASER.md).

## Manager lifetimes share one template (2026-11-28)

Laser, auxiliary owner, item, bullet, hint and pause-session managers are all
written the same way, and new ones can be reconstructed from `src/Laser.cpp`,
`src/Item.cpp`, `src/Bullet.cpp`, `src/Hint.cpp` or `src/PauseSession.cpp`:

- Create: `new T` whose constructor runs member constructors, then
  `memset(this, 0, sizeof(*this))`, sometimes `flags |= 2`, and publishes the
  global; then `Initialize(self)` and `delete self` on failure.
- Initialize: optional document load with `AppendLog` on failure, then two
  chain elements built inline (`flags &= ~1` constructor, callback, extra
  callbacks cleared, context, `flags = (flags & ~2) | 1`) and registered with
  the manager's update and draw priorities.
- Destructor: both elements unregistered under the chain lock (the
  `EnterCriticalSection`/`LeaveCriticalSection` pair around
  `UnregisterChainElement`), resource release, global cleared.
- Delete: `T *self = g_T; if (self) delete self;`, as `DeleteTitleMenu`.
  `delete g_T;`, `if (g_T) delete g_T;` and a local without the test all
  load EAX and copy it inside the branch.

- The constructor is sometimes out of line (hint 0x420E90, pause 0x42BBF0,
  ESI this) and sometimes inlined into the create function (item, bullet).
  Member constructors (timers clearing flag bit 0, selection initializers)
  run before the memset and survive it in the code.
- An unreferenced compiler scalar deleting destructor (destructor, delete,
  return this) often follows the create function (0x401440, 0x42BEF0).

Link the real `ChainRegistration.cpp` and `ChainRemove.cpp` (and
`AnimationDocument.cpp`, `LogBuffer.cpp` and the document load probe when a
document is loaded) and give the probe generic calls to every shared helper,
or LTCG specializes their arguments.

## Open: when a private parameter arrives in EAX (2026-11-28)

LTCG usually passes a private `this`/manager parameter directly in the
callee-saved register the callee keeps it in (EDI or ESI; the chain callbacks
then save that register around the call). Some native functions instead
receive it in EAX and copy it at entry: the pause-session update 0x42BF30
(EAX, kept in EBX, so its callback is `mov eax, ecx; jmp`), the ascii
initializer 0x401080 (EAX, kept in EDI) and the pause-session destructor
0x42BDC0. Our builds reproduce EAX for the destructor but choose EDI for the
pause update and the ascii initializer. Member versus free function, linking
the real bodies of every callee, and probe variants did not change it for the
pause update. The menu draw callback 0x439F20 got its EAX bridge only once the
real title caller was linked (TITLE_MENU_LIFECYCLE), so the deciding input may
be another caller or the registration site; this is the next thing to test.

## AnimationVmId has an empty default constructor (2026-11-28)

The pause-session constructor builds a `PauseMenuView` whose `root` and
`backdrop` are `AnimationVmId` members, and the native constructor writes
nothing there before its memset, so `AnimationVmId() {}` is empty. Adding it
changed no generated code; about 300 exact units include the header, so their
receipts had to be replayed (`--file src/AnimationVmId.hpp`).

## item.cpp needs /EHs, not /EHsc (2026-11-28)

The item manager destructor (0x423330) has an EH frame and takes `this` on the
stack. Its body only calls `EnterCriticalSection`/`LeaveCriticalSection`
imports and `UnregisterChainElement`, then the item array (members with
destructors) is destroyed. Under `/EHsc` extern "C" functions cannot throw and
LTCG proves `UnregisterChainElement` nothrow, so the frame disappears and
`this` moves to a register; under `/EHs` both the destructor and
`CreateItemManager` match byte for byte. Laser and auxiliary-owner
destructors call the same functions but have no destructible members, so
they cannot tell the two models apart. Treat `/EHs` as the likely game
profile and try it first when an EH frame or a stack `this` is missing; the
existing `/EHsc` exact units have not been re-proved with it.

## Where build and replay time goes (2026-11-28)

Every Wine launch in this game is serialized by the shared Factory lock, and
`winepath -w` is a full launch (about 1 s). The build used to run 7 per
compile and about 41 per context; `scripts/winpath.py` now converts paths
in-process, so a compile takes about 1 s instead of 6.5 s. Per-compile
compiler hashing and the per-run manifest validation are gone too (identity
is checked once per run and bound in receipts; `build-match-unit.py --check`
still validates the manifest). Parallel Wine work cannot help while the
Factory lock holds. The remaining cost is recompiling the same support
sources in every context (2,636 compiles, 585 distinct) and the 30 contexts
with 16-215 sources that each prove one or two small units; move those units
to narrow contexts when touching them.

## 0x4021A0 is the compiler's vector constructor iterator (2026-11-28)

0x4021A0 (33 bytes; ledger name `ConstructSecondaryPlayerElementArray`) is
VC9's `vector constructor iterator` (`??_H`) under LTCG: count in EAX,
array in ECX, constructor in EBX, element size on the stack, calling the
constructor with ECX = element. Our builds emit the same helper whenever an
array member has a constructor and no destructor, which is why the withdrawn
`SecondaryActorStateConstructor` now links as one call to it. It is
compiler-generated, so its row should eventually move to an excluded
compiler-generated origin rather than be matched from hand-written source.
The timer-constructor restore is the real fix for 0x410440.

Restoring it touches 336 of the 546 exact units through transitive includes;
`scripts/replay-exact-units.py --file src/StageResource.hpp` selects them.

## Plain-ABI leaves can still need /GL (2026-11-28)

`PauseSelectionComparisonView::IsDifferent`/`IsSmaller` (0x42F340/0x42F350,
14 bytes, ordinary `__thiscall`) load `value` into EDX in the target. A
normal-COFF build of the same source reuses ECX (12 of 14 bytes); a tiny `/GL`
context whose probe calls both gives EDX and zero differences. So when a
plain-ABI leaf misses as normal COFF only by register choice, retry it in a
small linked context before changing its source.

## The FSINCOS polar helpers are ZUN inline assembly (2026-11-28, revised 2026-12-22)

0x424670, 0x4197B0 and seven more copies are byte-identical 30-byte bodies:
`push ecx; mov [esp], ecx; mov eax, [esp]; fld angle; fsincos; fmul r;
fstp [eax]; fmul r; fstp [eax+4]; pop ecx; ret 8`. The store and reload of
ECX is what VC9 emits for `mov eax, this` inside an `__asm` block. The full
list is 0x40B9D0, 0x4197B0, 0x419BB0 (two radii, `ret 0xC`), 0x424670,
0x4288B0, 0x433CD0, 0x44EF80, 0x4526A0, 0x459AA0 and 0x45D890.

Earlier notes treated these as permanently non-exact because project rules
exclude assembly. That rule targets assembly used to force a match. Here the
assembly is the original source, as in the TH06-TH10 reconstructions, so write
it as `__asm` (operator decision, 2026-12-22). Keep it to these helpers.

The copies are not merged, so each marks one TU that uses it. Callers built
with `/GL` know the helper preserves EDX; link it as an LTCG input, not as a
normal-COFF one, when a caller keeps a value in EDX across the call.

## `(x | x >> n) & 1` is a bitwise OR of one-bit members (2026-11-28)

The laser update callback (0x424D70) tests two flags of the `GameInf` word as
`mov ecx, eax; shr ecx, 2; or ecx, eax; test cl, 1`. VC9 emits this for
`a | c` where `a` and `c` are one-bit bit-field members at bits 0 and 2. The
same members with `||`, or masks with either operator, fold into
`test al, 5`. When a native test shifts and ORs the same word, model the word
as bit fields and combine those members with `|`.

## Unreferenced functions survive; the inventory misses them (2026-11-28)

The target keeps functions that nothing references. In laser.cpp alone,
0x4248B0, 0x4248C0, 0x4248E0, 0x424910, 0x424920, 0x424940, 0x424BD0 and
0x424BF0 have no call, jump or pointer reference; several are out-of-line
copies of helpers that are inlined at their real uses (0x424940 is the
`LaserInf` constructor that `CreateLaserManager` inlines). This fits a link
without `/OPT:REF` (the default once `/DEBUG` is given). The Ghidra inventory
only found referenced code, so these bodies have no ledger row:
`.analysis/claude-ledger-gaps.txt` lists 336 ledger gaps in 0x401000..0x460000
that contain non-int3 bytes, about 40 KB (some are switch tables owned by the
preceding function, e.g. ExecuteStageScript's). The 0x4013F0 gap is the ascii
manager's create function. Adding rows means a reviewed boundary/origin row
per function; do it when the function is reconstructed, not as a bulk
inventory refresh. Inlined-everywhere helpers are evidence for which helpers
ZUN wrote as separate functions.

## In-place member increments keep the loaded register (2026-11-28)

The 83-byte `AdvanceStageTimer` (0x459270) was exact only through a naked
inline-assembly body; it is now exact from natural C++ in
`src/StageTimer.cpp`. The native `inc edx; ...; mov [esi+4], edx; mov eax,
edx` comes from `self->current++` followed by `return self->current`, after
`self->previous = self->current` loaded `current` into EDX. A separate
`int current = previous + 1` local gives `lea eax, [edx + 1]` and stores EAX.
/GL gave the ESI timer input to a plain C++ caller without any register
hints. No other source in `src/` or `probes/` uses inline assembly.

## Memory xor/and/xor stores mean bit fields (2026-11-28)

The memory `xor/and/xor` store (and `shl 31; and 0x7fffffff; or` for the top
bit) identifies a bit-field assignment. A masked `flags ^= (v ^ flags) & mask`
gives a load/compute/store sequence instead. In `ExecuteAnimationVm`, bit-field
setters fix 12 case bodies whichever way the bit field is declared. The
whole-owner alignment still moves by about 160 instructions between
declarations, because x87 operand order in untouched blocks flips. Compare per
case body (`.analysis/claude-case-bodies.py`) as well as whole-owner numbers
before deciding. Details in ANIMATION_EXECUTION.md.

## Compare switch body order before anything else (2026-11-27)

VC9 RTM lays switch case bodies out in lexical order, so a source whose cases
are sorted by number collapses whole-function alignment when the original was
not. `ExecuteSecondaryActorInstruction` went from 1,184 to 3,350 of 4,003
register-normalized instructions by reordering its 135 bodies alone.
`.analysis/claude-case-order.py BUILD SYMBOL ADDR CODE_SIZE` decodes both jump
tables (with or without a byte index table) and prints the body order;
`.analysis/claude-case-cmp.sh` reports how many positions agree. Exception
seen in `ExecuteAnimationVm`: a body that returns from inside the interpreter
loop (`case -1/1/2`) is in lexical position in native but placed after all
other cases by our build.

## Address-exposed game state changes /GL alias decisions (2026-11-27)

Native 0x4A56E0..0x4A576F is one 0x90-byte global object: its constructor at
0x420E20 does `memset(this, 0, 0x90)`, sets +0x40 and +0x6C to 1 and returns
`this`, and several functions call members with `this = 0x4A56E0` (0x419790,
0x41F510, 0x420A70). Score, power, lives, bombs, character, stage variant,
replay flags and more are fields of it (several reconstruction names alias one
address). Because its address escapes, VC9 must assume any pointer store can
change a field and reloads it afterwards.

The reconstruction names these fields as separate extern globals that no /GL
code takes the address of, so whole-program alias analysis lets VC9 keep them
in registers across pointer stores. Exposing the field addresses in the link
context (`probes/secondary-game-state-context.cpp`, a `dllexport` root that
only stores the addresses) moved `InitializeSecondaryReplay` from 1,327 bytes /
327 aligned to 1,370 / 394 of 406 (native 1,380), with no change to its source.
Functions that only read these fields between calls (the HUD animation
initializer) are unaffected.

Use this probe in frontier contexts whose owners interleave pointer stores
with game-state reads; `g_MainRuntime` aliases such as `g_ReplayModeFlags`
(+0x564) belong in it too. Modeling the object as a real struct would be more
faithful but touches every user and many exact units; the probe records the
same program property without changing owner code.

## x87 commutative operand order is a scheduling outcome (2026-11-27)

Several near-exact owners differ only in which memory operand of a float add is
loaded first (`StepAnimationFloatPairTween` mode 17, `ResetStageMesh`, the
`CullStageObject` eye/center sums). Swapping the source operands almost never
changes the result. In VC9 RTM's `c2.dll` the binary op is first emitted as two
loads plus a popping op; the list scheduler (`SchSchedGraph`, which consults
`LfFPRegsPressure`) orders the two independent loads, x87 stack assignment
follows (`FpAssignStackLevelAndFxch`), and the `try_fld_fopp_peep` /
`try_rev_op_peep2` peepholes fold the later load into `fadd mem`. The integer
commutation in `LoFinalLower` (via `LoFinalTupIsCommutative`) and
`LfFPCanonicalForm` do not decide memory-operand order. The choice therefore
depends on the whole block's dependence graph and tie-breaks, which explains
why it flips between components and when nearby code changes: rewriting
`CullStageObject`'s sums with D3DX-style member operators made the native
asymmetric eye.y/eye.z order appear by itself, but flipped center.x.
Treat these bytes as evidence about surrounding code shape, not about the
operand spelling.

## Barriers and volatiles often stand in for value-object code (2026-11-27)

Several earlier fixes forced native store/reload order with
`_ReadWriteBarrier()` or `volatile`. In three owners the real cause was the
shape of ZUN's value code: the next-ID counter is an ID object (below), the
stage fog bytes are fields of the same object (not a `char *`), and vector
differences are by-value operators that return temporaries. When a frontier
leans on a barrier or volatile, first look for a value-type or field-access
form; see [STAGE_SCRIPT](STAGE_SCRIPT.md). Counter-example: replacing the
program browser's volatile count read with TH10's `Select(value)` form let VC9
constant-fold the count and was worse.

## The renderer next-ID counter is an ID object (2026-11-27)

Every native scene-VM publisher (0x4556E0, 0x455760, 0x4557E0, 0x455860) and
the inline copies in the HUD owners (0x41A96B, 0x41BD84 and two more) encode
the ID wrap as `add [nextId], 1; cmp [nextId], 0; jne; add [nextId], 1`. With
`unsigned int nextId; ++nextId; if (!nextId) ++nextId;` VC9 RTM folds it into
`add; jne; mov [nextId], 1` in every link context we have built. Declaring the
counter as an `AnimationVmId` object with an inline prefix `operator++` and
`operator==(unsigned)` (TH10's `AnmVmIdView` shape, here free functions in
`src/AnimationVmIdCounter.hpp`) reproduces the native sequence exactly. All
four 118/123-byte publishers became canonical exact with their single
`g_RenderBatch` field.

Failed spellings, measured on `PublishSceneAnimationVm` in its own context
(`.analysis/claude-nextid/`): a `volatile` counter adds a frame push and
reorders the list update (124 bytes); a separate `unsigned *` alias still
folds the second increment. A member postfix `operator++(int)` works as well
as the prefix form.

The HUD initializer previously stored the renderer tail through a local
`volatile` pointer to recover store order. With the ID counter, a plain tail
store already keeps the native order, and the `volatile` store was what kept
VC9 from sharing one stack slot among the four hidden-return ID temporaries
(frame 0x14 -> 8; native 0xC).

## Interpreter layout: preserve real helper calls (2026-11-26)

TH11 VC9 RTM `/GL` confirms TH10's warning about manually expanded helpers.
The UV update in `ExecuteAnimationVm` calls the same `0x452010` quad-mode
helper as opcode 98. Expanding that call into a switch added two calls and a
16-byte jump table to the interpreter, concealing two missing float-reader
call sites elsewhere in its total call count. Restoring the call removes
144 owned bytes. Compare the complete owner, but count instructions only in
its code region; decoding trailing dispatch data distorted earlier metrics.

Linking the three real geometry TUs changes the helper from 100 to 108 bytes
and changes its private argument registers without changing interpreter size.
The helper remains non-exact. This is concrete evidence to inspect the real
callee graph before attempting local register or source-order adjustments.
See [ANIMATION_EXECUTION](ANIMATION_EXECUTION.md#conditional-return-checkpoint-2026-11-26)
for native call sites, result-buffer offsets and retained failed controls.

## VC9 stack packing traced in the actual linker backend (2026-11-26)

The pinned VC9 RTM `c2.dll` uses the same stack-color ordering principle found
in TH10: compare the color class, then the signed integer ratio
`weight * 1000 / size`. This was checked in the VC9 binary itself, not inferred
from VC7.1 addresses. Relevant RVAs are `StackPacking` at `0x1067D0`,
`StkColorCmp` at `0x1096D0` and `QSortColors` at `0x109750`. Runtime DLL bases
vary under Wine, so resolve the mapped `.text` before placing breakpoints.

The compiler component SHA-256 is
`215c21b66b7769e65fff3ca6a9af498c5a896695abdf69e2412f3c2cacd73c5b`.
The downloaded public PDB has the compiler's GUID
`53BF9F1F-671F-4485-AC1E-CA8A9B7FC280`; its stripped age is 12 while the DLL
records 11. Its four exported-function RVAs and section headers agree with
the DLL, and the named routines were checked against local machine code.
Use those names for compiler analysis, not as an Oracle identity receipt.

A read-only linker trace of the pre-child-local interpreter records 26 stack
colors. Four single-use, four-byte temporaries have weight 1 and ratio 250;
they occupy offsets -4, -8, -12 and -16 before the shared 48-byte quad group
at -64. That quad group combines two source arrays, with total weight 14
and ratio 291. The scale pair's eight-byte return shares a color with a
source target pair, with total weight 4 and ratio 500. The four word slots
come from copying factory return values into `scratch.childId`; the native
child paths pass the returned ID object directly to `ClearMissingAnimationId`.
This identifies a source-level return-object issue before changing stack-slot
or declaration order.

The group records are `0x1C` bytes. Unlike the TH10 trace's 32-bit sparse
vectors, this VC9 backend uses 64-bit nodes with base, low/high bit words and
a next pointer. Do not reuse TH10's vector decoder unchanged. Read groups
before and after sorting; they have already been recycled when
`StackPacking` returns.

The traced link and an ordinary relink of the same inputs/output paths have
identical 31,814-byte `.text` sections. Local evidence is in
`.analysis/compiler-vc9/execution-stack.baseline.txt`,
`.analysis/compiler-vc9/trace-stack-baseline-run.log` and
`.analysis/compiler-vc9/baseline.linked.receipt.json`. Reproduce the local
trace with `scripts/repo-python .analysis/compiler-vc9/trace-stack.py` after
building the intended focused context. The trace changes no IR, weights,
register assignments or generated instruction bytes.

## A conditional return preserves both opcode 97 readers (2026-11-26)

Changing only `ReadF` from two early returns to one conditional return restores
78 float reads and all 262 calls in the real-timer graph, with full-width script
IDs and the existing child-publication order. A TH10-style conditional macro
also restores them; the ordinary inline function suffices. A control using the same source and object paths keeps the exact reader symbol
and returns to 76 reads when the
old body is restored. The source path's anonymous-namespace hash is unchanged.

The maintained cold candidate owns 12,096 bytes: 11,680 code/alignment plus
416 table bytes, with 3,223 instructions and frame `0xE4`. Every direct call
resolves, and the complete 259-field REL32 destination inventory and
multiplicities agree with native. The complete inventory is 409 fields versus
415: the zero-vector components still have two reads each versus native four.
Conditional branches are 258/259 and jumps 142/147. VM/cursor remain EBX/EDI.
This restores a specific codegen property; the complete owner remains non-exact.

Both forms enter late flow with 78 reads and the child copy before the first
float load/test. `FgDoLateFlowOpts` leaves 76 reads for the old form and 78
for the conditional form. In the latter, the copy is still early at pre-encode
entry. The final `Schedule` call at RVA `0x125581` moves that same EAX→ESI
tuple after FLD/test, observed at its return `0x125586`. The earlier pointer-
placement difference is therefore a later scheduling result, not a sufficient
explanation of the merge choice. Both branch tags encode equality through
`TupCCEncode`; the raw tags cannot index the machine `CondCodeName` array
directly.

All paired debugger/ordinary text controls match: 33,446 bytes for the old
form, 33,542 for the macro and 33,590 for the conditional function. Four math
results retain immediate FSTP32 materialization, and all four strip windows
retain both three-component rounding stages. The complete 540-byte reader
and 104-byte integer destination have identical nonfield bytes and field
positions across the old/new control.

Evidence: `.analysis/gpt-6.1-sol-execution-readf-{macro,conditional}-control{.py,.log}`,
`gpt-6.1-sol-readf-same-path-control{.py,.log}`,
`gpt-6.1-sol-readf-conditional-main-{cold,code,fields}.log`,
`gpt-6.1-sol-readf-main-cold-rounding-review.txt`,
`gpt-6.1-sol-readf-expression-child-windows.txt` and
`.analysis/compiler-vc9/execution-child-{flow,flow-macro,conditions-baseline,conditions-conditional,schedule}.txt`,
with their `trace-child-*-run.log` controls.

The private constructed-result model also retains the restored readers. It
owns 12,176 bytes / 3,254 instructions, frame `0xCC`, all 415 fields, and the
native call/conditional/jump counts 262/259/147. Its direct-call inventory has
no missing or extra destinations. It remains non-exact and private: matching
these counts and the frame does not close the remaining allocation/copy gaps.
Evidence: `.analysis/gpt-6.1-sol-constructed-readf-conditional-{control,code,fields}.log`.
Replacing the sum value's three-argument constructor with a default constructor
and three component assignments leaves those size/count/frame results intact.
The copied control changes 22 nonfield bytes and retains every field position
and `ESP+24` vector-result slot. Evidence:
`.analysis/gpt-6.1-sol-constructed-sum-default-{control.log,body-comparison.txt}`.

## The extra animation-reader merge occurs in late flow optimization (2026-11-26)

A complete call-only VC9 trace localizes the opcode 96/97 merge to
`FgDoLateFlowOpts` (RVA `0x48BD0`), called from `dop2_FinalFlowOpts` at
`+0x125403`. On the 11,816-byte interpreter candidate, all 78 float-reader
calls survive lowering and remain present at global-register-allocation
entry. The late flow pass removes two of them; subsequent code motion does
not restore them.

| Candidate stage | Float reader | ID lookup | RNG next | All calls |
| --- | ---: | ---: | ---: | ---: |
| Before final late flow | 78 | 7 | 4 | 264 |
| After `FgDoLateFlowOpts` | 76 | 5 | 3 | 259 |
| Before encoding | 76 | 5 | 4 | 260 |

The two ID-lookup merges reproduce the native shared factory continuations.
An RNG call is merged and then duplicated again before encoding. The native
interpreter has 78 float reads, five ID lookups, four RNG calls and 262 calls
in total. This separates the unwanted reader merge from legitimate merges
and shows why a total call count alone is insufficient.

The three snapshots cover the complete function's region chain. The traced
link and normal relink have identical 31,798-byte `.text` sections. Evidence:
`.analysis/compiler-vc9/execution-phase-counts.txt` and
`.analysis/compiler-vc9/trace-phase-counts-run.log`; reproduce with
`scripts/repo-python .analysis/compiler-vc9/trace-phase-counts.py` against the
intended cold input family. This observation precedes the effect-local timer
constructor repair. A full operand dump reached the five-minute bound, so
retain the call-only snapshots for phase localization and trace only the
matched tails when investigating the register schedule.

## One common-tail deletion removes both opcode 97 readers (2026-11-26)

A focused trace inside the final late-flow pass catches one
`FgDoCommonTailMerge` deletion containing both opcode 97 float-reader calls,
their float spill/reloads, the child X/Y stores and the translation copy.
The kept sequence belongs to opcode 96. This is a common suffix merge, rather
than two independent call eliminations. All 241 observed deletion ranges
were fully traversed; only this range contained float-reader calls.

At `TupRemoveRange` entry (RVA `0x10F180`), EAX is the first removed tuple and
EBX is the exclusive end. The caller at `FgDoCommonTailMerge + 0x4B7`
(return RVA `0x4D1E7`) retains the kept range at `[EBP-0x4C]` and
`[EBP-0x58]`. Check these conventions against this pinned backend before
reusing the trace. Operand metadata is compiler IR, not game field offsets.

The removed prefix already moves the lookup result from EAX to ESI
(`scratch.child`) before the argument load and variable-bit test. Native
opcode 97 makes that copy after the load/test. Its case-local
`positionedChild` currently coalesces into the shared scratch pointer.
Later local-pointer/reference controls do not recover the calls. The
conditional-return and final-scheduler traces above separate the preserved
reader calls from the eventual child-copy placement.

Evidence: `.analysis/compiler-vc9/execution-merges.txt` and
`.analysis/compiler-vc9/trace-merges-run.log`; reproduce with
`scripts/repo-python .analysis/compiler-vc9/trace-merges.py`. The debugger
link and ordinary control have identical 31,798-byte `.text` sections.

## VC9 splits the interpreter pointers before choosing their registers (2026-11-26)

The 11,816-byte pre-strip-rounding interpreter's EBX-VM/EDI-cursor inversion
is already constrained before
`ChoosePhysReg` selects the final registers. In the integer allocation round,
the original pointer ranges change as follows:

| Stage | VM | Instruction cursor |
| --- | --- | --- |
| Before integer `Spillcosts` | Seven general registers | Seven general registers |
| After `Spillcosts` | EBP | EBX, EBP |
| After frame constraints | Empty | EBX |
| Main split range at `ChoosePhysReg` | EBX | EDI |

The earlier floating-register round leaves the integer masks untouched; keep
the two rounds separate when reading phase snapshots. The frame correctly
reserves EBP. Changing declaration order to break a final register-choice tie
therefore misses the earlier split planning that produced these singleton
sets.

Two hardware watchpoints on the original ranges' sparse-vector words capture
nine mask changes inside `Spillcosts` (RVA `0x32440`). Fixed EAX setup and
`SetStageTimer` first remove caller-clobbered registers. A child-ID result
address in ESI removes ESI; the float-destination argument moved into EDI
removes EDI; the vector-tween return buffer addressed through EBX removes EBX
from the VM range. These are constraints from different interpreter regions,
not only the handler currently being tuned. Inspect split costs and real
callee register use before changing another local's spelling.

Useful VC9 points: the pre-assignment selection at `ChoosePhysReg + 0x2A1`
(RVA `0x36C41`), `CmdSetConstraints` at `0x1CA060`, and the integer
`Spillcosts` call/return at `0x2F503/0x2F508`. The current tuple in that
`Spillcosts` frame is `[EBP-4]`; `[EBP+8]` is its operand cursor.
Evidence: `.analysis/compiler-vc9/execution-registers.txt`,
`execution-initial-splits.txt`, `execution-mask-writes.txt` and their
`trace-*-run.log` controls. Each completed debugger/control pair has identical
31,798-byte `.text` sections. The traces explain this candidate's decisions;
the native split graph is not available.

A later trace follows the competition directly. Before the first integer
selection, both the original cursor and the main VM split allow only EBX.
Their allocation priorities are 5,760 and 7,466 respectively. The VM wins;
`UpdateAffectedGlobregs` empties the cursor's mask, and a new cursor split
with priority 5,134 subsequently allows EDI. This explains the inversion as
a primary allocation followed by cursor splitting, rather than two unrelated
register preferences. The original VM receives 13 split-marker insertions,
mostly around tween-result stores. Range numbers are reused between floating
and integer rounds: qualify them by register class and source identity.

Evidence: `.analysis/compiler-vc9/execution-vm-split-markers.txt` and
`execution-cursor-deferral.txt`, with their independent control logs
`trace-split-markers-verified-run.log` and `trace-cursor-deferral-run.log`.
Both completed controls replay identical 31,798-byte `.text` sections.

Traces of the preceding 11,940-byte, 23-TU real-timer graph confirm the same
competition in that source epoch. VM split 462 has priority 7,466; original
cursor 37 has 5,778, and both allow only EBX. Assigning the VM empties the
cursor mask; cursor split 444 later allows only EDI at priority 5,032.
The two completed debugger/ordinary pairs each reproduce all 33,446 text
bytes. These range numbers apply before the conditional-return change.
Evidence: `.analysis/compiler-vc9/execution-registers-real-timers.txt`,
`execution-register-allocation-real-timers.txt`,
`trace-registers-real-timers-run.log` and `trace-real-timers-deferral-run.log`.

A case-local opcode 97 child-pointer control leaves its handler unchanged and
retains the 11,816-byte owner, 260 calls and `0xD4` frame. Its only code changes
swap x87 load/arithmetic operands in opcodes 9 and 13: addition improves while
multiplication loses native order. The copied-source baseline reproduces the
entire maintained interpreter byte-for-byte. Keep the local-pointer trial in
`.analysis/gpt-6.1-sol-opcode97-local-control.log` and
`gpt-6.1-sol-opcode97-local-diff.log`; it is not a maintained improvement.

## Geometry math options change the interpreter helper ABI (2026-11-26)

The rotated quad's two CRT trig calls force its VM into ESI in the interpreter
context. Compiling only `AnimationVmRotation.cpp` with `/fp:fast` replaces those
calls with FCOS/FSIN and restores EAX-VM. That change propagates into
`BuildModeQuad`: its inputs become native EAX-VM/ECX-output, and the complete
108-byte helper has zero diagnostic differences across all nonfield bytes,
including three alignment bytes and its four-entry table. The new worktree unit
`build-animation-vm-mode-quad` subsequently passes strict cold replay: all eight
fields, complete public primary-TU PDB ownership and all 108 bytes match.
Its receipt and comparison are in `.analysis/gpt-6.1-sol-mode-quad-cold.log`
and `gpt-6.1-sol-mode-quad-cold-compare.json`. The helper is now canonical
after the complete affected shared-input replay; the promotion replay is
`gpt-6.1-sol-mode-quad-canonical-checkpoint.json`.

The rotated body is then 482 bytes, not native 571, and still lacks the paired
FSINCOS. The option supplies a useful reproducible helper context; it does not
establish the original rotation TU's math settings. Keep the main interpreter
and rotated owner non-exact. Evidence:
`.analysis/gpt-6.1-sol-execution-rotation-fast-control.log`.

Repeating the isolated rotation-profile change in the preceding 23-TU real-timer
graph leaves the whole interpreter at 11,940 bytes / 3,183 instructions /
407 fields. Every field position stays the same; only four nonfield bytes
change, swapping the EAX/ECX inputs at its two quad-helper calls. Frame `0xE4`,
VM/cursor EBX/EDI and both missing readers remain. The downstream ABI repair
therefore does not resolve the whole-owner allocation gap in this graph.
Evidence: `.analysis/gpt-6.1-sol-real-timer-rotation-fast-control{.py,.log}` and
`gpt-6.1-sol-real-timer-rotation-fast-owner-delta.txt`.

Useful rejected controls: `/G6` leaves all 11,816 interpreter bytes unchanged.
Putting the same geometry bodies in the shared renderer TU, then retaining its
real drawing root in a merged 30-TU graph, leaves every interpreter nonfield
byte unchanged. An inline update helper also leaves those bytes unchanged and
adds an unused 2,286-byte helper copy. These controls are retained in
`.analysis/gpt-6.1-sol-execution-{g6,renderer-owner,live-renderer}-control.log`,
`gpt-6.1-sol-execution-update-helper.log` and
`gpt-6.1-sol-execution-context-controls-nonfields.log`. The maintained source
and original frontier profiles are unchanged.

## Strip coordinate sums require two float rounding stages (2026-11-26)

The native ring and arc loops store a complete three-float intermediate after
adding position and other-position, then add translation and store a second
three-float result. For the first ring vertex, `0x44DD98..0x44DDC6` forms the
first result and `0x44DDCA..0x44DDF0` forms the second. The same boundaries
appear after the other three polar calls. Scalar flattening in `06b6b93`
removed the first float rounding. With round-to-nearest, the exact integer
inputs `(2^24, 1, -2^24)` produce 0 through the two rounded additions and 1
through the flattened extended-precision chain.

`EmitStripPair` now uses nested `Sum` return objects for both vertices,
preserving each observed operand grouping. Before correcting the argument
and timer context, this source-only cold owner was
11,952 bytes (11,536 code/alignment + 416 table), with 3,187 instructions and
a `0xE4` frame. Native has 12,056 bytes, 3,203 instructions and a `0xCC` frame.
The candidate still has 260/262 calls and 407/415 complete address fields.
Keep the rounding correction even though its frame is larger. Evidence:
`.analysis/gpt-6.1-sol-strip-call-windows.txt`,
`gpt-6.1-sol-execution-strip-rounding-cold-code.log` and
`gpt-6.1-sol-execution-strip-rounding-cold-fields.log`.

A scoped result constructor inspired by TH10's `AnmFloat3View` retains the
rounding and gives 11,920 bytes / `0xD4`, but diagnostic register-normalized
alignment drops from 2,551 to 2,448 native keys. It is not maintained. Capturing
ReadF's literal before the flag test instead grows the owner to 12,424 bytes
without restoring the missing calls. Both controls preserve the frozen source;
see `.analysis/gpt-6.1-sol-execution-vector-result-constructor*.log` and
`gpt-6.1-sol-execution-readf-capture.log`.

The old consumer replay was deliberately stopped before the source update.
Its logs/receipts are preserved. The new replay carries a prior result only
when the complete current receipt still verifies. The quad helper's complete
108-byte/eight-field cold proof repeats after the correction in
`.analysis/gpt-6.1-sol-mode-quad-post-strip-compare.json`. The helper is now
canonical after the complete affected shared-source replay.

The six missing DIR32 fields are all reads of the global zero vector at
`0x4C326C`: native reads each component four times, candidate twice. Expanding
the two aggregate assignments in `ZeroControls` into six scalar assignments
does not restore those fields. That isolated control stays at 11,952 bytes,
260 calls and 407 fields; its full-owner copied-source baseline has zero byte
differences. Evidence: `.analysis/gpt-6.1-sol-execution-zero-components.log`.
Investigate the global's ownership and alias context before changing its type
or access semantics.

Direct Ghidra xrefs find 13 reads of each component and no direct write to
these three addresses (`.analysis/gpt-6.1-sol-zero-vector-xrefs.txt`). Native
copies interleave each integer load and destination store, then reload all
three components for the second control. TH10's corresponding two tangent
copies use `memcpy` in `AnmManager.cpp`; this motivates a bit-preserving copy
control, rather than adding volatile access to the global. TH10 supplies the
source hypothesis; the TH11 load/store sequence supplies target evidence.

That isolated `memcpy` control restores all six missing DIR32 fields. The
complete owner has 156 DIR32 and 257 REL32 fields versus native 156/259;
only the two known float-reader calls remain missing. It owns 11,984 bytes
with 3,193 instructions, retains the `0xE4` frame, and raises diagnostic
register-normalized alignment from 2,551 to 2,568 keys. Local windows confirm
that the second control reloads all three words. Evidence:
`.analysis/gpt-6.1-sol-execution-zero-memcpy{,-code}.log`,
`gpt-6.1-sol-execution-zero-memcpy-fields.json` and
`gpt-6.1-sol-zero-memcpy-windows.txt`. Keep it isolated until the current
shared-input checkpoint; field-count agreement alone does not close the owner.

Moving those copies directly into the two opcode cases gives 12,016 bytes
and 3,194 instructions, still 156 DIR32 / 257 REL32 fields. Its diagnostic
register-normalized alignment falls to 2,541 despite the closer size; the
helper form scores 2,568. Evidence:
`.analysis/gpt-6.1-sol-execution-zero-direct-memcpy{,-code}.log`.

The cold quad-helper context also permits a full interpreter-side control of
the corrected callee ABI. Its 11,952-byte interpreter differs from the ordinary
frontier in just four nonfield bytes: at `+0x1771/+0x1773` and
`+0x2480/+0x2482`, VM/output setup changes from ECX/EAX to EAX/ECX. Its frame,
pointer allocation and complete branch/call counts stay unchanged. Evidence:
`.analysis/gpt-6.1-sol-execution-mode-quad-context-{code.log,delta.txt}`.

Read-only C2 traces narrow the copy distinction further. Both variants reach
`PRE_LOWER` with 805 regions, 5,634 tuples and 81 `OPMBASSIGN` operations.
The four zero-vector copies have the same 12-byte block opcode and type word;
the destination indirect operand's byte at `+0x20` is 3 for typed assignment
and 4 for `memcpy`. This is alignment metadata: the pinned C2's
`TupMakeIndir` writes it at RVA `0x1101AB/0x1101D1/0x1101E0`, including paths
through `MscRestrictAlign`. Do not label it an alias flag. The two debugger
links equal their ordinary controls over all 31,958/32,006 `.text` bytes.
Evidence: `.analysis/compiler-vc9/execution-zero-{typed,byte-copy}-prelower.txt`,
`trace-zero-{typed,byte-copy}-prelower-run.log` and
`tup-make-indir-review.txt`. An earlier seven-stage trace exceeded its
300-second bound; its partial `execution-zero-typed.txt` is diagnostic only.

Native translation accumulation at `0x44D970..0x44D9A0` stores each float
sum directly to the VM. The maintained aggregate `Sum` introduces three stack
stores and integer reloads. A component `+=` control removes seven instructions
and 32 owned bytes, but leaves the `0xE4` frame and reverses all three x87
load/add operand pairs. Combined with the zero-vector byte copies it owns
11,952 bytes / 3,186 instructions / 413 fields; diagnostic normalized alignment
is 2,472, versus 2,568 for byte copies alone. Keep this control isolated while
checking operand order. Evidence:
`.analysis/gpt-6.1-sol-execution-translation-accumulate{,-code}.log`,
`gpt-6.1-sol-execution-zero-and-translation{,-code}.log` and
`gpt-6.1-sol-translation-accumulate-windows.txt`.
Writing explicit assignments with native operand grouping produces identical
nonfield bytes across the whole 11,920-byte control; it does not recover the
x87 order. See `.analysis/gpt-6.1-sol-execution-translation-direct-code.log`
and `gpt-6.1-sol-translation-direct-delta.txt`. Further local expression
spelling trials have no support from this control.

## VC9 promotes the zero-vector components during register allocation (2026-11-26)

These traces use the 11,952-byte strip-rounding context with the argument
support TU still at `/Ob0`. The typed and byte-copy variants both still have
twelve global-zero loads at
`dop2_GlobalRegAlloc` entry. By `dop2_PostCodegenFlowOpts`, typed assignment
has six loads whose destination symbols are the global's own three scalar
equivalents. The byte-copy variant retains twelve loads into temporary symbols.
This localizes the difference after global-allocation entry, rather than to
the original block-copy expansion. All equivalents here have type `0x1004`
and four-byte scalar accesses; scalar destination alignment is 3 in both
variants. The earlier block alignment difference alone does not explain the
later register promotion.

Scalar equivalents lose their direct names. The pinned C2's `SymNewEquiv`
copies the root link at `SYM+8`, clears the direct symbol pointer at `+0`,
and stores the byte offset at `+0x24`. Following the root recovers the zero
vector's `+0/+4/+8` names. A direct-name-only search incorrectly reports no
late references. Static review and corrected traces are in
`.analysis/compiler-vc9/sym-new-equiv-review.txt`,
`execution-zero-{typed,byte-copy}-equiv-lowering-verified.txt` and
`zero-global-promotion-summary.txt`. Both corrected debugger links match their
ordinary controls over all 31,958/32,006 `.text` bytes; see
`trace-zero-{typed,byte-copy}-equiv-lowering-verified-run.log`.

All twelve original typed-load tuples are freed from `SubsumePseudos` through
the call at C2 RVA `0x31C1E` to `TupFree` (stack return `0x31C23`). A trace
restricted to those twelve tuples completes and matches all 31,958 `.text`
bytes against its ordinary control. See
`.analysis/compiler-vc9/execution-zero-typed-free-fast.txt`,
`trace-zero-typed-free-fast-run.log` and `subsume-zero-loads-review.txt`.
The earlier unfiltered allocator breakpoint exceeded 300 seconds; its partial
trace is retained separately.

A local `const CameraVector *zero = &g_AnimationExecutionZero` followed by the
original aggregate assignments also restores all twelve reads, without calling
`memcpy`. It gives 11,984 bytes / 3,193 instructions / 413 fields, but diagnostic
normalized alignment is 2,462 rather than the byte-copy form's 2,568. This
isolates source addressability as a useful lead; the byte-copy form is still
the better complete-owner control. Evidence:
`.analysis/gpt-6.1-sol-execution-zero-address{,-code}.log`.

The third missing interpreter conditional belongs to opcode 17's `fmod`
assignment tail. Native `0x44D41B` tests operand-zero decoding and `0x44D44B`
separately tests destination decoding. The candidate's explicit jump to
`animation_float_destination` shares the second test with other math cases.
The other two missing conditionals accompany opcode 97's known merged readers.
The physical case comparison is in
`.analysis/gpt-6.1-sol-execution-case-predicates.txt`.

Replacing opcode 17's shared tail with a local result restores its destination
test but adds a sixteenth `AnimationFloatDestination` call; native has fifteen.
Caching its raw operand pointer while retaining `scratch.floatResult` still
adds that call. Both isolated owners are 12,016 bytes / 408 fields; the pointer
form has 3,205 instructions and 257 conditional branches. Native shares the
variable-destination slow path at `0x44D6E5` while keeping the literal store
local. Preserve that distinction in further lifetime and callee-context work.
Evidence: `.analysis/gpt-6.1-sol-opcode17-{local,pointer}-code.log` and
`gpt-6.1-sol-opcode17-pointer-fields.{log,json}`.

## The exact argument profile repairs its ABI inside the interpreter graph (2026-11-26)

Using the canonical float-destination leaf's `/O2 /Oy /Ob1 /GL` profile for
`AnimationExecutionArguments.cpp` in the main frontier restores its complete
124-byte body and ESI-VM/EDI-operand interface. The previous `/Ob0` support
profile emitted 140 bytes and received the VM in EAX. Only that support TU's
`/Ob0` changes to `/Ob1`; its source and the other TU profiles stay the same.

At this stage the cold interpreter owns 11,952 bytes / 3,187 instructions,
260 calls and 407 address fields, with frame `0xE4` and EBX-VM/EDI-cursor.
Diagnostic register-normalized alignment improves from 2,551 to 2,564 keys.
The complete cold support contribution also replays the existing fourteen
float-destination bindings with zero byte differences. The canonical leaf's
separate primary-TU proof remains its accepted exact row. Evidence:
`.analysis/gpt-6.1-sol-execution-argument-profile-cold{,-code,-fields}.log`
and `gpt-6.1-sol-argument-profile-leaf-cold-replay.log`.

The integer-destination and pending quad-helper receipts verify before and
after this frontier-only setting change. Their contexts, including their own
argument support profiles, remain unchanged. The complete earlier frontier
family was kept in `build/probe-ltcg/ExecutionBeforeArgumentProfile` until the
2026-11-28 cleanup removed it; rebuild from history if needed.

Relinking the zero-vector byte-copy primary object with the repaired argument
support gives 11,984 bytes / 3,193 instructions / 413 fields and raises
diagnostic normalized alignment to 2,581. Its only missing call fields remain
the two opcode 97 float readers. Relinking the opcode 17 pointer control still
gives sixteen float-destination calls, so correcting that callee interface
alone does not restore the native partial tail sharing. Both controls keep
frame `0xE4` and EBX-VM/EDI-cursor. Evidence:
`.analysis/gpt-6.1-sol-execution-argument-couplings.log`,
`gpt-6.1-sol-argument-coupled-{zero,opcode17}-code.log` and
`gpt-6.1-sol-argument-coupled-zero-fields.log`.

## RGB operand lifetimes affect distant interpreter layout (2026-11-26)

Native opcode 57/78 handlers retain blue and green reader results as full
32-bit values until red has been read, then pack the three bytes before
reading the duration. The maintained source truncates each channel immediately.
TH10's `src/AnmManager.cpp` uses full `finalBlue`, `finalGreen` and `finalRed`
locals followed by byte packing in both corresponding color-time cases
(lines 3553–3596). This supplies a useful source model after the TH11 observation;
it does not establish TH11's original nominal color type.

With the repaired argument profile, preserving full channel values produces a
12,000-byte interpreter, 3,202 instructions and 407 fields. Each physical RGB
handler aligns 45 of 47 native instruction keys; the native handler is 169 bytes
and the candidate 174. Whole-owner diagnostic register-normalized alignment
rises from 2,564 to 2,633. The frame stays `0xE4`. C2 stack traces explain why:
the four additional blue/green word locals join two existing stack colors,
raising their weights from 122/97 to 128/103 without adding colors. Both traces
retain 26 colors and 205 payload bytes, and their ordinary whole-text controls
have zero differences. Keep the existing three-byte color view; there is no
basis for adding a fourth padding byte. Evidence:
`.analysis/gpt-6.1-sol-execution-rgb-word-temporaries{.py,.log}`,
`gpt-6.1-sol-rgb-word-temporaries-handler-diff.txt`,
`.analysis/compiler-vc9/execution-stack-materialization-{baseline,rgb}.txt`
and `stack-materialization-summary.txt`.

## Opcode 17 shares only the variable-destination tail (2026-11-26)

Direct Ghidra references confirm the native opcode 17 trampoline at `44D474`
branches to `44D6E5`; another incoming branch at `44D6E1` reaches `44D6F3`.
The literal result stays local. Separating the raw operand's local role from
the pointer passed to the shared variable resolver restores the destination
test without adding a sixteenth float-destination call. This control owns
11,984 bytes, 3,194 instructions and 407 fields. It still misses the two opcode
97 float readers. Evidence:
`.analysis/gpt-6.1-sol-math-slow-tail-xrefs.txt` and
`gpt-6.1-sol-opcode17-split-roles{.py,.log}`.

Inlining all four math destinations in TH10's direct-expression style gives
12,096 bytes, 263 calls and 410 fields. Its call inventory has eighteen
float-destination calls versus native fifteen, while still missing two float
readers. Likewise expanding all child-creation tails reaches the native total
of 262 calls by adding an ID lookup and list insertion; it does not recover
the missing readers. Reject both controls. The aggregate call count can conceal
wrong callees. Evidence:
`.analysis/gpt-6.1-sol-execution-direct-math-family.log`,
`gpt-6.1-sol-execution-local-child-family.log` and
`gpt-6.1-sol-materialization-call-inventories.log`.

## Vector construction changes stack alignment without removing colors (2026-11-26)

A scoped three-float value constructor changes VC9's temporary alignment in
the interpreter. This was measured in a private context combining the full-word
RGB reads, zero-vector byte copies, opcode 17's partial shared tail and direct
component translation stores. The POD-sum variant owns 12,064 bytes with frame
`0xE4`; returning constructed vector values owns 12,032 with frame `0xD4`.
Both have 3,216 instructions, 413 fields and the same 26 stack colors with
205 payload bytes, identical sizes, members and weights. No color disappears.

Three twelve-byte colors change alignment from eight to four. Their allocations
move from `-152/-168/-184` to `-144/-156/-168`; the remaining eight-aligned
12-byte color moves from `-200` to `-184`. The quad slot stays 48 bytes at
`-48`, and the eight-byte pair stays at `-64`. The compiler's authenticated
`ColorStackElements+0x4A5` instruction (RVA `108F85`) loads color field `+0x14`,
then passes it with the size to `allotemp` at `1F68C0`; the latter's mask and
rounding operations confirm that this field is alignment. The 16-byte frame
reduction therefore comes from packing, not fewer source temporaries.

Both traced links reproduce their ordinary controls' complete 32,086-byte
text sections with zero differences. All four strip call windows still contain
two complete three-component `FSTP32` rounding stages. The constructed variant
has diagnostic normalized alignment 2,676, still receives VM/cursor in EBX/EDI,
and still lacks the two opcode 97 readers; native frame is `0xCC`. Naming the
five vector/color return results and passing their addresses to ordinary
inline copy helpers does not close the remaining eight-byte frame gap. The
five anonymous members of the last shared color require eight-byte alignment;
the other twelve-byte elements have alignment code 3 (four bytes). A complete
812-region / 6,058-tuple walk maps their address operands to three actual
`StepStageVectorTween` calls (elements 153, 154, 156) and two
`StepAnimationIntVectorTween` calls (155, 157). The call operand's source symbol
matches the corresponding previously observed compiler-function symbol.
These five return buffers impose the shared color's eight-byte alignment.
`colorElemental` takes the maximum member requirement at RVA `1094B3`; the
member encoding at `SYM+0x2C` is converted to `1 << (code - 1)`.

Constructing only opcode 59's rotation target does not change frame `0xD4`;
it adds four owned bytes and one instruction (12,036 / 3,217), with the same
413 fields and two missing reader calls. Evidence:
`.analysis/compiler-vc9/constructed-vector-return-buffer-map.txt`,
`execution-stack-materialization-constructed-vector-return-calls.txt`,
`trace-stack-constructed-vector-return-calls-run.log`,
`stack-color-alignment-formation.txt` and
`.analysis/gpt-6.1-sol-rotation-target-construction{.log,-fields.json}`.

Evidence: `.analysis/gpt-6.1-sol-execution-vector-value-context{.py,.log}`,
`gpt-6.1-sol-vector-value-strip-rounding.txt`,
`.analysis/compiler-vc9/execution-stack-materialization-{component-vector,constructed-vector}.txt`,
`stack-value-context-summary.txt`, `stack-color-alignment-review.txt` and
`.analysis/gpt-6.1-sol-execution-named-results.log`. These private source
controls remain separate from the maintained interpreter. Earlier isolated
constructor trials worsened alignment; the useful result depends on the
surrounding data lifetimes and branch graph.

## Tween result types account for the remaining frame alignment (2026-11-26)

Constructed three-component return values restore the native `0xCC` frame in
a private interpreter graph. The control gives `StepStageVectorTween` and
`StepAnimationIntVectorTween` ordinary derived value result classes with
converting constructors, updates their actual definitions and declarations
together, and recompiles the primary TU plus all twenty support TUs. Calling
conventions and the three-component payloads stay unchanged. These classes
are an experiment in value semantics; their original TH11 nominal identities
are unknown. TH10's `AnmInt3View` also has constructors, and its update path
keeps an evaluated color as a const value before publishing three bytes.

C2 still packs exactly 26 colors with the same sizes, members and weights.
The five hidden result buffers change alignment code 4→3 (eight→four bytes),
and their shared color changes alignment 8→4. Its eight members move from
`-184` to `-180`; the other twelve-byte colors keep their previous offsets.
The final frame shrinks from `0xD4` to `0xCC`, and all five tween calls use
`ESP+0x24`, matching the native result-buffer location. The complete traced
32,134-byte text section reproduces its ordinary relink with zero differences.
The primary owner is 12,016 bytes / 3,215 instructions / 413 address fields.
Only the two known opcode 97 reader fields are missing; all direct calls bind.

The three float-vector result copies now use the native interleaved
load/store sequence through EDX, ECX and EAX, instead of loading three words
before publishing them. Their complete seven/seven/eight-instruction
post-call publication sequences have identical instruction texts without
register or field-offset normalization; the enclosing owner still differs. The VM/cursor registers remain EBX/EDI. Whole-owner
diagnostic register-normalized alignment is 2,584 versus the previous 2,676;
this heuristic does not capture all the newly recovered local schedules.
The main owner remains non-exact. Keeping the color locals in the constructed
result type changes them to byte reads from a separate `ESP+0x20` slot and
owns 12,032 bytes; it does not reproduce native sharing. Keep both controls
private while investigating the actual shared vector type.

Evidence: `.analysis/gpt-6.1-sol-execution-constructed-return-context{.py,.log}`,
`gpt-6.1-sol-constructed-return-{code.log,fields.log,call-windows.txt}`,
`gpt-6.1-sol-constructed-return-float-copy-sequences.txt`,
`.analysis/compiler-vc9/execution-stack-materialization-constructed-return-types.txt`,
`trace-stack-constructed-return-types-run.log` and
`.analysis/gpt-6.1-sol-constructed-result-local-color-calls.txt`.
The separate 21-TU copied-family baseline restores the prior 12,032-byte
owner and `0xD4` frame. Its 32,086-byte text has one raw byte difference,
inside the PE DIR32 field at `408D4D`: the `AllocateSceneAnimationVm` compiler
EH handler's FuncInfo address moves from `409198` to `409180`. The FuncInfo
records have equal nonpointer fields and refer to byte-identical unwind maps
at `409190` / `409178`. Replaying this reviewed address field leaves zero
text differences. Keep the raw log unchanged. Evidence:
`.analysis/gpt-6.1-sol-execution-return-context-control{.py,.log}` and
`gpt-6.1-sol-return-context-control-eh-replay.txt`.

TH10's explicit infinite event scan and cursor-first local declaration order
were also tested in the earlier constructed-sum context. Both retain the
complete 12,032-byte owner, all 413 field locations and zero nonfield byte
differences. Neither changes the event-loop layout. Evidence:
`.analysis/gpt-6.1-sol-event-scan-body-controls.txt`.

## Real timer callees repair two interpreter call interfaces (2026-11-26)

The earlier main frontier omitted the actual timer TUs. Its declarations alone
made the compiler use ordinary stack calls for `RewindSecondaryTimer` and
`OffsetSecondaryTimer`; native uses ESI for the timer and EAX for rewind's
integer, with only the floating offset on the stack. Adding the real
`SecondaryActorMotion.cpp` and `SecondaryProjectileCallbacks.cpp` with the
established `/O2 /Ob1 /GL` profile recovers those private interfaces naturally.
The rewind support body is twenty bytes; offset is 96. Offset's known near-one
x87 operand-order gap remains open.

A paired private control uses the same two real TUs with either POD or
constructed tween results. The POD graph owns 12,032 bytes / 3,214 instructions
and frame `0xD4`; the constructed graph owns 12,016 / 3,213 and frame `0xCC`.
Both retain 413 fields and only the two known missing opcode 97 reader calls.
The type-dependent frame change survives the corrected timer interfaces.
Whole-owner diagnostic normalized alignment is 2,668 / 2,576 respectively.
These scores do not justify retaining a wrong callee interface.

Fresh allocation traces of the constructed-result graph before the timer
addition show VM split 461 (priority 5,507) winning EBX over original cursor
37 (4,282). `UpdateAffectedGlobregs` empties the cursor's EBX mask; its new split
443 receives EDI at priority 3,556. The earlier 449/431 IDs and 7,466/5,760/5,134
scores belong to a different input. Both fresh traces reproduce their ordinary
32,134-byte text controls with zero differences. The same mechanism persists
after fixing the frame; the register numbers are evidence tied to this graph.

Evidence: `.analysis/gpt-6.1-sol-execution-real-timer-contexts{.py,.log}`,
`gpt-6.1-sol-real-timer-{pod-results,constructed-results}-{code,fields}.log`,
`.analysis/compiler-vc9/execution-register-allocation-constructed-return.txt`,
`execution-register-allocation-constructed-return-deferral.txt` and the
corresponding `trace-constructed-return-{registers,deferral}-run.log` files.
Before the conditional-return change, the 23-TU cold family owned 11,940 bytes / 3,183
instructions / 407 fields, with frame `0xE4` and diagnostic normalized alignment
2,558. Its complete twenty-byte rewind / one-field support replay is exact,
as is the 124-byte / fourteen-field float-destination support replay. These
support diagnostics do not replace primary-TU acceptance. Evidence:
`.analysis/gpt-6.1-sol-execution-real-timers-cold{,-code,-fields}.log` and
`gpt-6.1-sol-real-timers-{rewind,float-destination}-support.log`.
The preceding family (`build/probe-ltcg/ExecutionBeforeRealTimers`) was removed
in the 2026-11-28 cleanup; keep the constructed-result and
RGB/source controls private while their whole-owner differences remain open.

## Dynamic renderer input and flag width do not close the wrapper (2026-11-26)

The full unrotated-draw cold replay produces 53 bytes / seven fields instead
of native 51 / six. Its renderer becomes a constant global under LTCG. An
existing generic `/GL` producer restores dynamic renderer input and RET4,
but the complete owner is 49 bytes and its submission flag uses BL. A real
32-bit member flag declaration restores stack flag passing without changing
that size; native additionally saves/restores a four-byte slot with ECX.
TH10's `DrawInner` takes an integer flag, but TH11's byte tests do not settle
its nominal width. Neither private control is promoted. The obsolete exact
claim is withdrawn, preserving the full extent and failed receipts. See
[the focused draw note](ANIMATION_VM_DRAW.md#unrotated-wrapper-exact-claim-withdrawn-2026-11-26)
for evidence and the remaining compiler-layout question.

## Execution-view identity does not recover the two reader calls (2026-11-26)

The type merge in `9abb56f` is not, by itself, the cause of opcode 97's lost
reader calls. A complete copied pre-conditional-return control reproduces the
11,940-byte / 3,183-instruction owner. A zero-storage derived execution view
produces 11,936 / 3,181, while a separate flat view of the same observed fields
returns to 11,940 / 3,183. All retain 407 fields, frame `0xE4`, and 76 float
reads. Routing the flat view's operand helpers through the original formal VM
pointer leaves all nonfield bytes and field locations identical. A case-local
child reference changes eighteen nonfield bytes but still leaves 76 reads.
These controls give no reason to replace the maintained VM view.

A later inline component-setter control also keeps 76 reads and the complete
11,940-byte owner. Its opcode 97 still jumps into opcode 96 immediately after
copying the child to ESI; passing the float by value does not delay that copy.
Evidence: `.analysis/gpt-6.1-sol-execution-child-setter-control{.py,.log}` and
`gpt-6.1-sol-child-setter-case-windows.txt`.

The copied control's complete 33,446-byte text differs at one raw byte in the
PE DIR32 field at `40929D`. Its owner-qualified compiler EH FuncInfo moves
`40A1DC`→`40A1D4`; equal nonpointer fields lead to byte-identical unwind maps.
Replaying this independently checked field leaves zero text differences.
Evidence: `.analysis/gpt-6.1-sol-execution-{view-copy-control,distinct-view-context,flat-view-context,flat-formal-input,child-reference-control}.py`,
`gpt-6.1-sol-view-and-reference-body-controls.txt` and
`gpt-6.1-sol-view-copy-control-eh-replay.txt`.

The retained 2026-11-24 child-result images really contain 78 reader calls to
the same 540-byte reader. They are not a clean comparison for the current
source: all still narrow script IDs to sixteen bits before the factory, and
two copy translation before the X/Y reads. The child-result variant has the
correct later translation publication but still has the narrowing. The actual
factory indexes `file->scripts` with the full integer; do not restore the old
narrowing to influence allocation. Evidence:
`.analysis/gpt-6.1-sol-historical-child-reader-inventories.txt` and
`gpt-6.1-sol-historical-child97-publication-review{,s-more}.txt`.

## Separating scratch values changes a distant RGB stack color (2026-11-26)

Replacing the active float/pointer scratch union with two ordinary locals
reduces the pre-conditional-return private owner from 11,940 to 11,924 bytes and
frame `0xE4`→`0xDC`, with the same 3,183 instructions, 260 calls and 407 fields.
It does not recover the two readers. C2 traces show 26→25 colors and
205→202 payload bytes. The disappearing color is a three-byte RGB target,
not the float result: that result remains a four-byte stack element and joins
an existing word color. The RGB target (trace element 2) joins the vertex
pointer's four-byte color, moving from `-116` to the shared `-180` slot.
The quad stays at `-48`.

A focused color-choice trace exposes the propagation. Among the first fourteen
nonparameter elements, the changed bitmap rows are 0/1/2/3/4/7; each loses
element 8. In particular, maximum 7 no longer excludes the float/scratch
element. The float can join that word color, displacing angle 11 into the
instruction/v color. Color 12 then joins RGB initial 3, and vertex 13 joins
RGB target 2. Vertex 13's entire neighbor bitmap is identical in both runs;
the previously chosen color members differ. `colorElemental` scans colors
backward, rejecting membership conflicts before `SbvAnyCommon`, so a changed
earlier exclusion propagates through otherwise unchanged later lifetimes.
Evidence: `.analysis/compiler-vc9/scratch-color-choice-comparison.txt`,
`execution-stack-materialization-scratch-choice-{baseline,separated}.txt` and
`trace-stack-scratch-choice-{baseline,separated}-run.log`. Both complete
debugger/ordinary text controls again have zero differences.

Both complete traced text sections reproduce their ordinary links with zero
differences: baseline 33,446 bytes, separated scratch 33,430. This explains a
nonlocal frame change without inventing padding or assuming that eliminating
a source union removes its float spill. At both `fmod` calls and the `acos`
and `atan` calls, both bodies immediately materialize the result with a
four-byte `FSTP` stack store. The alternative remains private pending the
next affected-source comparison.
Evidence: `.analysis/gpt-6.1-sol-execution-active-scratch-control{.py,.log}`,
`.analysis/compiler-vc9/execution-stack-materialization-scratch-{baseline,separated}.txt`,
`active-scratch-stack-comparison.txt`, `active-scratch-stack-offsets.txt` and
`trace-stack-scratch-{baseline,separated}-run.log`. The four rounding windows
are in `.analysis/gpt-6.1-sol-active-scratch-math-rounding.txt`.

The same scratch change is not additive with the constructed tween-result
model. In its real-timer graph, the owner changes 12,016→12,008 bytes and
3,213→3,212 instructions while frame `0xCC` stays unchanged. Paired C2 traces
still show 26→25 colors and 205→202 payload bytes, but the five hidden-result
buffers move `-180`→`-176`. All three vector calls use `ESP+0x28` instead of
the native-matching `ESP+0x24`; the interleaved publication instructions remain.
Both traced links reproduce their ordinary complete 33,622-byte text sections
with zero differences. Keep the scratch model private: its smaller body loses
an independently recovered native layout. Evidence:
`.analysis/gpt-6.1-sol-constructed-active-scratch-control{.py,.log}` and
`.analysis/compiler-vc9/constructed-active-scratch-stack-comparison.txt`, with
`trace-stack-constructed-scratch-{baseline,separated}-run.log`.

## Stage culling and auxiliary switch owners (2026-11-17)

- The stage layer's formerly source-less `CullStageObject` (403950, 1,643
  bytes) projects **12** vertices, not just eight cuboid corners. Four
  center-X-plane samples join the eight AABB corners before the D3DX projection.
  The caller `DrawStageLayer` (404190, 727 bytes) runs 12 layer entry points
  and updates VM Fog/Z render state; see [STAGE_CULLING](STAGE_CULLING.md).
- The auxiliary stage's `g_MeshEffectEnemy` singleton at 4A8D64 is the same
  physical 0x4A0-byte owner whose registration (4061B0) and destruction
  (406260) are now reconstructed. Its callback jumps into the uninventoried
  406620 update owner: 208 code bytes plus a **24-byte six-entry switch
  table**, which must be included when comparing the complete owner. The
  typed C++ uses the existing character/partner globals rather than
  duplicating the data owner; see [STAGE_AUXILIARY](STAGE_AUXILIARY.md).
- The selector at 405E80 publishes camera base `runtime+0x204` with a
  0x118-byte stride and then calls `ApplyCamera` and D3D SetViewport; its
  original ESI/EBX convention is private LTCG, not a source-level custom ABI.
  See [RENDER_CAMERA](RENDER_CAMERA.md).

## NaN-sensitive stage culling and native stack ownership (2026-11-17)

The 1,643-byte `CullStageObject` at 403950 stores all three
camera-eye coordinates as independently rounded floats before
subtracting them from the object center. Native screen-space min/max
comparisons are **ordered**: an unordered/NaN X/Y comparison updates
neither extreme. The earlier C++ `>= / else` structure incorrectly
wrote a NaN into the minimum. The new strict `< / else if >` branch
and two groups of six projected samples match the source-level
flow. In the focused VC9 /GL context, dropping the forced EBP frame
and retaining camera-eye snapshots improves normalized instruction
alignment to **297/504** (1,468-byte candidate vs 1,643-byte native);
see [STAGE_CULLING](STAGE_CULLING.md). Do not promote diagnostic
instruction alignment to exactness.

## Disambiguating the CRT time-zone readers

The calls from `__localtime64_s` distinguish the three 57-byte readers at
`0x46A5B2`, `0x46A5EB`, and `0x46A624`: they are `__get_daylight`,
`__get_dstbias`, and `__get_timezone` from `timeset.obj`, not `__get_fmode`
from `setmode.obj`. Their masked instructions and two error calls are identical.
The deciding DIR32 fields point to `__daylight` (1), `__dstbias` (-3600),
and `__timezone` (28800). The three initialized words have the same layout
in the target and the pinned VC9 RTM archive. The parent `loctim64.obj` has separate
REL32 references to the three names.

Replaying those calls and data fields gives zero differences across the
696-byte converter and all three 57-byte readers (867 bytes, 33 fields).
For repeated library sections, check the data relocations and the named
incoming calls before accepting a symbol identity. These remain vendor
contributions, separate from the authored exact count. Evidence:
`.analysis/crt-localtime-next/{timezone-readers.txt,replay-timezone-readers.py,strict-library-replay-goal31.jsonl}`.

The same address bindings close the 838-byte `__tzset_nolock`, the 503-byte
`_cvtdate`, and the 472-byte `__isindst_nolock`. The pinned data sections
identify the transition records, timezone-name pointers, and both month
lookup tables. The IAT identifies the two Win32 calls. The `__tzset_nolock`
scope record also matches after replaying its local handler address;
the nested cleanup is part of the 838-byte contribution, not separate code.
The month-table bindings close the 579-byte `__gmtime64_s`. The 39-byte
wrapper at `0x46A58B` calls that converter, which identifies it as `__gmtime64`,
not the masked twin `__localtime32`.

The additional comparisons cover 2,670 bytes across 13 vendor contributions,
with all 138 code address fields replayed and zero differences. Evidence:
`.analysis/crt-localtime-next/{timezone-transitions-review.txt,utc-converter-review.txt,replay-timezone-transitions.py,strict-timezone-transitions-goal31.jsonl}`.

## CRT library code and withdrawn asm claims (2026-11-14)

`scripts/scan-library-code.py` matches every code section of the pinned VC9
`libcmt.lib` and `libcpmt.lib` against the image with relocated fields masked.
A section counts only with a single hit, or with several hits where a checked
REL32 picks the right member. Every checked REL32 must also land on the
callee's matched address. It classifies 889 inventory functions
(150,480 bytes) as library code. All of them lie at 0x45FC2C or above, so the
game's own code ends at 0x45FC2B. 773 rows equal their archive symbol's extent
and are now boundary-reviewed. The other 116 sit inside a matched section but
are split differently, mostly SEH `__finally` blocks and one-byte tail
differences. They keep library origin but still need boundary review. About 139
CRT-region rows (12.5 KB) remain unmatched: `entry`, tiny duplicated wrappers
and code from objects outside these two archives.

The scan showed that the "exact" 0x45FD49 `FreeHeapBlock` is libcmt
`operator delete` (`delete.obj`), and that its source was a naked `__asm` copy
of the target. A sweep found the same pattern behind 24 exact claims
(8,310 bytes). Those included the replay writer, compressor, replay
initializer/loader/stage, record factories, score insertion/preparation, draw
publishers, pair leaves and `DestroyTitleMenuRecord`, which is aliased through
`/alternatename` to a naked destructor that uses `_emit`. Two more claims forced
their reads through volatile casts: `ConstructReplayRecordStageLink` 437490 and
`MusicStreamingThread` 44A900. All 26 claims (29 after a symbol-level re-sweep) are withdrawn, and their
`functions.csv` notes say why. By the end of 2026-11-14 every one of these
sources was rewritten in plain C++ and no `__asm` remains. Their match units remain only as measuring
harnesses for real C++ rewrites. The continue, game-over and pause menus and
`RecordReplayInputFrame` still contain `__asm` (including the
`DeletePauseMenuReplayRecord` helper in `PauseMenu.hpp`), so measurements of
those owners are not evidence of a C++ shape.

## Link context size (2026-11-15)

- Narrow probe links create false gaps. LTCG inlines, constant-folds and
  picks register conventions for shared callees based on the callers it sees.
  `StepStageFogTween` 4055D0 matched only in a link with every `Secondary*.cpp`
  source added to the screen-effect context; its "inlined operator+" gap came
  from the narrow tween probe. Sweeping large existing links for masked matches
  (`.analysis/tool-dirsweep.py`, `tool-lsweep*`) found 24 more already-exact
  functions without units.
- Callees that are still non-exact (for example `UpdateStage`, `DrawSecondaryHud`)
  can make LTCG choose a different convention than native, so their callers'
  call sequences stay off until the callee bodies are right.

## Inline definitions and opaque COMDAT callees (2026-11-14)

- An inline-asm `call F` anywhere in the link makes LTCG keep `F` on the
  standard ABI. `AppendReplayWriteSegment` stayed on stack arguments until the
  asm writer was stubbed out; with C++ callers it gets native's EBX/EDI. So a
  private register convention can only be reproduced once every caller is C++.
  A probe that tail-calls `F` with its own stack arguments also pins it.
- LTCG can pass `this` on the stack. The replay record destructor 435C50 is an
  ordinary out-of-line destructor (`ret 4`, `this` at `[esp+4]`), and callers
  call it directly rather than through a wrapper.
- `UnregisterChainElement` 457080 is `__stdcall (manager, element)` in
  source. LTCG passes element in ECX and manager in EDX, and right-to-left
  argument evaluation makes callers set ECX first, as every native caller with
  both values in registers does. The former `__fastcall (element, manager)`
  reproduced the body as normal COFF but put EDX first at every call site. With
  the swap, the replay record destructor 435C50 matches byte for byte apart from
  relocated fields. The lock/unregister block also appears in the Ascii
  (401210) and stage (402740) destructors.
- `AsciiManagerObject`'s only virtual is a size method (vtable 0x4938C8 ->
  401DD0, `mov eax,0x184BC; ret`). The destructor is not virtual, which lets
  LTCG pass `this` on the stack as native does. `StageEmbeddedVm`'s destructor
  is an inline header member: native inlines it in the Ascii destructor and
  keeps the 402170 copy for array teardown. With both corrections the Ascii
  destructor matches 475/475 bytes apart from IAT fields.
- The record, Ascii and stage destructors are all SEH-framed. The linked
  oracle binds only public symbols and does not compare FuncInfo data, so
  these destructors cannot take exact credit until EH acceptance is designed.

- VC9 LTCG uses a callee's real register usage only for ordinary functions.
  The out-of-line COMDAT of an `inline` function whose inlining was declined is
  treated as a standard call. Native callers that keep `this` in ESI and
  reload ECX around a thiscall (`mov ecx,esi; call; mov eax,esi`) point to an
  inline callee. This made the three fog operators exact; see
  [STAGE_TWEEN](STAGE_TWEEN.md).
- A function inlined in one TU but called out of line everywhere else, even
  from small callers, is defined `inline` in that .cpp and only declared in the
  shared header (`SetStageTimer`, `Pack`).
- The image keeps unreferenced COMDAT copies of inline helpers. Small
  uninventoried islands next to their users, such as 405A90..405B6F and
  405C20, are such copies. When every call to an inline member is inlined
  under LTCG, its dead copy allocates EDX for the loaded field and keeps ECX;
  an address-taken or non-inline definition uses ECX. This reproduces the
  42F340/42F350 comparison islands byte for byte (see
  [PAUSE_GAME_OVER_MENU](PAUSE_GAME_OVER_MENU.md)) and the timer `>=` copy at
  405AC0 has the same shape.
- 20 source-present non-exact leaves have no direct calls and no stored
  address, so they are probably dead inline copies whose register conventions
  LTCG chose freely: 40FFC0, 410530, 42F340, 42F350, 433DD0, 433E10, 433E30,
  433E50, 433EA0, 433F10, 4353A0, 4353E0, 435430, 435460, 441650, 44ED70,
  453440, 459C60, 45DC80, 45DD50 (scan: E8/E9 targets plus little-endian
  address search over the attested image). The integer-pair group is already
  reproduced this way; see [SECONDARY_PATTERN](SECONDARY_PATTERN.md).
- 459C60 is `ChainElement::SetCallback` (callback=value, +0C=+10=0), not an
  audio helper: the same three stores are inlined in about two dozen chain
  registrations. As an inline member used by the ASCII lifecycle's chain
  helper it is exact (unit `chain-element-set-callback`). Searching the image
  for a dead copy's store shape is an effective way to find its real users.
- VC9 emits `add r,-4` (rather than `sub r,4`) for `if (x - 4 < 0) ...; x -= 4;`
  on a member: the test is formed on the unmodified member. Locals,
  `x += -4` and helper calls all canonicalize to `sub`.
- The length/angle copies 435400/435430/435460 do not reproduce as plain
  inline-copy probes. Native realigns their frame (`push ebp; and esp,-8`)
  around `_CIsqrt`/`_CIatan2`; probes with `sqrt(double)`, the float `sqrt`/
  `atan2` overloads, `sqrtf` or explicit double temporaries all give the
  unaligned 33/34/19-byte form. The alignment probably comes from LTCG's
  stack-alignment choice for the real (inlined) callers, so find those first.
- A global `/Ob2` is rejected: it inlines `ResetMusicDecoder` into the exact
  `ConfigureMusicDecoder`. Keep `/Ob1`; prefer source `inline` over
  `__forceinline` when testing why native inlined a helper.

## Latest continuation menu3192

42D9D0 owns3192 bytes through42E647, not its old3141 default. Full flow has872
instructions/3122 code+22 layout+48 table,88 calls/162 fields/15 RET4 GS paths.
Source covers states12..19, practice-score updates, replay mode0 save, separate
record-name writes and delayed runtime transition. The record-name and practice
score formulas differ; timestamp0C/stage68 must not alias difficulty64.

Historical63-support draft:3048 bytes/158 fields/2770 differences, frame58,
14/15 returns and four call-site gaps. After merging the case13 factory the
targeted63-support owner is now3172 bytes/160 fields/2767 differences, with15/15
returns and no call-count gaps. Frame54 now differs from native58. Keeping
two explicit result objects restored frame58 but regressed to14 returns and
three call-count gaps (3016 bytes/157 fields/2799 differences), so it was
reverted. The factory-merging source is retained for its closer call graph. Old19
inspected contributions stay byte-identical. No exact unit was added. Required
close92/show64 replay zero only in support; score33 and factory105 remain open.
See [PAUSE_CONTINUE_MENU](PAUSE_CONTINUE_MENU.md).

The formerly missing game-over child-finder caller42E6B0 has a fully
reviewed3208-byte owner including a seven-entry switch table, and VC9-compiled
state20..26 source. Targeted linked candidate3060/native3208 has88/88 calls
and14/14 returns; still nonexact. See
[PAUSE_GAME_OVER_MENU](PAUSE_GAME_OVER_MENU.md).
The native overlay queue42F400/103 now has a cold linked-PE **exact**
primary-TU proof with all103 bytes equal and zero fields. Its caller42F480/101
also has compiled C++ source but remains **non-exact**; the width/height
argument order was corrected using the established sprite layout. The neighboring 42F340/350
14-byte comparison candidates are 12/14 with ordinary C++ thiscall
source and unproved incoming references. See
[PAUSE_OVERLAY_RECTANGLES](PAUSE_OVERLAY_RECTANGLES.md) and
[PAUSE_GAME_OVER_MENU](PAUSE_GAME_OVER_MENU.md).
PreparePauseContinueRecords42D850/380 and its insertion callee42BA80/365
now have maintained VC9-compiled source; the normal-COFF diagnostic sizes are
387/232 respectively, neither exact. The insertion percentage uses target
double100.0 at497E50; the preparer rechecks stage7 after insertion.
Replay compression main4423A0/795 now has compiled source (normal COFF738/795,
non-exact), in addition to search442910/416 and four tree edits.
Replay writer436420/1856 and allocator437300/150 have VC9-compiled source,
but neither is exact. The scoped writer link now generates1765 bytes with
46/46 native call sites; the chunk constructor uses operator new and the
unconditional generic doubly linked-list insertion. ABI remains open. The adjacent compression dictionary reset4428D0/52 is
full normal-COFF exact with four reviewed fields, and predecessor442BE0/49
is now cold linked-PE exact with three reviewed node fields. The adjacent
416-byte tree matcher442910 has compiled source (same-length but nonexact
normal-COFF candidate); its four node splice/delete/replace/predecessor
helpers now also have compiled but nonexact source. Focused five-TU
VC9 /GL gives encoder760/795 and tree matcher414/416; same-length
node replacement still differs in 65 unmasked bytes. See
[REPLAY_WRITING](REPLAY_WRITING.md).
Existing ActorInstructions/HUD/gameplay sources do not implement these owners.

## Pause3212 and returned-ID lifetimes

42C8D0 owns3212 bytes, including both tables. All101 calls,164 native fields,
14 GS/RET4 paths and native frame68 were reviewed. The59-support candidate
3084/160 fields/3039 differences has frame68/cookie64. Seven direct child-query
expressions recover seven real hidden result slots; an inline wrapper reused
one slot and produced frame4C. Account for the actual source script push when
reasoning about stack addresses; never normalize byte comparison for credit.

Confirm/shortcut/cancel tests are independent. Replay mode1, transient state14,
two cancel timer resets, sound44, name persistence and raw metadata stores are
retained. Four native address-field occurrences are absent: session4A8E88,
active replay4A8EB8, name-string base4951E8 and runtime base4C3280. The shared
child finder is still76/native70/41; incomplete callers do not prove a forced
register ABI. See [PAUSE_MENU](PAUSE_MENU.md).

## Menu and shared-code findings to preserve

- Audio43AAD0/3836 is canonical linked exact. Caller43A6F0/992 still has nine
  prologue differences in its audio context. See [CONFIGURATION_AUDIO_MENU](CONFIGURATION_AUDIO_MENU.md).
- Difficulty1056, character1228, partner1516, practice1024, player-data2448/750,
  music2668 and joystick2439 are complete source owners but remain non-exact.
  Each topic records its own context. Smaller early extents omitted owned tables
  or late blocks; do not restore them.
- BindAnimationSprite44AB40 uses the QWORD1/256 coefficient, not0.5. The shared
  correction was cold-replayed over11 affected exact units; do not revert it.
- Void history push can naturally leave EAX live under /GL; this does not prove
  an original return-this API. Saved character/partner values may be published
  raw after clamp calls. The target's ordering must survive tidy-up.
- Normal/practice transitions use480/392 and a five-argument screen effect.
  Fade is float6.0; its FSTP replaces a pushed pointer slot. Partner writes
  runtime558=7 before fade; practice writes it afterward.
- MenuController and MenuPrimary measurements, including the isolated primary30
  differences, belong to historical contexts. Cold-build their public recipes
  before a new measurement.

## Trimmed VC9 environment

VC9 RTM21022 works without its installation Git database, ATL/MFC, CRT sources,
64-bit tools/libraries, managed/debug CRT libraries or unused SDK tools. The
retained x86 compiler, SDK headers/libraries and runtime passed normal C/C++, /GL,
resource and MAP/PDB link smoke. Temporary cold builds fully matched FileExists141,
sprite UV81 and screen-effect initialization1168, including all68 fields.
Factory's NTLM helper and complete dependency tree match the existing lock and
can be shared; keep the TH11 Wine prefix independent.

## Other large source owners

These native reviewed extents are source-present, not current byte-equality
claims. Rebuild a selected context before quoting a new candidate metric.

| Owner | Native bytes | Detailed evidence |
| --- | ---: | --- |
| ExecuteSecondaryActorInstruction412E30 |16556|[host dispatch](SECONDARY_HOST_DISPATCH.md)|
| ExecuteAnimationVm44B4B0 |12056|[animation](ANIMATION_EXECUTION.md)|
| RunSecondaryScript45B860 |7093|[script](SECONDARY_SCRIPT.md)|
| RunSecondaryDialogue41D380 |6980|[dialogue](SECONDARY_DIALOGUE.md)|
| UpdateSecondaryHud41B380 |4716|[HUD](SECONDARY_HUD.md)|

## Topic index

| Work | Evidence and remaining differences |
| --- | --- |
| Continuation/game-over menu3192 and replay/record names | [PAUSE_CONTINUE_MENU](PAUSE_CONTINUE_MENU.md) |
| Pause3212, replay slots and returned-ID lifetimes | [PAUSE_MENU](PAUSE_MENU.md) |
| Difficulty, character and partner selection | [difficulty](MENU_DIFFICULTY_SELECTION.md), [character](MENU_CHARACTER_SELECTION.md), [partner](MENU_PARTNER_SELECTION.md) |
| Practice, player data, music and joystick | [practice](MENU_PRACTICE_STAGE.md), [data](MENU_PLAYER_DATA.md), [music](MENU_MUSIC_ROOM.md), [joystick](MENU_JOYSTICK.md) |
| Complete animation interpreter12056, events and all tween/strip paths | [ANIMATION_EXECUTION](ANIMATION_EXECUTION.md) |
| HUD4716, real dialogue caller and full boss/animation lifecycle | [SECONDARY_HUD](SECONDARY_HUD.md) |
| Dialogue6980 and complete27-opcode script source | [SECONDARY_DIALOGUE](SECONDARY_DIALOGUE.md) |
| Gameplay and ECL debug factory callers | [SECONDARY_GAMEPLAY](SECONDARY_GAMEPLAY.md) |
| Mesh and effects | [STAGE_MESH](STAGE_MESH.md), [MESH_EFFECTS](MESH_EFFECTS.md), [VM factory](ANIMATION_VM_FACTORY.md) |
| Stage interpreter and interpolation | [STAGE_SCRIPT](STAGE_SCRIPT.md), [STAGE_TWEEN](STAGE_TWEEN.md), [STAGE_EASING](STAGE_EASING.md) |
| Stage lifecycle, updates and drawing | [STAGE_LIFECYCLE](STAGE_LIFECYCLE.md), [STAGE_UPDATE](STAGE_UPDATE.md), [STAGE_DRAWING](STAGE_DRAWING.md) |
| Stage/ANM resources | [STAGE_RESOURCE](STAGE_RESOURCE.md), [ANIMATION_CHUNKS](ANIMATION_CHUNKS.md), [ANIMATION_TEXTURES](ANIMATION_TEXTURES.md), [pixel processing](ANIMATION_TRANSPARENT_PIXELS.md) |
| Renderer quad construction/submission | [ANIMATION_QUAD](ANIMATION_QUAD.md), [ANIMATION_VM_DRAW](ANIMATION_VM_DRAW.md), [ANIMATION_PROJECTED_QUAD](ANIMATION_PROJECTED_QUAD.md), [ANIMATION_IMMEDIATE_DRAW](ANIMATION_IMMEDIATE_DRAW.md) |
| Secondary script interpreter, typed stack and threads | [SECONDARY_SCRIPT](SECONDARY_SCRIPT.md) |
| Secondary program installation and context selection | [SECONDARY_PROGRAM](SECONDARY_PROGRAM.md) |
| Secondary extension parser and trace context | [SECONDARY_EXTENSION](SECONDARY_EXTENSION.md) |
| Secondary lifetime, counters and large actor owners | [SECONDARY_LIFETIME](SECONDARY_LIFETIME.md) |
| Actor construction/destruction, pair interpolation and source contexts | [SECONDARY_ACTOR](SECONDARY_ACTOR.md) |
| Complete actor state, transitions, motion and VM return contracts | [SECONDARY_ACTOR_STATE](SECONDARY_ACTOR_STATE.md) |
| Pair arithmetic, omitted vector leaves and vendor floor | [SECONDARY_PAIR_MATH](SECONDARY_PAIR_MATH.md) |
| Complete damage/collision, projectile records and region allocation | [SECONDARY_DAMAGE](SECONDARY_DAMAGE.md) |
| Complete projectile update/homing, iterator/literal math and atan2 | [SECONDARY_PROJECTILES](SECONDARY_PROJECTILES.md) |
| Complete spawn, corrected record layout and omitted integer/emitter leaves | [SECONDARY_PATTERN](SECONDARY_PATTERN.md) |
| Real pattern file/callers, complete callbacks and containing emitter array | [SECONDARY_PATTERN_CALLBACKS](SECONDARY_PATTERN_CALLBACKS.md) |
| Complete emitter reset, list directions and factory ownership | [SECONDARY_EMITTER_RESET](SECONDARY_EMITTER_RESET.md) |
| Complete player controller, real callback contracts and full movement/drop tables | [SECONDARY_PLAYER_CONTROLLER](SECONDARY_PLAYER_CONTROLLER.md) |
| Exact orbit/aim callbacks, player death and life HUD | [SECONDARY_EMITTER_MOTION](SECONDARY_EMITTER_MOTION.md) |
| Exact VM release/position publication, ID values and marker read timing | [SECONDARY_ANIMATION_VALUES](SECONDARY_ANIMATION_VALUES.md) |
| Large interpreter caller context, trace types and native fixed frame | [SECONDARY_INTERPRETER_CODEGEN](SECONDARY_INTERPRETER_CODEGEN.md) |
| Large actor host dispatcher, full tables and missing interpreter caller context | [SECONDARY_HOST_DISPATCH](SECONDARY_HOST_DISPATCH.md) |
| Complete scene/actor/object clearing and floating comparison distinctions | [SECONDARY_CLEARING](SECONDARY_CLEARING.md) |
| Complete collision transition, primary plus32 VMs and timer/spell gates | [SECONDARY_COLLISION](SECONDARY_COLLISION.md) |
| Complete player movement, callback-slot correction and event setter | [SECONDARY_PLAYER_MOVEMENT](SECONDARY_PLAYER_MOVEMENT.md) |
| Complete horizontal wrap and exact item attraction | [SECONDARY_PLAYER_WRAP_ITEMS](SECONDARY_PLAYER_WRAP_ITEMS.md) |
| Pause ranking draws: keep character-group and row offsets separate across the timestamp test | [PAUSE_SESSION](PAUSE_SESSION.md#keep-the-ranking-group-base-separate-from-the-row-offset) |
| Streaming factories and lifetime ownership | [MUSIC_FACTORIES](MUSIC_FACTORIES.md) |
| Device setup and buffer recreation | [AUDIO_DEVICE](AUDIO_DEVICE.md) |
| Streaming buffers, decoder state and fades | [MUSIC_STREAM](MUSIC_STREAM.md) |
| Audio command queue and streaming worker | [SOUND_QUEUE](SOUND_QUEUE.md) |
| Animation interpolation, dispatch and pool allocation | [ANIMATION_TWEEN_DISPATCH](ANIMATION_TWEEN_DISPATCH.md) |
| Renderer lifecycle and pixel helpers | [ANIMATION_RENDERER_LIFECYCLE](ANIMATION_RENDERER_LIFECYCLE.md) |
| Buffered drawing and randomized fan | [ANIMATION_FAN](ANIMATION_FAN.md) |
| Renderer and device | [RENDER_CAMERA](RENDER_CAMERA.md), [DEVICE_INITIALIZATION](DEVICE_INITIALIZATION.md), [RENDER_STATE_RESET](RENDER_STATE_RESET.md), [RUNTIME_SURFACES](RUNTIME_SURFACES.md) |
| ASCII lifecycle, glyph drawing and formatting | [ASCII_LIFECYCLE](ASCII_LIFECYCLE.md), [ASCII_DRAWING](ASCII_DRAWING.md) |
| Text | [TEXT_RESOURCES](TEXT_RESOURCES.md), [TEXT_DRAWING_COMPOSITE](TEXT_DRAWING_COMPOSITE.md), [OUTLINED_TEXT](OUTLINED_TEXT.md), [FORMATTED_TEXTURE_TEXT](FORMATTED_TEXTURE_TEXT.md) |
| Title-menu and replay object lifecycles | [TITLE_MENU_LIFECYCLE](TITLE_MENU_LIFECYCLE.md), [REPLAY_RECORD_LIFECYCLE](REPLAY_RECORD_LIFECYCLE.md), [REPLAY_INPUT_RECORDING](REPLAY_INPUT_RECORDING.md), [REPLAY_FILE_BROWSER](REPLAY_FILE_BROWSER.md) |
| Pbg archives, disk paths and resource lookup | [PBG_RESOURCE_SESSION](PBG_RESOURCE_SESSION.md), [PBG_DIRECTORY_LOADER](PBG_DIRECTORY_LOADER.md), [PBG_RESOURCE_LOOKUP](PBG_RESOURCE_LOOKUP.md), [PBG_LOW_LEVEL_FILE](PBG_LOW_LEVEL_FILE.md) |
| Pbg memory streams and Win32 resource/process APIs | [PBG_MEMORY_FILE](PBG_MEMORY_FILE.md), [PBG_WINRESOURCE_MEMFILE](PBG_WINRESOURCE_MEMFILE.md), [PBG_PROCESS_LAUNCHER](PBG_PROCESS_LAUNCHER.md) |
| File/archive | [RESOURCE_FILES](RESOURCE_FILES.md), [SHARED_FILE](SHARED_FILE.md), [ARCHIVE_DECOMPRESSION](ARCHIVE_DECOMPRESSION.md) |
| Frame timing and thread lifetime | [FRAME_CLOCK](FRAME_CLOCK.md), [THREADINF_LIFECYCLE](THREADINF_LIFECYCLE.md) |
| Callbacks, input, frame and startup | [CALLBACK_CHAIN](CALLBACK_CHAIN.md), [INPUT_POLLING](INPUT_POLLING.md), [FRAME_LOOP](FRAME_LOOP.md), [STARTUP_WINDOW](STARTUP_WINDOW.md) |

The player controller's eight-pair VM reset42F580/286 now has
complete cold linked-PE exactness (286/286, one reviewed global DIR32)
from a naturally compiled 304-byte controller reset caller.
The parent `42FEC0` first built as a 319-byte draft. See
[SECONDARY_PLAYER_ANIMATION_RESET](SECONDARY_PLAYER_ANIMATION_RESET.md) for
the later full-extent comparison.

Controller initializer42F8A0/1557 now has full VC9-compiled source,
13 native calls/2 returns in the narrow linked context; both narrow1479
and helper-linked1520 remain non-exact. Refer to
[SECONDARY_PLAYER_INITIALIZATION](SECONDARY_PLAYER_INITIALIZATION.md)
for caller and codegen gaps.


The player storage constructor's native vector-loop callbacks
at4021D0 and433F00 are now distinct **3/3-byte cold normal-COFF exact**
owners with zero fields; each is an identity-only ECX-to-EAX constructor.
The initializer42F8A0/1557 also has a source-level data-flow correction:
the second collision extent reads table4A7AB0, not focus table4A7AC0.
The large initializer remains nonexact. The storage constructor now matches
all 272 bytes and ten fields; see [SECONDARY_PLAYER_INITIALIZATION](SECONDARY_PLAYER_INITIALIZATION.md).


The player allocation factory at 0x4301B0 now directly owns a
`SecondaryPlayerVmOwner`. It remains 150/152 bytes after all seven fields
replay: its local frame is four bytes versus native eight. Removing the
old raw-storage wrapper fixes the extra construction unwind state and the
constructor-return data flow; adding the real initializer does not fix the
frame. See [player lifetime](SECONDARY_PLAYER_INITIALIZATION.md).


The player iterator at 0x4021A0 is now emitted by real C++ member-array
construction and matches all 33 bytes. Earlier handwritten-loop and inline
VM-prefix controls recovered call counts but left private register and EH
layout differences. The complete member constructor and destructor now
match as well; the emitter's actual timer removes the remaining pointer
cache and loop-count spill. Current proofs and useful controls are in
[SECONDARY_PLAYER_INITIALIZATION](SECONDARY_PLAYER_INITIALIZATION.md#complete-member-constructor-and-generated-iterator-2026-12-01).


Animation document cleanup4549E0/243 is now **strict cold-linked
exact 243/243**, with eight reviewed native fields and the full
six-byte internal alignment. Maintained C++ in
AnimationDocumentDestructor.cpp frees texture COM objects, source
buffers and five document allocations in observed order. The
separate menu marker4564C0/78 is also **cold-linked exact 78/78**
with zero fields, when a real generic renderer/file caller
prevents LTCG over-specialization. Both strict units retain
complete source/support/tool/PE/MAP/PDB receipts. See
[ANIMATION_DOCUMENT_DESTROY](ANIMATION_DOCUMENT_DESTROY.md).


An earlier manual player-buffer teardown recovered all three native direct
free calls but left a 435/415-byte parent. Real member lifetime supersedes
that control; see
[SECONDARY_PLAYER_INITIALIZATION](SECONDARY_PLAYER_INITIALIZATION.md#complete-player-member-destructor-2026-12-01).


Animation document slot free4549A0/51 now has strict cold-linked
**exact 51/51** from natural C++ in AnimationDocumentSlotsLifecycle.cpp,
replaying two REL32 calls to exact document cleanup4549E0 and operator
delete45FD49. Its neighboring 32-slot scanner4548D0/135 has source
but is non-exact (115-byte scoped /GL), with the original unchecked
pending-destroy reload retained. See
[ANIMATION_DOCUMENT_SLOTS](ANIMATION_DOCUMENT_SLOTS.md).


The animation-document slot scanner4548D0/135 is now a focused
VC9 /GL **135/135-byte**, 50-instruction, 3-call/2-return complete
candidate. Its ordinary C++ restores the signed lower index check,
nonvolatile busy memory comparison and renderer-index reload; after
one DIR32 and three REL32 native fields only **one instruction byte**
differs (EDI vs EAX in the **then-non-exact** AdvanceAnimationDocument4544C0/212 context).
This scanner remains **non-exact**; the neighboring 51-byte slot
release remains strict canonical exact. See
[ANIMATION_DOCUMENT_SLOTS](ANIMATION_DOCUMENT_SLOTS.md).


Animation chunk decoding at4545A0/811 is now a **cold linked-PE
exact 811/811-byte boss function**, with all 15 independently reviewed
DIR32/REL32 fields replayed and nine owned alignment bytes.
The natural `script[i].offset` loop and the native sprite
fileIndex/texture/textureIndex assignment order eliminate all ten
previous code differences. The 149-byte StoreAnimationSprite is
separately exact. The later AdvanceAnimationDocument4544C0/212 cold
proof supersedes this historical non-exact observation; see the later
entry below and [ANIMATION_CHUNKS](ANIMATION_CHUNKS.md). See [ANIMATION_CHUNKS](ANIMATION_CHUNKS.md).


The 221-byte LoadAnimationChunkSource real parent context now includes
BeginLoadAnimationDocument: the dedicated load-animation-chunk-source
unit reproduces all 221 bytes, six calls and two RET4 exits. Its twelve
DIR32/REL32 fields replay with zero differences. A natural register-offset
local restores both native SIB selectors at B3 and BD. It is strict
linked-PE exact and remains independently built from the 811-byte decoder.
See [ANIMATION_CHUNKS](ANIMATION_CHUNKS.md).

Renderer priority callbacks 455140..45531E: the real
`AnimationRenderer` constructor provides the natural /GL producer context
for all 22 formerly source-open wrappers. They carry renderer in EDI,
selected dense layer in EAX and call dispatcher455660. Ordinary COFF
collapses the wrappers to 9 bytes, but the real producer reconstructs
12/15 bytes exactly, with one independently reviewed REL32 field per
callback and zero remaining byte differences under strict cold replay.
The five stateful priorities are now independently exact (see below).
See [ANIMATION_RENDERER_LIFECYCLE](ANIMATION_RENDERER_LIFECYCLE.md).

The 221-byte animation source loader4543E0 is now strict linked-PE exact.
The remaining SIB0A/SIB11 mismatch was resolved with the natural
register int offset = index * sizeof(*file->textures); source expression;
the dedicated producer unit replays all twelve fields and all 221 bytes
with zero differences. The earlier rejected variants remain isolated in
.analysis/try-animation-load-sib-20261111.py; the separately exact
811-byte decoder remains an independent unit.

Five renderer-priority stateful callbacks 455170/126, 455320/46,
455350/74, 4553A0/74 and 4553F0/133 become strict linked exact under
the real constructor, existing exact ApplyCamera and batch-flush code.
All 43 DIR32/REL32 fields bind the runtime's three cameras at root
+204/+31C/+434, active pointer+54C, index+550, fog cache+990,
renderer offsets, and the existing camera/layer dispatcher functions.
The 133-byte priority-62 owner restores screen camera after drawing
the alternate layer and retains the first draw result. No full-cohort
cold replay was needed. See
[ANIMATION_RENDERER_LIFECYCLE](ANIMATION_RENDERER_LIFECYCLE.md).

A real 48-byte four-slot animation surface-copy producer at445460 calls the
313-byte D3D9 texture blitter at454EC0 through a private EAX record/ECX
renderer ABI. The slots are the existing renderer four40-byte prefix entries.
After a managed-texture check and batch flush, the child acquires backbuffer
and texture level0, **copies from backbuffer into texture surface** with
source rectangle fields at command +8 and destination fields at +18 (filter2),
marks the texture dirty after success, and releases both surfaces. The 313-byte
native has113 instructions; reloading document/texture entries after each
opaque COM call rather than keeping the texture pointer cached recovers a
312-byte /113-instruction focused VC9 /GL candidate. Two RECT stack slots and
last reload codegen remain non-exact. See `ANIMATION_SURFACE_COPY.md`.

The source-open 976-byte billboard boss at450700 now has C++ that projects a
translated origin and camera-right vector, bounds-checks normalized depth,
derives a projected half-size and rotates an anchored four-corner screen
quad. The first real-parent /GL build yields927 bytes versus native976;
native paired FSINCOS and float evaluation lifetimes remain open. See
`ANIMATION_PROJECTED_QUAD.md`.

The two outstanding animation renderer **update-chain** callbacks `455120`
and `455130` also reconstruct exactly under the genuine constructor producer.
Each is a 7-byte `MOV EAX,ECX; JMP` adapter to the larger update routines
`455480`/`455560`; independently strict linked-PE proof replays one REL32 field
per owner. They were absent from the earlier set of 27 draw callbacks.
See `ANIMATION_RENDERER_LIFECYCLE.md`.

The secondary ECL program browser at438AC0/934 and its 438570/83 filename
cleanup now have source and reviewed physical selection fields. The native
934-byte state machine has267 instructions/22 calls; a focused VC9 /GL
independent-caller family gives859/249/22. That selection-init gap is now partially closed: a native-aligned
post-store count reload and three-way split reconstruct the full267 native
instructions in a scoped912/934-byte VC9 /GL candidate. The large browser
still has hundreds of byte differences and remains NON-EXACT. See
[SECONDARY_PROGRAM_BROWSER](SECONDARY_PROGRAM_BROWSER.md).


The 83-byte filename cleanup `ClearSecondaryProgramBrowserFiles` at438570 is
now strict VC9 /GL exact. A saved `char *filename` local before the null test
restores native MOV/TEST/PUSH rather than CMP-memory/LEA/MOV; both original
CRT free calls at 45FC3B are independently bound. The larger934-byte ECL
browser retains its 859-byte /22-call diagnostic and remains non-exact.
See [SECONDARY_PROGRAM_BROWSER](SECONDARY_PROGRAM_BROWSER.md).

Original callback at438900 was missed by Ghidra's initial function inventory.
The browser's actual registration at438CBE takes its address, and the complete
8 bytes are CALL438910, XOR EAX,EAX, RET. Natural VC9 /GL linked code is
exact 8/8 with one reviewed REL32, independent of the still non-exact 277-byte
`LoadSecondaryProgramSelection` body. The bigger934-byte browser has been
corrected to register this callback. The separate83-byte filename cleanup
remains exact after a scoped cold recheck. See
[SECONDARY_PROGRAM_BROWSER](SECONDARY_PROGRAM_BROWSER.md).


The 934-byte ECL browser now uses the actual post-store selection count
reload and separate zero/positive/negative initializer branches. Its real
VC9 /GL narrow body grows from859/249 instructions to912/267, equal to
all267 native decoded instructions while retaining22/22 calls. It is not
byte exact (659 nonfield diagnostic differences). The shared83-byte file
cleanup stays strict exact after a scoped cold replay. See
[SECONDARY_PROGRAM_BROWSER](SECONDARY_PROGRAM_BROWSER.md).


The ECL browser deferred loader438910 now compiles to full native277 bytes
and81 instructions under the real `ResourceFile` archive/critical dependency
producer, with8/8 calls. Changing its filename storage from256 to MAX_PATH260
restores native `SUB ESP,108`; expressing an explicit 0/positive/negative
selection rule restores original code length. Only18 nonfield bytes remain,
mostly the ordering of constructor vptr write and the final EBX/ECX index
register allocation. Resource loader466/466 remains exact and the separately
accepted 8-byte thread caller still passes a scoped strict cold replay.
See [SECONDARY_PROGRAM_BROWSER](SECONDARY_PROGRAM_BROWSER.md).

The `SecondaryManager` 77-byte factory at45DB90 now reproduces every native
instruction and three reviewed fields in a real browser+`SecondaryScript`
VC9 /GL producer. Its two embedded `SecondaryVm` stack-zero stores require
`stack.top=0; stack.frame=0;` in that order; the previous chain assignment
reversed the two writes. The full distinct factory is cold linked exact;
see `SECONDARY_PROGRAM_BROWSER.md`.


Mode4 of the 934-byte browser has a second native manager-null check after
script completion, not merely a delete nested under the earlier guard. A
natural local snapshot plus independently reread manager field restores it
under the real browser/debug caller+manager producer: 915/259 instructions
becomes928/262 with22 original calls, and positional nonfield differences
drop629 to412. Both exact browser dependents, the83-byte cleanup and77-byte
manager factory, cold replay unchanged. See `SECONDARY_PROGRAM_BROWSER.md`.

The 548-byte secondary ECL browser ASCII overlay at438E70 and adjacent
10-byte draw-chain adapter at4390B0 now have natural C++ sources. The overlay
contains130 complete instructions, 11 calls and three returns, rendering
file/ECL/quit/position state via the existing AsciiManager. Narrow VC9 /GL
produces504 bytes/11 calls; compiling actual ASCII print dependencies changes
that context to445 bytes/10 calls. Neither is exact. The distinct size getter
at4390D0 returns0x5B94 and is **6/6 strict exact** with no fields. The
header-dependent83-byte cleanup, 8-byte loader callback and77-byte manager
factory all rechecked exact. See `SECONDARY_PROGRAM_BROWSER.md`.


The 548-byte ECL ASCII draw owner at438E70 must reload g_AsciiManager
after opaque AsciiManagerPrint calls. Retaining its pointer throughout the
function causes VC9 /GL to keep it in ESI and use EDI for the browser, losing
one of the native11 calls when real ASCII support is compiled. Removing the
long-lived cache naturally recovers native browser-in-ESI, the complete x87
opening position setup, and11/11 calls: the real-ASCII candidate improves
from445/548 (10 calls,298 nonfield differences) to526/548 (11 calls,262
nonfield differences). The related six-byte size getter remains strict exact.
See `SECONDARY_PROGRAM_BROWSER.md`.

Another ECL browser owner missed by initial Ghidra function discovery:
4390A0..4390A4, a complete five-byte update-chain tail JMP to438AC0.
The real registration stores its address at4386A2. With the maintained
934-byte update source visible to VC9 /GL, the natural five-byte forwarding
body is strict linked-PE exact with the sole REL32 at+1; the neighboring
six-byte size getter independently rechecks exact. See
`SECONDARY_PROGRAM_BROWSER.md`.

The browser draw callback4390B0 is now fully **10-byte exact**. Natural
`PUSH ESI/MOV ESI,ECX/CALL 438E70/POP ESI/RET` appears only when the real
update/draw-chain registration producer at438660 and the large ASCII drawing
owner are visible together to VC9 /GL. The full 173-byte registration is **now strict exact**, all60 instructions,
four calls and six reviewed fields. Its initial159/153-byte diagnostics were
caused by over-specialization when no independent dynamic-priority chain
caller was present; linking that caller naturally restores native EBP/EBX/ESI
ABI. Splitting `link.next=0; link.previous=0;` repairs the two remaining
constructor store-order differences. It binds priority5 callback4390A0 and
priority44 callback4390B0. See `SECONDARY_PROGRAM_BROWSER.md`.

The Ghidra-missed ECL browser storage constructor4385D0..43865D is now
**142/142 strict exact** in natural VC9 /GL C++. Its 32 instructions preserve
the worker initializers, three selector initializers and final 0x2E4-byte
memset/global publication order. All three fields (worker table4978D0,
memset46A720, browser singleton4A8EC4) replay exactly. It directly precedes
the independently exact 173-byte chain registration. See
`SECONDARY_PROGRAM_BROWSER.md`.

The complete 439-byte `DestroySecondaryProgramBrowser` at438710 now has
natural C++ source. Full original PE/Ghidra review shows116 instructions,
16 calls, one RET4 and an SEH frame. Cleanup is files -> chain update/draw
with separate optional locks -> raw ECL -> program -> manager -> ANM slots6/5
-> singleton -> worker thread. Scoped VC9 /GL has455/439 (112 instructions,
16 calls) with external dependencies or372/439 (91 instructions, 16 calls)
with real helper TUs; EH and ESI receiver ABI remain open. See
`SECONDARY_PROGRAM_BROWSER.md`.


The browser destructor438710/439 now expresses the nontrivial worker-member
lifetime as a scoped C++ destructor, not a manual final call. A separate
independent call probe that lets its stdcall function address escape restores
original SEH entry and RET4 rather than producing a specialized ECX/RET.
The real 16-call producer now yields448/439 bytes and118/116 instructions,
still non-exact (233 non-address-field positional differences). See
`SECONDARY_PROGRAM_BROWSER.md`.


The previously open 548-byte ECL browser ASCII overlay at438E70 is now
**strict full exact** with all130 native instructions and11 call sites. A
fresh distinct local `float position[3]` in each case1/2/3 restores
the target's x87 redundant XYZ initialization/stack lifetimes; earlier
526/548 and 123/130 candidate was non-exact. The full primary-TU source
passes independent pinned VC9 `/GL` cold-linked PE/MAP/PDB replay, with
all43 fields verified: 11 calls, 12 AsciiManager globals, nine native
string literals and 11 byte-exact float/double literals; zero differences.
The 10-byte draw callback and 6-byte size getter retain separate exact units.
See `SECONDARY_PROGRAM_BROWSER.md`.

`StartSecondaryDebugThread` at4594A0 is **56/56 strict exact** under a
natural `/GL` dynamic-callback producer and genuine exact stop-thread source.
Its actual ABI passes worker in EAX, callback in EDI, context on stack, and
returns with RET4; two reviewed REL32 calls go to StopRuntimeThread459430
and CRT __beginthreadex46184B. It is the real thread-start dependency of
934-byte ECL browser update. See `SECONDARY_PROGRAM_BROWSER.md`.

The 30-byte six-instruction `SetSecondaryGameplayRuntimeMode` helper at40DEA0
is now **strict exact** with no relocations. Its actual generic EAX runtime,
ECX mode ABI requires an independent dynamic-mode user; literal mode3 in
the 934-byte ECL browser would otherwise be specialized away by VC9 /GL.
When combined with real 56-byte worker-start and 101-byte stop sources,
the frontier unit `secondary-program-browser` reproduces the
large browser at928/934 bytes and262/267 instructions (all22 calls), with
nonfield mismatches reduced from412 to173. That browser remains non-exact.
See `SECONDARY_PROGRAM_BROWSER.md`.

The 313-byte `CopyAnimationTextureSurface` owner now uses a short-lived
texture-table lookup only after a successful backbuffer-to-texture D3DX
copy, preserving every COM/RECT direction and release. Its real parent plus
screenshot producer (frontier unit `animation-surface-copy`) creates a
311/313-byte 112/113-instruction candidate with all8 native calls and46
positional nonfield differences, vs the old312-byte/55-difference candidate.
The missing instruction is in the final indexed texture AddDirtyRect setup;
this remains non-exact. See `ANIMATION_SURFACE_COPY.md`.


The 135-byte `UpdateAnimationDocumentSlots` scan at4548D0 is now **strict
exact**. Its formerly lone ModRM byte +70 (EAX versus target EDI) is
naturally recovered when the real 811-byte decoder dependency TUs are
linked alongside the scanner and `AdvanceAnimationDocument`. All135 bytes,
50 instructions, three calls, two returns, and four native DIR32/REL32
fields now match, independently cold accepted. This proves the non-exact
212-byte advance callee's private EDI input without asserting that callee
is exact. See `ANIMATION_DOCUMENT_SLOTS.md`.


`AdvanceAnimationDocument` at4544C0 is now **212/212 strict exact** under
real 811-byte decoder + 135-byte exact document slot scanner production.
Its original EDI document receiver, five argument decoder call, first four
DWORD stack locals, 32-bit decoded flag, sprite/script prefix order and
non-volatile direct CMP of busy+124 restore all74 instructions. Three native
DIR32/REL32 fields are independently reviewed and the full primary-TU VC9
/GL PE/MAP/PDB cold replay reports zero differing bytes. The exact 135-byte
scanner, 811-byte decoder and51-byte slot release remain compatible in the
same linked diagnostic context. LoadAnimationChunkSource is also now strict linked-PE exact.
See `ANIMATION_CHUNKS.md` and `ANIMATION_DOCUMENT_SLOTS.md`.


`ClosePauseContinueMenu` at42D7F0 is now **92/92 strict exact** (22
instructions, two calls, four reviewed native fields). A dynamic caller
and actual `SecondaryActorAnimation.cpp`/`StageMesh.cpp` TUs recover the
native ESI receiver and two direct signal calls; standalone source without
the real callee was94 bytes due over-specialized stack argument pushes.
Full unique PE/MAP/PDB owner cold replays with zero differences. The helper
restores animation time scale, not audio. Parent3192 continuation owner is
still non-exact. See `PAUSE_CONTINUE_MENU.md`.


The 64-byte `ShowPauseMenuAnimationTree` helper at456610 is **strict exact**:
20 native instructions including a reached six-byte loop-alignment LEA,
one call and two independently reviewed DIR32/REL32 fields. The genuine
`StageMesh.cpp` finder alone specializes away the renderer and yields only
52 bytes; adding `probes/stage-mesh-context.cpp` with a dynamic renderer
restores the original EAX ID reference / EDX renderer private ABI. The
linked primary owner is byte-exact with zero differences; the 3192-byte
parent remains non-exact. See `PAUSE_CONTINUE_MENU.md`.


The title-menu thread at `0x4394F0` is now **165/165 strict linked exact**.
Its native callback has no consumed argument and uses plain `RET` even though
the caller passes its address to `_beginthreadex`. After the real animation
document destructor, the original re-reads renderer slot 1 before scalar
delete; preserving that pointer reload naturally restores ESI/EDI register
allocation and all 47 instructions. The genuine title/document `/GL`
producer and 12 reviewed address/call fields replay with zero differences.
See [TITLE_MENU_LIFECYCLE](TITLE_MENU_LIFECYCLE.md).


`TitleMenuView` construction at `0x439420` is now a strict **201/201-byte**
public primary-TU `/GL` match: 39 native instructions, one memset call and
four reviewed target fields. VC9's dynamic title-lifecycle producer recovers
the original private ESI-this/EAX-return convention. Surprisingly, the
original initializes selection records and ThreadInf before zeroing the
complete 0x5B94-byte object, then publishes flags and its singleton. This
exact match does not establish original TU partition. See
[TITLE_MENU_LIFECYCLE](TITLE_MENU_LIFECYCLE.md).


The complete title resource initializer at `0x4395A0` is now **275/275
strict exact**; its important producer context is the separate generic
priority/slot caller together with the real chain, document, log and document
load sources. A mere real-document link left two instruction-byte differences,
but constraining both dynamic priority and dynamic file slot restored all
90 native instructions/7 calls and 15 reviewed fields. The same real producer
also gives the 28-byte singleton deletion exact. The title startup at
`0x439900` is **106/106 strict exact** under the true runtime-thread stop
producer. The ThreadInf constructor + non-deleting destructor are **21/21 +
16/16**; its 36-byte deleting destructor is **non-exact owner identity**
despite identical bytes because MAP aliases the `??_E` and `??_G` entries.
See [TITLE_MENU_LIFECYCLE](TITLE_MENU_LIFECYCLE.md),
[THREADINF_LIFECYCLE](THREADINF_LIFECYCLE.md).

`DestroyTitleMenuStorage` 561 still differs in 231 position-wise nonfield
bytes under its 561-byte/15-call/RET4 real-worker context. A true C++ virtual
title class generated 559 bytes and ordinary RET, and direct record deletion
spelling or real chain removal did not help. The related 429-byte replay
record destructor still differs in exactly three ECX/EDX load pairs, 6
nonfield bytes. No unsupported match credit is assigned; probe evidence is
retained in `.analysis/probe-title-*20261112.log`.

## Front HUD runtime: preserve the returned ID expression

For TH11 v1.00a with VC9 RTM `/GL`, assigning
`self->animationId = CreateAnimationVmId(...)` directly reproduces DrawFront's
103-byte owner at 0x428F30. Copying the return into a named local first makes
VC9 reload that local from the stack, producing 105 bytes instead of loading
through the returned EAX pointer. The direct assignment also lets the compiler
schedule the state increment before the destination store, as in the target.

The same small context recovers InitializeFront (238 bytes), UpdateFront
(83 bytes), and both ten-byte fastcall adapters. It needs real chain
registration, StopRuntimeThread and CreateAnimationVmId bodies, with generic
probe callers to preserve their parameters. All five complete public PDB
contributions pass strict field replay; see [FRONT](FRONT.md) for target review
and canonical unit names. No existing shared header needed modification.

The HUD destructor at 0x428C30 also reproduces all 465 bytes with real
ThreadInf/StageEmbeddedVm members. Its native EH table has two member cleanup
states. `/EHsc` removes two late EH state stores that `/EHs` retains around
the member cleanups; retaining the ASCII pointer explicitly across its
destructor and operator delete restores the target register allocation.
The complete public owner has 42 reviewed fields, including its authenticated
EH-static handler address. Handler code has no separate exact claim.
CreateFront now matches all 117 bytes by retaining `/Ob1` on FrontLifetime
and compiling its ThreadInfLifecycle callee with `/Ob2`. The callee's settings
make its member constructor eligible for inlining. Uniform `/Ob1` had given
102 bytes; raising the caller to `/Ob2` moved the entire HUD constructor out
of line and gave 70 bytes. All three complete lifetime owners pass in the
new context, with no C++ source change. See [FRONT](FRONT.md).

## Runtime render-target callbacks clear a viewport rectangle

TH11 v1.00a's draw callbacks at 0x429220/0x4292B0 (priorities 11/35) select
secondary/primary offscreen surfaces. Both require the primary surface,
flush pending render batches and clear color plus depth. The four runtime
words at +0x500 are x, y, width and height: the callbacks construct right and
bottom by addition. Color is at +0x9C0, depth is 1 and stencil is 0.

A normal `D3DRECT` aggregate in an inline helper reproduces both complete
141-byte public owners with VC9 RTM `/O2 /Ob1 /EHsc /GL`, using a small real
FlushRenderBatch producer. All 11 address fields per owner are replayed;
the COM virtual calls add no relocated fields. See
[RUNTIME_RENDER_TARGETS](RUNTIME_RENDER_TARGETS.md) for target review and units.

The 315-byte initial drawing callback at 0x4290E0 needs its function address
published to a chain node. With only a direct call, VC9 RTM `/GL` specializes
the fastcall receiver into ESI and produces 311 bytes. Storing the callback
and context in a supplied ChainElement, as the target registration does,
preserves ECX entry and recovers all 315 bytes. Link the real perspective
camera body and retain its generic caller. The same family now also matches
the full 90-byte backbuffer restore and 33-byte camera-offset reset; the
existing two surface switches still replay exactly. See
[RUNTIME_RENDER_TARGETS](RUNTIME_RENDER_TARGETS.md).

The neighbouring surface-compositing callbacks at 0x4293D0/0x429420/0x429470
have the native 73/73/59-byte lengths with real VM drawing, layer dispatch
and flushing bodies. Each still has nine differing bytes: the renderer load
into ECX precedes the VM load into EAX, whereas the target reverses them.
A renderer-first inline helper and explicit VM locals leave this unchanged.
Keep the three source-present frontiers separate from exact claims; see
[RUNTIME_SURFACE_COMPOSITING](RUNTIME_SURFACE_COMPOSITING.md).

The 255-byte runtime music update at 0x42B8E0 advances modes 1, 2, 4 and 3
in that order. It reloads the global controller between modes, stops the
first buffer only on mode-1 completion, and otherwise uses the existing
SetMusicBufferVolume interface. Explicitly retaining the decremented count
improves the natural source from 230 to 228 bytes, but the target's separate
ECX receiver/EDX mode address and lack of a cached-zero register remain open.
Calling the existing four fade methods does not recover the owner: `/Ob2`
on the caller leaves a 30-byte wrapper, while `/Ob2` on MusicStream inlines
three modes and gives 176 bytes. See [RUNTIME_MUSIC_FADE](RUNTIME_MUSIC_FADE.md).

## Front's sound initialization callees share a small exact context

VC9 RTM `/O2 /Ob1 /EHsc /GL` reproduces StopRuntimeSoundThreads at 0x449050
(173 bytes), PrepareRuntimeMusicArchive at 0x449B30 (226) and
InitializeRuntimeSoundEffects at 0x44A0A0 (308). The family links real
prepared-music cleanup and stream creation, with generic callers. The effect
initializer's 56 eight-byte table records contain buffer indices and signed
volumes: COM slot +0x3C is SetVolume. Its twelve-ID reset loop fully unrolls.

PrepareRuntimeMusicArchive needs two separate failure checks and direct
evaluation of the device receiver at CreateFileMusicStream. A combined check
and named receiver gave a shared late failure block and a spilled pointer.
Explicit unsigned doublings also preserve the target's wrapped duration
calculation. These natural changes reduce 247 to 234 to the exact 226 bytes.
See [RUNTIME_SOUND_INITIALIZATION](RUNTIME_SOUND_INITIALIZATION.md).

Front's full 340-byte resource worker is now source-present at 0x4289E0.
It is another InitializeAsciiManager caller (0x428A38), beyond the previously
known factory. Its 338-byte candidate exposes the same private ABI gap:
the initializer receives the ASCII pointer in EDI instead of EAX, leaving
the worker's HUD pointer in EBP instead of target EDI. Real reset/sprite
callees and generic callers do not fix it. Both native worker returns are
plain RET; the no-argument cdecl declaration and original CRT callback cast
preserve that entry boundary. See [FRONT](FRONT.md).

## WAV loading preserves the target's chunk traversal

The complete 71-byte FindRuntimeWaveChunk at 0x449660 is strict linked exact
with its strncmp field replayed. It traverses raw chunk length + 8 without
odd-byte padding. The 59-byte loading-thread entry at 0x449100 also matches
all bytes and seven fields; it waits for any nonzero stop value and publishes
completion 1 even when device initialization failed.

The 793-byte device initializer needs an integer fill loop to produce its
REP STOSD and description-before-format clearing to restore zero-store order.
Its format constants still allocate different registers. The 306-byte release
is close with pointer loops, but signed integer-count and pointer-difference
rewrites grow to 321/327 bytes rather than recovering its signed branches.
The WAV loader retains a 0x5C frame but merges native failure tails. Compile
the no-op trace as normal COFF to retain its call. See
[RUNTIME_SOUND_LOADING](RUNTIME_SOUND_LOADING.md).

The 66-byte manager startup at 0x448FF0 and 34-byte read-thread startup at
0x4494F0 also match completely, with eight and four reviewed fields. The
startup's memset confirms the full manager size is 0x52F4. Its worker ID is
stored at +0x5220, whereas the read-thread startup uses a local DWORD. Neither
thread consumes the passed manager parameter. The 107-byte file-reading
worker remains at 112 bytes: VC9 strength-reduces its two indexed arrays but
keeps a second index for the error path. Moving that error handling outside
the loop or using an explicit increment/break grows the candidate to 117/128
bytes. Keep its source and the real ResourceFile context for further work.

Two unreferenced entries in the same group are also complete linked exact:
0x449040 publishes cancellation value 2 (13 bytes), and 0x449B00 loads
`../../bgm/thbgm.fmt` into the records field (34 bytes). The neighbouring
single-WAV preloader at 0x449AD0 has the native 34-byte length but reverses
the self/index registers. For the 793-byte initializer, actual SDK
WAVEFORMATEX packing and local declaration order leave code unchanged;
conventional PCM field ordering gives 778 bytes. These attempts do not
resolve its format-store scheduling. See [RUNTIME_SOUND_LOADING](RUNTIME_SOUND_LOADING.md).

## Address-taken screen-effect cleanup preserves the callback ABI

The 166-byte chain-release owner at 0x448F20 and 27-byte cleanup callback at
0x4489A0 are complete linked exact under VC9 RTM `/O2 /Ob1 /EHsc /GL`, with
19 and two reviewed fields. The release helper uses fresh manager pointers
for update and draw and keeps both member slots. Its natural section-zero
wrappers recover the cached EBP import and second EBX flag mask.

An isolated direct call to ScreenEffectCleanup lets LTCG take the context in
ESI and removes four save/copy bytes. Publishing the callback through
ChainElement::auxiliaryCallback restores its ECX interface and all 27 bytes.
This follows the actual initializer's pointer store at 0x448EA3; merely writing
a fastcall declaration does not preserve the callback interface in a context
that never takes its address. See [SCREEN_EFFECT_INITIALIZATION](SCREEN_EFFECT_INITIALIZATION.md).

## Screen-effect opacity uses signed storage and distinct callback exits

VC9 RTM `/O2 /Ob1 /EHsc /GL` reproduces the complete opacity-update callbacks
at 0x447F10 (93 bytes), 0x448420 (130), 0x448610 (172) and 0x448500 (123).
The shared word at +0x18 is signed in these updates. Assigning an int cast
into its unsigned physical view still generated unsigned FISTP64; a signed
int reference recovers the native ftol2 calls. Mode 4 also treats color0 as
a signed repeat count and converts color1's alpha to float before multiplying.
The double conversion chose a different-width adjustment constant.

Mode 2's GameInf flag0/flag2 condition is bitwise OR. Logical OR collapses it
to TEST mask 5 and gives 121 rather than 130 bytes. Its timer retains two
trailing frames. Modes 0/2 return 7 on the global initialization flag, mode 4
returns 0, and mode 6 has no such check. Preserve those differences. All four
cold-replay in a small real-timer context; see
[SCREEN_EFFECT_CALLBACKS](SCREEN_EFFECT_CALLBACKS.md).

The unreferenced 517-byte helper at 0x448180 is a four-color rectangle draw,
now complete linked exact with fourteen fields. Its ordinary five-argument
declaration becomes EDI rectangle/four stack colors/RET16 under VC9 LTCG.
Top-left/top-right/bottom-left/bottom-right vertices keep independent colors.
The same vector-copy shape as the solid helper, reverse RHW initialization
and separate color assignments recover all 161 instructions in a 0x5C frame.
The real flush body and generic rectangle/color/renderer inputs preserve the
target's private interfaces. See
[SCREEN_EFFECT_CALLBACKS](SCREEN_EFFECT_CALLBACKS.md).

The 265-byte shake update at 0x448720 is also exact with eleven fields. Its
amplitude needs separate float multiply, divide and add statements; combining
them omits two rounding stores/loads and gives 249 bytes. It advances before
the duration check, consumes two RandomNext32 values modulo 3 and writes
MainRuntime +0x51C/+0x520. Mode 8 at 0x448830 needs a rounded decline numerator
and keeps a guarded +0x2EC/+0x2F0 camera offset. Its 362-byte candidate differs
from 361 only at the third phase's end sum: MOV/ADD/ADD instead of LEA/ADD.
Regrouping, signed casts and a local two-step sum leave that gap open.

All five screen-effect drawing callbacks at 0x448390/0x4484B0/0x4486C0/
0x448580/0x4485C0 match completely (132/74/81/64/74 bytes; 29 fields) in a
small VC9 `/GL` context with real DrawHudSolidRectangle and FlushRenderBatch.
Only Draw0 resets the viewport to 640x480, leaving its depth range untouched.
Draw0/6 use the full screen; Draw2/7 use (32,16,416,464). Draw4 masks color1
to RGB, while the other callbacks OR shifted opacity into color0 without
clearing its alpha. The two identical game-rectangle computations remain
separate authenticated public PDB owners. See
[SCREEN_EFFECT_CALLBACKS](SCREEN_EFFECT_CALLBACKS.md).

## Runtime scene switches own their compressed selector data

The 169-byte frame callback at 0x429030 is strict linked exact with eleven
fields. Its F10 pressed edge updates the pending resize bit and a two-bit
cycle after the delay counter permits it. A bit-field physical view recovers
the native OR/XOR/increment sequence. The scene-result comparison against 1
also retains the native zero-distance JNE.

The adjacent scene switch at 0x42B0E0 owns 739 rather than 636 bytes: 636 code,
18 primary and four secondary pointer cells, then fifteen selector bytes.
Grouping the adjacent current/previous variant words at 0x4A5728/+4 recovers
four state stores otherwise scheduled after variant publication. Complete
source now has the native executable instructions and full PDB length. The
initial Oracle stopped in the last selector; bounded CMP/JA/MOVZX/JMP
recognition now covers that literal tail while retaining every-byte comparison.
All 739 bytes and 63 fields strict-replay, including 22 pointer cells and all 15
unchanged selector bytes. Positive/negative controls reject wrong bounds,
registers, guard-bypass edges, missing relocations and extra tails.

The full stage-selection table at 0x4A3828 needs its own g_RuntimeStageSelections
binding: g_MenuStageSelections already names record index 7 at 0x4A39E8 in the
exact pause-continue owner. These addresses differ by 7*64, matching the runtime's
indexed record stride. Do not reuse the narrower symbol for the root. See
[RUNTIME_UPDATE](RUNTIME_UPDATE.md).

## DirectInput setup preserves the staged keyboard cleanup

VC9 RTM `/O2 /Ob1 /EHsc /GL` reproduces the complete 422-byte initializer at
0x447AB0, the 23-byte interface release at 0x42B7F0, both enumeration callbacks
(54/100 bytes) and two 79-byte availability wrappers. HINSTANCE initialization
must precede the option guard to recover the native TEST/MOV/JE schedule.
The first source otherwise matched all instructions; no shared header change
was required.

The global input fields are interface +0xC, keyboard +0x20, joystick +0x24,
44-byte capabilities +0x2C and window alias +0x58 at the common runtime root.
Callbacks use that global root even if initialization receives another pointer.
Keyboard failure cleanup is progressive; joystick setup ignores its HRESULTs.
The device callback continues on CreateDevice failure and stops when a slot
is populated. The object callback uses dwType with DIPROP_RANGE/DIPH_BYID to
set axis bounds -1000..1000. Both refresh entries republish pointer presence
regardless of the initialization result. All six owners and 43 fields replay
exactly; see [RUNTIME_INPUT_INITIALIZATION](RUNTIME_INPUT_INITIALIZATION.md).

The three unreferenced pointer helpers at 0x447DB0/0x447DC0/0x447DD0 are also
complete linked exact (4/8/4 bytes). They read, clear and take the address of
the interface slot at +0xC, using EAX self. The clear helper performs no COM
release. All nine input owners cold-replay in the same small family.

## LTCG caller visibility controls the frame-timing stack alignment

The complete presentation helper at 0x4465D0 (119 bytes) and timing update
at 0x419D90 (257 bytes) match under VC9 RTM `/O2 /Ob1 /EHsc /GL` with the
real frame clock. A normal-COFF probe instead produced 117/261 bytes: the
timing entry dynamically aligned ESP to eight bytes and presentation lost
its stack slot and ended in a tail jump. Keeping the ordinary probe in LTCG
restores both owners without a source change. Check caller visibility before
rewriting otherwise matching floating-point code to fix a stack prologue.

The record timing view shares the global pointer at 0x4A8D80 with pause-record
insertion. Its sample time is +0x14, unsigned frames +0x20 and float FPS +0x34;
the elapsed/limit counters retain the existing +0x24/+0x2C layout. Presentation
updates record timing before secondary spell timing. Both complete bodies
and 23 fields strict-compare; see [RUNTIME_PRESENT](RUNTIME_PRESENT.md).

The neighbouring member presentation entry at 0x446790 is now a separate
`present-frame` frontier. Real clock/timing bodies align all 65 middle
instructions in the diagnostic comparison, but it keeps dynamic ESP
alignment and totals 233 rather than
226 bytes. One/two generic frame callers and `/EHsc` do not change that
prologue. The no-argument presentation helper's caller-visibility solution
therefore does not directly resolve this member entry. `run-frame` remains
315/307 because ExecuteUpdateChain receives its manager on the stack instead
of EBX. See [FRAME_LOOP](FRAME_LOOP.md).

## Explicit clamp branches preserve the adaptive present register choice

The complete 554-byte adaptive presentation owner at 0x4461F0 is linked exact
under VC9 RTM `/O2 /Ob1 /EHsc /GL` with the real clock and record-timing bodies.
Its initial source matched 163 of 165 instructions; only an integer clamp's
AND destination and following store differed. A ternary and the Windows max
macro both selected EAX. Explicit negative/nonnegative if/else assignments
select ECX and recover all 165 instructions. When a clamp differs only in its
mask-result register, compare the ordinary conditional statement form before
changing types or the surrounding calculations.

The receiver's +0x78 index selects four 12-byte records at +0x7C: maximum,
current delay and growth counter. Window initialization confirms maxima
15/12/12/8. Growth requires fifteen consecutive opportunities; the raster wait
uses 13 ms and 1/57-second thresholds, separately from the requested-wait
formula's 1/60 and 2.5 ms bias. The neighbouring system save/restore and
timing-only entries are also exact (100/62/31 bytes); the latter two were
unreferenced inventory gaps. See [RUNTIME_FRAME_PACING](RUNTIME_FRAME_PACING.md).

## Runtime depth-write helpers keep the zero return after the change block

The two 54-byte entries at 0x42A340/0x42A380 flush before writing the depth
cache at runtime +0x994 and invoking SetRenderState(ZWRITEENABLE, 1/0).
Early-return source has the right length and instructions but reverses the
two blocks. A conditional change block followed by return zero recovers both
complete VC9 `/O2 /Ob1 /EHsc /GL` owners. The neighbouring generic setter,
worker-stop wrapper and two twelve-section lifecycle helpers are also exact,
all six in one small context with real flush/stop bodies. They were separate
inventory gaps. See [RUNTIME_DEVICE_CONTROL](RUNTIME_DEVICE_CONTROL.md).

## Three-VM runtime prompts share globals but keep separate creation owners

The entries at 0x42A5A0/0x42A6A0 have identical complete 148-byte creation
bodies: receiver file +0x58C, state +0x93C, scripts 0/1/2, layer22 and one
shared position. The ID array starts at 0x4A8E9C. A shared inline helper
stayed out of line under VC9 `/Ob1` and reduced each public wrapper to a
five-byte jump; keeping complete source bodies recovers both owners.

The endings at 0x42A640/0x42A740 send events1/2, clear all three IDs and move
state1 to0/2. Their global flag clear at 0x4C323C is independent of state.
Real factory/event/position/lookup bodies with generic callers reproduce the
private interfaces naturally, including EDI/EBX creation inputs and different
EBX/EDI receivers for the endings. All four functions and 46 fields replay
exactly; see [RUNTIME_PROMPTS](RUNTIME_PROMPTS.md).

## The runtime configuration reuses the 60-byte settings layout

The full 542-byte loader at 0x429EB0 is linked exact on its first VC9 RTM
`/O2 /Ob1 /EHsc /GL` build with real initializer, file and log bodies. It loads
`th11.cfg` into MainRuntime +0x1C8; the existing ReplayHeaderStorageView is the
same physical layout used here. No shared type change is needed. A valid
version0x110003/60-byte block publishes its 18-byte defaults to 0x4C93DC.
Six mode bytes have bounds 2/3/2/4/3/3. The native copy precedes size validation.

Compatibility logs read the supplied receiver's +0x200 flags and +0x114 window
mode, while file operations always use the global configuration. The +0x57C
clear uses the receiver; the no-vsync write uses the global root. Preserve
these distinctions when implementing surrounding startup code. All 62 fields
and 542 bytes replay exactly; see [RUNTIME_CONFIGURATION](RUNTIME_CONFIGURATION.md).

## Game creation preserves settings construction before the outer memset

The 99-byte factory at 0x4202D0 clears bit zero at object +0x20 and calls the
settings initializer on +0x24 before zeroing its whole 0x78-byte allocation.
Keeping that nested construction in a source-local GameInf-derived view
recovers all instructions on the first VC9 RTM `/O2 /Ob1 /EHsc /GL` build.
The later frame-delay reset, D3D eviction, flag2/mode/global stores and worker
startup also match. The 38-byte deletion entry calls scene cleanup and frees
the saved object. It has no direct g_Game store; the called cleanup clears
that global at 0x420263.

The 134-byte worker startup uses critical section six and the existing +0x7F0
thread view. Its published entry at 0x41FE00 is a separate five-byte jump to
the zero-input scene initializer. Full initializer and cleanup review confirms
plain RET status0/-1 versus a one-stack-input RET4 boundary, respectively.
All four lifetime owners and 30 fields are exact in one small context; see
[RUNTIME_GAME_LIFETIME](RUNTIME_GAME_LIFETIME.md).

## Hint VM cleanup needs pointer advancement before the countdown decrement

In the 362-byte destruction entry at 0x4210A0, `++id, --remaining` recovers
the native renderer/count/mask registers and ADD/SUB/JNE sequence. The reverse
comma order had different registers plus DEC/ADD/TEST. With real list and
chain implementations linked under VC9 RTM `/O2 /Ob1 /EHsc /GL`, the first
90 instructions now agree diagnostically; early register restoration around
the final save/list calls remains. The 73-byte factory emits69 bytes because
its register saves and temporary stack slot differ. Both stay frontiers.

The separate global deletion at 0x4212E0 is complete linked exact (28 bytes,
three fields). It preserves the object pointer across destruction, which
clears the global, and then frees the saved allocation. See
[HINT_LIFETIME](HINT_LIFETIME.md).

An owning HintInf destructor, ordinary failure-path delete and direct member
destructor call produce the same362-byte destruction tail and69-byte factory.
Changing free-function spelling to a member is insufficient; the private
experiment was reverted. Evidence:
`.analysis/hint-owning-destructor-build-20261130.log`.

## A chain callback producer preserves the game's ECX draw interface

The 43-byte callback at0x420850 tests GameInf flag2 before clearing four
renderer counters. In a direct-call-only VC9 `/GL` context, it instead takes
the owner in EAX. Publishing its address in a ChainElement restores ECX and
complete strict equality. The neighbouring filename helper at0x420900 needs
`strcat(buffer, input); return buffer;`: returning strcat directly has the
same length but different pointer bookkeeping. Five helpers cold-replay in
one context; the local-static screen-position helper stays a frontier because
its object and guard lack public MAP identities. See
[RUNTIME_GAME_HELPERS](RUNTIME_GAME_HELPERS.md).

## Reward notification's eleven-byte inventory prefix owns a seven-way switch

The owner at0x41F010 extends through0x41F2A7:634 bytes code, two alignment
bytes and seven table words at0x41F28C. Its five incoming calls use EBX HUD,
EAX kind and one stack value; case five goes directly to the shared RET4
epilogue. The complete source emits664 bytes but retains a range guard and
EDI receiver. That receiver difference accounts for two missing save/restore
bytes in both life and power awards. Moving the kind parameter first changes
neither allocation nor sizes; it was reverted. Life-fragment collection is
independently linked exact at77 bytes with ten fields. See
[RUNTIME_GAME_REWARDS](RUNTIME_GAME_REWARDS.md).

## Stage-clear bonus retains the full award and adds its signed quotient

At0x41F2B0 the HUD bonus is the wrapped32-bit `(stage + lives) * 1000000`;
score increases by its signed quotient by ten and caps at999999999. Script48,
HUD bit200 and the timer at4424 drive the stage-clear display. Its200-byte
source delays two stores; scalar ID assignment and a separate bonus local
do not restore the native schedule. The finish, message signal,120-frame
pending query and two chain-pause helpers are complete linked exact,214 bytes
in one cold context. See [RUNTIME_GAME_STAGE_BONUS](RUNTIME_GAME_STAGE_BONUS.md).

## HUD accessors preserve signed division and the stage-selection root

At0x41F450, a signed stage comparison against seven controls incrementing;
the published record is `g_RuntimeStageSelections + stage * 0x40`, rooted at
0x4A3828. The collision helper41F4E0 divides by100 and caps at899 without a
lower clamp. Gauge helpers41F640/41F680 read the existing selection-state
word+14, wrap multiplication by100 and divide the signed result by10000.
Only41F640 checks the original gauge >=10000 first and returns100. All13
new accessor owners and18 fields pass one cold context. See
[RUNTIME_HUD_ACCESSORS](RUNTIME_HUD_ACCESSORS.md).

## Gameplay's release helper walks the existing LaserInf list

The68-byte0x41F810 owner starts from LaserInf head.next, saves the next pointer,
calls virtual slot10, unlinks and deletes each laser. Existing LaserDataInf
types reproduce the whole body and the23-byte standalone unlink at41F7F0.
Use Unlink directly: manager Remove would also change count/tail, absent here.
The adjacent65-byte41F880 resets the master timer50 and clears list endpoints
68/6C. All three owners and four fields pass a small cold family. See
[RUNTIME_GAME_OBJECT_RESET](RUNTIME_GAME_OBJECT_RESET.md).

## The gameplay VM-vector helper returns3E8, not the view's position3DC

The complete six-byte0x41F5E0 helper returns `&vm->translation` at3E8 in the
current AnimationVmView. Returning position3DC passed the instruction-key
diagnostic but failed strict comparison in one immediate byte. At41F620,
ordinary `(corner, vm, value)` parameters recover EAX base/ECX index; VM-first
source swaps them. Ten helpers,96 bytes and one event-call field pass one
cold context. See [RUNTIME_VM_HELPERS](RUNTIME_VM_HELPERS.md).

## Inlined double setters recover the gameplay initializer's aligned frame

The15-byte setters41F7D0/41F7E0 accept a stack double, store it at timing owner
+24/+2C and retain ST0 for the return. Both are now linked exact. Inlining
their zero-reset calls in41F8F0 recovers its native aligned frame, second EBP
save and epilogues. A controlled same-probe build replacing only those calls
with direct stores loses the frame and falls from1292/343 to1281/336 bytes/
instructions. The real thread-entry producer alone did not restore alignment.

Separating initial and rounded player-value calculations from their stores
recovers the native schedule, reducing the earlier 91 differences to 75.
Keep those calculations and the double-setter calls in the maintained source.

## Direct statistics fields recover the initializer's difficulty register

The complete 1,292-byte scene initializer at 0x41F8F0 is now linked exact.
Read `Statistics().records[State().difficulty].highScore` and `.lives`
directly. Caching the record pointer instead produces the same length but
75 byte differences: record/character use EAX and difficulty uses ECX.
Direct expressions recover native EAX difficulty and ECX record, including
the one-byte absolute load/store forms and every downstream field position.
All 122 fields and all 343 instructions match; both existing timing setters
also pass the same canonical cold family (three units, 27 seconds).

A pinned C2 trace identifies the local `_record` node taking EAX before the
other prefix values. Its EAX/ECX/EDX preference weights tie, so candidate order
chooses EAX. Debugger and ordinary links have identical 16,135-byte `.text`
sections. This suggested testing whether the pointer itself affected
allocation. A record reference retains 75 differences; a group reference
with direct field reads gives 94. Earlier difficulty getters/enums, record
getters, signed-byte bitfields and selection aggregates also retain the gap.
See [RUNTIME_GAME_SCENE_INITIALIZATION](RUNTIME_GAME_SCENE_INITIALIZATION.md)
for the complete owner review, trace and failed controls. Acceptance:
`.analysis/initialize-runtime-game-scene-strict-20261201.json` and
`.analysis/runtime-scene-direct-fields-canonical-cold-20261201.log`.

## Parent data roots recover replay setup's memory ordering

The 297-byte replay stage setup at 0x436F30 first compiled to 278 bytes using
separate global aliases. Reading stage through the existing game-state root
+0x48 restores its reloads and length; using that root for restored values
recovers further scheduling. Passing RandomStateView* to an inline counter
reset recovers all but one store. Reading the runtime source-mode field
through g_MainRuntime+0x564 restores that last stage-number write before the
mode-bit update; a separate alias had allowed it to move afterward. The full
owner and 22 fields cold-replay exactly. See
[RUNTIME_REPLAY_SCENE_RESTORE](RUNTIME_REPLAY_SCENE_RESTORE.md).

The same change resolves the 200-byte stage-clear start at 0x41F2B0. Reading
stage/lives/score through g_SecondaryHostSelectionState+0x48/+0x38/+0x04 keeps
the banner write before input loads and the bonus write before the score load.
Independent aliases had let both stores move; scalar ID assignment and a local
bonus had not repaired them. All 200 bytes and eight fields now match, and
all six owners in RuntimeGameStageBonus.cpp pass one cold context. See
[RUNTIME_GAME_STAGE_BONUS](RUNTIME_GAME_STAGE_BONUS.md).

## Scene cleanup needs the positioned-VM producers in its linked context

The full 1,203-byte cleanup at0x41FE10 now has complete source. Adding real
VM allocation, script binding and publication to its direct-destructor
context recovers the cached bit2 constant across transition creation. The
positioned helper still differs in hidden-result argument order and
stack/saved-register placement (151/153 bytes); a normal-COFF
control has a different hidden-result ABI and RET20 versus native RET16.
Binding the transition-ID field as a reference preserves its address in ESI
across creation. Directly testing and updating the six chain fields now
recovers their memory-test/load pairs: the relocated candidate's 104-byte
resume region agrees locally with native 0x4200BC..0x420123. The complete
support contribution remains nonexact at 1,207/1,203 bytes and 972
differences after all 120 fields replay. The older primary context had 986
differences before the player member-lifetime repair. No exact credit is added.

Both owners contain three transition-overlay calls; their block order
differs, correcting the old merge hypothesis. A switch adds dispatch tables
absent from the target (1,221 bytes/123 fields/1,121 differences). A void-address
destructor/free template leaves the earlier 1,201-byte result unchanged.
The actual positioned factory takes position in EAX, file in stack argument
one and hidden result in argument two. A file-member model does not recover
the caller temporary slots. See
[RUNTIME_GAME_CLEANUP](RUNTIME_GAME_CLEANUP.md).

The player destructor's native stack argument and RET4 come from the full
C++ member lifetime. `SecondaryPlayerVmOwner` owns the two VMs at +0x14
and +0x448; ordinary implicit destruction supplies the unwind states and
inlines both buffer releases. Pass the chain manager before the null test,
put the retain branch first, and reload document slot 7 after its destructor
before deallocation. Actual document/marker definitions plus the generic
document caller preserve their native private register allocation. These
changes recover all 415 bytes and 32 fields in the public primary-TU owner.
The old free adapter is removed; all source callers invoke the member.
The 272-byte constructor now also matches all ten fields. Actual timer and
array members keep the two VM unwind states alive through initialization.
The emitter timer at +0xB8 removes a cached array pointer and extra count
spill, restoring native EDI owner/EBP count. Automatic seven-pair array
construction emits the exact 33-byte public compiler iterator at 0x4021A0;
the handwritten replacement is removed. The final three-owner family passes
one canonical cold context, and both debug owners retain their passes.
The broader affected consumers are replayed separately. See
[SECONDARY_PLAYER_INITIALIZATION](SECONDARY_PLAYER_INITIALIZATION.md#complete-player-member-destructor-2026-12-01).

## VM reset's nine explicit duration stores restore the complete 303-byte body

The maintained reset at 0x401FD0 had regressed to 249 bytes after losing its
nine tween-duration assignments. Adding explicit zero resets for position,
color, alpha, rotation, scale, second color/alpha and both UV velocities
after the main timer reset recovers all 69 instructions and 303 bytes under
the existing VC9 RTM `/O2 /Ob1 /GL` profile. The full extent still has only
the memset REL32 field at offset 45. No shared header change is needed.

Although the whole VM is already cleared, these duration stores are present
in the native owner and remain in the compiled natural field assignments.
Keep them explicit rather than relying on memset's equivalent final values.
The source file is a linked input of 56 older exact units in 15 contexts;
its restoration therefore also replays that bounded dependency set. See
[RUNTIME_SURFACES](RUNTIME_SURFACES.md).

## Score-digit temporaries explain the reward loop's retained stack copy

For TH11 1.00a's 0x41F010 owner under VC9 RTM /O2 /Ob1 /EHsc /GL, an inline
digit helper recovers the incoming-score copy before the argument slot becomes
the digit index. Computing a remainder temporary and committing it at the end
of the iteration recovers the load/store at 0x41F0E8/0x41F0EC: the compiler
coalesces both locals into one slot and retains their copy. A pointer-based
release/clear helper restores clearing message/status IDs before loading the
file. Keep these source forms when working on the remaining receiver and
dispatch differences; the complete candidate is still 672 versus 664 bytes.

Neither a guarded generic kind nor separate constant-kind probe calls removes
the range check. Removing the generic lives-display probe call specializes
that callee and shrinks the life award to 66 bytes, so retain it. A member
owner also leaves the reward receiver in EDI. See
[RUNTIME_GAME_REWARDS](RUNTIME_GAME_REWARDS.md) for the full candidate/target
extent evidence and the unaffected fragment award's cold proof.

## Spell completion needs two index reads and typed completion records

For TH11 1.00a's 0x40CD60 owner under VC9 RTM /O2 /Ob1 /EHsc /GL, the second
completion counter uses a fresh stage+0x8DC index after the first record
write. A shared offset snapshot suppresses this native reload. Root-based
game fields, a 0x90-byte record with its counter at +0x80, independent index
reads and a pointer-based positioned-ID release recover the complete335-byte
candidate and the native record/clear sequences; the first real-notification
candidate was305 bytes. Its receiver/save and cached-one allocation remain
open. See [SECONDARY_SPELL_STAGE](SECONDARY_SPELL_STAGE.md).

The adjacent eleven accessor gaps all reproduce their complete99 bytes and
seven fields in one cold context. They reuse existing Ascii, replay, VM and
GameInf views; the raw table getter reads owner+0xB4+index*0x24 without an
inferred capacity. See [RUNTIME_SPELL_ACCESSORS](RUNTIME_SPELL_ACCESSORS.md).

The HUD score updater initially had23 strict byte
differences across18 fields in its small context. Linking all visible
notification callers without a generic receiver specialized that receiver to
the HUD singleton; passing the updater's cached pointer instead retained the
parameter but changed its register placement. Keep the generic notification
probe for now. See [RUNTIME_HUD_SCORE](RUNTIME_HUD_SCORE.md).

## An inline Ascii field getter restores the notification's EBX receiver

Under TH11's VC9 RTM /O2 /Ob1 /EHsc /GL context, replacing the direct Ascii
animation-field read in the score-digit loop with an inline getter taking
`const AsciiManagerObject*` changes the reward notification receiver from EDI
to the native EBX. The getter returns the animation pointer; its field-read
body agrees with the separately exact 0x40CF10 accessor. No caller API changes.

Life and power awards then reproduce their complete 84/98-byte bodies, and
the complete 271-byte HUD score updater loses all 23 differences. All four
exact consumers, including the 77-byte fragment award, pass two cold contexts
in 26 seconds. Spell completion also recovers its entry save and cached one:
only its statistics-pointer load is early, leaving 13 strict byte differences
in the full 335-byte owner. Keep the inline getter. Source-local declaration
moves, separate category inputs and deferred table assignment worsened the
record-register allocation and were reverted. The finisher now uses the
shared replay/statistics roots. See [RUNTIME_GAME_REWARDS](RUNTIME_GAME_REWARDS.md)
and [SECONDARY_SPELL_STAGE](SECONDARY_SPELL_STAGE.md) for complete field and
cold evidence.

## A statistics receiver closes spell completion's last load-order gap

For TH11 1.00a's 0x40CD60 owner under VC9 RTM /O2 /Ob1 /EHsc /GL, an early
statistics-pointer local loaded before character/shot and left 13 byte
differences. Looking up category records through a statistics receiver reads
the arguments before that pointer. The second receiver lookup then reuses
the cached base across the first counter write. All 335 bytes and 18 fields
now agree in a cold context. Plain declaration moves, separate category
inputs and deferred assignment had changed register allocation without
fixing the order. Keep the receiver methods, independent spell-index reads
and the real reward/VM callees. See
[SECONDARY_SPELL_STAGE](SECONDARY_SPELL_STAGE.md) for full extent and cold evidence.

The finisher's receiver pattern does not by itself fix the 1,292-byte scene
initializer. A three-index statistics receiver, a record-loading member and
a common root for its adjacent default tables all retain the difficulty/
record EAX/ECX exchange. The last variant replays all 122 fields with the same
75 byte differences. A local enum cast of the reward selector likewise keeps
its range guard, and an Ascii member getter keeps the free getter's register
choices. All five experiments were reverted; details and evidence are in
[RUNTIME_GAME_SCENE_INITIALIZATION](RUNTIME_GAME_SCENE_INITIALIZATION.md) and
[RUNTIME_GAME_REWARDS](RUNTIME_GAME_REWARDS.md).

## Float branch results preserve music-fade rounding and block order

For the 80-byte music-fade helper at0x42A270, VC9 RTM `/GL` reproduces the
target when three branches assign a separate float result, then write it
back to the duration parameter before integer conversion. Reading the scale
global directly removes the old copied-local spill. A flat conditional changes
the comparison; nested conditionals recover 80 bytes but reorder the unscaled
block. An inline early-return helper instead removes the target's float
store/reload. The branch-result local recovers all 28 instructions and five
address fields with zero strict differences. See
[MENU_PRACTICE_STAGE](MENU_PRACTICE_STAGE.md#exact-music-fade-helper) for evidence
and the affected cold replay.

## Hint persistence needs captured-next traversal and a scoped timestamp

The complete TH11 save at 0x422650 serializes lists 8..15 into hint_auto.txt.
Its 2,470-byte owner includes two final name-lookup success tails after RET4.
Header writes call the shared-file writer; the 15 record/stage writes expand
its short-write close/unlock path. A private inline record writer preserves
that split under VC9 RTM `/GL /Ob1`. All-external writes produce 1,459 bytes;
`/Ob2` on the file TU expands header writes too and gives 3,046 bytes.

The saved-next for-loop gives 2,454 bytes. A guarded do/while testing the
captured next pointer recovers the native branch/register layout and all 772
instruction forms, but full field replay still finds 46 stack-offset changes.
Scoping timestamp formatting before traversal recovers the target's reuse of
ESP+0x78 for the final write's byte count. Every loop local then lands in its
native slot, closing all 46 differences. The complete 2,470 bytes and 200 fields
pass strict comparison and two affected cold contexts. Standard time wrappers
and an inline writer returning status had not resolved the slot differences.

The original Japanese TH11 data retains an older wind-god header title. Tips
and End both pass an unused stage vararg; negative Remain skips formatting
but still writes the previous Tips text. These observed details are retained.
The Hint destructor's early restores and the factory's missing stack slot stay
open with this exact save producer. See [HINT_PERSISTENCE](HINT_PERSISTENCE.md).

## Hint counters preserve nonpositive values and choose one of two clocks

The 39-byte ECX-receiver helper at 0x423000 selects list 8+stage, captures the
next node, and decrements record+0x70 only when positive. Zero and negative
values remain untouched. The 20-byte helper at 0x423050 chooses state+0x58
when selection+0x50 is nonzero and state+0x54 otherwise. A result local with
conditional replacement retains its native load/branch order. Both previously
unlisted bodies and all four fields cold-replay exactly under VC9 RTM `/GL`.
See [HINT_RUNTIME](HINT_RUNTIME.md) for ownership and boundary evidence.

## Hint callback boundaries depend on the record processor's vector storage

The initialized callbacks are 0x421B20/0x421B30, not the larger entries before
them. Update saves EDI, forwards ECX to the EDI body at 0x421860 and returns;
drawing only returns 1. Record processing at 0x421300 receives the list node in
EAX and its owner on the stack. Its manager tail holds ten positions at 0x104,
widths at 0x17C and a ring index at 0x1A4. Manual alpha checks VM alpha-tween duration
0x14C, not mode 0x150.

Named two-float pair objects and constructor temporaries introduced an aligned
record frame and a different owner register. Plain two-float storage through
the unchanged setter API removes that alignment, restores the stack/EDI
boundaries and makes both callbacks exact. A member-only manager spelling did
not help. The full record/update sources still have lookup, tween, scheduling
and floating-rounding differences. See [HINT_CALLBACKS](HINT_CALLBACKS.md).


## Hint trimming returns its pointer and controls caller registers

The TH11 helpers at 0x421B40, 0x4223B0, 0x422490 and 0x4224E0 are exact
across 484 bytes in `HintParsing.cpp` with VC9 RTM `/GL`. The trim's EAX
result is consumed directly by `atoi` at native calls 0x422216 and 0x42225A.
Returning the same pointer recovers its native EAX input and both caller
interfaces; a void declaration had selected EDX. Its overlapping left shift
is a forward character loop that VC9 lowers to REP MOVSB, while `memcpy`
remains an external call. In the line reader, breaking from the unterminated
case instead of returning directly preserves the native conditional EDI save.
The complete owners and twelve address fields pass strict comparison and one
four-unit cold context. See [HINT_PARSING](HINT_PARSING.md) for target paths,
failed attempts and private evidence. The main loader at0x421BD0 remains open.

The neighbouring reverse lookup at0x421BA0 is now exact too (35 bytes, no
address fields). It was missing from the inventory and has no observed
incoming reference. Natural indexed traversal recovers its EDI table, EDX
count and ESI value interface; adding its generic caller leaves the first
four helpers exact. All five cold-replay in one context (519 bytes total).


## Hint loading keeps the comma cursor distinct from its component pointer

The complete 2,002-byte TH11 loader at0x421BD0 is now exact in `HintLoading.cpp`
with VC9 RTM `/GL`, including all698 instructions and72 address fields.
An explicit destination walk in the first header copy restores two cached
pointer differences and the outer EBP key register. A second split is present
in the native body. The guard `stage <= 0 || stage >= 8` restores its compares.

Color initially emitted2,000 bytes; assigning trim results back to the
component pointer made it2,002 with27 strict differences. Passing the advancing
comma cursor itself to the second `strchr`, rather than the equal component
alias, preserves the early ESI increment and later EDI copy. Ignoring the
green trim result keeps its original EDI pointer for `atoi`; its returned
pointer had pushed EAX instead. These choices close all byte differences.
A private void-trim experiment selected EDX and112 bytes, so retain the real
116-byte pointer-returning trim. Shared locals, channel fields and a color
helper alone did not fix allocation; a cursor-reference tokenizer gave1,998
bytes/695 instructions and was discarded. All three loading owners pass one
affected cold context. See [HINT_LOADING](HINT_LOADING.md) for the complete
flow, earlier trials, reviewed extents and strict evidence.


## Hint allocation distinguishes scalar mode and timeline-view accesses

Private VC9 RTM `/GL` controls for0x422560 reach229 bytes/67 instructions when
the existing scalar mode read is followed by the real `ReadHintTimelineFrame`
callee, compiled as an `/Ob2` support TU. All nine fields replay, leaving32
byte differences: EDI/EBX position and late stores at+64/+68. A local frame
value or common selection-state root emits233/71; a reference position does
not fix the register. The public shared allocation source remains unchanged.
See [SECONDARY_EMITTER_MOTION](SECONDARY_EMITTER_MOTION.md#complete-death-effect-caller-chain)
for the bounded contexts, complete comparison and remaining work.


## Hint-adjacent tween helpers reuse the physical timer and pair layout

The eight inventory gaps at 0x423070..0x423113 now reproduce 99 bytes in
`HintTweenHelpers.cpp` with VC9 RTM `/GL`. They include the cdecl `strrchr`
tail wrapper, current-frame/alpha-duration reads, duration/mode setters,
two pair copies and a lazy timer reset. Existing `StageTimerView::SetFrame(-1)`
reproduces the complete 52-byte reset, including its initialization stores and
later overwrite. Value-first duration parameters retain EAX object/ECX value;
owner-first mode parameters retain ECX object/EAX value. Their two fields bind
`strrchr` and `g_AnimationTimeScale`. All eight have reviewed complete extents,
no observed incoming references, and one independent cold context; shared
animation types are unchanged. See [HINT_TWEEN_HELPERS](HINT_TWEEN_HELPERS.md).
The original class/template owner is unknown.


## The standalone ItemInf constructor matches its existing inline body

The previously unlisted owner at 0x4231E0 is the complete 57-byte `ItemInf`
constructor. Existing `Item.cpp`, compiled with `/Ob0 /EHs /GL` in an
independent context, emits all 16 native instructions and five fields exactly.
Keep the support-source profiles unchanged. The body constructs the ItemData
array through the real EH vector constructor iterator, then clears the whole
manager, sets flag 2 and publishes its global. This covers the standalone
owner separately from the inlined body already accepted inside creation.
No source edit or old item-context replay was needed. See [ITEM](ITEM.md) for
complete extent review, fields and the new one-unit cold proof.


## Scale-tween argument order determines its private pointer registers

`SetAnimationScaleTween` at 0x423120 matches all 138 bytes/29 instructions when
its ordinary VC9 RTM `/GL` definition accepts initial before target. The native
private interface is EAX VM, EDX initial, ECX target and stack duration/mode.
The two same-typed pointer parameters had been reversed in the source API.
Correcting their order and both source consumers retains the whole-VM receiver
and all existing timer/field operations; no register convention is declared.
A private version using the adjacent checked helpers still had 24/29 aligned
instruction forms, so extraction alone did not fix it. The canonical setter
and both initialized Hint callbacks compare identically; record/update owners
remain at 1,342/1,371 and 654/681 with 27/14 fields. See
[ANIMATION_SCALE_TWEEN](ANIMATION_SCALE_TWEEN.md) for extent and field evidence.

The shared-header correction passes all 131 related exact units in 62 cold
contexts (2,003 seconds). Only the affected closure was replayed. The one-field
setter proof and the two existing Hint callback proofs remain complete; the
larger record/update bodies receive no additional exact credit.


## The former replay-browser view is the numeric popup manager

Original TH11 code at 0x438440 publishes decimal glyph records into the
0x4A8EC0 singleton, with a cursor at +14 and 0x40-stride slots from +44C.
Update at 0x438020 ages thirteen slots; draw at 0x4380D0 renders their glyphs.
The 0x78C-byte allocation fits one 0x434-byte VM at +18 and thirteen slots;
constructor flag clears at +478 address the slot timers. The previous browser
interpretation is withdrawn. Link order supports association with the tag
`smollscore.cpp:59 SmollScoreInf` at 0x495908, without recovering original
C++ symbols. See [SMOLL_SCORE](SMOLL_SCORE.md) for direct Ghidra/PE evidence
and the private publication/update source draft.

The item updater at 0x423550 owns 2,544 bytes, rather than the default
2,478-byte Ghidra code span: two alignment bytes and eleven/five-entry jump
tables follow RET. All sixteen entries target the same owner, including five
equal entries at 0x423F2C. Keep those tables in full comparisons. Linear
decoding of table data stops at 0x423F3B; the successful code-span and table-root
reviews are separate. The later maintained source is `ItemUpdate.cpp`; its
full cold owner is 2,508/2,544 bytes and remains nonexact. See [ITEM](ITEM.md).

## Inline popup timer code depends on writing the fraction field

The complete 162-byte numeric-popup update at 0x438020 is reproduced by an
ascending thirteen-slot loop and direct `time.fraction = *time.scale +
time.fraction; time.current = static_cast<int>(time.fraction);`. Holding the
sum in a local before both assignments gives the same extent but reverses
the native x87 load/add operands. Explicit countdown loops also move the
counter setup and add TEST or change the return sequence. The scale lower
bound is `static_cast<double>(0.99f)`, whose widened float bits matter.

The real initialization producer preserves both seven-byte fastcall adapter
entries. Update moves ECX into EAX and tail-jumps; draw pushes ECX and calls
the complete stack-owner function. All three owners pass strict complete
linked replay with seven fields in total. Publication and draw have complete
source but remain nonexact. See [SMOLL_SCORE](SMOLL_SCORE.md) for evidence and
bounded layout/register trials.

## Numeric popup unwind state owns its embedded VM

Native destructor 0x437E40 uses one EH cleanup state. Its unwind action at
0x48A2D0 retrieves the owner and tail-calls `StageEmbeddedVmDestructor`
(0x402170) on owner +0x18. Direct Ghidra handler review and the original
FuncInfo/unwind-map fields confirm the real VM member, complementing the
numeric runtime layout. See [SMOLL_SCORE](SMOLL_SCORE.md) for evidence.

A private owning model with that VM and thirteen timer-bearing slots emits a
119/117-byte factory without the manual placement-construction null guard.
Initialization still uses EDI where the target passes EAX; making it a member
does not change that. The destructor is 209 bytes under `/EHsc`, without EH,
or 281/273 under `/EHs`, with the native stack receiver but an extra write
of -1 to the EH state before inline VM cleanup. The target keeps state zero armed. The next
question is the compiler's lifetime/exception knowledge across those calls;
the new class model alone does not close these owners.

## Numeric popup constructors were hidden in the inventory gap

The gap before popup initialization contains a standalone 58-byte owner
constructor at 0x437D00 and a seven-byte slot constructor at 0x437D40.
`SmollScoreStorage.cpp` gives the owning storage an ordinary out-of-line
constructor; VC9 `/Ob1 /EHsc /GL` naturally keeps its complete public body
and inlines the thirteen member flag clears. The implicit slot constructor
also survives as its own public primary-TU PDB contribution. Both bodies and
all three address fields are exact, without editing shared timer or runtime
headers. See [SMOLL_SCORE](SMOLL_SCORE.md) for direct target review and cold
proof. The independent constructor proof leaves factory and destructor gaps
open.

## The popup destructor's EH scope depends on the allocator contract

The complete 273-byte member destructor at 0x437E40 matches with a real VM
member, thirteen timer-bearing slots and VC9 `/EHs /GL`. The C allocator's
`free` release does not throw C++ exceptions. An explicit contract on that
function removes the extra eight-byte write of -1 to the EH state while the chain calls
retain the native EH frame. All 23 reviewed fields replay exactly, including
the compiler's owner-qualified EH-handler address.

A free-function facade stays a seven-byte adapter because VC9 does not inline
the EH-bearing member destructor, even when forced. Native callers therefore
use the owning member directly. The global deletion remains 28-byte exact in
the coupled linked context. The constructor body moves to the owning header
and the real factory replaces the old manual placement construction. See
[SMOLL_SCORE](SMOLL_SCORE.md) for the current proof and affected callers.

An independent real `BindAnimationSprite(file, index, vm)` caller must keep
all arguments variable: a constant-C4-only context specializes away the index.
Restoring that argument is necessary but leaves the initialization owner/file
register choice open.

The primary caller's exception profile matters too. In the debug-session
family, compiling popup support with `/EHs` still leaves its body at 209
bytes when the primary remains `/EHsc`; the caller becomes 461/462 bytes
because the callee accepts EBX instead of a stack argument. With `/EHs` and
the allocator contract on the primary, preserving all support profiles,
the popup body is 273 bytes and the caller is exactly 462 bytes with all
47 fields. Both affected contexts pass in
`.analysis/numeric-popup-session-consumer-repair-cold-20261201.log`.

## Document capture before VM reset recovers the popup factory

Native initialization loads the document into EDI before `ResetAnimationVm`,
at 0x437E13/0x437E16. Capturing it afterward had kept the owner in EDI and
made the 119-byte factory save/restore EDI around initialization. The real
pre-reset snapshot preserves the document across the call, changes the
initializer receiver to EAX and reproduces all 117 factory bytes and seven
fields. That snapshot alone reaches the complete 230-byte initializer but
retains two operand-byte differences in the final VM/file moves. Direct VM
member syntax and the binder's `/Ob1` profile do not close those moves. See
[SMOLL_SCORE](SMOLL_SCORE.md) for field replay and related cold proof.

## Sprite binding's file receiver reproduces its popup caller

For Japanese TH11 v1.00a and VC9 RTM `/GL`, both a VM-owned and a file-owned
sprite-binding body reproduce all 389 bytes at 0x44AB40. The file receiver
also reproduces the final sprite/VM/file argument moves of the complete
230-byte initializer at 0x437D50; the VM receiver leaves two differing
operand bytes. This makes the caller useful evidence when a callee's exact
body does not distinguish source interfaces.

`SpriteBindingFileView` already supplies the implementation's read-only file
layout. Giving that view the binding member keeps the shared headers intact;
the old VM-member and stdcall APIs are simple forwards. The first private
file-derived-class trial and the smaller file-view trial both match the
binder and caller. Strict public evidence and affected cold replay are linked
in [SMOLL_SCORE](SMOLL_SCORE.md). Original class identity remains unknown.

The item draw loop supplies a second caller check. Keeping its VM-member
facade calls emits 334/336 bytes: the document root loads into EAX before
EDX. Calling the existing file-binding interface instead emits the native
EDX loads and all 336 bytes, with 15 fields, under unchanged primary and
support profiles. See [ITEM](ITEM.md) for the complete direct Ghidra extent
review and affected cold proof.

## The item updater reuses the dialogue clear-value helper

For Japanese TH11 v1.00a, the complete 37-byte 0x41F510 owner is the existing
`SecondaryDialogueClearValue` source: game-state +0x10 divided by 100, then
rounded toward zero to a multiple of ten. Its four callers include two
point-item reward paths and two dialogue-clear paths. This mapping was absent
from the ledger even though the source existed. VC9 `/O2 /GL` emits a full
43-byte owner; the native final `IDIV 10` remains a codegen gap. Size profiles
change both divisions and emit 24 bytes. See [ITEM](ITEM.md) for the bounded
cold recipe and full-extent evidence.

## The complete item updater retains both tables in natural C++

Japanese TH11 v1.00a's 0x423550 owner now has maintained source in
`ItemUpdate.cpp`. Under VC9 `/O2 /Ob1 /EHs /GL`, explicitly inlined vector
motion gives 2,508/2,544 bytes; the ordinary inline helper stayed out of line
and gave 1,996. Separate source cases assigning the same value preserve the
five identical entries of the second jump table. The full 111-field replay
includes both tables and still differs at 2,273 positions.

State 5 decrements slot +0x474 and skips normal VM/timer advancement. Manager
+0x265E6C is reset each update, so its legacy `historyCount` name denotes a
per-update spawn sequence. Slot +0x470 is float attraction speed. Keep reward
rounding as division by 100 followed by truncation to a multiple of ten, and
keep the widened float acceleration constants. Script-binding parameter
allocation and floating spills remain open; a file-member binding trial did
not resolve them. Full evidence and the bounded recipe are in [ITEM](ITEM.md).

## Item collision bounds retain vector-shaped floating storage

For Japanese TH11 v1.00a and VC9 RTM `/O2 /Ob1 /EHs /GL`, representing the
item's minimum and maximum as `CameraVector` values recovers the native
floating store/reload order and twelve-byte spacing. Native x/y slots are
ESP+0x50/+0x54 and +0x5C/+0x60. Four scalar locals or two two-float arrays
lose that spacing. The maintained cold owner is 2,512/2,544 bytes with all
111 fields replayed and 2,271 differing positions; it remains a frontier.
The original vector class is unknown. See [ITEM](ITEM.md) for full evidence.

Motion has a separate return-value issue: aggregate scaling returns allocate
sixteen-byte temporary slots, while an output-parameter helper uses twelve.
Combining that helper with vector bounds still leaves register and floating
cache differences, so it stays private. `/fp:fast` introduces a float
reciprocal absent from the target; `/fp:strict` still leaves the VM's private
EBX argument instead of native's stack input. Neither replaces the maintained
profile.

## A live outer do-loop recovers the popup publisher's cold negative tail

For Japanese TH11 v1.00a, VC9 RTM `/O2 /Ob1 /EHsc /GL` reproduces all
225 bytes of `ShowSmallScorePopup` at 0x438440 with an outer `do` loop
around sign handling and an inner decimal while. The outer condition uses
the remaining value. This preserves the native negative-before-zero tests,
the positive backedge and the five-byte negative-glyph block after RET.
A fixed one-iteration loop gives 221 bytes; a zero-guarded outer while gives
225 bytes but swaps the first two branches, leaving seven differences.
Both address fields pass the complete cold linked Oracle. See
[SMOLL_SCORE](SMOLL_SCORE.md#decimal-loop-structure-closes-publication) for
failed forms, field meanings and affected replay.

## Standalone item activation provides a native binding sequence

Japanese TH11 v1.00a's previously unmapped 0x424590 owner sets item state 2
and binds script `kind + 0x60` after VM reset. Direct Ghidra and PE review
retain all 67 bytes, both calls, the RET and thirteen following INT3 bytes;
no incoming or foreign interior reference or table was found. Its game-state
and resource operations establish authored item glue independently of codegen.

`ItemActivation.cpp` with the existing VM TU and a variable-argument binding
probe reproduces all 67 bytes and three fields under VC9 RTM
`/O2 /Ob1 /EHsc /GL`. An ordinary stdcall source declaration becomes native's
EAX item input, while binding receives EBX script, EDI file and EAX VM.
This supplies a reviewed counterpart of the larger updater's delayed
activation block. Exact recipe and evidence are in [ITEM](ITEM.md#standalone-item-activation).

## Check a renderer facade's actual extent before binding its call target

In the Japanese TH11 popup context, `DrawAnimationVm` as a free stdcall
function owns a separate thirteen-byte forwarding contribution. Native
0x4383C8 calls the 0x44F880 member body with ECX renderer, EAX VM and a stack
flag. Mapping the facade symbol to that body address obscured a real ABI
difference in the earlier nonexact diagnostic.

Calling the existing renderer member directly restores all four native
call-setup instructions under VC9 RTM `/O2 /Ob1 /EHsc /GL`. The complete
caller is 843/845 bytes and still needs its aligned-frame and register gaps
resolved. All 22 fields replay, and all four related exact runtime units
pass cold replay. See [SMOLL_SCORE](SMOLL_SCORE.md#popup-draw-calls-the-renderer-body-directly).

## Popup draw alignment comes from final function flags (2026-12-01)

For the Japanese TH11 845-byte popup draw owner under pinned VC9 RTM
`/O2 /Ob1 /EHsc /GL`, all eight stack colors and 22 elements require only
four-byte alignment. `StkSetStackAlignment` also leaves alignment at four.
A hardware watchpoint catches `MdmInitFrameInfo+0x43` (C2 RVA 0x1F7703)
raising it to eight: function flags +0xB4 are 0x181, and the emitter tests
bits 0x100/0x80 before setting dynamic alignment. Investigate the creation
of these flags and the LTCG call graph before attributing the EBP frame to
an eight-byte local. Successful debugger/ordinary controls reproduce all
12,460 `.text` bytes identically.

Grouping XY locals, hoisting them, adding direct callers and explicit
`/Oy`, `/EHs` or `/fp:precise` retain the 843-byte/737-difference frontier.
Bound-sprite alias reads reduce the complete diagnostic to 720 differences
but retain the frame, so the shared source remains unchanged. Evidence and
the other rejected controls are in
[SMOLL_SCORE](SMOLL_SCORE.md#draw-alignment-is-imposed-during-final-frame-initialization).

The upstream writes are in `CgNewDoubleAlignDecision`, not its later final
pass: popup draw receives node bit 0x80000, then renderer analysis propagates
0x100000 to that caller. The successful 12,460-byte control is
`.analysis/compiler-vc9/popup-new-graph-20261201.txt`. VC9 rejects an `_frnd`
intrinsic declaration with C4163; four actual CRT calls still distinguish
the renderer source from native inline FRNDINT.

## Packed pixel reads recover both inline and out-of-line code (2026-12-01)

For Japanese TH11 0x4534C0 and VC9 RTM `/O2 /Ob1 /EHsc /GL`, read the A1/A4
alpha and RGB fields through the existing two-byte packed pixel union. Both
45-byte out-of-line accumulators remain byte-identical, while their inlined
neighbor address formation now recovers the complete 1,427-byte fixer. Word
snapshots, scalar references and typed single-word views also match the
standalone helpers but leave the inlined owner 570 bytes different. Equivalent
neighbor-pointer spellings do not resolve that difference.

Keep the preceding chain clearing, real texture/chunk/sprite/resource context
and all 46 bytes of owned alignment/tables. The fresh public primary-TU cold
owner passes all six local fields and every byte in the strict linked Oracle.
Evidence and controls:
[ANIMATION_TRANSPARENT_PIXELS](ANIMATION_TRANSPARENT_PIXELS.md#packed-field-reads-close-the-complete-owner).

## Two existing-surface texture upload owners (2026-12-01)

Japanese TH11 0x453B50/0x453C50 update existing D3D level-zero surfaces,
then run transparent-pixel cleanup and publish destination bytes per pixel.
Their complete 252/319-byte owners have no incoming target references.
Natural C++ with real pixel support recovers all native private arguments
under VC9 RTM `/O2 /Ob1 /Gy /MT /GL`. The data upload now matches all 252
bytes, 79 instructions and eight fields. Read embedded width/height/format
directly through the inline reference accessor; form pixel data from the byte
base, chunk offset and header size. A cached header pointer instead produces
251 bytes with 124 complete differences. Direct access restores the native
LEA and ECX/EDX allocation. The isolated cold context passes in 46 seconds;
proof: `.analysis/update-animation-texture-data-strict-20261201.json`.

The region upload remains 319/319 bytes with 33 differences after replaying
all eight fields, including when its header fields are read directly.
The region's encoded branch uses surface height as destination bottom;
only the embedded branch adds the vertical offset to its header height.
Preserve that distinction. Its six stack colors have 56 payload bytes and
only four-byte alignment, despite the source frame being eight bytes larger.
The later VC9 trace identifies that gap: `MdmFixFrameAlignment` adds eight
bytes after packing finishes at -56. The call graph selects alignment 8;
its collector counts eight-byte aggregate accesses as well as eight-byte
operations. Header, rectangle/descriptor-storage and consistent source/caller
data-pointer controls had left both complete frontiers unchanged. Retain
these measurements when resuming allocator analysis.
Evidence and rejected controls:
[ANIMATION_TEXTURES](ANIMATION_TEXTURES.md#existing-texture-uploads-at-0x453b50-and-0x453c50).
Frame-pass evidence:
[ANIMATION_TEXTURES](ANIMATION_TEXTURES.md#upload-frame-padding-comes-from-the-ltcg-alignment-decision).

## An omitted file-texture loader matches all 237 bytes (2026-12-01)

The gap before 0x453B50 contains a complete owner at 0x453A60..0x453B4C,
not padding. Its `MAX_PATH` sprintf buffer, disk-resource load, variable D3DX
color key, failure free and success retention of source bytes reconstruct
naturally under pinned VC9 RTM `/O2 /Ob1 /Gy /MT /GL`. Real resource/pixel
support and a caller with an independent dynamic resource mode recover ESI
texture/ECX format and two stack arguments. The fresh canonical public
primary-TU contribution passes all thirteen fields and all 237 bytes.
Direct Ghidra and independent 76-instruction review exclude the three trailing
INT3 bytes. No incoming reference establishes its original nominal API or
authorship. Proof and source context:
[ANIMATION_TEXTURES](ANIMATION_TEXTURES.md#missing-entry-file-loader-is-complete-linked-exact).

## A file receiver fixes the positioned draw factories' hidden-result slots

For Japanese TH11 v1.00a and VC9 RTM `/O2 /Ob1 /EHsc /GL`, the ordinary
free-function interface reproduces 151/167-byte factory bodies but swaps two
file/result stack selectors in each. Making the file the receiver of a normal
C++ member preserves position in EAX and places file, hidden result and script
in the native stack order. All bytes and all 11/14 fields pass the complete
canonical cold-linked comparison. No explicit register convention or reordered
argument list is needed. Original file-class identity remains indeterminate.

`SecondaryDrawPositioned.hpp` supplies a view derived from the existing file
layout, with the old free APIs forwarding to the members. The probe keeps all
three inputs variable and consumes both returned IDs. Complete target field
review and the affected canonical replay are linked in
[SECONDARY_EMITTER_RESET](SECONDARY_EMITTER_RESET.md#file-owned-positioned-factories-recover-the-native-stack-order).

## The real VM graph recovers the complete item-conversion shape

For Japanese TH11 v1.00a and VC9 RTM `/O2 /Ob1 /EHs /GL`, adding the existing
VM, VM factory and emitter publisher TUs to the item conversion context
recovers all 308 bytes of owner extent, the EBX manager and four independent
positioned-VM return slots. Exhaustive replay of all eight address fields
leaves 52 byte differences solely at four drop-spawn argument setups.
The maintained algorithm and source interface are unchanged. This isolates
the next question to the allocator's EAX-position/ECX-kind/EDX-manager private
convention. Keep this separate frontier in `build/match-linked/ItemConversion`
so the accepted lifetime/draw contexts retain their executable inputs.
Evidence and useful failed source/profile trials are in [ITEM](ITEM.md).

## Bullet bounds require lazy half-extents and asymmetric reflection tests

For Japanese TH11 v1.00a and VC9 RTM `/O2 /Ob1`, the two full-size rectangle
predicates at 0x408820/0x408890 match all 103 bytes each only when height is
halved after the X checks. Eager half-width/height locals preserve length but
move the multiply and leave 31 diagnostic differences. Direct short-circuit
expressions recover all ten fields and all bytes in the normal-COFF lane.

The neighboring reflection owners use `x < -192`, `x >= 192` and `y >= 448`;
the equality behavior on the latter two is visible in x87's AH/JP sequence.
Natural methods recover all 94/94/64 bytes and nine fields in one `/GL`
family with existing normal-COFF angle support. Complete target reviews,
failed forms and canonical cold proofs are in [BULLET](BULLET.md#exact-viewport-and-boundary-methods).

## Direct bullet draw fields avoid a second retained VM address

For Japanese TH11 v1.00a under VC9 RTM `/O2 /Ob1 /EHsc /GL`, a nested VM
reference makes layer drawing retain EDI and emits 157/150 bytes. Naming the
physical position, rotation and flags directly in a partial record view
recovers the native single record pointer and forms VM+8 only at the renderer
call. The complete 150-byte primary owner then passes all seven fields.

Its 44-byte chain callback also needs its entry address exposed to preserve
the known ECX callback boundary; a direct-call-only probe emits 41 bytes.
The original registration at 0x408527 supplies independent evidence for this
constraint. Both complete owners pass one affected cold context. See
[BULLET](BULLET.md#exact-layer-drawing-and-draw-chain-callback) for sources,
target reviews and strict proof.

## The bullet update callback includes its apparent ten-byte neighbor

Japanese TH11's address registration at 0x4084D2 points to 0x408EC0. The
complete entry owns 40 bytes through 0x408EE7; 0x408EDE is reached by its two
internal conditional branches. Replacing the ten-byte auto-analysis row with
the complete callback resolves the inventory split. A source probe retaining
the address boundary and nine real callee TUs reproduces all 40 bytes and
both fields under VC9 RTM `/O2 /Ob1 /EHsc /GL`.

In the first remaining-count loop, advancing the record pointer before the
count recovers the full 256-byte extent; reversing them emits 262 bytes.
The current indexed loop additionally restores timer induction setup. Reading
the positional sound record before pan conversion and walking its queue by
pointer restores sound EDI, record EBX and timer EDI across the real call
graph. In the pre-interpreter context, the manager differs only at offsets
200/202, where VC9 swaps
the floating-add operands. Float-local, double and timer-helper forms leave
the same two bytes. Twelve actual motion/boundary bodies subsequently give
the full record 1,023/1,019 bytes, 35 fields and 775 differences. Adding the
complete interpreter subsequently gives 1,026/1,019 with 742 differences,
while exposing a new EAX-versus-EBX record entry gap.
The adjacent reset's two `SetFrame(-1)` operations reproduce all 162 bytes
and both scale-pointer fields. Complete target and cold evidence is in
[BULLET](BULLET.md#complete-update-source-and-exact-resetupdate-entry).

## Bullet motion assignment order recovers three complete repeated turns

On Japanese TH11 with VC9 RTM `/O2 /Ob1 /EHsc /GL`, assigning the member
speed before its local copy (`speed = self->speed = pattern.speed`) recovers
the native x87 store/reload sequence. Reversing the assignments omits four
bytes in each repeated relative/absolute/aim turn. Direct pattern-field
expressions also avoid hoisting a separate pattern pointer and shortening
the native full-record displacements. These three complete owners now match
262, 256 and 280 bytes, including all 14 fields.

Keeping the real 0x40B830 angle difference in its established `/GL` lane and
nesting the homing angle expression recovers the argument placement and all
189 caller bytes/eight fields. The previous angle remains on the stack across
the nested calls; angle difference consumes two floats with RET8. A float-local form introduces
extra rounding spills. Position drift separately matches all 198 bytes and
two fields: its timer resets on every call, and expiry clears mask 0xA.
The nearby 0x40AC60 owner uses the vector tween at record +0x8C0; its former
follow-player name was misleading.

Full source, remaining four frontiers, target reviews, failed trials and
cold strict proofs are linked in
[BULLET](BULLET.md#six-exact-motion-patterns-and-three-complete-frontiers).

## Bullet wrap branches determine VC9's register saves and block layout

Japanese TH11's complete horizontal/vertical wrap owners match 153/175 bytes
when each direction retains its timer decrement and optional sound in source.
VC9 RTM `/O2 /Ob1 /EHsc /GL` naturally merges those instructions into the
native shared blocks. A common source tail instead moves ESI's save/restore
and changes the vertical branch ordering. Compiling the actual viewport body
with `/GL` also supplies its preserved point ECX/sprite EDX information.

The neighboring 281-byte wall-bounce owner needs a 32-bit integer reflection
result. A `bool` changes EBX operations to BL and emits 269 bytes. Pattern-four
count/limit/side fields are +0x778/+0x77C/+0x780; the speed replacement threshold
is double -990. All three complete owners and their 21 fields pass strict
cold proof. Source forms, independent target review and proof links are in
[BULLET](BULLET.md#exact-wall-bounce-and-horizontalvertical-wrapping).

## The bullet interpreter owns its fifteen apparent external entries

Japanese TH11's 0x409700 interpreter owns 2,796 bytes through 0x40A1EB,
including 2,670 code bytes, two alignment bytes, three five-entry jump tables
and 64 selectors. Ghidra's default code-only owner reports fifteen external
interior references; every one originates in those owned tables. All table-byte
references come from the interpreter. Four CC bytes precede the separate
0x40A1F0 emission loop. Full review and complete-table comparison recipes are
in [BULLET](BULLET.md#complete-command-interpreter-emission-loop-and-exact-sprite-callback).

Its 24-byte commands use a raw integer execution gate. Child emission consumes
an additional command, packs the existing 0x214-byte record and copies the full
18-command array. Non-clearing emission advances twice; clearing advances
three times. Native appearance setup first indexes size/script with the full
integer type, then uses the stored signed short to choose clear behavior.
The shared type table has 0xD0 stride, 48 sprite indices and collision size at +0xC4.

The omitted 0x40B7D0 sprite callback is now exact at 59 bytes/two fields under
VC9 RTM `/O2 /Ob1 /EHsc /GL`. A short type local emits MOVZX followed by MOVSX;
an int local directly recovers native MOVSX. The full interpreter remains
2,692/2,796 bytes with 67 replayed fields and 2,541 differences. `/GS-` removes
the draft's cookie and restores the target's 0x220-byte aligned frame, but its
input is still EBX rather than native ECX. The complete emitter similarly
retains a four-byte-versus-eight-byte local-frame gap. Current proofs and failed
status forms are linked in the same note.

## The spawner's natural search loop unrolls five times under VC9

Japanese TH11's 0x408F20 owner is 2,004 bytes through 0x4096F3, including
1,945 code bounding bytes, three alignment bytes and 9/5-entry pointer tables.
Ghidra's sparse 1,939-byte body omits six loop-alignment bytes. All fourteen
apparent external code entries originate in its owned tables; twelve CC bytes
separate the next interpreter. Full review is in
[BULLET](BULLET.md#complete-2004-byte-bullet-spawner).

An ordinary bounded 2,000-slot cursor scan with state-5 wrapping naturally
produces the native fivefold unrolling under VC9 RTM `/O2 /Ob1 /EHsc /GL`.
The record kind must remain unread until a slot is acquired. Hoisting it gives
closer register saves but changes the original operation order and was rejected.
Random bounds by reference remove argument copies. Squared player distance
uses one final float rounding, rather than rounding separate XY differences.
Together with the native branch structure these forms reduce the whole
contribution from 2,048 to 2,000 bytes; 1,549 full-byte differences remain.

The complete interpreter comparison also corrects an earlier working
hypothesis: VC9 already duplicates the post-switch event write into its
appearance-case exits. Copying that store into each source branch would not
address the remaining input/register gap. Adding the actual VM execution body
changes neither the spawner nor emission-loop sizes in the private trial.
Sources, complete field comparisons and cold evidence are linked in the same note.

## The unlisted XY squared-length owner ends at 0x40B825

Japanese TH11's complete 0x40B810..0x40B825 owner contains eleven instructions
and 22 bytes, including the final float store/reload and RET. Ten following CC
bytes precede the angle-difference function. Direct Ghidra explicit-span and
independent PE review find no data, address fields or foreign interior entry;
no original caller or class identity was recovered. A normal float squared-sum
local under VC9 RTM `/O2 /Ob1 /EHsc /GL` matches all 22 bytes with the vector
naturally in EAX. Canonical source and complete cold proof are linked in
[BULLET](BULLET.md#exact-unlisted-xy-squared-length-owner).

For the nearby 136-byte emission loop, changing the implementation to a record
member, hoisting the live status variable or hoisting both loop counters leaves
the same 132-byte contribution and four-byte frame gap. All four fields were
replayed in each failed form. These trials do not justify changing the shared
record interface; retained sources and full comparisons are linked in the same note.

A further double-aim local trial emits 144 bytes, a 16-byte local frame,
qword storage and an extra float conversion. Native uses dword storage and
an eight-byte frame, so the double local is rejected as an explanation.
The full comparison is `.analysis/bullet-emission-double-aim-full-replay-20261201.json`.

Likewise, spelling the spawner RNG unit as all-float division by 4294967296.0f
retains the same 2,000-byte contribution, 59 fields, 1,549 differences and
qword 2^32 conversion constant. That form does not resolve the native dword
constant. The complete trial is
`.analysis/bullet-spawn-float-division-full-replay-20261201.json`.

## A member declaration alone leaves the bullet interpreter in EBX

Under the current Japanese TH11 VC9 RTM `/O2 /Ob1 /EHsc /GL /GS-` graph,
a private record-member implementation of 0x409700 retains the canonical
2,692-byte contribution, all 67 fields and 2,541 differences. Its input remains
EBX rather than native ECX. An indexed do/while form instead grows to 2,696
bytes and 2,569 differences. Neither form is adopted. Child emission can
re-enter the command graph, so post-call index increments must read current
record memory. Full cold evidence and retained sources are linked in
[BULLET](BULLET.md#interpreter-input-and-indexed-loop-trials).

## The weighted bullet query preserves corners before mutating their Y values

Japanese TH11's previously unlisted 0x40B630..0x40B7C6 query is exact across
407 bytes and five constant fields under VC9 RTM `/O2 /Ob1 /EHsc /GL`.
It scans 2,000 slots, skips state0/3 and scores nearby corners by sprite width.
The native condition skips only when every float-rounded squared corner
distance exceeds the squared radius, including equality on the scoring path.
Preserving two corners before adjusting the original Y coordinates by the full
height reproduces native float stores and common X-distance squares. Computing
all four corners after both bounds instead emits 397 bytes. The complete owner
includes width-dependent tails after its RET4; stopping at that RET would omit
57 bytes. Target review, failed source forms and the complete cold strict proof
are linked in [BULLET](BULLET.md#exact-407-byte-weighted-proximity-query).

## VC9 float math wrappers remain visible in the bullet motion owners

Japanese TH11's acceleration and velocity-tween targets retain a float
atan2 return store/reload. Explicit double arguments in the current VC9 RTM
`/O2 /Ob1 /EHsc /GL` graph remove that round-trip but leave the aligned-frame
gap. A const tween-result reference does not remove its extra copy; direct
component writes shorten the code while changing native aggregate stores and
XY reloads. An inline vector-member heading merges the acceleration tail but
retains the floating-value cache. Keep the maintained source while resolving
actual vector operations and frame layout. Complete trials and failed forms
are linked in [BULLET](BULLET.md#motion-expression-trials-retain-the-aligned-frame-gap).

## A void VM event assignment can leave EAX equal to two

Japanese TH11's unlisted 0x40B980..0x40B98C leaf matches a plain void function
that assigns `vm->event = 2` under VC9 RTM `/O2 /Ob1 /EHsc /GL`. The compiler
naturally chooses VM ECX and emits `MOV EAX,2` followed by a word store from AX.
That EAX value does not establish an integer return type. This owner and four
neighboring VM/vector leaves are exact across 92 complete bytes with no address
fields. The XY distance helper rounds only the final squared sum; its adjacent
subtraction helper updates XYZ in place. Original class/TU and authorship remain
unknown. Full target review and five cold strict proofs are linked in
[BULLET](BULLET.md#five-exact-vm-and-vector-leaves-in-the-bullet-neighborhood).

## A live aligned float recovers the bullet acceleration frame

An initial Japanese TH11 VC9 RTM `/O2 /Ob1 /EHsc /GL` acceleration trial used
a direct, eight-byte-aligned float heading result, as in the existing exact
nearby angle wrapper. Together with direct heading math in the tween owner, this recovers
the acceleration's native 0x14-byte aligned frame and movement slots. The first
33 instructions agree; the first differing byte is +0x80. That complete owner
remained nonexact at 290/274 bytes, seven fields and 153 differences, with XY
values cached in x87 registers instead of reloaded from the record. An aligned
member was not inlined, and the shared-helper/extra-accumulation-helper forms
introduced non-native fabsf/atan2f calls. Full failed forms, comparisons and all
ten affected exact units' four cold contexts are linked in
[BULLET](BULLET.md#an-aligned-heading-result-recovers-the-acceleration-frame).

## An unannotated volatile float closes the full bullet acceleration owner

Japanese TH11's 0x40A300..0x40A411 acceleration is exact across 274 bytes and
six fields under VC9 RTM `/O2 /Ob1 /EHsc /GL`. Reading stored velocity through
a const volatile view preserves native XY reloads; one volatile float work value
preserves the absolute-value and atan2 rounding. Passing double math inputs
avoids the float overloads' extra argument round-trips. Explicitly aligning the
work value instead reserves eight extra stack bytes and shifts movement slots,
leaving seven differences. Ordinary float alignment yields the entire native
body and its naturally aligned frame. Scope/declaration changes and GS removal
did not fix the annotated form. Full target fields, failed forms and cold strict
proofs are linked in
[BULLET](BULLET.md#exact-acceleration-through-stored-float-velocity-and-a-rounded-work-result).

## The bullet tween copy depends on the returned vector's C++ value type

Under TH11's VC9 RTM `/O2 /Ob1 /EHsc /GL` context, a real 12-byte vector class
return plus inline member subtraction reproduces the complete 352-byte bullet
tween caller and all five fields. A member view over a POD return does not.
Both actual caller and callee definitions were compiled with the class type.
Its CameraVector conversion must use the ordinary base copy: float field
assignments replace native MOVs with x87 copies. Base copying restores the
callee's 883-byte extent, leaving four mode17 Y/Z add-operand bytes, while
acceleration remains exact. The interface has not been adopted or credited;
the remaining callee bytes and shared consumers must be preserved first.
An inline function that converts the existing POD result into a real class
value also retains the extra caller copy: 376/352 bytes with a larger frame.
The native caller match requires the actual class-return implementation in
these experiments. Complete experiments and scope planning are linked in
[BULLET](BULLET.md#a-class-valued-tween-result-reproduces-the-complete-bullet-caller)
and [the inline conversion result](BULLET.md#an-inline-conversion-cannot-forward-the-pod-tween-result).

## A genuine value-conversion bridge preserves the tween caller match

The TH11 VC9 RTM value-class experiment also works with a single actual tween
algorithm in its own TU and an ordinary inline conversion to the existing POD
view API: the complete bullet caller stays 352 bytes/five fields/zero differences.
The callee stays 883 bytes with four mode 17 operand differences, so no canonical
credit is added. Its wrapper has no native target binding in the diagnostic.
A class-typed previous value fixes the entire mode 17 branch but changes Hermite
scheduling, yielding 887 bytes; it cannot be combined with the other form's tail
to claim a match. Full paired source epochs and useful rejected forms are in
[BULLET](BULLET.md#paired-value-return-boundaries-and-the-remaining-four-callee-bytes).

## Reloading the stored heading closes bullet angular acceleration

For Japanese TH11's 159-byte owner at 0x40A420, VC9 RTM
`/O2 /Ob1 /EHsc /GL` otherwise retains the `AddAngles` result across the
scalar-speed update. Reading record +0x458 through a local const volatile
float reference forces the native float writeback followed by its later
reload. The complete public primary-TU contribution and all six fields then
agree. The shared velocity helper remains unchanged. Target fields and the
affected cold comparison are linked in
[BULLET](BULLET.md#exact-angular-acceleration-through-a-stored-angle-read).

## A local operand reload closes the perspective-camera owner

Japanese TH11's complete 361-byte `ApplyPerspectiveCamera` at 0x42A970 is
exact under VC9 RTM `/O2 /Ob1 /EHsc /GL`. A const volatile reference to target
X in only the cross-product Z expression preserves native `FLD up.y; FMUL
target.x`; the unqualified source commutes those two memory operands. This
closes all four differing bytes without changing the 0x28-byte frame, vector
temporary copies, other instructions or 12 address fields. A corresponding
up-Y reference also matches. Complete target review, compiler variants and
affected cold proofs are linked in
[RENDER_CAMERA](RENDER_CAMERA.md#perspective-camera).

## Caller-owned division pairs close the spell checksum

Japanese TH11's 80-byte record checker at 0x40BB50 is exact under pinned VC9
RTM `/O2 /Ob1 /EHsc /GL`. A natural inline helper writes quotient and remainder
into a caller-owned `div_t` and takes its divisor by const reference. Returning
the pair instead preserves native's four IDIVs but leaves 79 bytes: MOV/ADD
becomes LEA and the final sum uses another register. Output storage resolves
both differences. A value divisor produces reciprocal multiplication throughout;
standard div is not an intrinsic in this toolchain. The complete target,
actual-parent context, failed forms and cold strict proof are linked in
[SECONDARY_SPELL_STAGE](SECONDARY_SPELL_STAGE.md#complete-checksum-through-caller-owned-quotientremainder-pairs).


## The stage constructor retains real EH vector callbacks

The unchanged stage constructor now has a complete VC9 RTM
`/O2 /Ob1 /EHsc /GL` proof: 180 bytes, 48 instructions and nine fields.
Preserve its two actual VM arrays and member lifetimes before the whole-object
clear. Their constructor/destructor callback addresses and both calls to the
EH vector iterator at 0x45FF91 are executable inputs; masking those fields
was insufficient. The owner-named handler field is now authenticated without
claiming separate handler-code equality. See the
[constructor proof](STAGE_LIFECYCLE.md#complete-constructor-with-the-real-member-array-lifetime).


## An untyped allocation snapshot closes the stage destructor

For Japanese TH11 v1.00a and VC9 RTM `/O2 /Ob1 /EHsc /GL`, adding the actual
document cleanup callee restores the stage receiver in EBP and file in EDI.
Retain the signed lower index test and unsigned capacity test to reproduce
both native branches. Reload the post-cleanup allocation into `void *memory`
before operator delete; this restores EAX at deletion and EDX for the first
automatic VM-array cleanup. Direct typed access, an inline release helper and
a volatile reference retain four operand differences. The complete 603-byte,
145-instruction owner now passes strict cold replay of all 47 fields; every
existing exact consumer of the changed source also passes. See the
[complete destructor evidence](STAGE_LIFECYCLE.md#complete-destructor-with-mixed-bounds-and-untyped-deallocation-storage).


## A branch-scoped COM output can share a cached table-pointer slot

For TH11 v1.00a with VC9 RTM `/O2 /Ob1 /Gy /MT /GL`, the file-texture
constructor's branch-scoped destination surface allows its local slot to
share the cached format-table pointer. Moving the declaration into function
scope restores the 0x4C frame and closes all forty byte differences. All 484
bytes, 177 instructions and eleven fields then match. Resource pairs recover
the frame but still place locals differently; no aggregate is needed. See
[the complete constructor proof](ANIMATION_TEXTURES.md#function-scope-destination-restores-every-file-constructor-local-slot).


## An empty ID destructor leaves spell initialization temporaries unchanged

In the isolated TH11 v1.00a/VC9 RTM `/O2 /Ob1 /EHsc /GL` initialization
context, adding an inline empty destructor to `AnimationVmId` changes none
of the complete 1,828 owner bytes after all 101 address fields are replayed.
The 0x3C frame and 1,202 differences against the full 1,808-byte target remain.
This type-lifetime control does not solve return-slot reuse; keep the current
public declaration. The isolated source/header copies differ only at that
one header. See the [initializer experiment](SECONDARY_SPELL_STAGE.md#real-initialization-callees-restore-the-name-abi-and-record-accesses).

## Independent sound arguments retain the session-cleanup call boundary

For Japanese TH11 v1.00a with VC9 RTM `/O2 /Ob1 /GL`, the 431-byte session
release needs a variable-input EnqueueSoundCommand caller in its real-callee
context. A constant-only call removes opcode/value pushes and the EDI text
argument. Restoring independent arguments recovers the native EBX session
receiver and those arguments. Explicit timing destruction plus operator delete
also recovers its saved ESI owner. All bytes after the first twelve then agree;
VC9 still moves the three register saves below the sound-drain loop. Natural
loop-break and EHsc forms do not change that scheduling. The associated
95-byte timing destructor passes complete cold primary replay of eleven fields.
See [session release](RUNTIME_APPLICATION.md#session-release-and-frame-timing-ownership)
for the complete target review, failed attempts and proof artifacts.

## Untyped new results restore WinMain's common publication paths

For Japanese TH11 v1.00a with VC9 RTM `/O2 /Ob1 /GL`, storing the real new
expression in a local `void *` before its typed global publication restores
the chain-manager and renderer null-result merge. Direct global assignment
splits those stores; explicit placement new changes the receiver instead.
The full 2,193-byte WinMain frontier moves from 1,714 to 1,194 differences
without changing its 2,176-byte candidate extent or 0x12C frame. The real
session-release callee also recovers its private EBX receiver. All five exact
consumers pass their four affected cold contexts. See
[the application findings](RUNTIME_APPLICATION.md#untyped-allocation-results-preserve-publication-and-null-merging)
for the complete primary comparison and useful constructor/byte-load controls.

## Callback context-store order changes the session initializer's constant register

For TH11 v1.00a and VC9 RTM `/O2 /Ob1 /GL`, moving a new chain element's
context assignment before its flag/callback setup restores EBP as the constant
three in the complete session initializer. The candidate grows from 713 bytes
and 32 fields to the native 738 bytes and 40 fields. Nine context stores still
precede the native positions, leaving 150 byte differences. Direct expansion,
a receiver specialized from the singleton, bitfields, SetCallback and EHsc
retain the shorter code when context is assigned last. This narrows the problem
to retaining the native constant allocation while moving those stores later.
The first registration also exposes a missed 226-byte resource-initializer
callback at 0x429560, now fully reviewed but unimplemented. See
[session registration](RUNTIME_APPLICATION.md#complete-session-callback-registration)
for complete comparisons, explicit Ghidra span review and failed controls.

## Complete viewport branches recover camera startup's final stores

For Japanese TH11 v1.00a and VC9 RTM `/O2 /Ob1 /GL`, ordinary three-float
value constructors recover the startup camera routine's temporary copies and
x87 stack scheduling. Assign eye offset after viewport depth/mode. Keep equal
X/Y and width/height values as separate assignments. Put camera two's Y zero
in both complete viewport branches: VC9 merges it after the native flag test,
where an outside assignment remains earlier. These changes close the complete
807-byte, 173-instruction owner with all 69 fields replayed in a cold primary
proof. See [camera startup](RENDER_CAMERA.md#complete-runtime-camera-startup).

## The session cleanup's opaque buffer holds the version marker

The complete 174-byte loader at 0x4294B0 opens th11.dat, formats
`th11_%.4x%c.ver` with 0x100 and 'a', and loads that resource through
LoadResourceFile. It publishes size at MainRuntime+0x9A0 and data at +0x9A4.
Thus the buffer freed by ReleaseRuntimeSession is the version-marker data.
The file-open failure and missing version marker use different error strings.
Direct Ghidra and independent PE review are in
`.analysis/runtime-resource-helpers-next-20261202.txt`; a complete natural
private candidate is 177/174 bytes, with an additional EBX save caused by
OpenPbgFileSession's remaining call-boundary gap:
`.analysis/runtime-version-data-initial-20261202-full-replay-20261201.json`.

## The resource callback's worker handle is a large sound-owner member

Japanese TH11's complete resource initializer at 0x429560 is now cold primary
exact under VC9 RTM `/O2 /Ob1 /GL`: 226 bytes, 58 instructions and 27 fields.
Untyped allocation snapshots preserve the three real VM constructor/null-result
publications. The worker handle is g_SoundManagerQueue+0x521C, not a nearby
log-anchor field. Four-KiB diagnostic anchors can overlap this large member;
source-field and target-address review resolve its binding. The real callback
and exact 807-byte camera body leave the 738-byte parent's nine context-store
moves unchanged. See [the resource callback](RUNTIME_APPLICATION.md#complete-resource-initialization-callback)
for strict proofs, complete support comparison and failed qualifier controls.

## Standard string operations recover the complete Pbg path helper

For TH11 v1.00a with VC9 RTM `/O2 /Ob1 /GL`, ordinary `strlen + 1` and
guarded `strcpy` recover the full 47-byte, 24-instruction path duplicator,
including its private EDI pathname and sole malloc field. The hand-written
NUL-count/copy loops were shorter and used a different parameter lifetime.
The standard helper also restores the version loader's Pbg call boundary
when the opener reloads its owned stream after directory/path calls. The
full 174-byte version loader is now cold primary exact after an explicit
negative missing-version branch preserves error-block placement. Its cookie
and both checks are among the 15 replayed fields. A member-method prototype
and a single shared error-pointer form do not fix the old code. See
[Pbg findings](PBG_RESOURCE_SESSION.md#owned-stream-reload-restores-the-version-loader-boundary)
and [version proof](RUNTIME_APPLICATION.md#complete-archive-and-version-loading).

## Directory loading still caches a stream that the target reloads

The reviewed 336-byte native loader at 0x441910 reads session+0xC before each
virtual open/read/size/seek operation. The current source keeps the first
stream pointer across those calls. The native frame also clears one decoded
pointer slot at entry; the 16-byte header read at frame+4 is not pre-cleared.
The source instead zero-initializes the header and declares decoded later.
These are concrete next source corrections, not tested changes yet. Relevant
evidence is `.analysis/pbg-load-directory-review-20261113.txt`, especially
0x441913, 0x441916, 0x44193E, 0x441996, 0x4419A4 and 0x4419C6. The private Pbg
opener with real path/directory/cipher bodies is only one byte longer than
its 134-byte target because the directory call still receives different inputs.

## Owned stream reads and a packed-length snapshot close Pbg directory loading

For TH11 v1.00a with VC9 RTM `/O2 /Ob1 /EHsc /GL`, the complete 336-byte,
126-instruction directory loader is exact after stream rereads, an uninitialized
header, entry-scoped decoded pointer and a compressed-length snapshot after
Seek. The snapshot occupies EBX across allocation/Read/cipher/decompression,
freeing the other registers for the native directory offset and decoded slot.
The final byte was a parser argument changed to ECX by LTCG. Its observed
three-stack-argument/RET12 contract is preserved by an ordinary-COFF producer,
while the actual parser stays /GL. All ten fields then replay with zero
differences. This also closes the File opener's entire 134-byte/eleven-field
primary owner. See [directory proof](PBG_DIRECTORY_LOADER.md#complete-336-byte-directory-loader)
and [File proof](PBG_RESOURCE_SESSION.md#complete-file-opener-with-the-real-directory-loader).
The ResFile sibling retains just an 18-byte constructor-store-order gap.

## Late ResFile publication and a normal member caller close two Pbg owners

For TH11 v1.00a/VC9 RTM `/O2 /Ob1 /EHsc /GL`, initializing the ResFile's
three zero words before assigning its vtable closes all 18 differing bytes
of the complete 101-byte opener. An ordinary-COFF caller of the session's
member destructor also preserves its observed ECX receiver, preventing the
five-byte private-ESI tail-jump specialization. The real /GL owner then matches
the complete ten-byte save/CALL/restore body. Strict cold replay passes six
fields for ResFile and the destructor's sole release-call field; all twelve
actual consumers pass nine affected contexts. See [both proofs](PBG_RESOURCE_SESSION.md#complete-resfile-opening-and-session-destruction).

## An ascending source index recovers the Pbg parser's native countdown

For TH11 v1.00a/VC9 RTM `/O2 /Ob1 /EHsc /GL`, the complete 363-byte entry
parser at 0x441A60 becomes exact with standard `strlen + 1`/guarded `strcpy`,
a local input cursor, four-byte input advances after each metadata field,
and `for (int index = 0; index < static_cast<int>(count); ++index)`.
VC9 lowers the ascending loop to a stack countdown, including the native ECX
reload before EBP becomes the record cursor. A handwritten countdown has the
same useful behavior but omits that reload and changes compiler alignment,
leaving 351 bytes. The local input cursor separately restores the array and
EH temporary slots. All 363 bytes and seven fields pass cold primary replay;
the field list includes the authenticated owner-named EH handler address and
the default array allocator's verified transparent forwarding to the common
CRT allocator. See [the complete parser proof](PBG_DIRECTORY_LOADER.md#complete-363-byte-directory-entry-construction-and-parsing-owner)
for bindings, useful failed forms and affected replay evidence.

## Pbg Open needs the post-scan character test and its virtual-slot boundary

For TH11 v1.00a/VC9 RTM `/O2 /Ob1 /EHsc /GL`, the complete 238-byte file
Open method becomes exact when the mode loop tests `*cursor` and retains a
fresh character check after the loop. Returning from inside an unconditional
loop removes that check and changes the shared failure epilogue. The native
virtual slot also requires ECX this, two stack arguments, AL status and RET8;
an ordinary-COFF caller preserves this contract while the body remains /GL.
Together these recover all 79 instructions, the 0x10C-byte cookie frame and
six address fields. Either change alone remains nonexact. See
[the full Open proof](PBG_LOW_LEVEL_FILE.md#complete-238-byte-open-owner)
for direct Ghidra review, independent decode and affected cold replay.

## Real local File construction and inline cleanup close both resource APIs

For TH11 v1.00a/VC9 RTM `/O2 /Ob1 /EHsc /GL`, a real Pbg::File constructor
places the three local field stores before EH cleanup becomes active. A
trivial object followed by a field-initialization helper activates cleanup
too early. Keeping the actual destructor inline then recovers the local
conditional CloseHandle path, while ordinary dead-store elimination removes
its final handle/access/base-vtable writes. Those writes remain in the shared
body needed by the exact standalone destructor.

A shared inline Win32 size operation preserves both the observed inlined
GetFileSize paths and the existing independent 21-byte Size owner. An unused
header-only Size member lost that standalone COFF symbol. ReadWhole's observed
ECX this/stack limit/RET4 boundary also needs an ordinary-COFF caller in this
otherwise /GL family; without it, private ESI leaves one byte different.
Both complete resource APIs now pass primary cold proof: 218 bytes/eleven
fields and 202 bytes/ten fields, including authenticated owner-named EH
addresses. See [the resource APIs](PBG_RESOURCE_LOOKUP.md#complete-218-byte-resource-read-and-202-byte-size-apis)
for target review, complete comparisons and the affected header replay.

## Concrete deletion locals remove five copies in full scene cleanup

For TH11 v1.00a/VC9 RTM `/O2 /Ob1 /EHsc /GL`, explicit typed pointers followed
by the real member destructor and operator delete recover the native ESI
loads for both Stage owners, the reused secondary Stage, StageAuxiliary and
Spell. The former delete expressions and a shared template introduce extra
EAX-to-ESI copies. Applying concrete locals selectively improves the full
1,203-byte scene-cleanup target from a fresh 1,208-byte/1,015-difference primary
candidate to 1,203 bytes/506 differences after all 120 fields replay.
The final 562 bytes agree; the whole function remains nonexact. Expanding
all other deletions at once or splitting the scene4/16 branches worsens the
complete comparison. See [scene cleanup](RUNTIME_GAME_CLEANUP.md#concrete-owner-locals-recover-esi-through-destruction-and-free)
for cold primary evidence and directly affected player checks.

## Matching cleanup EH and shared branch destinations leaves nine bytes

For TH11 v1.00a/VC9 RTM `/O2 /Ob1 /GL`, the scene-cleanup primary TU needs
`/EHs` and the true nonthrowing CRT free declaration before its headers.
Keep support profiles fixed, with Item and browser lifetime under `/EHs`.
This recovers their native stack receivers; the primary TU's inline/type
context had let the browser lose EH and switch to EBX despite its support
profile. Concrete destructor/free locals then recover all deletion sequences.

Separate scene4 and scene16 tests targeting one plain-transition label recover
the native block order. An OR moved that call later; duplicated calls restored
length but retained 52 differences. The combined repair gives the complete
1,203-byte primary contribution with all 120 fields replayed and nine differing
bytes, confined to the positioned-VM call/result setup. The first 294 and final 881 bytes
agree. This supersedes the earlier selective-delete checkpoint without granting
exact credit to the remaining frontier. Actual allocator source, a live returned-
ID producer and ordinary overlay caller do not close the factory's missing ECX
save/restore and its early register-save placement. See
[scene cleanup](RUNTIME_GAME_CLEANUP.md#current-compiler-and-source-requirements)
for complete cold proof, focused controls and affected player replay.

## Early-return VM lookup recovers the complete ending text constructor

For TH11 v1.00a / VC9 RTM `/O2 /Ob1 /EHsc /GL`, returning immediately from
each matching renderer list recovers the full 687-byte EndingTextPlayer
constructor. An accumulated nullable result with a guarded second search
produced 727 bytes instead. A separate wrapper clears a missing ID. Three
calls remain inline and recover the target registers and owned alignments.
The last one-byte mismatch was a real field error: the native flag write is
at VM+408, not +404.

Three actual StageTimer members and ThreadInf construction before memset
recover the native initialization and EH layout. The ThreadInf support TU
uses `/Ob2`; other inputs remain `/Ob1`. A real ending initializer supplies
the stack-this/script RET8 call. Cold primary proof covers all 687 bytes and
eighteen fields, including the owner-qualified EH address. See
[ending construction](ENDING_SEQUENCE.md) for layout, full target evidence,
strict report and the separate 559-byte initializer.

## Ending index snapshots and alias visibility restore native scheduling

For TH11 v1.00a / VC9 RTM `/O2 /Ob1 /EHsc /GL`, the complete ending
initializer improves from 562 bytes/299 differences to 559 bytes/seven
differences. Real resource/log callees restore their private argument registers.
An index snapshot before loading the statistics pointer removes an early
shared address calculation. Computing the script argument inside `new`
preserves its native evaluation after allocation.

Keeping the difficulty address visible through the real variadic log boundary
also preserves the statistics store before its comparison. Otherwise VC9
hoists the comparison and leaves twelve additional differing bytes. This
compiler observation does not identify the target's original alias source.
Snapshotting the positioned-VM file receiver closed the argument sequence.
For the last SIB byte, fold the field offset into the scalar index before
indexing the record's object representation; making an indexed pointer first
left the commuted SIB. See [the exact initializer](ENDING_SEQUENCE.md#index-the-first-seen-byte-by-its-displacement)
for the 559-byte cold proof.

## Real ending lifetimes close four complete owners

For TH11 v1.00a / VC9 RTM `/O2 /Ob1 /GL`, the 178-byte text destructor,
405-byte scene destructor, 96-byte factory and 27-byte delete entry now have
complete primary exact proof. A real ThreadInf member explains the text
destructor's first explicit stop and final automatic vtable/stop sequence.
Reusing the early-return VM lookup also recovers both owned loop alignments
and all five deletion-marking paths.

The scene releases renderer file slots 28..31, not the start of its file
array: the target's +435130 address is +70 into the array at +4350C0.
Concrete local destruction/free in DeleteEnding removes the redundant ESI
copy emitted for direct delete of the global singleton. Its complete length
falls from 31 to 27 bytes; the scene destructor and factory remain exact.
The scene TU uses `/EHs` and the genuine nonthrowing free declaration while
its support TUs retain their previous profiles. See
[ending lifetime proof](ENDING_SEQUENCE.md#complete-ending-lifetime-owners)
for full extents, field counts and current cold receipts/reports.

## Ending records need typed cursor accesses and an out-of-line timer setter

For TH11 v1.00a / VC9 RTM `/O2 /Ob1 /GL`, the ending message processor owns
1,648 bytes, including a 72-byte/eighteen-entry table omitted by the original
auto boundary. Its complete maintained source now cold-compiles to the same
extent; strict replay accepts all 91 fields and leaves 22 differing bytes.
Reading the initial deadline directly through the script header, while using
the typed cursor for dispatch, preserves the native loop-header pointer reload
and case-3 entry. Snapshot/getter/negative-guard forms did not restore it.
Spelling out both case-6 completion paths lets VC9 merge their tail and place
the optional sound call afterward; an explicit backward goto chose the opposite
block order. Constructing a lookup ID from its word restores the clearing loop's
argument registers. Remaining differences are in text formatting and case-5
registers. `.analysis/ending-script-cursor-page-strict-20261202.json`.

A consistent typed record cursor preserves argument reloads after VM creation
and keeps all four factory sites. The old ID slot is captured before release;
the new destination index is read after creation. Inline accessor calls changed
that evaluation order and allowed three conditional sites to merge. Named ID
locals retained four sites but introduced stack loads instead of native EAX
return-pointer loads.

LTCG can inline StageTween.cpp's inline SetStageTimer definition across a plain
caller declaration. Its three expansions after memset enlarged this processor.
The ordinary `/GL` StageTimerSet.cpp definition preserves the native calls;
its complete 59-byte support body also matches. Supplying the real RET-only
TraceAnimationLoad additionally restores Acquire's ECX input and makes the
74-byte ending loading worker primary exact. The 105-byte message replacement
helper is primary exact too. See [ending messages](ENDING_SEQUENCE.md#complete-message-processor-replacement-and-async-loading)
for full cold evidence and the open processor/update gaps.

## Ending wrappers retain full bodies while sharing inline loading and update logic

For TH11 v1.00a / VC9 RTM `/O2 /Ob1 /GL`, the ending text update wrapper is a
complete 32-byte owner at 40F480, missed by auto-analysis. Its inline natural
source returns 1 on processor termination, otherwise advances the first timer
and returns 0; the scene update inlines that logic. The registered update/draw
callbacks at 40F1B0/40F1C0 have separate 10/6-byte owners with six CC bytes
between them. Both callbacks and the wrapper are cold primary exact.

A receiver-based loader has a complete 68-byte retained body at 40FB60; the
same inline source supplies the exact 74-byte global callback at 40FB10.
The standalone transition completion at 40FBC0 matches all 27 bytes when its
source captures the ASCII manager pointer before addressing the transition ID.
A direct field reference gives 28 bytes. Inlining the manager form into the
loading bodies instead makes them 67/73 bytes, so those bodies keep a captured
ID reference. All five new owners and the two existing helpers pass complete
strict comparisons against one cold family:
`.analysis/ending-five-owners-seven-strict-20261202.log`.
See [ending wrapper evidence](ENDING_SEQUENCE.md#ending-update-wrappers-and-loading-completion).

The processor remains 22 bytes different. Its five relevant lookup/text/event
support bodies have zero complete diagnostic differences in this context;
member/pointer line helpers and a pointer countdown leave the gap unchanged.
Raw opcode/payload views worsen it. The scene update remains 114/116 bytes
with 48 differences after nested-return, ternary and result-local attempts.

## Explicit ID copying does not recover the positioned factory's missing stack pair

For TH11 v1.00a / VC9 RTM `/O2 /Ob1 /GL`, both positioned factories at
455A70 and 455B10 begin with PUSH ECX and end with POP ECX. The current
153-byte factory candidate lacks that pair and moves EBX/ESI saves below the
entry lock. An explicit `AnimationVmId` copy constructor, defined in the class
as a word copy, leaves its complete member-model body at 151 bytes. This was
tested with all 24 TUs rebuilt against one private header tree, avoiding mixed
value-object definitions. The full cleanup caller also remains 1,202/1,203
bytes with 505 diagnostic differences, exactly as in the member-model control.
The original shared source/return convention remains open.
Evidence: `.analysis/runtime-vm-id-copy-semantics-20261202.log` and
`.analysis/runtime-vm-member-explicit-copy-factory-20261202-full-replay-20261201.json`.

The wide dispatcher family now reproduces `455B10` without an ID-type
change. With `src/MeshEffects.cpp` as primary, the cold build restores the
ECX stack pair and early EBX/ESI saves; all 171 bytes and 14 reviewed fields
pass strict replay (`.analysis/gpt-6.2-sol-dispatch/positioned11-mesh-wide-proof.log`).
The narrow mesh, projectile-clearing and real-parent controls remain at 169
bytes. The sibling direct-position factory `455A70` is 151/153 bytes
in the maintained dispatcher link.

The layer-22 menu transition caller prevents the direct factory's layer
argument from folding to 8. A file-view member then puts the file and hidden
ID in their native stack order. Copying the unadjusted position with
`memcpy` instead of assigning a `CameraVector` restores the layer load before
the flag update. A cold private primary-TU proof now matches all 153 bytes,
including 11 reviewed address fields (`.analysis/gpt-6.2-sol-dispatch/positioned12-direct-wide-proof.log`).
The matching dispatcher context also reproduces the 131-byte `110` case after
address pairing. In that context, using the manager-capturing `Integer`
reader and keeping the raw ID word restores `111`'s full 233-byte interval;
`108` matches all
56 bytes apart from linked addresses. See `positioned12-case111-selected-review.txt`
in the same evidence directory.

The ending processor's 22-byte gap likewise survives explicit default/empty
switch cases and ordinary formatting wrappers. Inlining an indexed formatting
wrapper changes it to 24 differences; the maintained source remains unchanged.
Controls: `.analysis/ending-process-focus17b-20261202.log` and
`.analysis/ending-process-focus18-20261202.log`.

## Motion speed assignment restores the shared dispatcher return

In TH11's VC9 `/GL` dispatcher, clearing the polar bit after the optional
`11C/11E` speed store in C++ makes VC9 emit the clear before the store, in
both native exit blocks. The 195-byte window matches except for the two
speed spill operands (`ESP+48` instead of `ESP+44`) after pairing five
calls, seven branches and four constants. This removes the x87 cleanup at
the common return: `172` again falls through after its 15-byte body, which
matches after pairing its single reader call. See
`.analysis/gpt-6.2-sol-dispatch/tween12-speed-reviewed.txt`. Duplicating the
flag clear in both source branches restores `172` but still hoists one
clear ahead of the speed comparison in `11C/11E`.

In the later `spawn14` trial, an inline indexed integer reader in `100`
changes the dispatcher's stack allocation. It restores the speed spill at
`ESP+44` and completes `11C/11E`, even though `100` itself still differs.
Together with the packet-copy change below, the same build reproduces all
1,601 bytes of `11C/11E`, `119/11B`, `131/132`, `120/122`, `12C/12E` and
`142` after pairing their address fields. It preserves the earlier ranked,
record and positioned-factory windows. The `121/123` and `12D/12F` spill
homes still need work, and the compiler drops the alignment branch at
`1C0` in this layout. See `spawn14-next-adjacent-review.txt`,
`spawn14-next-tween12-speed-review.txt` and `stack14-observations.txt` in
`.analysis/gpt-6.2-sol-dispatch/`.

The `118/11A` world sum also matches its complete 181-byte case window if
it takes a named result from the existing vector-add helper. That source
changes an unrelated load in `191`: the world X loads first and the record
X becomes a register-indirect add. This shortens `191` from 244 to 239
bytes. Retain the applied source until both windows can coexist. The named
sum and five `191` controls are in `motion15-named-chosen-reviewed.txt` and
`record15-world-projection.log` in the same evidence directory.

## Packet position copies isolate two x87 operands in `1AC/1B1`

In TH11's VC9 `/GL` dispatcher, copying a named packet-position sum with
`memcpy` and constructing the sum directly in each arm are two ways to
restore the `1AC/1B1` case to its native 462 bytes and 94 instructions.
After pairing ten calls, four jumps and the threshold constant, only two
literal bytes differ: `FLD` and `FADD` take the local and offset Z operands
in the opposite order. Reversing the C++ addition operands does not change
that lowering. Keeping the copy shared across the packet cases matters;
changing only this case to use the existing record-position helper leaves
more differences. See `.analysis/gpt-6.2-sol-dispatch/packet12-line-reviewed.txt`
and `packet12-common-control.log` in the same directory.

Passing `19D/1B0`'s destination as a named position reference, like
`1AD/1B2`, brings its window to the native 554 bytes. It then has the same
two Z operand differences as `1AC/1B1`. Both windows and the preceding
motion, count, record and animation windows were checked in the same
candidate (`packet16-chosen-reviewed.txt`). Replacing the aggregate sum
with a small vector constructor did not fix the Z order.

Giving `100` and `101` separate request locals has the same effect on
`19D/1B0` in the ranked-reader link, without modifying the packet arms.
It also brings `19C/1AF` to 471 bytes with only four relative X/Y operand
bytes different after 16 fields are paired. The earlier `1AE`, `1B3`,
`1B4`, `191` and positioned factory windows survive. The spawn register
roles do not change. Declaring only one of the requests locally or
value-initializing it does not produce that combination. See
`.analysis/gpt-6.2-sol-dispatch/spawn20-both-local-reviewed.txt`.

## Shared displacement storage and vector interfaces recover the complete bullet field

For TH11 v1.00a / VC9 RTM `/O2 /Ob1 /EHsc /GL`, the registered host callback
at 418290 is now complete 450-byte primary exact, with all eight fields replayed.
It conditionally moves the player along a normalized planar displacement, then
reverses active bullets in state 1 using script 0x22 and clears those within half the
configured diameter. The threshold is an ordered strict comparison after the
squared XY distance is rounded to float.

A separate motion view made VC9 keep an angle-field induction pointer and an
extra EBX counter. Direct bullet speed/polar operations recover the full native
extent. Reusing the displacement vector for both movement and bullet distances
recovers the 0x28 stack frame and leaves four differences; reference-returning
in-place scale plus output-pointer addition recover the remaining x87 stores
and operand order. A value-returning scale gives 466 bytes instead. All 450
bytes, including the three-byte loop alignment, pass scoped cold proof:
`.analysis/secondary-host-bullet-reversal-field-strict-20261202.json`.
See [host bullet effects](SECONDARY_HOST_BULLET_EFFECTS.md) for target review,
source controls and the separately open polar helper.

## The beam callback's rectangle rejects only ordered outside coordinates

For TH11 v1.00a / VC9 RTM, the 921-byte host callback at 418520 clears matching
subtypes after rotating host-minus-bullet displacement. Its native rejection
chain is `x > 295 || y > 8 || x < 0 || y < -8`. Every rejection is ordered, so
unordered coordinates pass the chain. Replacing it with the decompiler's
positive inside-bounds conjunction would reject those coordinates. The native
FNSTSW/TEST/Jcc sequence and all flows are in
`.analysis/secondary-host-bullet-beam-full-span-20261202.txt`.

The complete owner includes a seven-byte loop alignment outside Ghidra's
914-byte body ranges. Its callback table cell is 4A3D80. Source now covers the
endpoint bounds, record-0 emission at remainder 0 or near-player remainders
3/6, temporary projectile scale and subtype-filtered clearing. The current
cold primary body remains 875/921 bytes with 30 resolved fields and 717 byte
differences. Naming only the squared-distance result, rather than its two
components, removes the component spills and recovers the native 0x30 frame.
Temporary locations, native per-branch length/trig stores and the float-184
comparison remain open. Tested math wrappers do not recover those stores;
fp-fast/strict controls give 725/895 bytes. The existing 450-byte
circular/reversal callback remains exact after this change. See
[beam callback](SECONDARY_HOST_BULLET_EFFECTS.md#complete-source-for-the-921-byte-beam-callback)
for complete review, cold proof and failed controls.

## Host bullet conversion owners include their switch tables

For TH11 v1.00a / VC9 RTM, the host callbacks at4189D0 and418D20 own 800 and
1,220 bytes, including two/four five-entry tables after their code. The initial
757/1,139-byte Ghidra bodies omit those tables. All apparent foreign interior
references originate in the tables themselves. Independent decoding covers
all167/234 code instructions and every table destination; the neighboring
33-byte callback starts immediately at418CF0. Keep these full extents for
comparison. Evidence and current natural-source frontiers are in
[host bullet conversion](SECONDARY_HOST_BULLET_EFFECTS.md#complete-radial-and-angular-conversion-callbacks).

The radial test uses host+1620 (meshProgress), a float-rounded squared distance
and an unrounded double radius expression. A named double radius adds an
unwanted aligned frame in VC9. The angular conversion tests ordered outside
rejection, accepting unordered values on its conversion path. The collision sizes
use double(1.2f)/double(1.6f), as confirmed from the target constants.

The neighboring beam's value-class controls do not recover its missing x87
rounding: a length wrapper leaves875/717 differences, vector constructors give
923/794 and a trig coefficient class gives875/721. These controls are private
in `.analysis/secondary-host-bullet-beam-types-20261202.log`; preserve the
875-byte maintained source while investigating the native temporary stores.

## Physical tail and host views recover the bullet relay's scheduling

For TH11 v1.00a / VC9 RTM /GL, the227-byte callback at4188C0 is now primary
exact. Its initial same-sized source differed at two instruction-order pairs.
A concrete host record/scale view recovers the scale load before the final Z
store. A bullet tail view beginning at position-Z (+444), with state/type at
relative6E/4C8, recovers the native pointer base and its initialization before
the loop counter. All227 bytes and four fields then pass cold strict replay;
the450-byte reversal owner remains exact in the changed family. Loop spelling
and position-only cursor controls did not close those differences. See
[relay callback](SECONDARY_HOST_BULLET_EFFECTS.md#exact-227-byte-bullet-relay-callback)
for complete boundaries, source and focused proofs.

## Dynamic sound input and float boundaries close the 800-byte radial owner

For TH11 v1.00a / VC9 RTM /GL, `UpdateSecondaryBulletRadialConversion` at4189D0
now passes cold strict comparison over its full800 bytes and34 fields,
including both switch tables. The original six-support context only called
sound24, so LTCG specialized away the positional sound's integer input. Adding
the existing dynamic sound probe restores its EDI argument, the caller's EDI
host/EBP bullet allocation and separate switch exits, giving796 bytes.

A float-returning inline squared-distance helper restores the native x87
product order and800-byte extent. Capturing type1's collision size before the
flag clear then fixes the remaining float-load and VM-argument scheduling.
Named component floats/vector constructors instead add rounding stores;
ordinary expression commutation leaves the796-byte body unchanged. Full proof,
source and private controls are recorded in
[host conversion](SECONDARY_HOST_BULLET_EFFECTS.md#complete-radial-and-angular-conversion-callbacks).
The angular callback benefits from the same dynamic producer but remains open.

## Complete angular conversion differs only in three stack-slot roles

For TH11 v1.00a / VC9 RTM /GL, the full1,220-byte angular callback at 418D20 now
passes all60 strict fields, including all four switch tables, and differs in
only16 stack-displacement bytes. Explicit double fabs restores the aligned0x10
frame. An unsigned subtype snapshot and unsigned integer classification,
narrowed for its stores/tests, restore native classification. Early collision
snapshots and type28-before-subtype0 assignment restore the flag and argument
register sequences.

At loop ESP, native scalar/host/count slots are14/18/1C; current slots are
1C/14/18. While/do spelling, counter types and named/output/value/predicate
magnitude controls do not change this permutation. Preserve this source while
resolving temporary allocation. The800-byte radial callback remains exact in
its changed16-second cold family. The adjacent21-byte event3 setter is also
exact; the33-byte event2/execute callback remains26 bytes because its second
VM pointer load is eliminated. Full current proofs and boundary reviews are in
[host bullet effects](SECONDARY_HOST_BULLET_EFFECTS.md#complete-radial-and-angular-conversion-callbacks).

## Three marked-host actions occupy the apparent circular-field gap

For TH11 v1.00a / VC9 RTM /GL, the interval after the284-byte owner at418050
contains three distinct callbacks:418170/132,418200/54 and418240/67. They share
the master list and host marker0x400, respectively applying wrapped99999 damage,
writing1 to parameter+128 and replacing0x400 with0x100. The damage path preserves
the scaled-counter baseline formula and signed division by7. Callback cells
4A3D6C/70/74 and the separating CC bytes establish their individual extents;
the67-byte body owns four loop-alignment bytes. All three natural sources pass
complete cold strict replay with one DIR32 each. See
[marked-host actions](SECONDARY_HOST_BULLET_EFFECTS.md#exact-marked-host-master-list-actions).

The1,220-byte angular frontier's remaining16 stack-displacement bytes are also
unchanged by typed parameter-pointer/reference views, including entry-hoisted
forms. Evidence: `.analysis/secondary-host-bullet-angular-parameter-views-20261202.log`.

## Circular host sampling uses a private oriented-collision interface

For TH11 v1.00a / VC9 RTM /GL, complete sources now cover the348-byte arc-damage
callback at417EF0,284-byte arc-collision callback at418050 and680-byte oriented
collision helper at432520. The last takes its point in EAX and three float stack
arguments, with seven RET12 paths. Including its real ordinary-stdcall body
restores this interface in the caller. The VM lookup also needs a dynamic
renderer producer to preserve its observed EDX renderer input.

The284-byte caller owns three alignment bytes omitted by the sparse Ghidra body.
Its complete cold contribution now passes all 12 strict fields and leaves17 byte
differences in stack displacements and Y-add operand order. The680-byte helper
uses ordered outer rejection for both axes; Ghidra's positive final outer-Y
predicate changes unordered behavior. Both arc callbacks leave the polar
position's Z uninitialized because the helper only fills XY. The348-byte path
uses31 samples and nonlinear damage caps; the284-byte path uses32 samples and
counter-dependent rectangle height. Full scopes, controls and current cold
proofs are in
[circular sampling](SECONDARY_HOST_BULLET_EFFECTS.md#complete-circular-sampling-and-oriented-collision-source).

## A collision-size pair recovers the arc caller's scalar slots (2026-12-02)

For Japanese TH11 v1.00a's284-byte arc-collision callback at418050 under VC9 RTM
`/O2 /Ob1 /EHsc /GL`, represent the collision extent as `{height, 12.0f}` rather
than a scalar height. VC9 retains the full eight-byte pair even though the fixed
width becomes an immediate argument. This restores all 11 stack-displacement
bytes, leaving six Y-add operand-order bytes with all 12 fields strictly replayed.
The complete348/680-byte neighbors retain their previous codegen.

Read-only C2 tracing shows position, extent, next-angle and angle at offsets
-12/-20/-24/-28. The earlier scalar-height frame placed these at -12/-20/-16/-24
and left its four-byte hole at the bottom. The small function skips the color
sort at C2 RVA 108F07 and reaches 108F0C directly; allocations follow reverse
creation order. Do not apply weight-ratio explanations until the sort actually
runs. Both debugger and ordinary controls have identical 8,982-byte text.
Evidence and rejected sum/precision controls are in
[circular sampling](SECONDARY_HOST_BULLET_EFFECTS.md#complete-circular-sampling-and-oriented-collision-source).

## Angular conversion also bypasses weighted stack-color sorting (2026-12-02)

For TH11 v1.00a's complete 1,220-byte owner at 418D20 under VC9 RTM /GL, the
read-only C2 trace shows three four-byte colors: host pointer, loop count and
six shared floating temporaries. The sort call is skipped. Reverse creation
order gives shared/count/host offsets -4/-8/-12, while native needs
count/host/shared at -4/-8/-12. A natural member-function entry and address-taken
member callback leave the same 16 differences. The debugger/ordinary links
have identical 5,254-byte text. This narrows the next investigation to stack-home
creation rather than color weights or a free-function/member spelling change.
Trace and rejected controls are linked from
[bullet effects](SECONDARY_HOST_BULLET_EFFECTS.md#complete-circular-sampling-and-oriented-collision-source).

The related 680-byte collision helper has 12-byte spacing between its XY
displacement, scaled-size and bounds slots. Three-component source temporaries
recover its `0x34` allocation but do not recover dynamic alignment or the native
FP rounding/lifetimes. Keep that as a source-shape clue; those controls are not
adopted into the current frontier.

## Replay input playback closes as a complete 345-byte owner (2026-12-02)

For Japanese TH11 v1.00a under VC9 RTM `/O2 /Ob1 /EHsc /GL`, the existing replay
stage-link layout is sufficient for exact playback at436190. The +4/+0C/+10/+14
link fields are the key cursor, sample cursor, stage-header pointer and current
stage frame. The three input masks are unsigned16 words; the frame limit at
header+4 is signed. The source retains fresh stage/cursor loads after the
continue sentinel and each input store, plus the byte-only write at state+1C8.

The actual ten-byte fastcall chain callback at436D30 calls a normal stdcall
source body; VC9 naturally assigns its long-lived receiver to ESI and moves the
save/restore into the callback. The first complete candidate reproduces all
345/10 bytes. Canonical cold replay verifies all13/1 fields with zero differences.
Full boundaries, references, inputs and reports are linked from
[replay input](REPLAY_INPUT_RECORDING.md#exact-complete-playback-and-its-chain-callback-2026-12-02).

## Replay recording is one constant-materialization choice from its full shape

For Japanese TH11 v1.00a at 435FE0 under VC9 RTM /GL, the actual fastcall chain
callback and real writer restore the private EAX recorder and EBX/EDI append
interfaces. Keeping the input repeater in its established normal-COFF producer
also preserves the native call. The complete 417-byte target now has a 418-byte
candidate with all 23 fields diagnostically resolved. Native loads the first
hold count into ECX; source shares constant 5 across the two `<5` comparisons.
This adds one byte and shifts the otherwise matching suffix, including the
already-correct inline x87 byte conversion. Snapshots/getters/predicate/condition
controls retain this gap; `/Os` introduces `__ftol2` and is unsuitable. Current
cold producer and full diagnostic are linked from
[the recording frontier](REPLAY_INPUT_RECORDING.md#current-complete-recording-frontier-2026-12-02).

## Recorder constant sharing is introduced in Globregs (2026-12-02)

A read-only trace of pinned VC9 RTM `c2.dll` shows both hold-limit constants
passing through `GrgRewriteImmedAsReg` at RVA 0x74530, called from `Globregs`.
The two distinct constant operands have value 5 and identical type flags; both
rewrites return operands referring to the same temporary symbol. The unwanted
shared register therefore exists before final instruction scheduling. Inspect
immediate-register eligibility and cost decisions in this phase rather than
changing local variable names or the final encoder.

The traced and ordinary links reproduce all 3,209 text bytes identically.
Evidence: `.analysis/compiler-vc9/replay-recording-immediate-20261202d.txt` and
`.analysis/compiler-vc9/replay-recording-immediate-run-20261202d.log`. The trace
only reads compiler state; it does not change IR, flags, weights or decisions.

## Dialogue startup retains timer construction and ID-result lifetimes

For Japanese TH11 v1.00a / VC9 RTM `/O2 /Ob1 /EHsc /GL`, the 697-byte constructor
at 41CFE0 initializes the existing 0xAC dialogue layout. The real three timer
members clear their flags before the body memsets the whole object. Preserve
this C++ lifetime order rather than replacing it with a plain reset function.
The caller confirms a script stack argument, EDI receiver and returned this.

An ID-reference lookup recovers native argument registers and reduces the full
697-byte diagnostic from 588 to 334 differences. Read-only C2 tracing shows the
first/third VM results sharing the script argument home, while the second/fourth
need a separate four-byte slot; three returned vectors share twelve bytes.
Native puts all four ID results in the script home. Scoped initialized IDs and
word-returning factory wrappers worsen the owner to 711 bytes; vector constructor
and const-return controls retain 334 differences. Source, full field review,
cold evidence and next caller work are in
[dialogue initialization](SECONDARY_DIALOGUE.md#complete-dialogue-constructor-2026-12-02).

## VM lookup can reuse EDX without a different interface

The cold `ProcessRuntimeHintRecords` and `MenuPrimary` links push the VM ID
from EDX before loading the renderer into EDX, matching the native order
missing from `RunSecondaryDialogue`'s first plain line. The hint path also
keeps the slot address for the failed-lookup clear, just like the dialogue
path. Its source uses a typed ID reference and the ordinary
`FindAnimationVmById(g_RenderBatch, id)` call. Native uses this schedule
for both an indexed hint slot and a fixed menu slot. A different callee ABI
or a different argument order is not needed; compare the caller's ID and
slot lifetimes. Evidence:
`.analysis/dialogue-next/{vm-lookup-late-renderer-native-goal71,late-renderer-exact-hint-and-menu-goal71}.log`.

## Dialogue allocation order and cleanup are now explicit (2026-12-02)

For Japanese TH11 v1.00a / VC9 RTM /GL, startup at 41D2A0 destroys/frees the old
HUD dialogue, allocates 0xAC bytes, then reads the script table and constructs the
replacement. Keep the script lookup inside `new`; capturing its base earlier
moves a native post-allocation read before the allocation. A direct progress
comparison avoids the SETNE/TEST introduced by a boolean snapshot. An address-
returning producer preserves the stack index/RET4 contract; a call-only producer
lets LTCG specialize it into EBX. The complete current frontier is 188/181 bytes.

The 125-byte 412880 helper captures next before optional VM creation, applies the
A0/C0400 exclusion with 100 override, sets 200000 through the live flag word and
advances the captured master timer at+50. Its source has 121 bytes. The real
caller/callee graph leaves the 697-byte constructor's 334 differences unchanged,
while the existing 101-byte destroy body remains byte-identical as support.
The source, complete native fields and scoped cold evidence are linked from
[dialogue lifetime](SECONDARY_DIALOGUE.md#complete-replacement-and-actor-cleanup-paths-2026-12-02).


## Actor global-reference readers and random-state specialization (2026-12-02)

The VC9 RTM `/GL` actor float reader at4174B0 is exact over1,272 bytes and117
fields, including69 table cells. Its integer peer's reviewed extent is1,204,
not the initial927-byte Ghidra code span. Both use native ECX/stack thiscall
and RET4; slots494078/494080 select the integer/float methods.

A context containing only global-state random calls lets LTCG specialize the
random helpers and removes their ESI input setup. Including the existing
independent argument reader restores the real convention and complete float
match. Native float difficulty predicates compare converted floats; unsigned
flag conversion preserves FILD and 2^32 correction even when the high-bit path
is unreachable. Integer source remains1,188/1,204: ECX allocation permits a
world-X/first-actor tail merge absent in native, and master loads rotate registers
differently. Numeric case order worsens the result. Full observations, failed
control and cold/strict references: [secondary globals](SECONDARY_GLOBALS.md).


The paired destination methods are now complete primary exact as well:
4173A0/270 bytes/21 fields and4179B0/278/19, including both dispatch and selector
data. Their physical script-variable view fills state124..153 with four integers
and eight floats; the remote float path exposes only its first four floats.
Local grouping and typed master counter/actor fields do not change the integer
reader's tail merge. [Cold/strict proofs and controls](SECONDARY_GLOBALS.md#exact-destination-methods).


## Dialogue clear marks pause player animations (2026-12-02)

The existing `MarkSecondaryDialoguePlayerClear` declaration denotes41A0F0,
now complete linked exact over287 bytes/all2 fields. Native opcode21 calls it
at41EB1C immediately after the preparation call41F2B0. It sets player flags8,
signals event3 to both IDs in eight E4-byte emitter records and their bound
children when marker018 is null, then clears8BC8. The renderer and player are
captured once; missing IDs are not cleared. Its eleven internal alignment bytes
belong to the complete98-instruction owner. The existing event2/flags-clear
reset42F580 is a separate286-byte owner. [Full cold/strict evidence and role](SECONDARY_PLAYER_ANIMATION_RESET.md#exact-dialogue-side-animation-pause-2026-12-02).


## The last portrait binder puts the master operand four bytes late

In the cold 6,980-byte dialogue link with the shared clear event, 26 of the
27 displaced fields are in opcode 14. Stages 1–6 already span their native
widths. Their 14 displaced fields are all `g_SecondaryMaster` loads in the
last bind of a portrait triplet: VC9 packs the sprite argument before that
load instead of after it. Stage 7 accounts for the other 12 portrait site
shifts. Outside opcode 14, only the first ordinary line's renderer operand
moves, from `+0x333` to `+0x32F`. Compare the third bind's file capture before
tuning the earlier bind registers. Evidence:
`.analysis/dialogue-next/{portrait-field-site-audit-goal69,clear-event-nonportrait-shift-goal69}.log`.

## Line-laser commands have ordered float gates and owned selector data (2026-12-02)

The complete TH11 line-laser slot0 at425370 owns1,236 bytes:1,197 code,
three alignment, five pointer cells and16 selector bytes. The18-record command
array begins at46C, uses24-byte records and retains integer/float argument views.
Native x87 status tests distinguish source predicates: tag100 uses requested
speed >=0 (signed zero included), falling back for negative/NaN;10/20/40 use
requested speed >-999.0 and fall back on NaN. Their argument0 transfer into124
is an x87 float copy. The helper4288B0 writes XY only.

A command-tag reference restores the direct ECX prefix; direct pattern fields
and per-case index updates restore the larger block structure. The complete
current VC9 /GL source remains1,220/1,236,27 diagnostic fields/1,007 differences;
constant-one sharing, integer registers, tail merges and selected float stores
remain open. All43 existing exact consumers of the added override declaration
pass five scoped cold contexts. [Full native review, controls and receipts](LASER.md#complete-line-command-processor-2026-12-02).

## Real VM callee and visible caller recover laser initialization frames (2026-12-02)

VC9 RTM21022 `/GL` laser initialization needs the real animation interpreter
and a visible direct caller to recover its aligned frame and saved pointers.
Linking only the VM reset/bind functions leaves line initialization at 618
bytes against 636. Real interpreter support without a line caller still leaves
that gap; adding the caller recovers the frame. Keep the interpreter's established
`/Oy- /Ob2 /GL` profile and its normal-COFF primitive supports.

With that context, ordinary source order closes the remaining line differences.
Declare the second script/file before its VM pointer. Assign the positive and
fallback `unknown064` values in explicit branches; a float ternary introduces
an extra store/reload. Copy position before assigning `unknown058` to let its
first float-rounding temporary reuse stack `+0x14` rather than `+0x10`.
The complete 636-byte public primary owner and all 16 fields are exact:
`.analysis/laser-line-initialize-final-strict-20261202aw.json`.

The same real callee restores the first 340 bytes of the 455-byte infinite
initializer; its remaining zero-register and tail-scheduling gap is separate.
See [laser initialization](LASER.md#infinite-initialization-and-the-shared-vm-call-context-2026-12-02).

## Infinite laser ownership and scalar helpers close its full Update (2026-12-02)

The infinite laser Update is 920 bytes, including its four-entry dispatch table;
the initial 903-byte Ghidra body excludes that table. All four table references
are owned by this function. The full owner and all 36 fields are exact under
VC9 RTM21022 `/O2 /Ob1 /GL`:
`.analysis/laser-infinite-update-final-strict-20261202bp.json`.

Real VM interpreter/factory definitions and generic positioned-VM/sound callers
restore the frame and retain native variable-parameter ABIs. Inline position
helpers preserve the target state-load schedule and Z operand order. A double
collision-width temporary avoids an early float spill. For final VM scaling,
reference parameters and a double ratio let the dirty-bit store precede the
component store without an extra float round trip. Direct embedded-VM sprite
reads recover the remaining load schedule and base register. The complete
source is [LaserInfiniteUpdate.cpp](../src/LaserInfiniteUpdate.cpp).

The wide-beam collision formula divides `(16+width)` by 3, and its graze-value
array starts 20 bytes beyond the line array. Its four phase durations produce
intentional growth-to-active-to-fade fallthroughs. Keep these target findings
when carrying the compiler-context lessons to other owners. The line Update
closure below applies them with its own scalar/alias requirements. See [complete infinite lasers](LASER.md#complete-infinite-laser-update-and-draw-2026-12-02).

## Real call context and scalar references close line-laser Update (2026-12-02)

The complete line Update at `0x425CC0` is exact over 1,175 bytes and all 34
fields: `.analysis/laser-line-update-final-strict-20261202by.json`. Real VM
interpreter/factory support and generic factory/sound callers recover the native
frame and retain variable-parameter interfaces. Earlier scalar controls in an
incomplete call graph do not predict this family's code generation.

Direct scale factors, ordered growth/clipping expressions and a double collision
half-width recover most of the body. An output-reference vector sum restores
collision X load order. A scalar reference add for movement Z closes the last
six math bytes; reversing a plain expression or returning a double sum does not.
For VM X scale, compute the double ratio and mark the embedded VM dirty before
binding its cached pointer, which keeps LEA after the flag store. The Y scale
uses a reference helper and direct embedded sprite read. These source forms
preserve the full native body without changing shared headers.

See [line Update](LASER.md#complete-line-update-2026-12-02) for complete target
reviews and useful failed controls. Its known shared-source consumer is the
collision frontier; recheck that family when editing this body.

## Waiting-laser steering exposes a pure collision sibling (2026-12-02)

The registered callback `0x428610` now matches its full 390-byte primary owner
and all 11 fields: `.analysis/laser-waiting-aim-ordered-accumulation-final-strict-20261202ea.json`.
It updates kind-1/state-3 lasers through the manager cursor, subtracting object
field `+0x134` from the stored target angle. Geometric hit 1 or the final 60
warmup frames enables the red warning tint; otherwise it clears word `+0x644`
and steers toward the target. The smaller-than-pi/64 test uses float-rounded
constants widened to double and scales larger or unordered differences by 0.1.

Keep the returned difference float, and select the double advance after its
absolute-value comparison. Early double binding adds a redundant `FXCH` and
widens the warning jump, producing 396 bytes; replacing the difference itself
with double removes a required round trip and gives 388. Reference helpers
preserve normalized-angle field stores and subsequent reloads. A normal-COFF
caller retains the observed ECX callback interface without changing the `/GL`
primary owner.

Its geometric helper at `0x4322F0` is a distinct 555-byte function without the
HUD/vulnerability/transition tail of `0x432070`. Its complete source currently
emits 555 bytes with all five fields replayed and 27 differences confined to
the rotation; the final 152 instructions agree. Separate scale outputs and
actual-stage boundary vectors recover the native stack-slot lifetimes. After
storing X, a `Y*cos; += X*sin` double accumulator narrows the former 30-byte
gap to 27. The widened relative Y still loads too early; resolve that load and
X rotation scheduling next. [Target reviews, controls and current proofs](LASER.md#waiting-infinite-laser-aim-callback-and-geometric-sibling-2026-12-02).

## Laser radius queries preserve product order through accumulation (2026-12-02)

The slot-9 line/infinite queries at `0x426FD0`/`0x4284F0` are complete exact
278-byte owners with three replayed fields each. They use radius-expanded
local point bounds, return 0 or 2, and have no damage-state side effects.
Double-radius vector helpers narrowed before arithmetic recover the aligned
36-byte frame and float comparisons. After storing rotated X, a double
`X*sin` product followed by `+= Y*cos` and a final float store preserves the
native x87 multiplication order. A single sum, reversed sum and reference
helpers leave four operand bytes different. This offers a concrete control
for other rotated-vector frontiers, rather than another expression spelling
change. [Target reviews, controls and strict cold proofs](LASER.md#complete-slot-9-radius-queries-2026-12-02).

## Laser clearing counts samples independently of emitted effects (2026-12-02)

The complete 469-byte line and 626-byte infinite slot-5 clear methods sample
from distance 8 in steps of 16 and return the sample count. Infinite samples
outside the 16-unit expanded viewport still count; only their effects are
suppressed. Line samples always create the positioned animation. Both optional
drop paths use a separate 32-unit viewport expansion. Protected early returns
preserve state, while every other exit sets state 1, including zero samples.
The second input is an integer despite Ghidra's float hypothesis.

Under VC9 RTM `/O2 /Ob1 /GL`, a value-returning initial vector sum and coordinate
self-add recover the native frame, temporary copies and loop alignment. The
line's complete 469-byte contribution replays all 16 fields, leaving only 14
bytes at the drop allocator's register setup. Scalar reference accumulation
for all three point coordinates restores the infinite cleanup blocks after its epilogues: the candidate now has all 626
bytes, 20 resolved fields and 18 differences. A Y-only helper does not recover
that layout. Its remaining differences cover drop-call setup and two Y-add
operand bytes; the angle constant field remains one byte off its native slot.
Keep the six-byte alignment LEA in the line extent. [Target reviews, complete comparisons and useful failed controls](LASER.md#complete-slot-5-clearing-source-2026-12-02).

## Ending processor register gaps survive value/reference wrappers (2026-12-02)

The 1,648-byte processor at `0x40F4A0` still replays all 91 fields with 22 byte
differences in the first-line, color/index and case-5 register choices. Value-ID,
renderer-member, VM output-reference and wait-input-reference controls each
retain those metrics; primary `/Ob2` does too. These are bounded failures, so
the maintained source/profile stays unchanged. [Current strict comparison and controls](ENDING_SEQUENCE.md#complete-message-processor-replacement-and-async-loading).

## Ordered item clamps preserve unordered coordinates (2026-12-02)

The original 851-byte drop allocator at `0x424230` keeps NaN X coordinates.
Its lower `TEST AH,1; JNE` and upper `TEST AH,0x41; JP` skip both stores on
unordered comparisons. The old negated-greater source instead compiled a
`TEST AH,5` path that wrote -192. Inclusive ordered `<=` / `>=` conditions
recover the native comparison sequence. This is a source behavior correction,
not just a register-selection experiment.

Capturing the animation file before each reset and storing the wrapping
history increment before reading its signed count also recover native
address-field occurrences and lifetimes. The complete target includes its
three-byte alignment, two-entry table and eleven selector bytes.
[Native/compiler excerpts and bounded controls](SECONDARY_PLAYER_CONTROLLER.md#drop-allocator-ordered-clamps-and-file-lifetime-2026-12-02).

## A VM field reference closes circular damage sampling (2026-12-02)

For TH11 `0x417EF0` under pinned VC9 RTM `/O2 /Ob1 /GL`, binding the VM arc
span to a local `float&` before its double-to-float assignment restores the
direct field store and reloads. The complete contribution shrinks from 362 to
348 bytes and all 12 address fields replay with zero differences. The changed
expression also recovers loop alignment and Y-add operand order later in the
same owner. A returned-reference store helper works too; void reference or
pointer stores and a reference getter retain the old shape. The sibling
collision sampler still has six Y-add operand differences.
[Cold strict proof and useful controls](SECONDARY_HOST_BULLET_EFFECTS.md#complete-circular-sampling-and-oriented-collision-source).

## Rectangle laser clearing keeps unordered coordinates (2026-12-02)

TH11 line slot 6 at `0x426230` uses ordered outside rejection for its rectangle
samples. Ghidra's positive containment gates reject NaN and change this path.
Sampling includes equality at both length gates, while whole-beam clearing
uses strict gates. Hits are masked at 16-unit intervals; partial clearing
keeps the first surviving run in the original laser and constructs later
runs longer than 24 from copied line parameters. The leading trim's
`!(length > 24)` exit also includes unordered values; the later short-run
test is ordered `< 24`. [Full target review, source and current codegen gap](LASER.md#complete-line-rectangle-clearing-and-splitting-source-2026-12-02).

## Field inventories expose specialized drop callers (2026-12-02)

In the pinned VC9 `/GL` rectangle-clearing context, one fixed drop-manager
caller removes the manager argument and its native DIR32 load. The existing
generic callee probe restores that field. A laser-manager local retained across
fragment processing and refreshed after child initialization restores the
other missing occurrence, giving all 27 reviewed fields. Full byte equality
is still open. A read-only C2 trace locates the 16-byte frame excess in two
aggregate temporary regions; ordinary and debugger links have identical text.
[Source lifetime evidence, trace and failed controls](LASER.md#complete-line-rectangle-clearing-and-splitting-source-2026-12-02).

## Explicit vector outputs narrow the rectangle frame (2026-12-02)

For the TH11 `0x426230` VC9 `/GL` owner, by-value vector results create two
12-byte temporary groups with eight-byte allocation gaps. Output-pointer
sum/scale helpers and named copy vectors remove those gaps: the observed C2
local endpoint moves from -864 to -848. The emitted frame shrinks by eight
bytes to `354h`, leaving eight above native. All 27 fields remain resolved in
the complete 1,445-byte candidate; byte equality is still open. Direct child
outputs lose copy instructions, while point reuse and returned pointers do
not improve the copy-preserving form. [Trace, cold proof and controls](LASER.md#complete-line-rectangle-clearing-and-splitting-source-2026-12-02).

## Scene cleanup frees the saved allocation (2026-12-02)

TH11 `0x429830` resets title/menu thread state, then destroys and frees five
scene owners. Each destructor may clear its published singleton; the following
scalar `operator delete` still receives the pointer captured before that cleanup. The
game pointer is captured before the thread-state store. Natural explicit
lifetimes reproduce the full call sequence in a 139-byte VC9 `/GL` owner;
native is 141 bytes, with EBX saved at entry and an extra scratch stack word.
Its 16 fields are resolved, but that register-save layout remains nonexact.
[Target review and bounded compiler controls](RUNTIME_APPLICATION.md#complete-scene-owner-release-source-2026-12-02).

## A verified viewport body restores caller register knowledge (2026-12-02)

For the VC9 `/GL` rectangle-clearing context, importing `0x428850`'s real
source exposes its preserved ECX input. The complete support body still
replays to all 93 native bytes/four fields, and an additional normal caller
with dynamic extents leaves the result unchanged. This callee knowledge is
retained even though the complete rectangle owner remains nonexact. The
nominal kind-first fastcall experiment also confirms that LTCG can choose a
different private register permutation. [Complete evidence and controls](LASER.md#complete-line-rectangle-clearing-and-splitting-source-2026-12-02).

## Radius laser clearing rejects only ordered greater distances (2026-12-02)

TH11 line slot 7 at `0x4267E0` stores both the radius square and sampled squared
XY distance to float, then rejects only ordered greater-than. The native x87
`TEST AH,5`/`JNP` sequence retains unordered hits; Ghidra's `<=` expression
would remove them. Effect bits 1 and 2 independently control kind-8 drops and
reverse-angle retaliation projectiles within a 32-unit expanded viewport.
Animation creation and hit counting occur outside those visibility gates.
The complete 1,540-byte owner now has natural source and all 40 fields resolved,
while its frame, exits and private call registers remain nonexact.
[Full boundary, cold comparison and useful controls](LASER.md#complete-line-radius-clearing-and-splitting-source-2026-12-02).

## Private call registers extend a laser hit counter's lifetime (2026-12-02)

In TH11 radius clearing `0x4267E0`, native keeps its hit count in EBX through
sampling and reuses the distance stack word only after the loop. The current
VC9 `/GL` projectile callee consumes EBX for its owner, forcing a live hit-count
spill while distance is still needed. A read-only C2 trace also shows a
four-byte gap at the initial-vector color; ordinary/debugger text is identical.
A coherent member-function callee does not change those private registers.
The real RNG body restores ESI at its calls and independently matches all
153 bytes/eight fields, although the parent remains nonexact.
[Trace and complete parent evidence](LASER.md#radius-frame-trace-and-the-real-rng-boundary).

## Projectile angle sentinels use nested index gates (2026-12-02)

TH11 `0x433F90` first tests angle against 1000, then tests the signed emitter
index. Index zero goes directly to ordinary normalization. Only the lower-angle
path tests 995, so it needs no second upper-bound comparison. Keeping the index
test inside the high-angle arm reproduces that control flow in natural VC9
`/GL` source and preserves the unordered fallback. In the complete primary
family, the bounded control removes 17 bytes while retaining all 26 address
fields; owner/descriptor registers and frame layout remain open.
[Full target review and comparison](SECONDARY_PATTERN.md#complete-spawn-primary-frontier-2026-12-02).

## A consumed stack argument supplies the projectile RNG scratch word (2026-12-02)

For the pinned VC9 `/GL` projectile-spawn candidate, the descriptor arrives at
entry ESP+4 and is copied to EBP. After twelve bytes of locals and three saved
registers, each RNG result is written to ESP+1Ch: the same consumed argument
word. Native receives the descriptor in EAX, saves four registers and uses a
separate scratch word in its sixteen-byte local frame. This explains the
candidate's four-byte frame reduction as an argument-lifetime consequence.
Its owner must also survive RNG's ESI input; native reloads the stack owner,
while the candidate keeps it in EBX. Preserve these actual data lifetimes
when investigating the private interface.
Evidence: `.analysis/secondary-projectile-spawn-argument-slot-review-20261202ht.txt`
and the [complete native review](SECONDARY_PATTERN.md#complete-spawn-primary-frontier-2026-12-02).

## Traversal-state storage isolates the angular host spill (2026-12-02)

For the pinned VC9 `/GL` angular converter at `0x418D20`, a host/counter record
moves the counter and floating temporaries into their native slots, leaving
only two host-spill displacement bytes in the full 1,220-byte owner. C2 retains
the eight-byte record for its counter, propagates the host member to the input
parameter, and allocates that parameter separately at -16. This control stays
private. References, constructors, debug records and a void-context callback
preserve the two-byte gap. [Compiler trace and controls](SECONDARY_HOST_BULLET_EFFECTS.md#angular-host-spill-isolated-by-a-traversal-state-control-2026-12-02).

The exact fix is simpler: one float serves both the rounded angular-distance
results and the per-branch collision-size snapshots. Naming only the magnitude
did not work. Sharing the float across all six disjoint lifetimes restores
all three scalar/host/count stack slots and leaves the traversal unchanged.
[Full cold proof](SECONDARY_HOST_BULLET_EFFECTS.md#exact-angular-conversion-through-one-float-workspace-2026-12-04).

## Both branch stores recover the progress setter's flags (2026-12-02)

For TH11 `0x419790` under pinned VC9 RTM `/GL`, putting the progress assignment
in both source branches produces the native CMP, unconditional MOV, JZ,
conditional counter reset and RET. A bool snapshot instead emits SETNE/TEST;
an integer previous-value snapshot needs a separate load. The complete
sixteen-byte primary owner now passes strict replay with zero differences.
The actual caller identifies the shared game-state receiver and progress/counter
members, while the source keeps the original class identity unknown.
[Cold proof, boundary review and failed forms](SECONDARY_DIALOGUE.md#complete-game-state-progress-setter-2026-12-02).

## An independent tail caller preserves VC9 leaf stack alignment (2026-12-03)

In the TH11 VC9 `/GL` geometry family, a combined caller lets the compiler
remove the helpers' eight-byte stack-alignment guards. Their mathematical
instructions still agree, but complete extents shrink. Independent exported
tail callers with dynamic inputs retain an unknown incoming stack boundary,
restoring all 52/31/32/26 native bytes across distance, two atan2 wrappers and
absolute value. All three call fields replay and every owner passes cold strict
acceptance. An additional absolute-function address root is unnecessary.
This is useful context evidence when a caller change removes another helper's
alignment guard. [Complete proofs and bounded controls](SECONDARY_PAIR_MATH.md#four-complete-aligned-geometry-leaves-2026-12-03).

The actual global-reader family distinguishes local alignment from caller
alignment: tail callers alone retain its older 38-byte distance and 20-byte
velocity-angle bodies. Eight-byte alignment on the consumed float-rounding
locals restores all 52/32 native bytes without adding a caller. The complete
1,272-byte float reader stays exact and the integer frontier is unchanged.
[Reader-context comparisons and cold proof](SECONDARY_GLOBALS.md).

For the 639-byte laser/player collision owner at `432070`, an independent
forwarding tail caller likewise restores the aligned 52-byte frame. Applying
the pure overlap sibling's distinct scale outputs and inner boundary objects
then reduces the complete mismatch from 627 positions to 147, with all seven
fields resolved. The remaining two-byte size gap comes from the actual damage
transition's private EDI input replacing native EAX; a separate tail caller for
that transition leaves its convention unchanged. The rotation also retains the
sibling's early relative-Y load. Both existing exact laser Update consumers
remain exact after related cold replay.
[Complete diagnostic and next gaps](LASER.md#restored-collision-boundary-and-shared-vector-lifetimes-2026-12-03).

## The timing display keeps a double formatting bias (2026-12-03)

TH11 `419EA0` displays the float FPS member at `34` using `%2.1ffps` and a
double `+0.05` bias. Its first color threshold is double 30, while the second
is float 40; unordered values select white. Natural C++ with those precisions,
the actual ASCII formatting body and an independent forwarding boundary
matches all 168 bytes and ten fields after cold VC9 RTM `/GL` compilation.
The singleton must be reloaded before restoring white after the formatter.
The adjacent timing factory allocates `8C` bytes and its registration installs
the display adapter at priority 59. Their natural source now also matches the
complete 90-byte factory, 86-byte registration and seven-byte adapter, including
all ten fields in one cold VC9 `/GL` family. Reusing the existing destructor
prefix as the base of the full physical allocation preserves normal construction
and deletion. Registration receives its owner in EDI; the callback bridges ECX
to the display's private EAX input. Explicit Ghidra span review recovers that
registered entry despite its missing auto-analysis function.
[Complete target review and exact proof](RUNTIME_PRESENT.md#complete-frame-rate-display-2026-12-03).

## Infinite rectangle cuts produce line fragments (2026-12-03)

TH11's 1,226-byte infinite-laser slot 6 at `427730` truncates its current length
to zero when leading samples are hit; otherwise it retains the first unhit run.
Every later retained run becomes a fresh line-laser request, even a single
16-unit sample. The 24-unit line-split threshold does not apply. Its position,
state and clearing flag stay unchanged. Fragment width comes from current width,
and the line request's `18` word receives infinite length cap minus the first
sample distance. Both animation and optional drops have separate viewport checks.
The complete VC9 `/GL` source remains a 1,212-byte frontier with 26 resolved
fields and 1,000 differences; a common return restores the single GS exit and
native `340h` frame. [Full native review and cold comparison](LASER.md#complete-infinite-rectangle-clearing-and-splitting-source-2026-12-03).

## The random-angle wrapper needs float unsigned conversion (2026-12-03)

For TH11 `419BD0`, converting the RNG sample to float selects the native dword
`2^32` correction before double `2^-31` scaling. A direct double conversion
changes only that correction's memory operand and leaves three byte differences.
The centered unit and final pi-scaled angle each have an explicit float
store/reload. With the actual shared RNG body and independent state probe, the
complete 63-byte owner and all six fields now pass cold VC9 RTM `/GL` replay.
The existing interpreter declaration and four original opcode-124/125 calls
identify the helper without a new ABI declaration.
[Native review and strict proof](SECONDARY_PAIR_MATH.md#complete-interpreter-random-angle-helper-2026-12-03).

## Preserve the VC9 string call in temporary-font construction (2026-12-04)

In the temporary-font family, a by-value factory reproduced the draw caller
but generated a 268-byte defaults body instead of the native 111 bytes.
Constructing in place removes the extra return path. With no independent
string instantiation, VC9 specializes the assignment to the Gothic face and
its fixed length; providing a normal-COFF instantiation alone instead lets
VC9 inline the library body. An `extern template` declaration together with
that instantiation preserves the original direct call with both arguments.
An unqualified local pointer to the same member also reproduced the call in
a private control, but the explicit instantiation records the real boundary
more clearly. [Exact proof](OUTLINED_TEXT.md#exact-temporary-font-constructor-and-drawing-wrapper).

## The floating-point model can differ per function (2026-12-22)

`BuildRotatedAnimationVmQuad` (`0x4503D0`, 571 bytes) sits in a `/fp:fast`
unit, but its x87 operation order only appears under precise semantics. Under
`/fp:fast` the best candidate was 506 bytes with 432 differing bytes; wrapping
the one function in `#pragma float_control(precise, on, push)` gave 573 bytes
and 131 differences, and the remaining gap was source form. The match needs:

- `float sine, cosine;` filled by inline `fld; fsincos; fstp cosine; fstp sine`
  (the sincos macro form ZUN uses), not the `sin`/`cos` intrinsics;
- corner offsets in two local arrays with chained assignments
  (`localX[0] = localX[2] = ...`), which keeps the `fst`/`fstp` sharing;
- `sine * localX[1] + cosine * localY[1]` in the second corner only; the other
  corners add the cosine product first;
- `first->z = second->z = third->z = fourth->z = z;`.

When a whole floating-point body is reordered relative to the target, flip the
model for that function before rewriting expressions.

`BuildBillboardAnimationVmQuad` (`0x450700`, 976 bytes) uses the same shapes.
It performs the FSINCOS twice, at entry and again before the flag switches, and
copies `screenCenter.x/y` to two locals after storing the four depths. The
candidate has the full native instruction sequence; 78 bytes differ in stack
slot assignment. `/fp:fast` is wrong for it (879 bytes), and `/Ob2`, `/GS-`
and `/Oy-` change nothing.

## A frontier's link context decides aliasing and callee conventions (2026-12-23)

`UpdateSecondaryHud` (`0x41B380`) was linked alone. Every callee was a data
anchor, so VC9 passed `QueueMeshEffectSound`'s argument on the stack where the
target uses ESI, and no code in the image took the address of
`g_SecondaryHostSelectionState`, so the gauge value stayed cached across
stores through `self`. Linking the implementations the function really calls
(`SecondaryDialogue.cpp`, `MeshEffects.cpp`, `AnimationSpriteBinding.cpp`,
`AnimationVmFactory.cpp`, `StageTimer.cpp`, `AnimationExecution.cpp`,
`SecondaryDialogueAnimation.cpp`) restored both. With that context, reading the
boss counter at each comparison and dispatching the indicator state with
`switch ((flags >> 1) & 3)` brought the body from 4,568 to the native 4,716
bytes.

Before rewriting expressions in a large frontier, check that its unit links
the real callees. Unexplained stack arguments, missing global reloads and a
missing `and esp, -8` are the usual signs.


## A forced 8-byte local in a leaf changes LTCG conventions up the call graph (2026-12-23)

`PollJoystickButtons` carried `__declspec(align(8))` on its 0x110-byte state
struct. The leaf is byte exact without it, and the native prologue still
realigns. With the attribute, every linked graph that reached this function
gave the menu page functions stack parameters; native passes them in
registers. Removing it moved the recorded residuals without any other edit:
`UpdatePauseMenu` 2,097 to 775, `UpdateMenuPage0A` 1,702 to 1,016,
character selection 545 to 181, difficulty selection 742 to 386.

When callers disagree with native about register parameters or saved
registers and the callee source looks right, remove support TUs one group at a
time (conventions are visible in each function's first instructions) and check
forced alignments in the leaves that flip it. Other `__declspec(align(...))`
uses remain in `JoystickInput.cpp` (no effect on
`MergeJoystickInput` itself), `SecondarySpellStageState.cpp`,
`SecondaryMotionQuantize.cpp` and several x87 leaf files. Their effect on
larger graphs has not been measured.

## VC9 `/GL` can still write assembly listings (2026-12-23)

Code generation for a `/GL` unit happens in `link.exe`, and it accepts
`/d2:-FAs`. The linker then writes one `<source>.asm` per object into its
working directory. `probe-variant.py --listing` does this inside the probe
directory. The header of each function lists every local with its stack offset,
for example `_instruction$ = -780`, so frame-size and stack-slot differences
can be traced to named variables instead of being inferred from disassembly.
Enregistered locals with no stack home do not appear. The listing shows our
candidate only; map its offsets to the original through matched instructions.

## Tween returns are distinct classes built from the arithmetic value (2026-12-23)

The stage vector, stage fog and animation colour tweens each return a class
that differs from the type the arithmetic produces:

```cpp
struct StageTweenResult : CameraVector
{
    StageTweenResult(CameraVector value) : CameraVector(value) {}
};
```

The by-value base parameter matters. The callee stays exact (it computes into
a temporary and publishes integer moves), and every caller sees a returned
object with a constructor, which changes its copy and stack-slot decisions.
Effects measured in callers: `ExecuteStageScript` 928 to 65 differing bytes,
`ExecuteAnimationVm` 9,912 to 68. When a caller of an aggregate-returning
helper has unexplained slot or scheduling differences, try this before
changing the caller. See [STAGE_TWEEN](STAGE_TWEEN.md).

## Aligned leaf helpers must stay outside `/GL` in frontier links (2026-12-23)

Linking a helper with a `__declspec(align(64))` local (the motion quantizer) or
inline x87 assembly as `/GL` support spreads its frame requirements to callers:
`ComposeSecondaryMotion` and the pair tween switched to stack arguments and the
caller frontier went from 125 to 185 differing hunks. Listing the file in
`normal_support_sources` keeps the native register conventions.

## Register-argument moves follow the declared parameter order (2026-12-24)

For a `/GL` callee with a private register convention, VC9 loads the register
arguments from the last declared parameter to the first, whatever registers the
linker then assigns. Two calls that differ only in the order of two `mov`
instructions before the `call` point at the declaration, not the call site.

The shared menu selector at `0x40DF10` takes its value in ECX and its
selection in EDX, and native callers load ECX first. `__fastcall(value,
selection)` loads EDX first; declaring
`int __stdcall SelectMenuItem(SecondaryDebugSelectionView *, int value)` in a
`/GL` object gives the same registers, a byte-exact 33-byte body and the native
load order. That closed the last six bytes of `UpdatePauseMenu`.

The same cause may sit behind other residuals recorded as argument or register
order. Try the reversed declaration on a probe copy before working on the call
site.

Declared order also affects where a stack push falls relative to the
computation of a register argument. In the [item popup control](ITEM.md#preserve-the-falling-y-reads-and-the-attraction-scale-reference),
declaring position before value leaves the 225-byte popup body and its two
fields unchanged. The value still arrives in EAX, but the caller now pushes
the position after the final quotient instruction at both sites. The new
callers also keep position in EBX instead of ESI, so the change is not a
whole-owner improvement. Check both the callee ABI and the complete caller
before adopting a declaration change. Evidence:
`.analysis/item-next/{popup-position-first-callee-field-replay,popup-formal-parameter-windows}.log`.

## Pause menu forms (2026-12-24)

All three pause menus share these source forms, read from native listings:

- Keyboard wrapping is `if (remainder != 0) ... -1; else ... 12;` and the
  mirror for `12`.
- The name character is passed by `const char &`, so it loads after the bounds
  check.
- The replay timestamp is written through `ReplaySaveMetadata *&` bound to
  `replay->header`, with the stage-eight arm first.
- `FindAnimationVmById` receives a by-value copy of the root ID.
- The confirmation arm stores `state == 7 ? 8 : 6`.
- Arms that each create an animation keep separate statements. A shared
  `__forceinline` helper reuses one hidden return slot.

Link context mattered as much as source. The runtime mode setter needs its
dynamic caller probe, the animation factory needs its own context, and the
replay destructor and record helper need their definitions.

## A register argument set up after the stack pushes suggests a member function (2026-12-24)

A hidden-return helper declared free, `StageFogResult __stdcall Step(Tween *)`,
and the member `StageFogResult Tween::Step()` can compile to identical bodies
under `/GL`, with the same private registers. Callers differ: for the member,
`this` is evaluated last, so the return-buffer address is pushed before the
register receiving `this` is adjusted (`push ecx; add ebx,0xe8; call`). The
free function adjusts the register first.

Both stage tween steppers are members. The change left their 883- and 737-byte
bodies and the 68-byte animation VM residual unchanged, and aligned every
instruction of `ExecuteStageScript`. Check other `add`/`lea`-versus-`push`
order residuals against a member declaration.

## Fill-style and value-returning vector reads allocate different slots (2026-12-24)

In `ExecuteStageScript` opcode 10, `const CameraVector control1 =
ReadScriptVector(values + 2);` left every low scalar slot four bytes below
native. `CameraVector control1; ScriptVector(control1, values + 2);` produced
the native frame and closed the last 60 bytes. The instruction sequence was
identical either way. When a frame has the right size but a block of slots is
shifted, try the other initialization form for a nearby aggregate, even one
used in a different switch case.

## The static type of an object pointer orders inline `strcpy` operands (2026-12-25)

An inline `strcpy` from a member to a global can end in `mov [eax+edx],cl`
(source iterator as SIB base) or `mov [edx+eax],cl` (difference as base). No
local rewrite of the copy moved it: array indexing, casts, helpers, extra
locals, deleted switch cases and a merged translation unit all kept the second
form. Declaring the receiver as a class derived from the one that owns the
member flipped every such copy in the function. A copy that native keeps in the
second form went through an inline helper taking the base pointer.

In TH11 this is the pause session object, `PauseContinueMenuView :
PauseMenuView`. When only SIB operand order differs, check whether the object
pointer should have a derived type.

## Which globals a callee writes through decides caller reloads (2026-12-25)

`QueueEffect` wrote a sound table and queue declared as separate globals, and
`/GL` proved that callers could keep `g_InputState.pressed` cached across it.
As a member writing through the sound manager object, the same body compiles
exactly and callers reload the input state. When native reloads a global after
a call and the candidate does not, look at how the callee names its storage.

## Small forms from the follow-up menus (2026-12-25)

- `flag == 0 ? 14 : 10` keeps the result in EDX; `(flag == 0) * 4 + 10` moves
  it to EAX.
- `const int current = self->selection.current;` before `f(current + 0x5e)`
  produces `lea ebx,[eax+0x5e]` instead of `add ebx,0x5e`.

## Menu pages: globals by reference and the game-state object (2026-12-25)

- A saved selection passed to an inline restore helper as `const int &` is read
  inside each branch. Passed by value, or read into a local first, VC9 hoists one
  load above the preceding member store. This closed `UpdateMenuPage08`
  (693 differing bytes to 0, together with the forms below).
- `probes/secondary-game-state-context.cpp` must expose every named field of the
  0x4A56E0..0x4A576F object. It had omitted `g_SecondaryActorDifficulty`, which
  let VC9 delete two difficulty stores on the primary menu page.
- A link context in which every caller passes the same global to
  `SelectMenuItem` turns that argument into a direct global read inside the
  callee. `probes/menu-selector-caller-context.cpp` keeps it dynamic.
- Open: the primary page keeps the difficulty in ESI across `SelectMenuItem`,
  although the callee preserves ECX. A non-/GL `__fastcall` selector reproduces
  that, but loads EDX before ECX, which contradicts the pause menus.

## Frontiers without a link graph, and one shared private convention (2026-12-25)

- `InitializeSecondaryPlayerController` had no support sources, so none of its
  callees used their private registers. With the real callee sources it moved
  from 1,492 to 1,553 of 1,557 bytes. Check for an empty `support_sources` list
  before working on a large frontier's source.
- The same function wrote the three collision widths to the configuration's
  speed fields. The native stores go to configuration `+4/+8/+0xC`; the speeds
  start at `+0x10`.
- Its two failure paths share one `goto` label, its chain elements use an
  inline constructor, and it reloads the configuration pointer for the pattern
  capacity. The stack frame and the placement of the pattern-load arm still
  differ.
- `SpawnSecondaryPlayerDrop` takes its position in EAX and its kind in ECX in
  the native image; ours has kind in EAX and position in ECX. With the real
  `SetPolar` body in the link and a local copy of the kind, 169 of 851 bytes
  differ, all from this one swap. VC9 hands out EAX, ECX and EDX from the last
  register parameter to the first, except that a pointer used only briefly may
  stay in ECX. Native therefore fits the order `(manager, kind, position, ...)`
  with position moved to EDI; ours keeps position in ECX with either order. The
  swap also accounts for the residuals in `laser-line-clear`,
  `laser-infinite-clear` and `emit-secondary-actor-effects`.

## The footer animation file is a local (2026-12-25)

Menu pages that create the footer from `g_AsciiManager->animation` hold the
file pointer in a local before the factory call. Writing the cast inline as
the argument rotates the scratch registers after the call. This one change
closed `UpdateMenuPage0A` (79 bytes) and, together with the forms in
[MENU_CONTROLLER](MENU_CONTROLLER.md), `UpdateMenuPage0B`.

`RefreshMenuPlayerDataRecords` reads its counters through a per-character
group at `statistics + 8 + character * 0x68D4` holding
`spells[175]` of 0x90 bytes from `+0x6E4`. A struct of that shape brings the
candidate from 715 to 753 of 750 bytes (579 differing). It is not applied yet:
`MenuPlayerDataRecords.cpp` is a support source of several exact units.

## Saved statistics layout and three more link contexts (2026-12-25)

The saved statistics block is an eight-byte header followed by seven groups of
`0x68D4` bytes (six characters and their total). Each group ends in 175
spell-card histories of `0x90` bytes from `+0x664`: a 128-byte name, captures
and attempts. `RefreshMenuPlayerDataRecords` now uses that shape and reaches its
750-byte length with 119 differing bytes; EBP and EBX are still swapped between
the statistics base and the record offset. Two points carried the last step:
rows are indexed as `rowVmIds[row]`, and the colour test reads captures through
a record reference while the printed values read them through the group.

Three large frontiers had no link graph at all. Borrowing one moved
`InitializeD3DDevice` to 1338/1338 (see
[DEVICE_INITIALIZATION](DEVICE_INITIALIZATION.md)),
`SampleSecondaryActorDamage` from 1514 to 1565 of 1579 bytes, and the two menu
functions above by a few dozen bytes.

For `SampleSecondaryActorDamage`, native spaces its query and projectile bounds
12 bytes apart, so they are four three-component vectors. Writing them that way
gives the native `0x54` frame and fewer differing blocks (112 to 100), but not
the `and esp,-8` alignment. `double` half extents, `double` sine inputs and
`double` scale temporaries did not produce it. The vector form is not applied:
the source is a support of about twenty exact units.

## The quad drawer's FRNDINT is original inline assembly (2026-12-25)

`DrawAnimationVm` is exact once the alignment step is written as inline x87,
as in TH06/TH07. A `_frnd` call cannot produce inline FRNDINT in VC9, and no
other function in the target contains the opcode outside the CRT. See
[ANIMATION_VM_DRAW](ANIMATION_VM_DRAW.md). Two general forms came out of it:
passing both operands of a float addition by reference to an inline helper
keeps the destination loaded first, which `x += y` and `x = x + y` do not; and
the direction of each bounds comparison decides the `test ah` mask and branch.

## Header-defined callees hide their register effects (2026-12-26)

VC9 `/GL` propagates a callee's real clobber set only when the callee is an
ordinary `.cpp` definition. When it is an unexpanded `inline` or in-class
function, callers assume that EAX, ECX and EDX are lost and that globals may
have changed. `__declspec(noinline)` on a normal definition does not have this
effect; `__declspec(noinline) inline` does, and it also stops expansion for
constant arguments.

`SelectMenuItem` (`0x40DF10`) preserves ECX and EDX, yet none of its native
callers relies on that. Moving it into `MenuPrimary.hpp` as
`__declspec(noinline) inline` made `UpdateMenuPage01` keep the difficulty in
ESI, which about twenty call-site rewrites had failed to do. A small callee
that preserves a scratch register nobody uses is a candidate for the same
treatment.

## Menu pages switch without a range guard (2026-12-26)

Pages 04 to 07 are exact as `switch (state) { ... } return 1;`, with no
`if (state > N) return 1;` in front and with nested early exits written as
`break`. The compiler creates the range check itself. The explicit guard
changed the prologue push order, and nested `return 1` changed tail merging.
In page 05, the event helper at `0x439230` had its EAX and ECX inputs swapped
until it was written as a member function.
`UpdateConfigurationAudioMenu` (992 bytes) follows the same rule and is exact.
In pages 0E and 0F the change leaves only the known SIB operand bytes in 0F.

A strict comparison does not check that a symbol has the right address, because
each unit derives its own bindings. `validate-tracking.py` does: it found that
the partner page used `g_MenuStageSelections` (`0x4A39E8`) where native uses the
start of the same table, `g_RuntimeStageSelections` (`0x4A3828`).

## Vector results, dropped locals and constant arguments (2026-12-26)

Four findings from `UpdateSecondaryActorState`; details are in
[SECONDARY_ACTOR_STATE](SECONDARY_ACTOR_STATE.md).

- **Return small vectors through a constructor.** An inline `operator-` that
  fills a named or aggregate-initialized result reserves a different stack
  layout from one that returns `Vector(x, y, z)`. Suspect this when every
  instruction matches but the vectors sit four bytes off.
- **Drop single-use pointer locals.** `Find(id)->file` and `vm = Find(id);
  file = vm->file;` rank the surrounding locals differently for registers.
- **A constant argument disappears.** If every caller in the link passes the same
  global, `/GL` reads that global in the callee and drops the parameter. Add a
  caller with an arbitrary value when native still passes it.
- **x87 addition order can depend on unrelated locals.** `a + b` flipped when a
  distant local was added or removed, so fix the register differences first.

## Parameter order, member globals and loop back edges (2026-12-26)

- **`BindAnimationScript` takes `(file, vm, script)`.** Every native caller loads
  the script into EBX before moving the VM into EAX. The old `(file, script, vm)`
  order cost nine two-byte swaps in `InitializeSecondarySpellStage` alone. When
  the same two `mov` instructions are swapped at every call to one callee, try
  another declaration order before touching the callers.
- **A global inside a larger object aliases with stores.** `0x4C3808` is the main
  runtime (`0x4C3280`) at `+0x588`. Declared as its own pointer, it was loaded
  ahead of earlier stores; read through `g_MainRuntime`, it stays behind them.
  Check whether a stray global lies inside a known object when only its load
  position differs.
- **The number of `continue` statements changes loop optimization.**
  `LaserLineInf::Unknown00` hoisted `fldz` out of the loop with three back edges
  and not with four. In its jump-table cases, `++index; continue;` put the
  constant 1 in EBX, while `break` to the shared increment did not.
- **A zero can be shared by where it is stored.** `LaserInfiniteInf::Initialize`
  clears `+0x644` after the conditional ID copy. Written earlier, the compiler
  uses an immediate zero instead of ESI.

## The dead bottom frame word is stack alignment (2026-12-26)

About twenty native functions reserve one frame word that no instruction uses,
usually `[esp+0]`, and push every saved register at entry. No local variable
explains it. The word is alignment padding that LTCG passes up the call graph:

- `ExecuteAnimationVm` (`0x44B4B0`) needs an 8-byte aligned frame
  (`and esp,-8`) and takes its argument on the stack. `BindAnimationScript`
  aligns for it, and callers further up pad their own frames.
- Two things must be in the link context to reproduce this. The first is
  `AnimationExecution.cpp` plus a caller compiled **without** `/GL`
  (`normal_support_sources`), which keeps the standard convention. The second
  is a **self-recursive** probe caller: with a plain caller the padding
  disappears, while recursion stands in for the native call cycles.
- With both, `InitializeSecondaryPlayerController`,
  `InitializePrimaryStageScripts`, `CreateSecondaryPlayerController` and
  `BeginSecondaryCollision` match. Before that, no source form had any effect.
- Keep the unit's earlier support sources when adding callees. Dropping them
  removed the writers of `g_MeshEffectSelection0`, and the compiler stopped
  reloading that global after stores.

Many frontier units had no `support_sources` at all and were measured against
standard-convention callees. Add the native callees to depth two and an
independent caller before trying source changes there.

A playfield-to-window conversion (`x + 32 + 192`, `y + 16`, `z`) written as a
helper that returns `Vector(x, y, z)` schedules its loads after an earlier
member store; the same arithmetic written in place moves them ahead of it.

## Parameter order, open callers and reversed loops

- LTCG picks a private register for each parameter, but the caller evaluates arguments in declaration order. A swapped
  EAX/ECX pair in every caller of one function means its parameters are declared in the wrong order.
  `SpawnSecondaryPlayerDrop` is `(manager, kind, position, ...)`; the color tweens are `(vm, initial, target, ...)`.
- The callee's own register choice comes from its body. In `SpawnSecondaryPlayerDrop`, assigning `entry->group`
  directly in each branch, instead of through a local, moved all three register parameters to their native homes.
- A constant that every linked caller passes is folded into the callee (`push -1` disappears). The probe needs one
  extra call to each direct callee with arguments read from memory.
- `sub reg,1; jne` with the counter loaded after the induction pointers is a compiler-reversed
  `for (index = 0; index < N; ++index)`. A hand-written down-counter loads the constant first.
- Early exits before the register pushes (shrink wrapping) disappear when the probe caller is recursive.
- Small position deltas in the clearing functions are three-component vectors; the unused `z` still owns a frame word.

## Duplicate cases, missing defaults and deep alignment (2026-12-26)

- **Merged duplicate cases still consume registers.** `ReadGlobalInt` missed two
  bytes of register choice at case `-9963`. Native writes `-9965` and `-9964`
  (player position) as their own cases just before it, although `-9991` and
  `-9990` return the same values. The compiler merges the bodies, but only after
  the extra temporaries have advanced its register rotation. When every
  register in a block is one or two steps off, look for a duplicated statement
  or a dropped local earlier in source order.
- **A `switch` with no range check has `default: __assume(0)`.**
  `ShowRuntimeGameReward` jumps straight through its table, like the exact
  `EvaluateStageEasing`. Passing only valid constants from every caller does
  not remove the check.
- **Check `ExecuteAnimationVm` deeper than two calls.** `CreatePositionedVmId`
  reaches it through `BindAnimationScript`. With the aligned callee in the link,
  `CreatePositionedVmId` takes its file on the stack, which made
  `ProcessRuntimeHintRecords` (1,371 bytes) exact.
- **Remove old workarounds after fixing the context.** `volatile` reads and split
  temporaries in `HintCallbacks.cpp` and `SecondaryGlobalReads.cpp` imitated
  effects of the wrong context; the plain expressions match once it is right.

## Motion helper, vector deltas and unnamed pi constants

- `SpawnSecondaryProjectile` (853 bytes) matches when the free-slot search is a
  counted loop holding the whole body, the motion advance is an inlined helper
  taking `SecondaryMotionView &` (`src/SecondaryMotionStep.hpp`), and the VM
  lookup clears its id through a reference. The motion reference alone removed
  the last register and scheduling differences around the position updates.
- The declared order of `CreatePositionedVmId` is `(script, position, layer)`.
- Radius and band clears compute their offset in a three-component
  `CameraVector`, although only x and y are used. The three functions with early
  exits before their pushes need a non-recursive, looping probe caller.
- `src/AngleMath.cpp` holds pi in an internal constant. Under `/GL` it absorbs
  the caller's equal literal, which then has no MAP symbol. Binding such a field
  to a neighbouring symbol plus an offset hides its value. Compiling the file
  outside `/GL` changes the callers; `probes/angle-math-literal-context.cpp`
  keeps `/GL` and yields `__real@400921fb60000000`. `emit-secondary-actor-effects`
  was rebound this way after it had been recorded with a neighbour binding.

## Commutative operand order follows compiler temporaries

VC9 picks the base/index order of `[reg+reg]` from internal temporary numbers.
Three findings from `PrepareRendererForReset`, `InitializeReplayScoreArchive`
and `InitializeSecondarySpellStage`:

- An inline helper taking the object and the index as parameters can swap the
  order without changing any other byte (`ReleaseEntry(*slot, i)`).
- Hand-unrolled loops give the wrong order. A plain `cells[row][column]` nested
  loop unrolls to the native bytes.
- Every native `strcpy` loop that uses the difference form stores through
  `[difference+source]`. A reversed store in a candidate means that the total
  number of temporaries in the function is off, and the cause can be far away:
  adding or dropping `switch` cases at the end of the spell-stage initializer
  flips a `strcpy` near its start. There, two `int` locals narrowed into the
  byte pair at `+0x41c` give the native count; byte-typed locals do not.
- Relocated fields hide which member of a global is read. The spell-stage
  initializer compared equal while loading `stage` before `difficulty`; only
  the binding check in `validate-tracking.py` showed two bases for one symbol.
  Run it before committing a new exact unit.

## The scene executor is not part of the private call graph

`BindAnimationFileScript` loads `ecx` with the scene registry before calling
`SceneVmRegistryView::Execute` (`0x405D60`), although that member never uses
`this`. The caller therefore sees the standard convention. Link
`src/SceneVmExecution.cpp` without `/GL`, or leave it external; inside `/GL`
its stack alignment spreads to every caller of the animation binder.

`BindAnimationFileScript` takes `(file, vm, script)`, like `BindAnimationScript`.
With several live callers of `InitializeSceneAnimationVm` in one link, the binder
moves `file` from ECX to the stack. A context for one of its direct callers
should leave out the unrelated `CreateAnimationVmId` variants.

`SpawnBulletFromRecord` (2,004 bytes) then matched by using `manager->bullets`
directly instead of a `first` local and a vector `operator+=` for the offset.

## Four source habits that closed DrawSecondaryHud

`DrawSecondaryHud` (0x41C660, 2,378 bytes) went from 406 differing bytes to zero
with these changes. Each applies to other functions as well.

- **An inline callee also hides what it does to pointer arguments.** Native
  reloads the four rectangle floats after `DrawHudSolidRectangle`; with an
  ordinary definition VC9 knows the callee leaves them alone and folds
  `41.0 - 1.0`. The definition is now inline in `HudSolidRectangle.hpp`.
- **Single-bit flag tests can come from bitfields.** `flags & 0x10` and a one-bit
  bitfield both emit `test byte ptr [flags], 0x10`, but the scheduler hoists the
  masked form above preceding stores and leaves the bitfield test in place.
- **Passing `AnimationVmId &` instead of `unsigned int &`** through the lookup and
  release helpers removes a temporary and fixes the eax/ecx/edx rotation.
- **`Manager()->field = value; local = Manager();`** loads the value before the
  manager pointer. `local = Manager(); local->field = value;` does the opposite.

If only stack offsets differ and no instruction does, a reused local was probably
a separate object in the original (`pointPosition` in this function).

## Address-taken globals and support-graph depth

Two properties of the link, not of the function's own source, explained residuals
that no local spelling could fix.

- **A global whose address is taken anywhere in the program may alias any pointer
  store.** In `CreateSecondaryHostActor` (0x4108F0) native reads the difficulty
  only after the preceding `actor->` stores. With `g_SecondaryActorDifficulty` as
  an isolated global VC9 hoists the read above them. Reading it as field `+0x40`
  of `g_SecondaryHostSelectionState`, which is passed by pointer elsewhere, gives
  the native order.
- **Unresolved callees change exception handling.** `UpdateSecondaryEclDebug`
  (0x40D600) needed three call levels in the support graph. With two, the actor
  constructor called unresolved functions, VC9 assumed that they could throw, and
  `CreateSecondaryHostActor` gained an EH frame and took its argument in ECX
  instead of EBX. Check the callee's prologue when only one argument register
  differs.
- **An inline accessor that returns by value consumes a register rotation step.**
  Returning a reference (`AnimationFileView *&HudFrontFile(...)`) removed the
  whole shift in `InitializeSecondaryDebugHudAnimations` (0x41A6D0).

## Operand order in the laser clears and the column mesh

`LaserInfiniteRadiusClearView::ClearRadius` (0x427C00),
`LaserInfiniteRectangleClearView::ClearRectangle` (0x427730) and
`InitializeColumnMeshEffect` (0x406920) differed only in x87 operand order,
stack slots and register rotation. These source shapes closed them:

- **Share one squared-distance helper.** Two spelled-out distance expressions
  with x and y swapped gave the wrong loads for the viewport constants after the
  first call. One inline helper used at both sites fixed all of them.
- **Write bounds as vector operations.** `half = size * 0.5`, `minimum = center -
  half` and `maximum = center + half` through inline helpers put `half` in the
  same stack slot as later temporary vectors, as native does. Scalar half sizes
  get slots of their own. The unused z components disappear.
- **A float with two definitions is not forwarded.** Initializing `skipped` at
  its declaration and assigning it later makes `step * skipped` load the vector
  component first. A single-definition float is forwarded into the inline
  parameter and loads the scale first.
- **Pointer locals in an inline helper change operand order elsewhere.** If one
  commutative operation is reversed and nothing else differs, try
  `const CameraVector *a = &left` in the shared sum helper, and vary whether
  doubling and advancing use the helpers or plain statements.
- **Test `point < minimum`, not `minimum > point`,** when native loads the point
  first.
- **`AnimationVmId(call(...).value)`** consumes one register rotation step
  compared with assigning the returned id directly.
- The mesh sample offsets need `MeshEffectSignedRange(4.0f)` for rows 0, 2 and 3
  and the expression written out for row 1. No volatile references are needed.

`LaserLineRadiusClearView::ClearRadius` needed both forms of the two-definition
rule. Its first scale goes through a `float leading = 0.0f;` that is assigned
again before `RadiusScale`, and its last scale is written out per component with
`static_cast<float>(first)`. In `LaserLineRectangleClearView::ClearRectangle` the
same first scale fixes +337, but it reorders the x87 values that live across the
sample loop (+184, +2DF, +39B) or the `24.0f` reload (+55A), depending on how the
step is doubled. No tested form satisfies both.

In `CheckLaserPlayerCollision` the rotation is written plainly, but only the y
difference goes through an inline helper that takes its output by reference.
Taking the address of one operand changes its rank in every later commutative
product, so `sine * difference.y` loads y first while `difference.x * cosine`
still loads the cosine first. Writing both components the same way gives the
wrong order for one of them.

## Frame realignment depends on the caller

VC9 LTCG emits `push ebp; mov ebp, esp; and esp, -8` for a function with double
temporaries only when the function has one call site outside a loop, or a caller
it cannot see. With a call in a loop, a recursive caller or two call sites, the
same body gets a plain `sub esp` frame. `ProbeLaserPlayerOverlap` is 555 bytes and
exact with a single straight call, and 552 bytes with every other probe.

A function that realigns its frame natively therefore needs a probe with exactly
one straight `/GL` call. A non-`/GL` caller also keeps the realignment, but it
forces the standard calling convention, so register arguments are lost.

## Source shapes behind the secondary collision checks

These five functions became exact with the single-call probe and the following
source changes.

- `CheckSecondaryPlayerRectangle`: write the box test in one direction,
  `owner.minimum > maximum || owner.maximum < minimum`. The written operand
  order decides which value is loaded first and which status bit is tested.
- `CheckSecondaryActorCollision`: the "cannot be hit now" test is an inline
  `bool` predicate. Writing it as early `return 0` statements puts the shared
  zero return at the end of the function; the predicate leaves it after the
  near-miss test, as in the target. A named `double reach` is what realigns
  the frame, and `distance >= reach` gives the native compare.
- `CheckSecondaryOrientedFieldCollision`: scaling the half size through an
  output-pointer helper stops the compiler from reusing the first product.
  The near box, the hit box and both scaled sizes are separate
  `CameraVector` variables; sharing any of them moves the stack slots.
- `UpdateSecondaryBulletBeamField`: each clipped side calls `SetPolar` and
  stores the record itself, and the compiler merges the tails. `length` and
  `reflected` are declared once before the branches. A by-value vector sum
  adds eight bytes of frame, so the sums use an output-pointer helper.
- `UpdateSecondarySpecialMode2`: the direction vector is declared at function
  scope and scaled through a reference. Its unused z product then survives
  without `volatile`.
- `SampleSecondaryActorDamage` (1,579 bytes): count the loops upward with an
  index (`sub counter, 1` in the target). An inline elapsed test that takes the
  region timer by reference gives the second induction pointer at `+0x50`. The
  projectile box and the rotated region test share one pair of vectors, and
  the box comes from a helper with output pointers. `kind` is read from the
  parameters each time; a local copy lets the compiler thread the branches.
  The probe needs further callers of the timer and region helpers, otherwise
  their constant arguments are folded away.

## Borrowed link contexts and the special damage family

Many open functions already have the native instruction shape inside link
outputs built for other units. Compare each open function against those bodies
first (addresses masked), then give the unit the support graph and entry of the
best build. Seven functions needed no source change at all.

- `SampleSecondarySpecialDamage2/3/4`: a hit is recorded as
  `int damage = 0; if (distance < reach) damage = 17;`, which gives the early
  `xor edx, edx` and `lea eax, [edx+0x11]`. The `+=` form in variant 4 belongs
  to the same pattern. Variant 3 keeps its box corners in `SecondaryVector2`
  pairs and puts the enemy's corner on the left of every comparison.
- `SampleSecondarySpecialDamage4` and `UpdateStageAuxiliaryMode4Effect` search
  the child VM list through an inline helper. The helper returns `node->vm`,
  hence the second load after the script comparison. Neither function needs
  `volatile`. In the stage effect, `center` is declared outside the loop.
- `SampleSecondarySpecialDamage`: selections 0, 1 and 5 have jump-table entries
  that only clear EAX, so they are inlined calls that return zero. The leading
  `push ecx` is alignment padding. A `const double reach` in variant 2 leaves
  that function's own bytes unchanged but makes the dispatcher pad its frame,
  provided the real caller `SampleSecondaryActorDamage` is in the link.
- `BulletUpdateManagerView::Update`: a named `scale` local fixes the x87 load
  order in the inlined timer step.

## Animation renderer dispatch: one signature and merged contexts

- `0x451EF0` is a free function `DrawAnimationVmByMode(renderer, vm)`, like the
  mode functions it calls. Modelled as a method of the VM it swapped the two
  register loads in `DrawAnimationRendererLayer`; every other caller hid the
  error because it passes the global renderer.
- `UpdateAnimationRenderer` keeps one tail pointer per layer VM, so the array
  has 31 entries like `additionalVms[31]`, although the loop clears only 29.
  `UpdateOtherAnimationRenderer` fills its two tails in a loop that VC9 unrolls.
- A function that saves EBX, ESI and EDI at entry without an obvious reason
  often calls something with a padded frame. `ReleaseRuntimeSession` matched
  without a source change once the supports of `ReleaseRuntimeSceneOwners`
  joined its link. `DrawAnimationVmByMode` needed the `DrawStage` graph.
- Screenshot path: the filename buffer in `HandleScreenshotHotkey` is 256
  bytes, and `CaptureScreenshot` computes the destination row before the source.

## How C2 orders operands and reloads

Read from VC9 RTM `c2.dll` (RVAs) while closing `ExecuteAnimationVm`. Both
rules explain differences that no local rewrite of the affected statement moves.

**Commutative operands** are sorted by a 32-bit key, larger first
(`0x42970`, key builder `0xD2C60`): expression complexity in the high half, a
hash in the low half. For a load through a pointer temporary the hash uses the
temporary's id modulo 8 plus the displacement. An extra named local or an
earlier inline call shifts later ids and can swap the operands of an unrelated
addition. Changing the structure of an inline operator changes ids relative to
each other; adding locals only shifts them together. In the final strip
loops, using a direct member path on the second arc vertex fixed the operand
order on the first one. The effect was not confined to the rewritten sum.
[Final cold comparison](ANIMATION_EXECUTION.md#finish-the-two-strip-loops).

**Reload order** at a use follows register-candidate ids, higher id first.
Ids come from a last-in-first-out free list (`0x3A3C0`, `0x79510`):

1. Integer constants take the first ids in order of appearance. Constants used
   once in ordinary blocks are released again, by bucket `value & 63` and newest
   first inside a bucket. Parameters and locals then reuse those ids.
2. Floating-point pieces that fail to get a register return their ids before the
   integer pass, which hands them to integer constant pieces and then to the
   variables.

So the order of two variables can depend on how many constants fail or are used
once elsewhere in the function. In the interpreter 17 failing pieces gave the
wrong reload order in opcode 47. Reading `integerVariables[0] - 1` twice in the
unrelated ring setup, which the compiler merges again, corrected it.

A constant is a register candidate only when one connected region uses it at
least twice, as with `0x400000` in the two flag tests of dispatcher arm `111`.
Such a candidate counts in `P` for every block that references it, so sharing a
constant between two blocks can change the register choice of other symbols.
A loop bound read directly from memory (`i < record->count`) is hoisted into
the preheader. If the original reloads a pointer from the stack for that one
load, try the loop without a length local.

### A shifted loop can grow without changing its instructions

In the cold dialogue link, `RunSecondaryScript`'s trace arm starts six
bytes before the corresponding arm in the dedicated polar link. Its scan
and literal-copy loops gain a three-byte `LEA ECX,[ECX]` and a one-byte
`NOP`, aligning the loop heads at `+0x1840` and `+0x1860`. The arm grows
from 506 to 510 bytes; only linked addresses and branch displacements
otherwise change. Both links still load the allocation before the final trace
call, unlike native; the four-byte width increase does not fix that order.
The same footer schedule
appears in the other already-built wide callers. Keep the dedicated polar
link for trace comparisons. Evidence:
`.analysis/interpreter-last/{trace-footer-current-contexts,trace-arm-byte-budget}-goal85.log`.

## Keep the pre-insertion VM registry separate from the ID receiver

In the HUD badge loop, giving the initial registry its own local pointer
prevents VC9 from merging the empty-list tail write with the nonempty path.
That restores the missing eight bytes in publication and realigns the rest
of the function. A separate `double` delta followed by `+=` also restores the
native x87 crop order where swapping the sum's operands did not.
See [the HUD registry comparison](SECONDARY_HUD.md#keep-the-badge-registry-receivers-separate).

## The HUD gauge and timer source choices interact with register allocation

Writing the gauge width before the dirty bit puts the shared mask in EAX
without moving the emitted stores. Naming the timer scale pointer, rather
than only its value, fixes the dialogue tick's x87 order. Adding the otherwise
matching tracked-VM guard snapshot undoes that timer improvement. Compare the
whole inlined owner before composing local register fixes. See
[the cold HUD comparison](SECONDARY_HUD.md#restore-the-gauge-mask-and-dialogue-timer-order).

## Retire standalone VMs separately from VM trees

In the HUD dialogue releases, spelling the standalone and tree cases
separately lets VC9 keep the renderer in ESI and the retirement mask in EDX.
The earlier spelling performed the same updates but interchanged those
registers across all eight releases. With the corrected layout, the final
seven releases match at their native offsets. See
[the HUD release comparison](SECONDARY_HUD.md#restore-the-badge-layout-and-dialogue-release-registers).

## A forwarding call can change the caller's register split

In `UpdateSecondaryHud`, calling the sprite-file member directly instead of
its forwarding function restored EBX as the later HUD pointer. The forwarder
had the same argument ABI and jumped straight to the member. Compare the
actual call destination before trying to fix caller allocation by rewriting
arithmetic. See [the HUD digit comparison](SECONDARY_HUD.md#bind-the-digit-sprites-to-their-actual-owner).

## A later pointer lifetime can evict an early constant

In `UpdateSecondaryHud`, capturing the renderer once across the eight dialogue
releases and reloading the master after the badge loop restored EDI as the HUD
receiver. VC9 RTM then emitted both native immediate `AND -2` instructions
without rewriting either flag clear. See [the HUD comparison](SECONDARY_HUD.md#restore-the-renderer-and-master-lifetimes).

## Callee visibility can replace the wrong global reload

VC9 RTM with the score body visible merges the stage 6 replay-state load with
an earlier read and reloads the HUD pointer instead. In the dialogue frontier,
linking the real stack-argument score body as ordinary COFF restores the replay
reload and retains the HUD snapshot through both calls. The score function
keeps its own exact `/GL` unit. See [the field review](SECONDARY_DIALOGUE.md#restore-the-four-switch-table-bases).

## Callee conventions and inlined helpers in the script VM (2026-12-27)

From `StartSecondaryThread` and `EnterSecondaryScriptFrame` (both exact)
and `RunSecondaryScript`; details in [SECONDARY_SCRIPT](SECONDARY_SCRIPT.md#frame-entry-and-thread-start-2026-12-27).

- When a whole function has ESI and EDI exchanged, look for a call that receives
  an argument in one of them. If the callee's private convention is wrong, the
  caller's long-lived pointer is pushed out of its native register. Fix the
  callee before trying source forms in the caller.
- Native `jmp` over a reload, with both paths leaving a value in EAX or `st(0)`,
  is an inlined reader written as `flag ? Read(vm, value) : value`. An `if` that
  overwrites a local gives a store on one path instead.
- A list head computed once with `lea` and used for all its fields is an inlined
  insert taking the head by pointer.
- If a zero is pushed from a register while nearby comparisons still use
  `test reg,reg`, try zeroing and reusing the local that actually owns the
  initial stack word. In the frame entry, separate zeros for the saved frame
  and the empty-stack push gave `cmp eax, edx`; using the zeroed `savedFrame`
  for both restored `test eax, eax`. `memset` of that local alone did not.

## The prepared loader reads the receiver cache but writes the singleton filename

In `LoadPreparedMusic` (`0x449C70`), the preliminary name comparison uses
`self->filenames[index]`. The copy destination at `0x449CC6` instead uses
`0x4C7F88 + index * 0x100`, the filename area of `g_SoundManagerQueue`. The
current source uses the receiver for both. A dynamic manager argument is
therefore useful for the compiler comparison even though the queue passes
the singleton.

Carry the selected track index, not a single record pointer, across the
file operations. The original reloads `self->records` for the allocation
size after the seek, for the read size after allocation, and for the
published track after unlocking. The queue's cold link also leaves
`LeaveRuntimeCriticalSection` anchored: it pushes the arguments where the
native loader uses ESI and EDI. Test the real section helper separately
from the address changes. See [the loader notes](SOUND_QUEUE.md#prepared-bgm-archive-load-boss-2026-11-12)
and `.analysis/sound-queue-next/{load-prepared-native-review-goal.txt,load-prepared-source-variants-goal.py}`.

## Reuse a finished projection slot for the later center copy

In the 976-byte billboard builder, VC9 RTM `/GL` already matched every
instruction position but assigned 78 stack displacements differently. Giving
squared distance and half scale the same local did not help. Reusing that
word for the horizontal center *after* both dimensions consume the scale
restored the native height and corner-array slots too. See
[the full 20-field comparison](ANIMATION_PROJECTED_QUAD.md#exact-billboard-projection-scratch).
