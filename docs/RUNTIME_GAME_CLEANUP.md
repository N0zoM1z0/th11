# Runtime game scene cleanup

The complete 1,203-byte owner at 0x41FE10 now has source in
`RuntimeGameCleanup.cpp`. Its maintained VC9 RTM `/O2 /Ob1 /EHsc /GL`
frontier produces 1,201 bytes and 336 instructions versus 329 native
instructions. It receives GameInf on the stack and retains RET4. No exact
credit is declared.

Cleanup saves gameplay statistics, resets the animation scale, clears two
stage flags and both post-draw callbacks, then handles the next scene.
Scenes10/11 create the ASCII transition VM at (480,392,0) if absent and
retain the restart flag when stage variants agree. Scene12 starts the
transition and selects partial reuse; scenes4/16 only start the transition.
Scene14 starts it, increments and caps the stage bonus at nine when variants
differ, and sets the restart flag.

The normal branch destroys recording state except for scenes15/16, both
stages, pause, HUD, player, bullets, items, lasers, hints and replay browser.
The reuse branch releases HUD resources, destroys only the secondary stage,
assigns the primary stage into that slot, resumes the retained pause/bullet/
record chains and clears just the item array (0x265E50 bytes at +0x14).
Depending on flags, it destroys or prepares the script master, then destroys
the auxiliary owner, stage auxiliary and spell owner.

Both GameInf chain elements are removed under separately tested runtime
locks. Cleanup then clears g_Game at0x420263, conditionally queues sound
command3/4 with the native dummy text, sets the clear color and publishes
the title initialization state. The saved allocation is freed by the outer
deletion wrapper after this function returns; see
[RUNTIME_GAME_LIFETIME](RUNTIME_GAME_LIFETIME.md).

## Remaining code generation differences

The first context, with real direct destructors, chain removal, sound queue
and positioned-VM creation, produced1,207 bytes. Adding the real allocator,
script binder and VM publisher changes it to1,211. It recovers the native
cached bit2 constant and first32 diagnostic instruction keys, but several
concrete gaps remain:

- The scene4/16 transition call block merges into another transition block.
- Global C++ delete expressions add pointer copies before several destructors.
- Player-storage destruction receives its pointer in EAX instead of on the
  stack; this changes the allocation register kept across the call.
- The positioned-VM helper still differs in hidden-result argument order,
  saved-register placement and its temporary stack slot (151/153 bytes).
- Resume-chain loads and small late register choices remain different.

An explicit bonus comparison against ten recovers the native bound, separate
sound-command statements recover the immediate-push branches, and a signed
byte extraction recovers the native MOVSX for clear-color selection. These
local improvements do not resolve the full owner. A normal-COFF diagnostic
for positioned-VM creation has a different hidden-result ABI and RET20,
so it cannot replace the target's private RET16 boundary.

The context contains ordinary generic consumers of the real destructor and
VM interfaces. Existing exact units' compilation inputs are unchanged.
Direct Ghidra and independent PE reviews cover three incoming calls, every
branch/return and following padding; no foreign interior entry or owned
table was found. Evidence:
`.analysis/runtime-game-scene-boundaries-review-20261130.txt`,
`.analysis/runtime-game-cleanup-extents-20261130.txt`,
`.analysis/runtime-game-cleanup-producers-build-20261130.log` and
`.analysis/runtime-game-cleanup-producers-diff-20261130.txt`.
After restoring the shared VM reset's duration assignments, the active
cleanup context was rebuilt and remains at1,211/1,203 bytes. Its current
diagnostic is `.analysis/runtime-game-cleanup-reset-dependency-diff-20261130.txt`.

The raw reference review also finds the unreferenced deletion wrapper at
0x420370, whose call at0x420372 enters this owner. Raw interior-address hits
are unaligned fragments crossing neighbouring data words: the float32.0
constant and tables containing scalar0x42. They are not pointer cells or
code entries. The instruction and aligned-word evidence is in
`.analysis/runtime-game-cleanup-reference-refinement-20261130.txt`.

Binding the transition ID field as a reference before VM creation keeps its
address in ESI across the call, matching the target and removing a global
reload. The current owner is 1,201 bytes and 336 instructions; strict comparison
rejects its extent. The full diagnostic aligns 250 instruction keys, which
is useful for locating gaps but gives no exact credit. Evidence:
`.analysis/runtime-game-cleanup-transition-reference-build-20261130.log`,
`.analysis/runtime-game-cleanup-transition-reference-strict-20261130.err` and
`.analysis/runtime-game-cleanup-transition-reference-diff-20261130.txt`.

A manual destructor/free template left the pointer copies unchanged. Modeling
the positioned factory as a file member corrected one callee stack ordering
but left the factory at 151/153 bytes and changed caller allocation. Direct
member calls with a generic consumer still left the transition helper's
vector/result slots different. Those shared-source experiments were reverted;
only the field reference remains. The target factory receives position in
EAX, file in stack argument one and hidden result in argument two. Its
transition caller reuses the incoming X argument slot for that result.
