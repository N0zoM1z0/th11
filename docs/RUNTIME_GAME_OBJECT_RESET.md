# Gameplay laser release and master reset

Three complete owners in `RuntimeGameObjectReset.cpp` are linked exact under
VC9 RTM `/O2 /Ob1 /EHsc /GL`: laser unlink at 0x41F7F0 (23 bytes), gameplay
laser release at 0x41F810 (68), and master reset at 0x41F880 (65). Their full
156 bytes and four address fields pass strict comparison and one cold family.

The release starts at the existing LaserInf head.next, saves each next pointer
before the virtual call at vtable offset 0x10, then unlinks and deletes that
laser. Reusing LaserDataInf::Unlink reproduces both the loop and the separate
unlink helper. The loop uses Unlink directly; it does not update the manager's
tail or count through LaserInf::Remove. The two gameplay callers are at
0x42046F and 0x4205AC. Source keeps their existing ReleaseSecondaryGameplayObjects
declaration.

Master reset restarts the StageTimer at +0x50, including its lazy scale-pointer
initialization, clears the actor-list first/last pointers at +0x68/+0x6C, and
returns zero. The scene initializer calls it at 0x41FCD8. A source-local view
describes these fields without changing the shared master header.

Direct Ghidra and independent PE reviews cover all bodies, calls, returns and
CC neighbours, with no foreign interior entry or owned table. Evidence:
`.analysis/runtime-game-hud-followup-review-20261130.txt`,
`.analysis/runtime-game-object-reset-extents-20261130.txt`,
`.analysis/runtime-game-object-reset-build-20261130.log` and
`.analysis/runtime-game-object-reset-cold-20261130.log`.
