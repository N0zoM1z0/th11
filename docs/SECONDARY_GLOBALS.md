# Secondary actor global references

`SecondaryActorManagerView::ReadGlobalFloat` at `4174B0` is exact across its
complete 1,272-byte contribution. The owner contains 993 instruction bytes,
three alignment bytes and a 69-DWORD dispatch table at `417894`. All 117 address
fields and every byte pass the strict linked comparator after one cold VC9 RTM
`/GL` build. The virtual table cell at `494080` selects this method; it receives
the manager in ECX, takes one stack reference, returns through ST0 and uses RET4.

The switch covers references -10000 through -9932, including aliases and default
arms. It reads actor motion, four integer and eight floating script variables,
the first master's actor, player position, difficulty, controller gauge and
master counters. It also computes motion/player angles and player distance.
The character/partner selection is `selection0 * 3 + selection1`. Difficulty
predicates compare a float conversion against float constants, then convert the
boolean result to float. Replacing them with integer comparisons changes codegen.
Unsigned random values and the unsigned flag bit retain the native signed-FILD
conversion and float 2^32 correction. The angle-scaled random result multiplies
by the double representation of float-rounded pi before rounding the return.

The accompanying complete integer reader at `416EE0` remains a frontier. Its
reviewed extent is 1,204 bytes: 927 instruction bytes, one alignment byte and the
69-DWORD table at `417280`. Current source contributes 1,188 bytes; all 134 source
fields resolve diagnostically, with 645 differing bytes across the full owner.
The native inventory has 135 fields. Most instructions already agree in sequence;
the missing world-X conversion arm is merged with the first-actor arm because
its temporary pointer receives ECX. Native uses EDX/EAX there and retains a
separate conversion body. Master counter loads also receive a different register
rotation. Sorting integer cases numerically produces 1,192 bytes and worsens the
instruction ordering, so the maintained source keeps the reviewed body order.

The context includes the existing independent random-state argument reader.
Without it, LTCG specializes both random helpers to the scene global, removes
receiver setup and changes the float owner's save/restore structure. Restoring
the real independent input recovers the native ESI convention and the entire
float owner. The motion/distance helpers also recover their complete native
32/52-byte bodies in this reader context after giving their float-rounding
locals eight-byte alignment. Independent tail callers alone leave the older
20/38-byte bodies unchanged here; the reader family needs no additional probe.
The float owner remains exact, and the integer diagnostic remains
1,188 bytes/134 fields/645 differences. These helper bodies cover the same
native addresses as the [geometry leaves](SECONDARY_PAIR_MATH.md#four-complete-aligned-geometry-leaves-2026-12-03)
and add no separate exact count.

The changed source's sole existing exact consumer passed a 14-second cold
replay: `.analysis/secondary-global-aligned-math-affected-cold-20261203in.log`.
Full helper-field comparisons are
`.analysis/secondary-global-{distance,velocity}-aligned-math-full-fields-20261203in.json`;
the float proof is
`.analysis/secondary-global-float-read-aligned-math-strict-20261203in.json`.
The complete integer diagnostic and strict extent rejection use
`secondary-global-int-read-aligned-math-20261203in` and
`secondary-global-int-read-aligned-math-strict-20261203in` respectively.
Bounded controls: `.analysis/secondary-global-alignment-context-controls-20261203im.log`.

Evidence from 2026-12-02:

- Direct Ghidra: `.analysis/secondary-globals-review-20261202f.txt`,
  `.analysis/secondary-globals-full-code-20261202f.txt` and
  `.analysis/secondary-host-reference-hypotheses-20261202f.txt`.
- Independent complete instruction, branch, table, neighbor and field review:
  `.analysis/secondary-globals-native-fields-20261202f.json`. All 69 apparent
  external interior references per reader originate in its owned dispatch table.
- Cold family: `.analysis/secondary-global-reads-checkpoint-cold-20261202f.log`.
- Exact proof: `.analysis/secondary-global-float-read-checkpoint-strict-20261202f.json`.
- Integer diagnostic: `.analysis/secondary-global-int-read-full-replay-20261201.json`;
  strict rejection: `.analysis/secondary-global-int-read-strict-20261202f.log`.

Next resolve the integer reader's pointer-register allocation and tail merging.
Original class names and TU partition remain unknown.


## Exact destination methods

Both write-address methods now pass complete cold linked proofs, including their
jump tables and byte selectors:

| Method | Address | Code | Alignment | Pointer table | Selector | Complete | Fields |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| `GlobalIntPointer` | `4173A0` | 173 | 3 | 48 | 46 | 270 | 21 |
| `GlobalFloatPointer` | `4179B0` | 176 | 0 | 52 | 50 | 278 | 19 |

The integer method exposes the actor's four script integers, three master
counters and the first actor's four integers. The float method exposes eight
local script floats and the first actor's first four floats. Unsupported
references return null. Both preserve the native thiscall contract and RET4;
virtual cells `49407C` and `494084` select them. All apparent external interior
references are their owned table cells, and all selector values stay in range.
The script storage occupies the existing 48-byte state interval `124..153`,
which contains four integer words followed by eight floats.

The source is isolated in `SecondaryGlobalDestinations.cpp`; the exact float
reader's source and context are unchanged. Cold family:
`.analysis/secondary-global-destinations-cold-20261202f.log`. Exact reports:
`.analysis/secondary-global-{int,float}-destination-strict-20261202f.json`.
Independent native inventory:
`.analysis/secondary-global-destinations-native-fields-20261202f.json`;
every instruction also agrees with the full Ghidra review above.

Further integer-reader controls leave the 1,188-byte result unchanged: grouping
all local integer/float variables together, named master-counter fields and a
named first-actor field. Moving remote variables after the local motion cases
produces 1,192 bytes and more reordered instructions. Private trial summaries:
`.analysis/secondary-global-int-grouping-20261202f.log`,
`.analysis/secondary-global-int-views-20261202f.log` and
`.analysis/secondary-global-int-actor-view-20261202f.log`.


Default-first placement, a local float for the remote world-X conversion and an
explicit double widening all retain1,188 bytes/645 differences. Moving the
constant-one arm near the gauge retains1,188 bytes but gives717 differences.
These controls do not resolve the integer reader's pointer allocation; avoid
repeating them. Results: `.analysis/secondary-global-int-layout-controls-20261202g.log`.


Inlining the complete integer reader through either an actor-pointer helper or
a state-pointer helper also retains 1,188 bytes/645 differences. These controls
are in `.analysis/secondary-global-int-inline-controls-fixed-20261202g.log`.

A private direct volatile read of the first actor's X coordinate prevents the
conversion tail merge, restoring all 135 fields and the 1,204-byte extent.
The first-actor arm still loads the master through EAX (`A1`) rather than EDX;
that one-byte length difference shifts the following instructions, and the
assembler uses two padding bytes instead of one before the table. A volatile
reference to just the float adds an address calculation; snapshotting the
whole position grows the owner substantially. Keep the ordinary reads in the
maintained source. Next isolate what assigns the master load to EDX without
introducing a new observation. Private controls:
`.analysis/secondary-global-int-world-x-20261204.log`.

### 2026-12-11: separate remote world-X conversion

Retain the first-actor X read as a distinct coordinate observation
through the actual vector reference. The compiler no longer merges its
conversion tail into the local world-X arm. Compared with the ordinary
read control (1188 bytes, 229/253 operand-sensitive keys), the complete
cold integer reader now has 1204 bytes, the 69-cell table at the native
+928 offset, 66 code address fields and 247/253 aligned instruction
keys. The table destinations for local and remote X now have their
native separate offsets. The remote master load still uses EAX rather
than EDX, shifting later fields and alignment by one byte. The complete
field inventory does not pass strict replay, so no exact credit.
The 1272-byte float reader remains exact in the same cold context.
Both-coordinate volatile controls worsen alignment and are not selected.
Evidence: .analysis/gpt-web-20261211-resume16/global-reader.log,
global-cold-disasm.txt, global-strict.txt and global-affected.log.

### Integer reader field bindings (2026-12-12)

The integer arm for `-9945` reads the same character and shot selectors as
its exact float counterpart, at `0x4A5710` and `0x4A5714`. The manifest now
names `g_MeshEffectSelection0` and `g_MeshEffectSelection1` instead of the
obsolete stock aliases. All 135 fields pair by role in the cold diagnostic;
24 sit at displaced offsets and strict replay still rejects the integer
reader. The first-actor X arm uses `MOV EAX, [master]` and then
`MOV EAX, [EAX+0x1C]`, one byte shorter than the native EDX/EAX sequence.
That shift moves 24 table destinations and changes the final alignment.
The rest of the code aligns after pairing address and branch operands.
Moving the volatile qualification to just the master or just the slot
retains the same wrong registers. The float reader passes strict comparison
across all 1,272 bytes and 117 fields in this cold build. See
`global35-{cold-review.txt,float-strict.json,reader-addresses.log}` in
`.analysis/gpt-6.2-sol-dispatch/`.

The pinned C2 trace locates the register choice in `RegAssignDsts`. At the
remote X arm, `NextIntPos` starts at EAX and the master load consumes that
slot. The next load, of actor slot zero, already has EAX assigned and does not
advance the cursor. The remote Y arm then takes ECX for the master and EDX
for the actor. This explains why merely changing the type or spelling of the
coordinate conversion does not recover the native EDX/EAX pair. The traced
link emits the same two complete reader bodies as the cold link. Evidence:
`global43-local-registers-observations.txt` and `global43-local-registers.log`.

### Typed global-reader member accesses (2026-12-14)

The integer -9961 arm reads the signed 16-bit script ID at VM+3A2.
Use the existing AnimationVmView::scriptId member and preserve its
signed conversion rather than indexing a short pointer at 0x1D1.
Both readers now use the established SecondaryMasterView members for
-9947 (+18, interpreted as signed) and -9946 (+70, actor count).
The other two manager fields retain their unresolved meanings.
The complete linked integer and float owners retain 1204 and 1272 bytes,
respectively, identical to their previous linked bodies. The float owner
passes strict replay; the integer owner's existing field-offset gap remains.
Evidence: `.analysis/gpt-web-20261214e/global-float-typed-strict.json`,
`global-int-typed-strict.json` and `global-readers-cold.log`.

### Retained gameplay state reset (2026-12-14)

The independent 420E20 entry clears the complete 0x90-byte state block
at 4A56E0. The existing SecondaryHostSelectionState describes its prefix.
The two subsequent stores set g_SecondaryActorDifficulty and
g_SecondaryPatternPowerUnit to one. The original returns the block address.
The natural full-extent view and existing global identities match the
complete 41-byte contribution, including all five address fields.
Original nominal ownership remains open.
Evidence: `.analysis/gpt-web-20261214l/gameplay-reset-strict.json`.
