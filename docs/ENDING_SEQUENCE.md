# Ending scene and text construction

## Complete 687-byte text-player constructor

`EndingTextPlayerConstructor` at `0x40F1D0..0x40F47E` is primary exact under
TH11 v1.00a / VC9 RTM `/O2 /Ob1 /EHsc /GL`. The cold linked contribution has
687 bytes and all eighteen address fields replay with zero differences.
Canonical unit: `ending-text-player-constructor`; strict report:
`.analysis/ending-text-player-constructor-strict-20261202.json`; cold build:
`.analysis/ending-text-primary-cold-20261202.log`.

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
In the text-player cold family its complete support contribution is 562/559
bytes, all 27 fields replayed, 299 differences; first 220 bytes agree:
`.analysis/ending-sequence-text-family-cold-20261202-full-replay-20261201.json`.
Reversing the chained callback/link assignments restores the native store
order. Dynamic priority calls in the producer also prevent LTCG from
specializing registration to just 28/52. The next gaps are the positioned-VM
call contract, resource/log callees and scheduling across message allocation.
This owner remains nonexact.
