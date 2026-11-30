# Runtime depth-write and synchronization helpers

Six independent entries missed by the initial inventory reproduce all 252
bytes under VC9 RTM `/O2 /Ob1 /EHsc /GL` in `RuntimeDeviceControl.cpp`.
The small context links the real render-batch flush and worker-stop bodies.

| Address | Function | Bytes | Address fields |
| --- | --- | ---: | ---: |
| 0x42A340 | EnableRuntimeDepthWrite | 54 | 2 |
| 0x42A380 | DisableRuntimeDepthWrite | 54 | 2 |
| 0x42A3C0 | SetRuntimeRenderState | 34 | 2 |
| 0x42A590 | StopMainRuntimeThread | 16 | 1 |
| 0x42A7B0 | InitializeRuntimeCriticalSections | 47 | 1 |
| 0x42A7E0 | DeleteRuntimeCriticalSections | 47 | 1 |

Depth-write enable tests whether runtime +0x994 differs from one; disable
tests whether it is nonzero. On a change each flushes the global render batch,
writes its cached value and returns SetRenderState(ZWRITEENABLE, value).
Otherwise it returns zero. The two ordinary source declarations acquire the
target EDI receiver through LTCG. Early-return source initially placed the
zero return before the changing path. Writing the change as the conditional
block and leaving the zero return at the end restores the complete target
layout at the same 54-byte length.

The generic state setter always flushes, then forwards any state/value pair.
It retains three stack inputs and tail-jumps through the device vtable; the
ordinary stdcall declaration reproduces this boundary without a special ABI.
The worker wrapper takes its runtime in EAX and passes the embedded +0x7F0
worker to the full stop implementation in ESI.

The synchronization helpers set/clear runtime flags bit 0x8000 before walking
all twelve critical sections at +0x810, in ascending 24-byte steps. Neither
changes the separate depth bytes. The observed EAX entry, EBX cached import,
ESI cursor, EDI countdown and loop alignment reproduce naturally.

Direct Ghidra review covers the containing span; its three incoming calls
enter the separate 0x42A500/0x42A640/0x42A740 owners. No call enters inside
these six bodies. A raw four-byte match for interior address 0x42A800 at
0x4980C9 crosses the floats 84 and 160 at 0x4980C8/0x4980CC. The original
FLD at 0x43FE07 reads 0x4980C8 as a float, so this is a data coincidence,
not an interior code reference. Every return or virtual tail call, adjacent
padding and full extent was independently reviewed; no owned table exists.

Strict linked comparison authenticates all complete public primary-TU PDB
contributions, PE/MAP/PDB identity, nine address fields and all 252 bytes.
Evidence: `.analysis/runtime-device-control-review-20261130.txt`,
`.analysis/runtime-device-control-extents-20261130.txt`,
`.analysis/runtime-device-control-branches-build-20261130.log` and
`.analysis/runtime-device-control-cold-20261130.log`.
