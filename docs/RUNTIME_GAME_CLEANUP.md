# Runtime game scene cleanup

The complete 1,203-byte target owner at 0x41FE10 remains a frontier.
The latest complete support contribution in the player-lifetime cold family
has 1,207 bytes and 972 differences after all 120 address fields replay.
This is support-owner diagnostic evidence; it does not establish a primary
exact owner. The earlier primary context had 986 differences before the
player member-lifetime repair. Current report:
`.analysis/runtime-cleanup-final-player-lifetime-support-full-replay-20261201.json`.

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

## Player member lifetime restores the native argument boundary

The player destructor at 0x430010 is now a real member of the physical
0x8D24-byte owner. Its two VM members supply the native unwind states and
recover the stack owner/RET4 boundary. Cleanup invokes that member directly.
The old 357-byte support body had no VM unwind frame; `/EHs` and the real
factory alone left it unchanged. Real document cleanup and VM marking alone
gave 347 bytes, still with two returns. These were useful failed controls.
See [player lifetime](SECONDARY_PLAYER_INITIALIZATION.md#complete-player-member-destructor-2026-12-01)
for the complete owner comparison and source requirements.

The cleanup owner's complete support contribution in the destructor's cold
family remains 1,207/1,203 bytes. All 120 fields replay with 972 differences,
down from 986 in its previous primary context; the player call now has the
native push/RET4 boundary. This is a support-owner diagnostic. Its
positioned-VM creation, transition blocks and other delete receiver copies
remain different. Evidence:
`.analysis/runtime-cleanup-final-player-lifetime-support-full-replay-20261201.json`.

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
