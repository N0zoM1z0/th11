# Secondary ECL debug owner lifecycle — TH11 v1.00a

The original Japanese executable has a debug-session object with two
chain pointers at +8/+C, an embedded runtime thread at +0x10, a
separately allocated filename table at +0x34 and signed filename
count at +0x38. The existing partial `SecondaryEclDebugView` in
`src/SecondaryGameplay.hpp` already models those original offsets.
All source changes use **natural C++** and the pinned VC9 /GL toolchain.

## HUD checkpoint (2026-11-18)

By this checkpoint, the HUD exact owners included the 208-byte constructor, 150-byte
factory, 101-byte dialogue release, 339-byte chain registrar, 336-byte
visual initializer, 105-byte front draw, 10-byte callback, 129-byte
resource finalizer and 28-byte global destroy. The remaining large HUD
owners are the 1,619-byte animation initializer (1,619/403 candidate),
the 468-byte precleanup (477/130 candidate) and the 729-byte destructor
(741/195 candidate). Those were the candidate sizes at this checkpoint;
see the later HUD sections below for subsequent source and compiler evidence.

## Filename-array leaf (0x40CFE0, 83 bytes)

`ReleaseSecondaryDebugFilenames` in
`src/SecondaryDebugFilenameCleanup.cpp` now covers the entire
83-byte native leaf. If the table exists, it iterates its signed
count, frees each non-null filename and sets its slot to zero.
Afterward it separately checks, frees and clears the table pointer.
A null table has no side effects; a nonpositive signed count
skips the inner loop but not the table release.

Direct Ghidra review of the complete 40CFE0..40D032 target verified
two callers, one native free callee, no unrelated interior refs,
the terminal RET and following CC alignment. The bounded real-caller VC9 /GL producer now generates
**all 83 original bytes exactly**. The selected cold strict
linked-PE replay validates both real CRT `free` calls at +1C/+3D,
all other owner bytes, the PDB section contribution and current
source/tool receipts, with **zero differences**. The recovered local
`char *filename` value preserves native load/test/free/slot-zero
scheduling: a direct repeated indexed expression instead generated
87 bytes. This is a genuine natural C++ improvement, not ASM or
padding. The leaf is now canonical exact under unit
`release-secondary-debug-filenames`.

## Exact debug-session registration and update callback (2026-12-04)

The factory calls `RegisterSecondaryDebugSessionChains` at `40D590`. The
195-byte registrar (`40D250..40D312`) selects stage row zero, clears both
variant fields, and registers separate 36-byte update and draw nodes at
priorities 5 and 44. It publishes the two node pointers after registration.
The update callback at `40DDD0..40DDD4` passes ECX through a tail jump to
`UpdateSecondaryEclDebug` (`40D600`). The draw callback at `40DDE0` and the
larger update and draw bodies remain non-exact.

Using independent dynamic priorities with the real chain helpers recovers
the native ESI node and EBX priority convention, as for the replay browser.
One cold build passed strict replay for the complete registrar (ten fields)
and update callback (one field). Native reviews are in
`.analysis/hud-pre-destruction-gap-20261204.txt`,
`.analysis/debug-session-registration-caller-20261204.txt`, and
`.analysis/debug-session-registration-callbacks-20261204.txt`;
scoped replay: `.analysis/debug-session-registration-strict-cold-20261204.log`.

## Exact debug-session factory (0x40D570, 68 bytes)

`CreateSecondaryDebugSession` allocates a `0x710`-byte owner, then calls the
registrar even if allocation returned null. A nonzero registration result
calls the ordinary destructor and scalar delete for a non-null owner, then
returns null. The allocator, constructor, registrar, destructor and delete
are the five reviewed fields. In the cold `/GL` build with the real lifetime
and registration producers, all 68 bytes match.

The complete 155-byte constructor at `40D1B0` constructs the thread and
three selection records, then the embedded VM at +2C8. Only afterward does
it clear the whole object, set bit 2 and publish the global session. The
physical selection defaults include count 999 and wrap enabled. The current
constructor emits 155 bytes with all four fields, but its selection stores
are scheduled differently (46 differing bytes). Using a member initializer
list made VC9 retain a loop instead (69 bytes).

The direct reviews are `.analysis/hud-pre-destruction-gap-20261204.txt` and
`.analysis/debug-session-creation-entries-20261204.txt`. The factory ends
before twelve CC bytes; the separate deleting entries at `40D5C0` and
`40D5E0` are not part of it. Cold replay of the factory and four exact
consumers of the changed header passed:
`.analysis/debug-session-creation-affected-cold-20261204.log`.

## Exact debug-session deleting entries

Both 18-byte entries after the factory are distinct owners. `40D5C0` takes a
non-null session, destroys and frees it, and returns its former address.
`40D5E0` is the optional deletion path: a null receiver goes directly to RET.
Neither has a known incoming reference. Their ordinary C++ lifetime forms
recover the private ESI receiver when linked with the real session destructor.

A single cold build replays both complete bodies and their two call fields
each (`40D320` destructor, `45FD49` scalar delete) with zero differences.
Review: `.analysis/debug-session-creation-entries-20261204.txt`. Proof:
`.analysis/secondary-debug-session-delete-strict-cold-20261204.log`.

## Full secondary debug-session destructor (0x40D320, 462 bytes)

`src/SecondaryDebugSessionLifecycle.cpp` now owns the complete
462-byte original destructor through a genuine natural C++
`SecondaryEclDebugOwner` class. Its 0x710-byte physical layout
retains the same fields already used by the non-owning
`SecondaryEclDebugView`: update/draw chains at +8/+C,
embedded thread at +10, filenames/count at +34/+38 and
an embedded script VM at +2C8 (its storage pointer is +6C8). The owning thread member has a **real
virtual C++ destructor**, so compiler-generated destruction writes
its genuine vtable pointer and calls the existing
`StopRuntimeThread` rather than hardcoding the original vtable
address or emulating its instructions.

Native teardown order is preserved:

1. Release every allocated filename via the separate 83-byte
   `ReleaseSecondaryDebugFilenames` owner.
2. Unregister update and draw chains separately, retaining the
   conditional runtime critical-section enter/leave operations
   and their independent post-callback flag checks.
3. Destroy and delete the existing HUD, player storage, scene
   projectile pool, enemy master, auxiliary stage, attraction
   items and replay browser **in that order**. Each owner calls
   its genuine separately bounded original destructor before
   `operator delete`.
4. Clear the debug-session singleton at 4A8D70 and let ordinary
   C++ member destruction release the embedded VM's +0x6C8 storage
   and stop the embedded thread.

There are **no invented second singleton globals** and no
naked/ASM machine-code wrappers. The original 462-byte span,
14 callee sites, SEH ownership, boundaries and neighboring
alignment were reviewed directly.

**Canonical exact (2026-11-27)** under unit
`secondary-debug-session-destructor`. The last difference was the
compiler-generated initial EH state (native 1, candidate 0). The native
FuncInfo at 0x49FD7C has two unwind states: state 0 destroys the ThreadInf
member at +0x10 (0x459410) and state 1 destroys a `StageEmbeddedVm` at
+0x2C8 through the out-of-line 0x402170. The body's final "free +0x6C8, then
clear it" is that member's inline destructor (0x2C8 + 0x400 = 0x6C8), not
hand-written cleanup. Declaring the real member and dropping the explicit
free gives all 462 bytes; the 46 reviewed fields include the owner-named EH
handler (MAP static), the security cookie, chain/critical-section globals
(`g_MainRuntime` +0x590/+0x810/+0x930), 14 callees and the thread vtable at
0x4978D0. The 83-byte filename leaf in the same TU was cold-replayed and
remains exact. Evidence: `.analysis/claude-debug-session-destructor-exact.log`.

Method note: when only the initial EH state differs, decode the native
FuncInfo unwind map first; each state names a member offset and destructor,
and an inlined member destructor may already be present as ordinary-looking
body code.

## Full 729-byte debug HUD destructor at 0x41AFC0

The original HUD singleton at 0x4A8D84 has a natural C++ owning type,
SecondaryDebugHudOwned, implemented in src/SecondaryDebugHudLifetime.cpp
and its companion header. It shares physical storage with the existing
non-owning HUD views.

The three real StageEmbeddedVm arrays contain 9, 2 and 4 elements at
+0x10, +0x25E4 and +0x2E4C; each VM is 0x434 bytes. The separate sixteenth
VM is at +0x3F1C. Compiler-generated member destruction releases the
arrays in reverse order 4, 2, 9.

The native body calls the separately bounded 0x41AD30 precleanup,
unregisters update/draw/overlay chains, releases two animation IDs,
visits eight tracked renderer IDs, marks matching VMs in both renderer
lists using the owner marker at +0x444C, clears the HUD singleton, and
frees optional storage at +0x431C. The source retains the real C++ owner
and all 16 embedded VM lifetimes.

A focused VC9 /GL experiment produced a 741-byte / 195-instruction
candidate against the native 729-byte / 195-instruction owner. That result
remains nonexact; the tracked source currently uses the shared
`UnregisterHudChain` helper. Older uncommitted experiments are not pending
working-tree changes.

## Exact attraction-item pool reset (0x40D040, 25 bytes)

`src/SecondaryDebugItemReset.cpp` now restores the complete native
`ResetSecondaryGameplayItems` body with an ordinary
`memset(g_SecondaryAttractionItems + 0x14, 0, 0x265E50)` call.
This retains the existing pool's original header and clears the
contiguous item data without changing the object layout.
The source does not contain hand-coded machine bytes or padding.

Selected cold pinned VC9 RTM normal-COFF replay confirms the entire
**25/25 bytes** match original TH11 1.00a. The original DIR32
global-pointer field at +01 resolves to 0x004A8E90 and REL32 at
+11 resolves to CRT memset at 0x0046A720. Both fields are
independently reviewed, with zero unmatched bytes. The exact
unit is `reset-secondary-gameplay-items`; nominal original
class/translation-unit attribution is still indeterminate.


## Player-chain pause and emitter reset (0x40D190, 31 bytes)

`src/SecondaryDebugPlayerPause.cpp` reconstructs the complete native
`PauseSecondaryGameplayPlayer` function with ordinary C++. It captures
the *existing* player singleton at 4A8EB4, sets bit1 in each player
update/draw chain element (+8/+C of that player owner), and calls the
separately maintained **2,508-byte** `ResetSecondaryPlayerEmitters`
at 432CC0, without adding null guards or substitute global data.

The original routine is 31 bytes and 10 instructions; two original
callers and its one emitter-reset callee were reviewed. The pinned VC9
/GL diagnostic `pause-secondary-gameplay-player-frontier` emits exactly
31 bytes with the same temporary/or/call structure, but selects **EDI**
instead of the original preserved **EBX**. Four source-shape trials and
four bounded real-callee context variants did not solve that original
private register assignment. The function is therefore **source-complete
but nonexact**; no fabricated C++ register constraint, ASM or padding
was inserted.


## Exact dialogue animation cleanup (0x419F80, 101 bytes)

The 101-byte native owner now has fully maintained natural C++ in
`src/SecondaryDebugHudDialogue.cpp`. Eight distinct
`AnimationVmId` member references correspond to the eight fields
at dialogue+0x40..0x5C. Each field is passed by value to the real
`ReleaseSecondaryAnimation` and is immediately set to zero.
The dialogue class identity is a physical compatible view, not an
assertion about the original C++ class name.

The selected native VC9 /GL strict cold replay reports **101/101
bytes exact** and 0 differences. The eight reviewed REL32 fields at
+06,+14,+20,+2C,+38,+44,+50,+5C all bind to the actual original
animation release at 0x4562E0. Declaring eight typed value references
causes the compiler to emit all 36 native instructions in order;
direct unsigned indexing only aligned 18/36 and a loop was far
shorter. No user-authored ASM, jump bytes, padding or NOPs were added.
The companion 468-byte HUD precleanup and 729-byte owning destructor
remain separate, nonexact owners.


## HUD destructor precleanup — 468-byte native owner

**2026-11-27:** 106/128 aligned (was 62). Two changes: the frontier links
`probes/secondary-game-state-context.cpp`, which exposes the game-state field
addresses (see KNOWLEDGE_BASE), so `g_StageResourceFlags` is reloaded after the
pointer stores and VC9 now gives EBP to `self` and EBX to zero as native; and
the three releases pass the stored IDs as `AnimationVmId` objects, which
restores the native EDX/EAX/ECX loads and immediate clears without the old
`volatile` pointer. Remaining: native materializes `&files[27]` in ESI, and the
tracked-VM loop rematerializes `0x4000000` per use. Both exact consumers of
this source pass (`.analysis/claude-precleanup-replay.log`).


src/SecondaryDebugHudPrecleanup.cpp restores the complete 468-byte
PrepareSecondaryDebugHudDestruction owner at 0x41AD30..0x41AF03. It uses
the same 0x4458-byte physical HUD allocation as the owning destructor,
with typed member offsets in SecondaryDebugHudLifetime.hpp.

The precleanup releases renderer animation document slot 27 when stage
flags mask 9 is clear, or marks VMs associated with the retained file
otherwise. It holds a typed AnimationDocumentView **documentSlot across
the document destructor, CRT delete and slot zeroing. It clears the retained
file pointer, destroys/deletes the
dialogue, frees the prepared cache or publishes the existing cache
pointer at 0x4C3238, clears the update-chain pause bit, releases the
specific animation IDs, zeros the eleven additional ID slots, releases
eight tracked IDs through the renderer lists, sets state bits 0x1C0
and clears +0x43FC.

The original body, caller, six callees and neighboring boundaries were
reviewed. A prior focused VC9 /GL experiment produced 477 bytes / 130
decoded instructions against native 468 bytes / 128 instructions. The
renderer snapshot, first-two-ID volatile accesses and volatile countdown
were tested in that historical frontier, but it is nonexact and must not be
mistaken for a pending dirty source change. The 150-byte factory and 28-byte global-destroy
owners passed their focused exact replays after these edits; the
101-byte dialogue leaf is independently exact but was not part of
that two-unit replay.

## Owning HUD destructor source-order refinement

The destructor processes eight tracked VM IDs with a counted loop,
captures the owner marker once for both renderer-list scans, and
snapshots each next list node before marking the current VM. These
source-level ownership details remain in the current implementation.
Earlier 772-byte and 725-byte codegen experiments are superseded by
the current 741-byte / 195-instruction result recorded below.

## Sixteenth embedded HUD VM and actual 0x4458-byte allocation (2026-11-17)

The native 0x41B2A0 HUD factory allocates **0x4458 bytes** (the
`push 0x4458` before operator new at 41B2C2), not 0x4450 as the
early destructor-only source view assumed. Its complete 729-byte
destructor at 41AFC0 also frees a VM storage field at +0x431C
*between* clearing the HUD singleton and destructing its existing
4/2/9 VM arrays. Those bytes are at +0x400 inside a previously
unnamed sixteenth `StageEmbeddedVm` starting at +0x3F1C.

`SecondaryDebugHudOwned` now contains the real named
`persistentVm` member at +0x3F1C and retains the original full
0x4458-byte allocation. Ordinary C++ destruction invokes this
member's real destructor in reverse declaration order, before the
4/2/9 VM arrays, rather than manually freeing its +0x400 storage.
The last eight bytes are left physically unknown. Both source
offset/size assertions compile under the pinned VC9 toolchain.

An earlier bounded destructor experiment preserved a 772-byte candidate
and raised normalized instruction alignment to 114/195 from 113/195.
That diagnostic is historical and has been superseded by the current
741-byte / 195-instruction build. The source class layout and actual
destruction sequence remain supported by the native factory and
destructor. No assembly, naked function or padding has been inserted.


## Strict exact owning HUD constructor (0x41A2F0, 208 bytes)

A direct reconstruction of the original 208-byte constructor now lives
in `src/SecondaryDebugHudConstruction.cpp`. The class physical size is
**0x4458 bytes**, not the older 0x4450 prefix. It owns genuine C++
`StageEmbeddedVm` arrays of **9, 2 and 4** at +10, +25E4
and +2E4C, plus a **sixteenth standalone** `StageEmbeddedVm` at
+3F1C. The latter's real storage pointer is +431C; the C++
destructor owns its release without an extra hand-coded `free`.
Two genuine `StageTimerView` members start at +43C8 and +4424;
their actual `flags` fields at +43D8 and +4434 have bit0 cleared
by the ordinary timer constructors before the game deliberately resets
*all* 0x4458 bytes, sets owner flag bit1 and publishes the singleton
at 4A8D84. The previously anonymous four-byte flag subobjects are now
recovered as full twenty-byte timer members; no duplicate storage is
introduced and the physical offsets remain the same.

The focused VC9 /GL context generates **208/208 native bytes with
53/53 x86 instructions**. All **14 native relocation fields** are
bound to the actual compiler-generated EH handler, security cookie,
three real VM-array constructor iterators, the standalone VM ctor,
VM array destructor callback, `memset`, and the singleton.
Selected strict cold linked-PE replay reports **zero byte
differences**. The handler's original CIL MAP static owner is
authenticated exactly, not substituted by a dummy or hidden field.
The constructor is therefore canonical byte-exact; the external
EH handler body and 729-byte owning HUD destructor are separately
scoped code owners. No ASM or executable padding was used.


## Exact owning HUD factory (0x41B2A0, 150 bytes)

The factory in `src/SecondaryDebugHudFactory.cpp` naturally
allocates a genuine 0x4458-byte `SecondaryDebugHudOwned`,
calls its separate 208-byte C++ constructor, and invokes the
independently bounded 339-byte registration function. Nonzero
registration result destroys and deletes the owner before
returning null; successful construction returns the real object.

The focused VC9 /GL unit `secondary-debug-hud-factory-frontier`
must include the **real constructor and destructor** sources,
rather than exposing them as opaque external signatures. With
those ordinary C++ owner bodies visible, the private stack
argument convention and compiler EH scheduling match the
original. Its primary PDB contribution is **150 bytes and all
49 original instructions align**. The selected strict cold
linked-PE replay proves **150/150 bytes with zero differences**,
checking all seven address fields: owner-specific static EH
handler, security cookie, operator new, constructor, registrar,
destructor and operator delete. The handler's identity is
verified against the real compiler MAP Static symbols section,
not guessed or masked.

This public factory body is now canonical exact. Its external
C++ EH-handler *code*, the 339-byte registrar and the 729-byte
destructor remain separately bounded owners; their exactness
must not be inferred from this success. No hand-authored machine
code, ASM or padding was added.

## Full HUD registration owner (0x41A3C0, 339 bytes)

The native 339-byte `RegisterSecondaryHudChains` now has natural
C++ in `src/SecondaryDebugHudRegistration.cpp`. Its physical
receiver is the existing `SecondaryDebugHudOwned` singleton,
whose 0x4458-byte allocation and 208-byte constructor are already
strict exact.

The registrar acquires the *actual* `front.anm` animation document
(index 5), stores it at owner+0x444C, and on failure writes the
original resource error through `AppendLog` and returns -1. A
successful file load calls the independent 336-byte
`InitializeSecondaryDebugHudVisuals` before installing any chain
callbacks; a nonzero return likewise prevents registration.
The native creates **three distinct 0x24-byte chain nodes**, assigns
callbacks at 41CFB0, 41CFC0 and 41CFD0, registers them with
update priority **24**, draw priority **57**, and overlay draw
priority **42**, and stores them at HUD+8,+C,+43DC respectively.
No allocation-error shortcut was added.

Ghidra verified the complete 339-byte body, six callees, unique
factory caller, terminal RET4 and absence of foreign interior
references. The scoped `secondary-debug-hud-registration-frontier`
compiles a real dynamic owning factory and real chain source under
pinned VC9 /GL, yielding a **328-byte candidate with 104 of 112
normalized native instructions aligned** in the current live
context. The initial /GL context produced 328 bytes because link-time optimization
specialized generic animation-slot and chain-priority callees. An independent
natural C++ probe now calls `AcquireAnimationDocument` with a runtime slot,
and both `AddToUpdateChain` and `AddToDrawChain` with runtime priorities;
the source remains the original three-chain constructor with real
`front.anm` and error logger, no forced ABI, ASM or padding.
This genuine generic producer restores the native EBX filename/ECX slot
and EBX priority convention. The **complete 339-byte public PDB primary-TU
contribution** passes the pinned cold VC9 /GL linked Oracle with **15
independently reviewed relocations, 339/339 bytes, zero differences**.
The same generic context remains a codegen input for the visual initializer.


### Physically typed HUD timers (2026-11-17 continuation)

The independent native HUD visual initializer at 0x41A520 uses the
first timer at +43C8 and tests its flags at +43D8; the existing HUD
updates read its frame and time-scale pointer at +43D4. The transition
timer lives at +4424, with the second flag bit at +4434.
`SecondaryDebugHudOwned` now declares both as real
`StageTimerView` values, enabling normal C++ initialization and
future `SetFrame` calls instead of representing only their flag
words. Both the **208-byte constructor** and **150-byte factory**
continue to pass their own selected strict cold VC9 /GL replay
with zero differences after this type refinement. The exact
machine code is unchanged; the source's physical semantics are better.


## Complete visual resource initializer (0x41A520, 336 bytes)

The original 336-byte `InitializeSecondaryDebugHudVisuals` owner now
has maintained natural C++ source in
`src/SecondaryDebugHudVisualInitialization.cpp`. It first acquires
animation document index 27 using slot 12 of the existing secondary
file table, storing the resulting document at HUD+43EC. Failure
records the original resource error and returns -1 without
registering any HUD callbacks.

The next path checks the real global prepared-resource cache at
4C3238. A cache hit publishes the cached pointer to HUD+443C,
calls the independently owned RET-only diagnostic tracer with the
current selection filename, then clears the global cache. That tracer is
the one-byte RET at 0x41F6E0, whose only caller is 0x41A58E. It is a
different function from the shared 0x459BC0 `InputAcquireHook` sink, so the
source declares it separately as `SecondaryHudLoadTrace` (corrected
2026-11-22; the earlier source reused the `InputAcquireHook` symbol). A
cache miss constructs the path in the existing shared filename
buffer at 4C9928 using the original unbounded append semantics,
calls `LoadResourceFile` with null size and disk mode zero, stores
the result at +443C, and uses the **same native error logger**
on load failure. The selection derives from the original pair
at 4A5710/14 and chooses the corresponding filename-table entry.
No duplicate global resource buffers are allocated.

On success, the real embedded `StageTimerView` at HUD+43C8
receives `SetFrame(-1)`, which includes its native first-use
time-scale binding and flag publication. Two status words at
+4440/+4448 are set to -1, and the current native display value
from 4A56E4 is stored at +43E4. Both the owning type's
0x4458-byte size and all newly named offsets are asserted.

Ghidra reviewed the full 41A520..41A66F code extent,
including four callees and the next owner boundary.
The bounded VC9 `secondary-debug-hud-visual-init-frontier`
initially produced **307 bytes**. Linking genuine generic-priority,
animation-file-slot, logger and resource-load producers restored the
native EBX/ECX conventions, raising the candidate to 315 bytes. The
native separately computes the filename table index on the cache-hit
and disk-load branches; preserving those two natural C++ paths restores
the **complete 336-byte candidate** with 21 detected address fields.
Its branch/file-copy instructions and most timer stores now agree in
layout with the original 336-byte body. The remaining timer/store
instruction scheduling differs; the candidate is **nonexact**.
No ASM, padding, cropped comparison or fake ABI is used.

## Independent 129-byte HUD scene-resource cleanup (0x41AF30)

`ClearSecondaryDebugHudResources` is a separate entry called by the
scene owner at 0x41FE10, not a tail of the 468-byte HUD destructor prepass.
The original function reads the 0x4A8D84 singleton and always releases
its non-null dialogue with the eight-ID animation destructor and operator
delete. When the stage resource flags at 0x4A5758 have no bits in mask 9,
it destroys and deletes renderer document slot 27, clears the HUD's
retained animation file, and frees and clears the prepared resource buffer.
With mask 9 set, the document and prepared data are deliberately retained.

The full 41AF30..41AFB0 code body, direct caller, four callees and
CC-padded following boundary were reviewed in the attested Ghidra
project. The first scoped `/GL` build was 134 bytes; linking the
actual 243-byte animation-document destructor recovered the native
register-private callee contract but produced 135 bytes. Holding a
natural `AnimationDocumentView **documentSlot` across destruction,
operator delete and zeroing recovered the original `add ESI,0x43512C`
and two-byte `[ESI]` accesses, reducing the complete function to
129 bytes. The strictly receipt-bound VC9 linked Oracle validates
**129/129 bytes**, all eight native relocations and **zero differences**.
No ASM, manually inserted padding, or artificial ABI was used.

## Global HUD teardown (0x41B360, 28 bytes)

`DestroySecondaryDebugHudSingleton` is the scene's conditional
destruction entry at 41B360..41B37B. It loads the true HUD singleton
at 0x4A8D84, and when present invokes the full 729-byte owning
destructor followed by CRT operator delete. Ordinary C++ `delete`
preserves all 16 embedded VM member lifetimes; clearing the global
singleton is already owned by the destructor itself. The single
scene caller is at 40D8D9, with no foreign interior references
or trailing non-padding bytes. A scoped pinned VC9 `/GL` link preserves
its **complete 28-byte public PDB function contribution**. Its single
DIR32 singleton load and two REL32 calls to the separately owned
HUD destructor and CRT delete were independently reviewed and replayed;
strict cold comparison reports **28/28 bytes, three verified fields,
zero differences**. No hand-authored ASM or padding is involved.

## Complete HUD animation initialization source (0x41A6D0, 1,619 bytes)

`InitializeSecondaryDebugHudAnimations` now owns the complete scene
initialization logic instead of only the neighboring constructor and
visual loader. The native owner pauses all three real chain nodes,
creates the initial animation ID at +43C4 if absent, and binds the
existing front animation file to nine main VMs (scripts 10..18) and
four overlay VMs (scripts 32..35). Two auxiliary VMs use ASCII scripts
3..4, and the standalone sixteenth VM binds ASCII script 0. Its
conditional script initialization depends on the first main VM's
active flag; the live/bomb display update still occurs on every call.

Mode and resource flags select scene scripts 0, 1 and 70. The original
0x41A806 and 0x41A870 scene-start branches reload the animation file at
HUD +0x43EC for scripts 0 and 1; the retained/overlay/replay paths instead
read the front-file owner at HUD +0x444C. The C++ source now keeps these
two distinct real pointers rather than sharing the front-file pointer for
all spawn paths. Difficulty, replay session and the complete shot-state word
gate script 44. The
replay-mode flag controls a retained VM at +43AC using character script
0x39+character; a second retained ID at +43B0 always uses
0x3E+character. The native uses the scene animation critical section
at 4C3B68 with depth 4C3BB9, allocates real renderer VMs and publishes
their linked-list IDs. Each retained VM signals event 3 to matching
renderer VMs and, when unmarked, their linked children. It clears the
HUD reset word +43FC at the end. The initial ID, second retained ID
and critical section are now physically named in source.

The original code owns 1619 bytes at 41A6D0..41AD22. Direct Ghidra
review found three callsites from two caller owners, no foreign interior
references, and a 10-byte compiler-generated instruction-alignment
island at 41AB96..41AB9F; these bytes belong to the original,
but no padding is inserted into reconstructed source. The initial
natural VC9 `/GL` context emitted a 1,523-byte primary PDB contribution.
Adding an independent **dynamic file/script/layer** consumer of the real
`CreateAnimationVmId` and sourcing the HUD front file at its actual
use sites (rather than hoisting it across the initializer) restores the
full **1,619-byte primary-TU PDB contribution**. The compiler currently emits **403 instructions** against the native 402,
with 85 decoded candidate address fields. A subsequent natural-source
refinement publishes the renderer-list tail through a local volatile pointer
before advancing the next ID, restoring native store order and increasing
normalized alignment to **385/402** (from 375/402) without changing the
1,619-byte owner. The final retained-animation path also keeps the character,
front-file and returned `AnimationVmId` as ordinary locals. The first stack
reservation is still 8 bytes rather than native 12, and the initial return-
buffer load, zero-ID overflow branch, retained-animation register schedule
and branches differ. This is a complete natural-source codegen frontier,
**not strict exactness**; no ASM or padding is used. Evidence:
`.analysis/hud-init-best-natural-source-diff-20261119.txt`.

## Full HUD animation owner: dynamic file lifetime and generic VM creation

Further direct original-code review found that the 1,619-byte
`InitializeSecondaryDebugHudAnimations` repeatedly reloads HUD
animation document pointer +0x444C between binding/creation calls. An
earlier C++ implementation captured it only once at entry. Calling the
existing `HudFrontFile(hud)` helper at each use preserves the original
resource state visibility and increases the scoped VC9 /GL owner from
**1,523 bytes / 391 instructions** to **1,603 bytes / 399
instructions**, without any padding or assembly.

The original initial `CreateAnimationVmId` call receives a real file
and two distinct arguments (script 0, layer 0x16), not a specialized
single-file signature. An independent normal C++ consumer now invokes
that exact same source helper with dynamic file/script/layer arguments,
preventing /GL from specializing away the parameters. The original
nine/four/two VM loops have natural do/while form, and the ASCII file
is re-read inside its two-VM loop as observed in the original. The
The current complete public PDB contribution has **1,619 bytes and 403
decoded instructions** versus original **1,619 and 402**, with **385/402
normalized native instructions aligned**. A volatile pointer store is used
only for the real renderer tail field to retain its native publication order;
the source does not add a synthetic code island. The owner remains **nonexact**:
initial return-buffer, stack reservation, zero-ID wrap and retained-animation
register scheduling still differ. The original's internal instruction
alignment was never copied into source.

## HUD animation initializer: 2026-11-27 status

Three native properties are now reproduced:

- The renderer next-ID wrap is `add; cmp [nextId], 0; jne; add` in all three
  inline retained publishes, through the `AnimationVmId` counter object (see
  KNOWLEDGE_BASE). The tail is again a plain store; the old `volatile` tail
  pointer is gone and the store order is still native.
- `UpdateSecondaryLivesDisplay` keeps its LTCG interface (EDI HUD, EDX lives,
  fragments on the stack) once the probe calls it with dynamic arguments; the
  HUD passes its cached `hud` pointer, not a re-read of the global.
- The initial ID is stored through the returned hidden-result pointer
  (`mov reg, [eax]`), because the source now uses the call's temporary
  directly instead of a named local, and the discarded scene IDs and the
  initial ID share one stack slot (one color of four members in the c2.dll
  `StackPacking` trace).

The candidate is 1,635 bytes / 406 instructions (native 1,619 / 402); 16 bytes
are loop-alignment islands that move with the code. Its frame is 8 bytes. The
native 0xC frame has a third color, allocated first (highest
weight/size ratio) at -12, that no final instruction touches; the HUD pointer
is at -8 and the shared ID slot at -4. Most remaining differences are register
choices (EDX versus ECX for HUD reloads in the VM loops, ECX versus EAX for
the initial ID) and the early hoist of the replay character and file before
the lock test for script 0x39. A block-scoped macro form for the scene spawns
was worse (it delays the file reads). Trace tool:
`.analysis/compiler-vc9/claude-trace-stack.py UNIT FUNCTION`.

## HUD visual initialization codegen refinement

The natural C++ visual initializer at 0x41A520 emits the complete
336-byte / 96-instruction primary-PDB contribution under pinned VC9
/GL. All 21 external address fields are reviewed. Strict cold replay
passes 336/336 bytes with zero differences. Ordered timer stores
preserve the native scheduling; this owner is exact under
secondary-debug-hud-visual-init.

## Front HUD drawing owner (0x41C5F0, 105 bytes)

The front-layer draw owner walks nine primary VMs at 0x434 stride,
checks the secondary master slot-zero actor's bit-5 and bit-0 gates,
conditionally draws the indicator VM at +0x3F1C, and returns one.
The complete 105-byte / 33-instruction body is exact with five
reviewed DIR32/REL32 fields and zero byte differences.

The adjacent 10-byte callback at 0x41CFC0 is a separate exact owner
under secondary-hud-front-draw-callback: 10/10 bytes, one reviewed
REL32 and zero differences. Its volatile ordinary C++ function-pointer
consumer preserves the native push-ebx / mov-ebx,ecx / call / pop-ebx /
ret handoff under VC9 /GL.

## 729-byte HUD destructor codegen frontier (0x41AFC0)

An earlier experimental destructor version removed the shared unregister
helper, expanded the three conditional C++ unregister paths, and reloaded
the chain-manager singleton separately. Its focused VC9 /GL contribution
was 741 bytes / 195 instructions versus native 729 / 195; it superseded
an older 725-byte / 192-instruction trial but remains nonexact. The tracked
source currently retains `UnregisterHudChain` and there are no pending dirty
unregister edits. The dependent 150-byte factory and 28-byte global-destroy
owners passed their separately selected cold replays in that earlier work.

A scoped cold build reproduces the maintained 725-byte owner. Direct Ghidra
and independent PE decoding bind all 42 native fields in the 729-byte target,
including the owner-qualified EH handler address and three `g_MainRuntime`
addends. The candidate also emits 42 fields, but only 40 match native roles:
it captures the chain manager once instead of three times and loads the
leave-critical-section import three times instead of once. The complete
comparison still has 507 masked differences.

Reloading the manager for each unregister and splitting the tracked-VM search
from its release gives a 713-byte warm control. It brings the release out of
the cold block at the end of the function, but still keeps `this` in EBP and
omits the native post-lookup null test. Keeping the ordinary tree branches
with separate manager reads gives 741 bytes instead. Neither replaces the
tracked source. Evidence: `.analysis/owner-fields-goal16/` contains
`hud-destructor-field-review-goal18.log` and
`hud-destructor-release-edge-hunks-goal18.log`.

## 2026-12-13: HUD replay inputs and initial-ID lifetime

The current cold HUD animation-initializer baseline is 1,635 bytes (native
1,619), with 363 of 402 native operand-sensitive instruction keys aligned.
Capture the replay character and front-file pointer in separate locals
before the retained-animation operation, just as the final character
animation already does. This restores the native late character-offset
calculation and EDI/EBX input allocation. The flag-test load precedes the
character read. A separate ordinary initial AnimationVmId value also
recovers the following VM-loop register rotation and the order of the
life/fragment reads. The selected full contribution remains 1,635 bytes,
406 instructions and 21 direct calls; aligned keys rise to 380/402.
All 87 candidate linked-field identities are retained (85 in identical
order, with the flag and character fields exchanged). Strict extent
comparison still fails; the early initial-ID load is from its local
instead of the returned pointer, frame size remains eight instead of
twelve, and the first two VM-loop alignments account for the extra layout.
This is a source/codegen improvement, not exactness. The selected unit's
source has no other exact consumers. Evidence:
`.analysis/gpt-web-20261213e/hud-selected-build.log`,
`hud-initial-local-diagnostic.log` and `hud-selected-fields.log`.

### HUD precleanup document-slot lifetime (2026-12-13)

Address the slot-27 document directly from the renderer singleton in the
release branch. The compiler coalesces the initial renderer read with the
marking branch and now materializes the slot address in ESI, retaining it
through the destructor and delete. This restores the native load, add,
reload, and clear sequence and the first fourteen address-field offsets.
The complete cold contribution remains 466/468 bytes; operand-sensitive
alignment rises from 106 to 110 of 128. The manifest now declares all 15
native fields; the candidate still reloads the renderer for the second VM
list (16 fields) and has ID clear and register-allocation differences.
The two affected exact owners pass scoped cold replay. Lookup snapshot,
explicit goto, typed clear and helper controls did not close the gap.
Evidence: `.analysis/gpt-web-20261213w/precleanup-{selected-diag,selected-strict,affected-cold}.log`.

### HUD startup uses the shared difficulty and bonus globals (2026-12-14)

The native script-44 gate reads the full DWORD at 0x4A573C. This is
the same stage-bonus storage used by replay initialization and the
ending selector, not a separate byte-sized pause-record field.
The two retained difficulty-specific animations (scripts 0x39+ and
0x3E+) both read 0x4A5720, the established secondary-actor difficulty
global. Use the real shared declarations rather than interpreting a
byte alias as a DWORD or giving the difficulty a character-selection
name. The cold full initializer retains 1,635 bytes, 380/402 aligned
instruction keys, all 87 linked fields and 21 direct calls; the three
global references now have their shared source identities. The 16-byte
extent and initial result-buffer/stack-home differences remain open.
No existing exact unit consumes this source.
Evidence: `.analysis/gpt-web-20261214c/hud-shared-globals-diag.log`.

### Typed HUD event traversal and game identity (2026-12-14)

The animation initializer now uses the actual GameInf mode and the
AnimationVmView draw-node links when signalling retained animations.
The earlier partial event/node view describes the same offsets; the
initial lookup retains its two-list search and the event traversal
still occurs only when the previous link is absent. The real scene
execution member and registry lookup context are now linked.
The complete candidate retains 1635 bytes, 380/402 aligned keys,
87 address fields and 21 direct calls. Direct initial-ID assignment
loses alignment; substituting a non-inlined lookup changes the native
inline traversal. No exact unit consumes the changed initializer.
Evidence: `.analysis/gpt-web-20261214q/hud-selected-diag.log`.
