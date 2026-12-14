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
| 0x428C30 | FrontInf destructor | 465 |
| 0x428E10 | CreateFront | 117 |
| 0x428EB0 | DeleteFront | 28 |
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

## Exact standalone runtime helpers

Three separately bounded entries following the front callbacks match in one
cold context: `PauseFrontAsciiChains` (`428FC0`, 32 bytes),
`SetFrontRuntimeMode` (`428FE0`, seven bytes), and `ReadFrontRuntimeOption4`
(`428FF0`, 13 bytes). They set flag 2 on the three ASCII chains, store the
runtime mode at `+558h`, and extract bit 4 of the input options at `+200h`.
The two runtime helpers use EAX for the receiver; the setter takes the mode
in ECX. No incoming references are known. Cold replay:
`.analysis/front-runtime-helpers-strict-cold-20261204.log`.

## Owner cleanup and creation

`FrontLifetime.cpp` uses actual `StageEmbeddedVm` and `ThreadInfView` members.
The target EH table at 0x49FB08 has two unwind states: 0x48A670 destroys the
thread member at +0x10 and 0x48A67B destroys the VM at +0x30. The normal body
stops the worker, removes both chains, releases documents 5/6/1, deletes the
ASCII owner, releases document 0, saves statistics and deletes the two-buffer
owner at 0x4A8EBC. Member destruction then frees VM storage at +0x430 and stops
the worker again.

VC9 `/EHsc /Ob1 /GL` reproduces the complete 465-byte destructor. `/EHs`
retains two extra EH state stores because C linkage alone does not rule out
exceptions in that mode. Explicitly retaining the ASCII pointer across its
destructor and scalar delete also recovers the native register assignment.
The matching 28-byte singleton deletion uses the same retained-pointer form.
The destructor has 42 reviewed fields, including an owner-qualified EH-static
handler address at 0x48A686. Handler code is not separately accepted.

CreateFront at 0x428E10 matches all 117 bytes with eight reviewed address
fields. Keep `/Ob1` on FrontLifetime and compile its ThreadInfLifecycle
support TU with `/Ob2`. This makes the callee eligible for inlining and
recovers the five member-initializer stores before the embedded VM constructor
call and whole-HUD clear. No C++ source change is needed. The destructor and
singleton deletion remain exact in the same family.

Uniform `/Ob1` previously gave 102 bytes because the thread constructor
stayed out of line. `/Ob2` on FrontLifetime itself put the complete HUD
constructor out of line and gave 70 bytes. The callee's compilation settings,
rather than raising the caller's inline level, resolve this case.
The destructor has four direct callers (creation failure, 0x428E90,
singleton deletion, and 0x42987A); creation is called from 0x42B15E. The raw
reference scan found no incoming calls to singleton deletion. All three
complete bodies and the intervening 18-byte entry at 0x428E90 have distinct
INT3 padding. The latter entry remains unclassified.

Private evidence: `.analysis/front-lifecycle-ghidra-20261130.c`,
`.analysis/front-runtime-review-20261130.txt`,
`.analysis/front-runtime-extents-20261130.txt`,
`.analysis/front-lifetime-extents-20261130.txt`; reproducible canonical units
are in `config/match-units.toml`. Original TU partition and origin attribution
remain indeterminate. The resource worker's register allocation remains open.

## Resource worker frontier

The complete worker at 0x4289E0..0x428B33 is now in `FrontResources.cpp`.
It consumes no argument and returns zero with plain RET on both paths. Its
declaration therefore uses a no-argument cdecl entry; InitializeFront retains
the observed CRT callback cast and context argument. The two stored entry
addresses still bind 0x4289E0.

The worker loads `sig.anm` into slot 1, enables the draw chain and starts its
animation state. It allocates and initializes the ASCII manager, loads
`text.anm` into slot 0 and reads `../../bgm/thbgm.fmt` into the sound manager's
record table. A missing format table logs an error and continues. It then
initializes effects and, when `thbgm.dat` exists, either prepares file music
or publishes the archive name for memory playback. Finally it loads the front
documents, enables the update chain and creates replay leaderboard storage.
Resource/ASCII failure instead publishes runtime mode 3 and enables the
update chain.

The genuine ASCII, VM reset/sprite binding, document/log, resource-loader and
sound producers give a 338-byte candidate against 340 target bytes. The
candidate keeps the HUD in EBP and the ASCII pointer in EDI; target keeps
the HUD in EDI and passes the ASCII initializer's receiver in EAX. Adding
real reset/sprite bodies and generic callers does not change the worker gap.
The 2026-12-14 context also links the real LoadFrontDocuments and replay
leaderboard factory/initialization bodies, and retains the standalone ASCII
factory through a separate probe. The worker stays at 338/340 bytes with 35
address fields; this removes two call-anchor substitutions without resolving
the receiver allocation. See `.analysis/gpt-web-20261214c/front-final-diag.log`.
The same ASCII receiver convention remains open in the standalone lifecycle
context. Strict acceptance rejects the complete PDB extent; no exact credit
is assigned to this worker.

Direct Ghidra span and independent PE review find only the initializer's two
entry-pointer stores, no foreign interior entry or jump table, and twelve
INT3 bytes before InitializeFront. Evidence:
`.analysis/front-resource-thread-review-20261130.txt` and
`.analysis/front-resources-extents-20261130.txt`. This also establishes another
caller of InitializeAsciiManager at 0x428A38, in addition to the previously
known 0x4013F0 factory.

### Shared resource factory and archive name (2026-12-14)

The worker now calls the maintained CreateAsciiManager factory rather
than a duplicate inline body. /Ob2 on its real support TU inlines the
factory and retains the original allocation, initialization and cleanup
calls. The prepared archive path is copied from the same immutable
ten-byte archive name used by FileExists; that query now links its
actual normal-COFF producer. The complete candidate remains 338/340
bytes, with 77/97 operand-sensitive keys and 35 fields. The ASCII
initializer receiver and HUD register lifetime remain open. No existing
exact context consumes the changed worker source.
Evidence: `.analysis/gpt-web-20261214m/front-shared-archive-diag.log`.
