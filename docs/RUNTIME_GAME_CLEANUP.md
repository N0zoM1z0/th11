# Runtime game scene cleanup

The complete 1,203-byte target owner at 0x41FE10 remains a frontier. Its
current cold primary candidate has **1,203 bytes, all 120 address fields and
nine differing bytes**. The first 294 bytes and final 881 bytes agree after
field replay. All differences are inside the positioned-VM call/result setup
at 0x41FF35..0x41FF51. Complete receipt-bound comparison:
`.analysis/runtime-cleanup-nine-primary-cold-20261202-full-replay-20261201.json`.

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
restored reads while fixing the other blocks. That earlier isolated context needed cold compilation; the later player
lifetime context now consumes this source. Evidence:
`.analysis/runtime-cleanup-direct-resume-canonical-cold-20261201.log`,
`.analysis/runtime-cleanup-direct-resume-canonical-full-replay-20261201.json` and
`.analysis/runtime-cleanup-direct-resume-local-observation-20261201.txt`.

## Current compiler and source requirements

Compile the primary cleanup TU under `/EHs` with the true nonthrowing CRT
free contract declared before its headers. Keep the other support profiles
fixed; Item uses its established `/EHs` profile, and the browser lifetime
already uses `/EHs`. This restores the native Item/browser stack receivers.
Under the former `/EHsc` primary, the browser body lost its EH frame and used
EBX. The common inline-member/type context affects this decision even when
the browser support TU itself already says `/EHs`.

Use concrete local pointers, actual member-destructor calls and scalar
operator delete for the scene owners. A delete expression introduces extra
pointer temporaries in this compiler context. Applying the concrete form
only to Stage and the two final owners gave the former 1,203-byte/506-difference
checkpoint. Expanding all owners looked worse at 1,200 bytes/1,065 differences
because an earlier three-byte displacement shifted the remainder. With the
correct EH model, their instruction sequences agree with the target.

The scene4 and scene16 tests need separate branches to the same live plain-
transition label. Combining them into a short-circuit OR lets VC9 move that
call after the bonus transition. Splitting the two calls restores the length
but leaves 52 byte differences. Separate tests with a common destination
recover the original order without duplicating the call, reducing the complete
comparison to nine differences. All three transition calls and the shared
cleanup join are preserved. Full diagnostics:
`.analysis/runtime-cleanup-eh-profile-trials-20261202.log` and
`.analysis/runtime-cleanup-eh-split-trials-20261202.log`.

Only the positioned-VM call remains different. Native passes position in EAX,
file in stack argument one and hidden result in argument two, then copies
through EDX. The current free-function interface swaps the two stack roles.
A normal file-member interface fixes those roles but changes temporary
register choices and later allocation; the complete caller remains nonexact.
The 153-byte factory itself currently emits 151 bytes: native saves/restores
ECX and saves EBX/ESI before the optional entry lock, while the candidate
clobbers ECX and moves EBX/ESI saves inside the lock branches.

The allocator call was a diagnostic anchor in the old cleanup context.
Adding actual AnimationRendererDispatch.cpp leaves both the factory and
cleanup comparisons unchanged. Consuming the returned ID in a dynamic probe
also leaves them unchanged. Default construction then assignment emits a
158-byte factory; entry value initialization emits 165. The real overlay
caller with a file-member factory gives 81 bytes but thirteen differences;
its 0xC-byte frame differs from native 0x10. These controls are in
`.analysis/runtime-vm-real-allocator-trials-20261202.log`,
`.analysis/runtime-vm-result-lifetime-trials-20261202.log` and
`.analysis/runtime-vm-overlay-trials-20261202.log`.

Direct Ghidra review of both complete VM helpers, their callers, returns and
neighbors: `.analysis/runtime-cleanup-vm-boundaries-review-20261202.txt`.
A fresh build reproduced the nine-byte baseline. An explicit result parameter
restores the native file/result stack order but still uses EDX for the buffer
address and ECX for the ID copy; it also shifts the later reuse path. Placement
construction and moving the result declaration do not change that result
(1,202 bytes, 120 fields, 505 differing positions). Compiling the member factory
with `/Ob2` or `/EHs` leaves the same result; `/Os` gives 1,204 bytes and 867
positions. The maintained source and profiles are unchanged. Evidence:
`.analysis/runtime-cleanup-resume-20261204-full-replay-20261201.json` and
`.analysis/runtime-cleanup-position-{result,member-profile}-20261204.log`.
Adding the real overlay and ending initializer callers together with the
allocator leaves the free-function cleanup at 1,203 bytes and nine differences.
The member form still shifts the caller and neither form changes the
151-byte factory. Evidence: `.analysis/runtime-cleanup-real-position-callers-20261204.log`.
The four native callers do not use the incoming ECX after the positioning
call: cleanup and ending initialization overwrite it, the overlay returns,
and the actor instruction jumps to the common exit. Both positioned factories
(`455A70` and `455B10`) nevertheless save and restore ECX. The adjacent
unpositioned factory (`455A00`) does not. See the target spans in
`.analysis/factory-neighbor-span-20261204.txt` and
`.analysis/positioned-{actor,ending}-live-registers-20261204.txt`.

Replacing the synthetic positioning call with all four real call sites tests
the caller-set hypothesis. VC9 still emits the 151-byte file-member factory
and the same 1,202-byte cleanup with all 120 fields. Without the actor caller,
VC9 specializes script/layer to 16/22 and reduces the stack pop to eight
bytes; the real actor call restores both arguments but not ECX preservation.
The `__stdcall` member, document receiver, const-reference position and
reordered source formals all produce the same file-member comparison.
Scope-lock destruction adds a native-absent EH frame. Evidence:
`.analysis/runtime-cleanup-vm-{actual-callers,calling-form,guard-and-file}-20261204.log`.
Keep the nine-byte baseline; a different caller mix or source spelling alone
has not reproduced the register contract.

## Player member lifetime restores the native argument boundary

The player destructor at 0x430010 is now a real member of the physical
0x8D24-byte owner. Its two VM members supply the native unwind states and
recover the stack owner/RET4 boundary. Cleanup invokes that member directly.
The old 357-byte support body had no VM unwind frame; `/EHs` and the real
factory alone left it unchanged. Real document cleanup and VM marking alone
gave 347 bytes, still with two returns. These were useful failed controls.
See [player lifetime](SECONDARY_PLAYER_INITIALIZATION.md#complete-player-member-destructor-2026-12-01)
for the complete owner comparison and source requirements.

The earlier cleanup support contribution in the destructor's cold
family had 1,207/1,203 bytes. All 120 fields replay with 972 differences,
down from 986 in its previous primary context; the player call now has the
native push/RET4 boundary. This is a support-owner diagnostic. Its
positioned-VM creation, transition blocks and other delete receiver copies
remain different. Evidence:
`.analysis/runtime-cleanup-final-player-lifetime-support-full-replay-20261201.json`.

## Concrete owner locals recover ESI through destruction and free

Explicit typed local pointers, member-destructor calls and operator delete
recover the original ESI loads for the primary/secondary Stage, secondary
Stage in the reuse branch, final StageAuxiliary and final Spell owners.
The source keeps real member lifetimes and the native allocation release;
the only removed instructions are copies from the compiler's delete-expression
temporary. A common templated destroy helper had retained those temporaries.

The current primary baseline was 1,208 bytes with 1,015 differences. Stage-only
explicit locals give 1,205/807; adding the final two owners gives 1,203/506.
Expanding every deletion gives 1,200/1,065, while adding just the replay-record
local to the retained form gives 1,202/999. Splitting scene4/16 into separate
branches gives 1,208/864 and nesting the branch retains 1,205/807. These are
complete 120-field diagnostics. That selective checkpoint is superseded by
the combined ownership/EH/control-flow repair above.
Evidence: `.analysis/runtime-cleanup-explicit-trials-20261202.log`,
`.analysis/runtime-cleanup-tail-trials-20261202.log` and
`.analysis/runtime-cleanup-branch-trials-20261202.log`.

The maintained source passes a fresh primary cold build and full field replay.
Its three exact player consumers pass one affected cold context:
`.analysis/runtime-cleanup-nine-affected-cold-20261202.log` (three units, one
context, 36 seconds). No other exact context consumes this source.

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

## Exact scene cleanup (2026-12-13)

Capture the actual DirectPositionAnimationFileView pointer in a local
before CreateDirectPositionAnimationVmId. In the current compiler context,
the previous expression produced 1202 bytes and 306/329 aligned keys;
the local file lifetime restores the complete 1203-byte contribution,
all 329 instruction keys and zero differences. The separate returned-ID
local does not reproduce this result.

An independent native operand inventory identifies all 120 fields (43
direct transfers and 77 absolute operands). The reviewed symbol and
addend mapping resolves each actual linked destination, including the
MainRuntime flag, critical-section, depth and scene-color fields.
Strict replay passes, as do the three affected existing player-storage
units in the other context. The earlier nine-byte checkpoint and
intervening compiler-context changes are superseded by this proof.
Evidence: .analysis/gpt-web-20261213o/cleanup-reviewed-fields.log,
cleanup-strict.json and cleanup-affected-cold.log.

The independent storage-release wrapper at 420370..420383 calls the
real scene cleanup at 41FE10, calls scalar operator delete, and returns
the previous address. Its newly maintained C++ source and dedicated
context link the full scene cleanup. The native receiver is ESI;
the 18-byte candidate retains that interface and both calls but lacks
the native ECX save and restore, so strict comparison rejects the
20-byte extent. Dynamic output-pointer and two-owner callers did not
restore the extra preservation. Existing exact contexts are unchanged.
Evidence: .analysis/gpt-web-20261213o/game-storage-release-review.txt,
release-final-strict.log and release-*-build.log.
