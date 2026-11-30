# Runtime configuration loading

The complete 542-byte owner at 0x429EB0 is linked exact in
`RuntimeConfiguration.cpp` under VC9 RTM `/O2 /Ob1 /EHsc /GL`: 133 instructions
and 62 reviewed address fields. Its ordinary one-argument stdcall declaration
retains the native stack receiver, EBP lifetime, EAX status and RET4.

The global 60-byte configuration is at MainRuntime +0x1C8 (0x4C3448). Its
layout matches the existing ReplayHeaderStorageView, also used by other
settings owners. The loader initializes this global block, loads `th11.cfg`
from disk, copies all 60 bytes and frees the input before validating its
reported size. Validation requires version 0x110003, size 60, and these
unsigned-byte upper bounds relative to the configuration block:

| Offset | Required value |
| --- | --- |
| +0x1A | less than 2 |
| +0x1B | less than 3 |
| +0x1C | less than 2 |
| +0x1D | less than 4 |
| +0x1E | less than 3 |
| +0x1F | less than 3 |

A valid block publishes its 18-byte defaults at +4 to the canonical storage
at 0x4C93DC. Missing or invalid input emits the corresponding log message and
initializes the global block again. The copy remains before the size check,
as in the original.

The remainder reads compatibility flags at the supplied receiver +0x200 and
its windowed field at +0x114. It logs fog suppression, forced 16-bit textures,
windowed mode, reference rasterization, disabled DirectInput, memory-backed
BGM, disabled vsync and disabled font-environment detection in native order.
It first clears receiver +0x57C, then writes global MainRuntime +0x57C to one
for the no-vsync flag. These receiver/global distinctions are preserved.

It always attempts to write the global 60-byte block back to the same file.
A nonzero WriteWholeFile result emits both original error-log calls and
returns -1; otherwise it returns zero. The first error includes the filename.
Original Japanese messages and the filename were read independently from the
target and bound through their named data addresses.

The small linked context uses the real settings initializer, resource loader,
file writer and both log implementations. Generic callers retain all callee
inputs; no source or header used by earlier exact units changes. The initial
source recovered every instruction without a follow-up codegen adjustment.

Direct Ghidra and independent PE reviews cover the complete body, caller at
0x4455EE, both RET4 exits and two following INT3 bytes. There is no foreign
interior entry or owned table. Strict linked replay covers the complete public
primary-TU PDB contribution, PE/MAP/PDB identity, all 62 fields and all 542
bytes. Evidence: `.analysis/runtime-configuration-review-20261130.txt`,
`.analysis/runtime-configuration-extents-20261130.txt`,
`.analysis/runtime-configuration-build-20261130.log` and
`.analysis/runtime-configuration-cold-20261130.log`.
