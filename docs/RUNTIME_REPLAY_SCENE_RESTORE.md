# Replay stage setup and restoration

The complete 297-byte owner at 0x436F30 is linked exact in
`RuntimeReplaySceneRestore.cpp` under VC9 RTM `/O2 /Ob1 /EHsc /GL`. All 73
instructions and 22 address fields pass strict comparison and one cold family.
Its sole caller is the alternate gameplay initialization path at 0x41FC98.

Recording mode zero allocates a cleared 0x90-byte stage record, publishes it
in the current stage slot, copies the RNG seed, resets its call count, writes
the stage number and copies bit zero of MainRuntime+0x564 into record+0x8C.
Playback mode one resets both event cursors and the link counter, restores
the RNG seed, score, signed power capped at the current maximum, scaled player
value, signed lives, flags, bonus and extra score. Other modes return directly.

The first source used separate global names and emitted only 278 bytes.
Accessing stage through the established game-state root at +0x48 restores
native reloads and the 297-byte length. Using that same root for the restored
values recovers further register and memory scheduling. An inline RNG-counter
reset taking RandomStateView* recovers all but one store. Finally, reading the
source-mode field through g_MainRuntime+0x564 restores the stage-number write
before the mode-bit update. The separate global alias instead lets that write
move after the update. Simple stage/mode setter members did not fix it and
were reverted. These compiler observations support keeping the container
views; original nominal classes and TU partition remain unknown.

Direct Ghidra and independent PE review cover both returns and seven following
CC bytes. Three raw unaligned interior matches cross ADD instructions or
adjacent floats; none is an entry or owned table. Evidence:
`.analysis/runtime-replay-scene-restore-review-20261130.txt`,
`.analysis/runtime-replay-scene-restore-extents-20261130.txt`,
`.analysis/runtime-replay-scene-restore-reference-refinement-20261130.txt`,
`.analysis/runtime-replay-scene-restore-runtime-mode-build-20261130.log` and
`.analysis/runtime-replay-scene-restore-cold-20261130.log`.
