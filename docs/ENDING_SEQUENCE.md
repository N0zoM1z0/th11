# Ending scene and text construction

## Complete 687-byte text-player constructor

`EndingTextPlayerConstructor` at `0x40F1D0..0x40F47E` is primary exact under
TH11 v1.00a / VC9 RTM `/O2 /Ob1 /EHsc /GL`. The cold linked contribution has
687 bytes and all eighteen address fields replay with zero differences.
Canonical unit: `ending-text-player-constructor`; current strict report:
`.analysis/ending-text-player-constructor-seven-context-strict-20261202.json`;
affected cold replay: `.analysis/ending-sequence-seven-affected-cold-20261202.log`.
The initial primary proof used `.analysis/ending-text-primary-cold-20261202.log`.

The 0xF0-byte object contains three real StageTimer members at +04/+18/+2C,
five VM IDs at +40, a script pointer at +54 and a real ThreadInf at +D0.
Default member construction precedes the whole-object memset. ThreadInf's
virtual table and constructor cleanup explain the native EH region; compiling
its support TU with `/Ob2` exposes the same inline construction. The other
family inputs retain `/Ob1`. The real ending initializer supplies the private
stack-this/script boundary and RET8.

Construction creates five VMs from the file at MainRuntime+588, scripts
0x44..0x48, layer 22, using the existing section-9 lock protocol. For each ID,
three separate searches write bytes +41C/+41D to 0x10 and set bit 1 at +408
(`flags2`). It then initializes the script, resets the three timers to -1,
sets its flag bit 0 and selects white text.

The lookup must return immediately on a match in either renderer list; an
outer wrapper clears a missing ID. Accumulating a nullable result and guarding
the second search instead generated 727 bytes and 462 differences. The early
return form recovers all native registers, searches, loop alignment and timer
code. Its first 687-byte candidate differed only because it wrote +404 instead
of +408; correcting the actual field completes the match.

Direct Ghidra review:
`.analysis/ending-text-full-span-review-20261202.txt` and
`.analysis/ending-lifetime-review-20261202.txt`. Independent PE decoding covers
220 instructions. The complete range includes three 3-byte `LEA ECX,[ECX]`
alignments at 40F24D/40F34D/40F38D, omitted from Ghidra's sparse function body.
There are no external interior references; the sole call is 40EE9B. A CC byte
separates the final RET8 from the next entry at 40F480.

The eighteen bindings cover the owner-qualified EH handler at 48A57E,
security cookie, ThreadInf vtable, memset, MainRuntime flags/section/depth,
the source file, VM allocation/initialization/publication, renderer and timer
scale. The handler address is authenticated through MAP Static symbols;
separate handler-code exactness remains open.

## Complete source for the 559-byte ending initializer

`InitializeEndingSequence` at `0x40EC90..0x40EEBE` now has maintained source.
It registers update/draw callbacks at priorities 28/52, acquires the transition
VM, selects one of twelve e00.msg..e11.msg files, updates persistent seen and
completion cells, loads the message and constructs its text player.

The index is `3 * selection0 + selection1`, plus six when the DWORD at
4A573C is zero. The statistics pointer at 4A8EBC supplies indexed bytes at
+2DDEA and an aggregate byte at +2DDF6. The source retains existing global
aliases; the +6 condition alone does not identify good versus bad endings.
The containing scene allocation at 40F080 is 0x28 bytes and publishes 4A8D78.

Full target/reference/neighbor evidence is
`.analysis/runtime-vm-caller-40ec90-review-20261202.txt`.
The complete primary cold contribution now has 559 bytes and all 27 fields
replayed, with seven differences:
`.analysis/ending-sequence-seven-primary-strict-20261202.json`.
The canonical frontier is `initialize-ending-sequence`; its full diagnostic is
`.analysis/ending-sequence-seven-primary-cold-20261202-full-replay-20261201.json`.
Reversing the chained callback/link assignments restores the native store
order. Dynamic priority calls in the producer also prevent LTCG from
specializing registration to just 28/52. The original support candidate was
562 bytes/299 differences, recorded in
`.analysis/ending-sequence-text-family-cold-20261202-full-replay-20261201.json`.

Real ResourceFile/LogBuffer bodies restore their native private EAX filename
and ECX log receiver. Snapshotting the ending index before reading the
statistics pointer prevents an early shared address calculation. Keep the
script-address expression inside `new`: a preceding local calculates it before
allocation, while the target calculates it after allocation. Naming the message
filename also preserves its load before the shared buffer is cleared.

The difficulty address must remain available to aliases in this compilation
context. Passing it through the real variadic log boundary restores the native
statistics store before the difficulty comparison. Without that address escape,
VC9 moves the comparison earlier, leaving twelve additional differing bytes.
This is an observed compiler requirement; the target's original aliasing source
is still unknown. Evidence: `.analysis/ending-alias-trials-20261202.log`.

The remaining bytes are six at 40ED8F..40ED94, where the free positioned-VM
interface reverses file/hidden-result argument preparation, and one SIB byte
at 40EDD2: `[ECX+EAX+2DDEA]` versus `[EAX+ECX+2DDEA]`. Both complete ranges
remain in the comparison. A natural file-member candidate fixes stack roles
but leaves four temporary-register bytes and the SIB byte; it does not close
the factory's own 151/153-byte gap. Evidence:
`.analysis/ending-sequence-member-20261202-full-replay-20261201.json`.
Pointer spelling, typed statistics, unsigned index and reference-returning byte
wrappers did not improve the complete comparison. This owner remains nonexact.
