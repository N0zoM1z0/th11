# Animation scale-tween setup

`SetAnimationScaleTween` at 0x423120 reproduces its complete 138-byte public
primary-TU PDB owner in the VC9 RTM `/GL` context, with one reviewed linked
field. Its ordinary C++ definition accepts the VM, initial pair, target pair,
duration and mode, in that order. LTCG supplies the native EAX VM, EDX initial,
ECX target and two stack arguments, with RET8.

The body writes duration/mode at VM+1D4/+1D8, copies initial to +1A0/+1A4 and
target to +1A8/+1AC, then resets the timer at +1C0. The control pairs remain
untouched. Lazy timer initialization binds `g_AnimationTimeScale` at 0x4A7948;
its only DIR32 field is at offset103. The complete owner includes all 29
instructions through 0x4231A9 and is followed by six INT3 bytes. Native calls
come from hint processing at 0x421624 and the VM interpreter at 0x44CAA8.

The earlier target-first declaration reversed the private pointer registers.
Keeping initial first and target second recovers every byte. Both source
consumers and the Hint generic probe now pass their values in that order.
Extracting duration/mode/pair/reset operations into the adjacent real helpers
had still emitted 138 bytes with only 24 of 29 instruction forms aligned;
that private experiment was discarded. No register annotations or toolchain
change are needed.

Direct Ghidra review is `.analysis/animation-scale-tween-review-20261201.txt`;
independent PE review is `.analysis/animation-scale-tween-extents-20261201.txt`.
The canonical comparison is
`.analysis/set-animation-scale-tween-scale-integration-strict-20261201.json`.
The two initialized Hint callbacks retain their exact bodies, and the complete
record/update frontiers retain their 27/14-field comparisons at 1,342/1,371
and 654/681 bytes. Their remaining mismatches are separate work.

Canonical unit: `set-animation-scale-tween`. Shared declaration changes affect
130 previously exact units in 61 contexts; adding this unit makes 131/62.
The affected replay with `--file src/AnimationExecution.hpp` passed all
131 units in 62 contexts (2,003 seconds), covering the other changed-source
and probe closures too. The log is
`.analysis/animation-scale-tween-affected-cold-20261201.log`. Each distinct
context was rebuilt once. The original TU partition remains unknown.
