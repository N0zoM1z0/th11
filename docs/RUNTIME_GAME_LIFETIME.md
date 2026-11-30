# Runtime game creation and loader lifetime

Four complete owners reproduce all 276 target bytes under VC9 RTM
`/O2 /Ob1 /EHsc /GL` in `RuntimeGameLifetime.cpp`.

| Address | Function | Bytes | Address fields |
| --- | --- | ---: | ---: |
| 0x4202D0 | CreateRuntimeGame | 99 | 7 |
| 0x420340 | DeleteRuntimeGame | 38 | 4 |
| 0x42A500 | StartRuntimeGameThread | 134 | 18 |
| 0x41FE00 | RuntimeGameThreadEntry | 5 | 1 |

Creation allocates 0x78 bytes. Its inline construction clears bit zero at
+0x20, initializes the 60-byte settings block at +0x24, then zeroes the whole
object. The settings initialization remains before the outer zeroing in the
target and source. A source-local derived view expresses this construction
and cleanup without changing the shared GameInf header.

The factory resets the global frame-delay index at MainRuntime +0xB80,
evicts managed D3D resources, sets GameInf flag2, publishes g_Game at
0x4A8E88, stores the supplied mode at +0x74 and starts the loader. Its mode
is a stack argument and the complete body ends in RET4. The deletion entry
also resets the frame-delay index; if g_Game is present, it invokes the
reviewed scene cleanup at 0x41FE10 and frees the saved allocation. The wrapper
has no direct g_Game store; scene cleanup clears that global at 0x420263.

Thread startup conditionally enters MainRuntime critical section six and
increments its depth byte. It stops the embedded worker at +0x7F0, publishes
the entry address at worker +0x18, sets pending=1/stopRequested=0 and launches
`_beginthreadex` with a null argument, flags zero and the embedded ID cell.
It then conditionally leaves the same section, decrements its depth byte and
returns zero. The real 101-byte stop implementation and settings initializer
are linked in the small context with generic callers.

The published entry at 0x41FE00 is a complete five-byte jump to 0x41F8F0.
Review of the full 1,292-byte initializer confirms zero explicit arguments,
ordinary RET exits and status 0/-1. The source therefore keeps a zero-input
cdecl entry and the observed CRT callback pointer conversion, as with the
existing resource-worker code. The separate scene cleanup consumes one stack
receiver and returns with RET4. Its 1,203-byte body also removes scene owners
and callbacks before clearing g_Game.
Its complete source and current codegen gaps are now recorded in
[RUNTIME_GAME_CLEANUP](RUNTIME_GAME_CLEANUP.md).

All four bodies matched on the first build. Direct Ghidra and independent PE
reviews cover every branch, call or entry publication, return and adjacent
padding. No foreign interior entry or owned table was found. The five-byte
entry was absent from the initial inventory and now has its own ledger row.
Strict linked replay authenticates complete public primary-TU PDB
contributions, PE/MAP/PDB identity, all 30 fields and all 276 bytes. Evidence:
`.analysis/runtime-game-creation-review-20261130.txt`,
`.analysis/runtime-game-thread-start-review-20261130.txt`,
`.analysis/runtime-game-scene-boundaries-review-20261130.txt`,
`.analysis/runtime-game-lifetime-extents-20261130.txt` and
`.analysis/runtime-game-lifetime-cold-20261130.log`.
