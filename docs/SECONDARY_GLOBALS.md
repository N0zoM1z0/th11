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
float owner. The two new motion/distance helper bodies reproduce the observed
operations and private pointer registers; their own stack frames remain open.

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
Its adjacent integer/float destination methods at `4173A0` and `4179B0` are also
reviewed in Ghidra and are useful remaining work. Original class names and TU
partition remain unknown.
