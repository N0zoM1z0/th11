# Hint manager lifetime

`HintLifetime.cpp` adds complete source for the 362-byte destruction owner at
0x4210A0, 73-byte factory at 0x421270 and separate 28-byte singleton deletion
at 0x4212E0. The deletion wrapper is linked exact under VC9 RTM
`/O2 /Ob1 /EHsc /GL`, with all three address fields and its full public
primary-TU PDB contribution. The two larger entries remain frontiers.

Destruction unregisters both chain elements with independent flag-guarded
critical-section operations. It walks ten VM IDs, searches both renderer
lists, marks each found VM and its unowned related VMs with 0x04000000, then
clears the ID. Hint mode two calls the separately reviewed save boundary at
0x422650. It frees all sixteen lists and clears g_HintManager. The complete
save body now lives in `HintPersistence.cpp`; its natural
64-bit timestamp and inline write locals reproduce the 64-byte-aligned frame.
Its complete 2,470-byte owner is now exact; the connected lifetime context is described
in [HINT_PERSISTENCE](HINT_PERSISTENCE.md).

The initial source had the correct 362-byte length but used different loop
registers and DEC/ADD/TEST instead of ADD/SUB/JNE. In the comma update of the
countdown loop, advancing the ID pointer before decrementing the count
recovers the native allocation and the first 90 instructions. The resulting
body has all 102 native instructions, but restores registers before the final
save/list calls rather than after them. This tail scheduling remains open.

The factory allocates 0x1A8 bytes, constructs HintInf and initializes it. A
nonzero initialization result destroys and frees a nonnull object, then
returns null; success returns the object. Its maintained context links the
real constructor, initializer, destructor, list release and chain bodies.
It emits 69 rather than 73 bytes: ESI is saved only around construction, and
the target's PUSH/POP ECX stack slot is absent.

The exact deletion wrapper saves the global pointer, invokes destruction and
frees that saved allocation when nonnull. The called destruction clears the
global. It has no explicit status result. The adjacent 20-byte entry at
0x4212C0 also frees an object and returns its old address; its original
compiler-generated role needs separate review before source registration.
The same helper shape at 0x420370 for GameInf motivated an owning C++
destructor experiment. Defining HintInf::~HintInf, using ordinary delete on
initialization failure and directly invoking the member destructor during
singleton deletion leaves both larger bodies unchanged at362/69 bytes, with
the same tail and stack differences. The experiment was reverted; nominal
member spelling alone does not recover the missing context.

Direct Ghidra and independent PE reviews cover all three complete bodies,
incoming calls, returns and padding. No foreign interior entry or owned table
was found. Evidence: `.analysis/hint-lifetime-review-20261130.txt`,
`.analysis/hint-deletion-review-20261130.txt`,
`.analysis/hint-lifetime-extents-20261130.txt`,
`.analysis/hint-deletion-extents-20261130.txt`,
`.analysis/hint-lifetime-loop-build-20261130.log` and
`.analysis/hint-and-game-lifetime-cold-20261130.log`. The latter replays only
the new exact wrapper and the four game-lifetime units whose source comment
was corrected after reviewing the scene cleanup's global-pointer store.

The connected save producer returns the native zero result and preserves the
stack receiver. Linking it and the shared-file producer leaves destruction at
362 bytes with the same early register restoration, and creation at 69/73.
The existing deletion wrapper cold-replays exactly in the updated context;
evidence is `.analysis/hint-persistence-lifetime-final-cold-20261201.log`.
