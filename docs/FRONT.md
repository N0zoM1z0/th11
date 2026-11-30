# Front HUD

The Japanese TH11 v1.00a `front.cpp` HUD lives at `g_Front` (0x4A8E98).
Its 0x478-byte layout contains update/draw chain pointers at +8/+0xC,
`ThreadInf` at +0x10, an embedded animation VM at +0x30, an animation ID at
+0x464, and the loaded file, two initialization states and frame counter at
+0x468..+0x474. `src/Front.hpp` describes these fields without changing shared
animation or thread layouts.

## Runtime functions

| Address | Function | Complete bytes |
| --- | --- | ---: |
| 0x428B40 | InitializeFront | 238 |
| 0x428ED0 | UpdateFront | 83 |
| 0x428F30 | DrawFront | 103 |
| 0x428FA0 | FrontUpdateCallback | 10 |
| 0x428FB0 | FrontDrawCallback | 10 |

Initialization registers update priority 3 and draw priority 53, stops the
previous worker and starts 0x4289E0 with the HUD as context. The first update
ensures runtime surfaces, enables the three ASCII chains, clears runtime flag
0x2000 and changes the runtime mode to 4. Drawing creates script 0 on layer 22
when the file state is 1, starts the overlay at (480, 392) when its state is 1,
and advances the frame counter. The two fastcall adapters naturally move ECX
to ESI and EDI respectively in the VC9 RTM `/GL` context.

The `FrontRuntime` diagnostic family links the real chain registration,
thread-stop and VM factory bodies. Generic callers preserve their shared
parameters. Each unit compares its complete public primary-TU PDB contribution
and all address fields: ten for initialization, six for update, four for draw
and one for each adapter. Update's three interior runtime addresses are bound
to `g_MainRuntime` with addends +0xB80, +0x590 and +0x558.

Direct Ghidra review and independent PE disassembly cover every branch and
return, the adjacent INT3 padding and incoming references. The initializer is
called by 0x428E5F; each runtime body has only its adapter as a caller, and each
adapter is referenced by the initializer. There are no jump tables or foreign
interior entries. A raw unaligned match at 0x4A7AB5 for 0x428C00 crosses adjacent
floating-point data (70.0 and 100.0), rather than identifying an interior code
entry. Ghidra missed the draw adapter as a function, so its full ten-byte row
was added independently of the auto-inventory.

Private evidence: `.analysis/front-lifecycle-ghidra-20261130.c`,
`.analysis/front-runtime-review-20261130.txt`,
`.analysis/front-runtime-extents-20261130.txt`; reproducible canonical units
are in `config/match-units.toml`. Original TU partition and origin attribution
remain indeterminate. The resource worker, destructor and creation path are
the next lifecycle work.
