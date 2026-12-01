# Runtime game scene cleanup

The complete 1,203-byte target owner at 0x41FE10 remains a frontier. The
maintained VC9 RTM `/O2 /Ob1 /EHsc /GL` cold body has 1,207 bytes and 336
instructions versus 329 native instructions. Complete diagnostic replay of
all 120 address fields finds 986 differing byte positions. Strict ownership
comparison rejects the size; no exact credit is declared.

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

Both GameInf chain elements are removed under independent conditional runtime
locks. Cleanup then clears g_Game at0x420263, conditionally queues sound
command3/4 with the native dummy text, sets the clear color and publishes
the title initialization state. The saved allocation is freed by the outer
deletion wrapper after this function returns; see
[RUNTIME_GAME_LIFETIME](RUNTIME_GAME_LIFETIME.md).

## Direct chain fields recover the native reloads

Read each pause, bullet and recording chain field in both its null test and
flag update. The old const-reference helper let VC9 retain the pointer from
the test. Direct expressions recover the six native memory-test/load pairs.
After complete owner/field replay, the relocated candidate's 104-byte resume
region agrees with native 0x4200BC..0x420123.

The prior helper body was 1,201/1,203 bytes with 975 differences. Later byte
and branch shifts increase that count after the local repair. Preserve the
restored reads while fixing the other blocks. Only this isolated context
needed cold compilation; no existing exact context consumes the changed
source. Evidence:
`.analysis/runtime-cleanup-direct-resume-canonical-cold-20261201.log`,
`.analysis/runtime-cleanup-direct-resume-canonical-full-replay-20261201.json` and
`.analysis/runtime-cleanup-direct-resume-local-observation-20261201.txt`.

## Remaining code generation differences

- Transition calls have a different block order. Both owners contain three
  `StartMenuTransitionOverlay` calls; the earlier merge hypothesis was wrong.
- Global delete expressions add pointer copies before several destructors.
- Player-storage destruction has a different physical argument boundary.
- Positioned-VM creation has different hidden-result argument order, saved
  registers and temporary slot placement (151/153 bytes in this context).
- Small late register choices remain different.

Keep the real VM allocator, script binder and publisher: they recover the
cached bit2 constant. Binding the transition-ID field as a reference preserves
its address in ESI across creation. The target positioned factory receives
position in EAX, file in stack argument one and hidden result in argument two;
the transition caller reuses its incoming X argument slot for that result.
A normal-COFF control has RET20, unlike native RET16, and cannot replace it.

Explicit signed bonus comparison against ten, separate sound-command branches
and signed-byte clear-color extraction recover their native operations.
Typed and void-address destructor/free templates retain the old pointer
copies. A semantically equivalent switch adds dispatch tables absent from the
target: 1,221 bytes, 123 fields and 1,121 differences. Keep the if form.
A file-member factory model changes caller allocation and leaves the factory
at 151/153 bytes. Relevant controls:
`.analysis/runtime-cleanup-dataflow-trials-20261201.py`,
`.analysis/runtime-cleanup-transition-switch-20261201.py` and
`.analysis/runtime-game-cleanup-positioned-member-diff-20261130.txt`.

## The player destructor's VM unwind lifetime needs reconstruction

Direct Ghidra review of 0x430010 shows a 415-byte body, an owner load from
`[ESP+0x24]` after its EH prologue, and RET4. Its guessed thiscall signature
does not describe that physical argument. The cleanup family instead emits
a 357-byte support body using EDI, no EH frame and two plain returns.
Changing only this support TU to `/EHs`, or adding the actual player factory,
leaves both bodies unchanged. Real document destruction and VM marking give
a 347-byte player body using EBX and still two plain returns; cleanup becomes
1,200/1,203 bytes with 977 differences. These controls remain private.
Next inspect how the two embedded VM members supply the native unwind states
before revisiting caller allocation. Evidence:
`.analysis/runtime-game-cleanup-abi-review-20261201.txt`,
`.analysis/runtime-cleanup-player-storage-ehs-20261201.log`,
`.analysis/runtime-cleanup-player-factory-consumer-20261201.log` and
`.analysis/runtime-cleanup-actual-document-and-marker-full-replay-20261201.json`.

## Complete target review and private probe inputs

Direct Ghidra and independent PE review cover 0x41FE10..0x4202C2, all known
incoming calls, returns and following padding. There is no foreign interior
entry or owned table. The deletion wrapper at 0x420370 calls this owner at
0x420372. Raw interior-address hits are unaligned fragments across data words,
not pointer cells. Reviews:
`.analysis/runtime-game-scene-boundaries-review-20261130.txt`,
`.analysis/runtime-game-cleanup-extents-20261130.txt` and
`.analysis/runtime-game-cleanup-reference-refinement-20261130.txt`.

Scratch sources live in a private subdirectory to avoid the existing
`.analysis/PauseContinueMenu.hpp` shadowing the maintained header. Reused
objects are selected from declared support sources; an old, undeclared
`support-23-MenuPracticeStageSupport` object also remains in this family.
