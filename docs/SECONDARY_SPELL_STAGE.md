# Secondary spell stage update (TH11 1.00a)

Current canonical exact owners are the 624-byte updater, 370-byte HUD draw,
368-byte time settlement,
80-byte record checker, 256-byte chain
registrar, 317-byte destructor, 206-byte factory, 18-byte scalar deleting
destructor, 28-byte global destroy, 335-byte finish routine and 10/7-byte
update/draw callbacks, and the [1,808-byte initializer](#complete-exact-initializer),
including its switch table. The sections below retain useful earlier experiments.

The 624-byte native owner at 0x40C0A0..0x40C30F now has natural
C++ source in `src/SecondarySpellStageState.cpp`. Ghidra verified
the complete native body (621 instruction bytes and 3 in-function
alignment bytes), six direct calls, all returns and no foreign
interior references. The complete owner now passes strict linked exact comparison; see the
latest contiguous-interpolation section below.

The physical `SecondarySpellStageView` has two animation VMs at
+0x10 and +0x444, three follower animation IDs at +0x878,
a tracked-position animation ID at +0x884 and the stage timer
at +0x888. Its flags live at +0x8E0, score fields at +0x8E4..8EC,
the active-frame counter at +0x8F4, and its interpolated position
at +0x910.

The original update returns 1 even when spell flag bit0 is clear.
When active, it increments the frame counter and, once the timer
reaches 60, clears the primary stage's +2FF0 bit0. At age 300
and without spell flag bit3, it reduces the score using signed
divisions and rounds downward *toward zero in tens* via the
signed C++ remainder. No divide-by-zero guard was invented.

It then executes the two embedded animation VMs, advances the real
stage timer, and tests the newly advanced age against 120.
Without flag bit2, player Y below 96 signals event3 to each live
follower VM and related children, then sets that bit. With bit2,
player Y above 128 signals event2 to those VMs and children,
then clears the bit. Each lookup uses the actual renderer VM list
and each child traversal is conditional on VM+18 being null.

The updater reads the real first scene actor at master+1C,
samples its world position at actor+1070 and computes a rounded
three-axis delta. It moves stage position +910 by 0.05 of that
delta, with the native double multiplication and float stores,
then publishes it to animation ID +884 through the existing
`PositionSecondaryAnimation` function. Finally it clears spell
flag bit5 if the auxiliary-stage singleton at 4A8D64 is inactive.

The native private VC9 /GL EDI receiver is reproduced by the selected natural
C++ caller/callee context. Original class and TU identity remain open.

## Shared state layout for the original initializer (2026-11-17)

The formerly local `SecondarySpellStageView` physical definition now lives
in `src/SecondarySpellStage.hpp`, while its 624-byte update code stays
in `src/SecondarySpellStageState.cpp`. This makes the same real state
view available to the source-open **1,808-byte initializer owner** at 40C650.
In that native initializer, the spell name is copied into the
0x40-byte field at +0x89C and the signed spell index is stored at
+0x8DC. Both have compile-time offset assertions in the shared header,
along with VM, timer, follower IDs, flag and position offsets.

At the layout-extraction stage only the updater was source-mapped. The
initializer's score-history writes, VM bindings and seven-way configuration
switch were subsequently recovered in the complete source section below.

## Stage-spell initialization (0x40C650, 1,808 owned bytes)

The initializer has natural C++ source in `src/SecondarySpellStageInitialization.cpp`
and shares its physical layout with the updater through `SecondarySpellStage.hpp`.
Its full owner is `0x40C650..0x40CD5F`: 1,777 code bytes, three alignment bytes
and the owned seven-entry table at `0x40CD44..0x40CD5F`. Ghidra lists only
1,769 sparse code-body bytes. The latest ownership review below corrects the
earlier code-only extent. The table is emitted naturally by the C++ switch.

It resets the timer at stage+0x888 to frame -1. This owner uses its
native field-write order directly: fraction zero, current zero, previous
sentinel (-999999) and scale pointer/flag on first initialization; then
fraction zero, current zero and previous -1 on every call. This local sequence
does not change the shared StageTimerView method. It then stores the spell
index at +0x8DC, copies the NUL-terminated name at +0x89C,
and updates the +0x8E0 flags. Unless the record mode at global 4A8EB8+10
is one, it records the spell name and increments a capped 99,999
attempt count in two separate native records. The first record
uses `(selection0*3+selection1)*0x68D4 + index*0x90 + 0x66C`;
the second uses `index*0x90+0x27B64`. The native copies through the NUL
terminator without a bound check.

Both records are in the same statistics file. The exact row accessor
`0x40BC60` skips the eight-byte file header; the writer emits seven rows,
and the menu looks up 175 spells. Within each `0x68D4` row the history starts
at `+0x664`: `0x664 + 175*0x90 = 0x68D4` exactly. Thus `+0x27B64` is the
start of row 6's history, not separate storage. TH10 also uses row 6 for
its shared history. Direct row indexing and an inline row accessor both
produce a 1,824-byte VC9 link with all 101 fields paired and every switch
entry shifted by 16 bytes. Using the existing `g_SecondaryGameplayStatistics`
symbol for the same file pointer gives the same replayed body. Keep the
layout finding, but not the source replacement yet. See
`resume/spell-candidate-statistics-rows.log`.

The initializer clears stage flags bit5, then sets it only if
the auxiliary owner at 4A8D64 is active and the selection pair is
not mode five. It clears bit6, starts the active counter at one,
creates follower animation IDs for scripts 1, 0x4A and 2 from
their observed independent files, looks up the name VM, renders
the name with the real formatted-text helper and queues sound 14.
Another positioned ID uses scene script 0x8B and the original
scene actor's position. The function locates its two embedded child
VMs with signed script IDs 0x89 and 0x8A and publishes the user
duration at child+0x3BC, without inventing fallback VMs when missing.

The score is set from `(level+difficulty)*1,000,000`, with its
initial copy clamped only above 99,999,999. The function also
creates the native script 0x95 animation and dispatches seven
difficulty cases: case1/2 bind scripts 7/8; case3 binds 8/9;
case4 binds 12/13; case5 binds 16/17; case6 selects 21/22
or 18/17 depending on progress below 24; case7 selects 11/12
or 7/8 on the same threshold. Each branch creates its own
overlay script (10, 11, 15, 19, 20, 23 or 13) only under
the original spell-index and progression conditions.

The original caller at `0x415BE8` confirms the private argument layout:
it pushes the duration returned by the selector-1 lookup, pushes the spell
index, loads the name address with `lea eax,[esp+0x29c]`, then calls
`0x40C650`. Thus EAX carries the NUL-terminated spell name and the callee
consumes two stack arguments with `RET 8`; this is not a normal three-argument
`__stdcall` ABI. The maintained C++ signature is a semantic adapter, not an
ABI claim.

The name lookup also supplies the VM state consumed implicitly in ESI by the
right-aligned text helper at `0x454D00`. Its five visible arguments are
foreground `0xffffff`, outline zero, font choice zero, spacing zero and the
spell-name format string. `FormatRightAlignedTextureText` models that VM state
as its explicit first C++ parameter; changing it to the spell-name pointer
would be incorrect.

The source preserves real VM reset/bind and allocation calls and compiles
under pinned VC9. No byte-exact claim is made; actual linked /GL caller
ownership and relocation comparison remain to be resolved.

## Stage-spell HUD drawing (0x40C4A0, 370 bytes)

The native 370-byte `DrawSecondarySpellStage` owner now has a
complete source body in `src/SecondarySpellStageDrawing.cpp`,
sharing `SecondarySpellStageView` with the 1,808-byte initializer owner
and 624-byte updater. The source now has a strict complete exact proof in the real callee/dynamic
renderer context described in the latest section below.

Only when stage spell flag bit0 is active does it draw the two
embedded VMs at +10/+444 and look up follower VM ID +880. An
absent VM zeros that ID and returns one. With a live VM, the
function prepares the **existing** AsciiManager at global 4A8D58:
sets style flags +1849C=1, +18498=2 and copies the VM byte at
+377 into manager alpha +18483. It then draws the score at
(265,51,0) with `%.8d` if spell flag bit1 is set, or the
currency marker `$` at (279,51,0) if not.

The historical counter line uses (360,51,0) and the native
format `%.2d/%.2d`. The two counters are read from
the shared record table at global 4A8EBC, using index
`(selection0*3+selection1)*0x68D4 + spellIndex*0x90`
and offsets +6EC/+6F0. The manager style fields are reset to
zero afterward, alpha becomes 0xFF, and all paths return one.
The original call sites and the three native callees were
reviewed; no extra null guards or fake render methods were added.

## Real instruction-owner call edge for spell initialization (2026-11-18)

The spell-start opcode in `SecondaryActorInstructionCases.inc` now calls
`InitializeSecondarySpellStage` directly instead of the unresolved
`BeginSecondaryHostSpell` placeholder. The `secondary-actor-instruction-adapter`
frontier links `SecondarySpellStageInitialization.cpp` and
`SecondarySpellStageState.cpp` into the same VC9 `/GL` graph as the real
`SecondaryActorInstructions.cpp` owner. The focused unit builds successfully,
and its linked PDB contains both the 16,260-byte candidate
`ExecuteInstruction@SecondaryActorStateView` and the 1,560-byte initializer
candidate.

This restores the real source-level call edge; it does not yet restore the
private native ABI. The native call at `0x415BF1` (interpreter entry `0x412E30`) places the spell-name pointer
in EAX, pushes only the signed spell index and duration, and reaches the
initializer's `ret 8`. The natural C++ candidate still pushes all three
arguments and the initializer returns with `ret 12`. Keep this explicit as an
open whole-caller/LTCG ABI problem. No register shims, inline assembly, or
padding are used, and no exactness credit is added.

## Scoped native-compiler comparisons (2026-11-17)

The seven-way difficulty dispatch now keeps native cases 1 and 2 separate,
uses direct returns for cases 1/3/4 and the early case-5/6/7 branches, and
routes the remaining cases through the shared overlay-script tail. The focused
frontier improves from 115/468 to 124/468 normalized native instruction keys
with the event owner fetched at its use sites. The candidate is 1,564 bytes and
134/468 aligned keys; it remains nonexact and does not resolve the private ABI.

Two new diagnostics build only their affected source owners and a
live dynamic caller under the pinned VC9 RTM `/O2 /GL` context:

| Unit | Native span | 2026-11-17 PDB contribution | Normalized native instruction keys |
| --- | ---: | ---: | ---: |
| `secondary-spell-stage-init-frontier` | 1,777 B | 1,564 B | 134 / 468 |
| `secondary-spell-stage-draw-frontier` | 370 B | 384 B | 65 / 89 |

Both are **nonexact frontiers**. The initialization owner's private
EAX spell-name argument, register allocation, seven-branch producer
partition and real animation/script callees have not yet been
recovered in a native-equivalent whole-caller link. The historical 1,777-byte figure in this table excludes the owned
seven-entry jump table and three alignment bytes. Use the corrected complete
1,808-byte owner below for further comparisons.

The drawing owner originally built a single three-float text
position before its branch. This produced 352 candidate bytes and
53/89 aligned native instruction keys. The source now initializes
the 265/279,51,0 text position separately on its two print paths,
then publishes 360,51,0 for the history counters. This matches the
original branch-dependent sequence of float stores; the local
linked result has 384 bytes and 65/89 aligned keys. A separate
`const int` spelling experiment changed no instructions and was
not retained. Both results need exact original register/argument
ownership before any strict byte claim.

The shared `SecondarySpellStageView` is now checked for its complete
0x91C-byte prefix size as well as its critical member offsets.
Neither test runner performs the full cold replay cohort.

## Natural signed-decimal result checksum (0x40BB50, 80 bytes)

`src/SecondarySpellRecordChecksum.cpp` reconstructs the complete
80-byte record-checking leaf. It reads the signed 32-bit result code
from spell-stage+0x90C and checks whether

`code / 100000 - 22` differs from
`((code / 100) % 100 + 34) % 100 + (code % 100 + 67) % 100`.

All divisions and remainders retain the original **signed** C++
rules. The native function receives its physical stage pointer in
EAX (private VC9 register allocation), has one caller at 40C461
and contains no external calls or embedded tables. Ghidra reviewed
the full 80 bytes and their neighbors. A separate pinned VC9
normal-COFF diagnostic was 102 bytes with no relocations and did not match.
The later output-pair form below closes the complete owner under `/GL`.

The shared `SecondarySpellStageView` now identifies the actual
+8F0 record index, +8F8 final frame count, +8FC/904 double clock
fields and +90C record code. A scoped `#pragma pack(push,4)` keeps
those double fields at their real x86 offsets, rather than allowing
the compiler to align the first double to +900. Compile probes of
the initialization code, 624-byte updater and 370-byte HUD
owner all pass with this shared physical layout.

## Complete spell result timing/settlement owner (0x40C310, 368 bytes)

The 368-byte native owner is now written as
`SettleSecondarySpellStageTime` in
`src/SecondarySpellStageTimeSettlement.cpp`. It uses the previously
source-present `GetFrameClockSeconds` at 446920 and the 80-byte
`CheckSecondarySpellRecordCode` leaf at 40BB50. This owner is
called from the three native frame/clock operations at 4463EC,
446640 and 44686B; its original Ghidra extent contains no
foreign interior references.

While spell flag bit0 is active, its first call stores the current
clock in the stage's double field +8FC and sets flag 0x40.
When the spell becomes inactive and the flag was set, it
captures the active frame count at +8F8, computes elapsed seconds,
and removes the residue modulo **0.0167**. If the residue is
ordered greater/equal to **0.00835**, one 0.0167 interval is
added back. The rounded result is stored as double at +904.
The integer seconds use `floor` and an upper cap of 999; the
fractional remainder is multiplied by 100 and converted to a
signed integer without inventing a nonnegative clamp.

The encoded record result uses native 32-bit wrapping arithmetic
with `(hundredths+seconds)*1000`, adds
`seconds+0x5632`, multiplies by 100, and adds signed
`(hundredths+33)%100`. The double at +904 is then reset to
zero, the active clock bit0x40 is cleared, and the result goes
to +90C. In a normal run it is also written to the native
difficulty-indexed record table at global 4A8EB8, offset
+3C plus index*4. In replay mode (global 4A8E88+74 nonzero),
the result is loaded from the alternate table and checked
with the 80-byte leaf; an invalid entry is replaced by
the original sentinel `0x06AE9C24`. Both paths advance the
record index at +8F0 once.

The packed physical source view retains original +8FC/+904 double offsets.
The complete 368-byte settlement now has a strict exact proof through direct
record receivers, described in the latest section below. Its dependent
80-byte checker retains its separate canonical exact proof.

## Complete stage-spell termination (0x40CD60, 335 bytes)

The native 335-byte game owner is now reconstructed as
`FinishSecondarySpellStage` in `src/SecondarySpellStageFinish.cpp`.
The function exits immediately when stage flags bit0 is clear.
Otherwise it sets primary stage flag bit0 at +2FF0, signals events
through *all three* follower animation IDs at stage+878/87C/880,
clears the active and pending stage spell bits (mask `~0x21`),
releases the positioned animation ID at +884 and zeros that ID.

When the stage spell was a success (flags bit1 remains set), the
real global score receives signed stage score/10, with 32-bit wrap
and upper clamp at 999,999,999. The original 41F010 score-feedback
owner is called using the stage's unscaled score. Unless the
spell record status has mode 1, two different completion counters
at record +80 are incremented independently up to 99,999:
the character/mode-specific record at
`4A8EBC + (selection0*3+selection1)*0x68D4 + spellIndex*0x90 + 0x66C`
and the generic record at
`4A8EBC + spellIndex*0x90 + 0x27B64`.
The success path queues sound 0x2D; the failure path calls the
score-feedback owner with zero without incrementing either record.

The source now calls the real `ShowRuntimeGameReward` owner: success uses
kind zero and the unscaled score; failure uses kind one and zero. This
replaces the old one-argument placeholder, which could not express the two
notification types or the HUD receiver.

The maintained /O2 /Ob1 /EHsc /GL context emits a complete 335-byte owner.
Root-based score/selection fields, a typed 0x90-byte completion record,
independent spell-index reads and a pointer-based positioned-VM release
restore the native record and clear sequences. The first candidate had
cached one spell offset across both counter writes and emitted 305 bytes.
Keep the independent index reads: the target reloads the stage index after
the first record write. Moving the record-table local below category
calculation worsens register allocation and was reverted.

The complete owner is now linked exact: 335 bytes, 79 instructions and
18 address fields. The inline Ascii-document getter in the reward callee
first recovered the entry save and cached one, leaving 13 byte differences.
Moving the category lookup onto a statistics receiver restores the final
load order: character/shot precede the table pointer. A second receiver
lookup reuses the same pointer across the first counter write, matching the
native code without an explicit early snapshot. The source uses
g_SecondaryReplayCurrent and g_SecondaryGameplayStatistics.

Moving the table declaration or assignment inside the branch and separating
category inputs had changed register allocation without fixing the order;
those variants were reverted. Retain the receiver methods and the real
notification/VM producers. One affected cold context passes.

Direct Ghidra reviewed all 335 bytes, the sole caller at 0x415C24, four actual
callees, returns and the following CC byte. Evidence:
`.analysis/secondary-spell-stage-finish-review-20261130.txt`,
`.analysis/runtime-reward-callers-extents-20261130.txt`,
`.analysis/secondary-spell-stage-finish-statistics-method-diff-20261130.txt`,
`.analysis/secondary-spell-stage-finish-statistics-method-strict-20261130.json` and
`.analysis/secondary-spell-stage-finish-statistics-method-cold-20261130.log`.

## Owning stage spell registration and callback pair

The original separate owner behind the physical 0x91C-byte spell stage
view has now been modeled with natural C++ `SecondarySpellStageOwned`
in `src/SecondarySpellStageOwned.hpp`. It has two genuinely
constructible/destructible `StageEmbeddedVm` members (0x434 bytes
each) starting at +0x10, followed by the same follower IDs (+0x878)
and timer (+0x888) that the updater, initializer and HUD sources
already use. The complete owning allocation is 0x924 bytes; no new
singleton storage is introduced.

`RegisterSecondarySpellStageChains` at 40BD00..40BDFF (256 bytes)
is restored in `src/SecondarySpellStageChains.cpp`. It allocates
two native-size 0x24 chain elements, sets the observed flags and
callbacks, registers them in the update and draw chains at priority
**22** and **9**, stores the two nodes at owner+8 and +C, then
sets the timer at owner+888 to frame -1. It always returns zero;
the target's lack of allocation-error checks is retained. The
C++ source uses the existing `ChainElement` constructor fields
and real `AddToUpdateChain`/`AddToDrawChain` boundaries.

The registration code points to two distinct callbacks. The 10-byte native
`SecondarySpellUpdateCallback` at 40C630 saves EDI, forwards the context
through EDI to the 624-byte updater and returns. The 7-byte native
`SecondarySpellDrawCallback` at 40C640 forwards ECX into the 370-byte draw
owner by a tail jump. Both have natural `__fastcall` source adapters. The draw
callback remains **7/7 bytes exact** in its dedicated real downstream LTCG
producer, including its REL32 field to DrawSecondarySpellStage; its cold replay
is recorded below.

The update callback is **canonical strict linked exact (10/10 bytes)** in the
wide real LTCG producer, including its sole REL32 field at +04 to the updater.
The `secondary-spell-update-callback` selected cold replay validates the full
primary PDB owner, current PE/MAP/PDB and build receipt, and exhaustively
rebinds the original call target at 0x40C0A0 with **zero byte differences**.
Its natural C++ adapter compiles to `push edi; mov edi,ecx; call; pop edi; ret`.
The native class/TU attribution is still unknown, and this exact callback
result does not prove the 624-byte updater exact. The updater candidate
has the exact native extent: **624 bytes versus 624 bytes**. A normalized
instruction comparison now aligns **165 of 167 native instructions** against
167 candidate instructions (98.80%). Replacing the earlier volatile divisor
with an ordinary local `int roundingBase = 10` retains the native signed
`cdq; idiv esi; sub ecx, edx` computation and recovers its register form
(`mov esi,10`) without a separate stack store/load. The signed remainder and
round-toward-zero score behavior are unchanged. The follower-pointer
declaration order restores the native ESI-before-EBX setup in the event-3
loop. The only remaining normalized instruction-key difference is the final
Z interpolation's x87 operand order: the target loads rounded `scaled.z`
before adding `position.z`, while VC9 loads `position.z` before adding
rounded `scaled.z`. This is normal C++ with no assembly, byte patches or
padding. The focused 2026-11-20 comparison is retained in
`.analysis/spell-update-divisor-plain-local-20261120`.
Modeling timer advance as `StageTimerView::Advance()` keeps the original update
callback saving EDI, the updater's EDI stage receiver and ESI timer setup.
The private `FindSecondarySpellVm` C++ fastcall adapter is 79/79 bytes
identical to the existing exact `FindAnimationVmById` owner at 0x4561E0.
It preserves the native hidden context in ECX, renderer in EDX, and single
stack ID argument. The existing `find-animation-vm-by-id` unit has also
passed its canonical cold replay.

The follower-event branches are now separate natural C++ traversals. The
event-3 branch uses ESI as the follower cursor and EBX as its count, loading
the renderer into EDX after reading each ID. The event-2 branch caches the
renderer in EBX and uses a stack counter. This recovers the native two-loop
register/counter pattern rather than forcing both branches through one
generic loop.

The final position update is represented as a natural member operation on a
12-byte `SecondarySpellPositionView`. Its implicit object stays in ESI, so
the updater pushes only the animation ID before calling it; the former
explicit position-pointer stack argument is gone. The call setup loads the ID
before the renderer, matching native order. The focused position method is
132 bytes, matching the native helper extent. Its child-node loop computes the
position member base once and writes the three contiguous floats, reproducing
the native EAX/ECX cursor schedule. Its five relocation sites still resolve
through the focused helper/global/constant bindings; this alternate member
adapter is not counted as a second owner of the already maintained
PositionSecondaryAnimation target.

The updater's position interpolation now keeps both `CameraVector *position`
and `const CameraVector *target` live across the X/Y/Z difference, scale and
writeback. VC9 consequently reuses ESI for the position base throughout the
whole sequence and the final member call. This restores the native stack
scratch layout, but **not** the native Z x87 instruction order: VC9 still
loads `position.z` before adding the rounded `scaled.z`, while the target
loads `scaled.z` first. Several equivalent C++ spellings leave this difference
unchanged. The timer member is 83 bytes and has the native `inc` fast path,
although its ECX/EDX assignment still differs. The remaining updater gaps
are the extra local load of the signed modulus, event-3 branch scheduling,
and the Z x87 load/add order. The 256-byte registrar is independently
strict exact. No callback is implemented with inline ASM or a hand-authored
jump.
## Owning constructor, destructor and lifetime wrappers

The 0x924-byte owning stage spell C++ object now has real lifecycle
source in `src/SecondarySpellStageLifecycle.cpp`. This **does not**
allocate another singleton; it publishes/clears the same 4A8D6C
object that the initializer, updater and HUD treat as
`SecondarySpellStageView`.

`CreateSecondarySpellStage` (40BF90, 206 bytes) uses
`new SecondarySpellStageOwned`. Its **two genuine
StageEmbeddedVm members** are constructed as normal C++ array
members before its constructor clears the entire 0x924 bytes,
sets bit1 at +0 and publishes the singleton. The target
similarly resets VM constructor state after the vector constructor
runs; the original behavior is intentionally preserved, not
"fixed" by avoiding the initialization.

It then calls the real two-chain registrar (40BD00) even if
allocation returned null. On a nonzero registrar result, it
destroys and deletes the owner and returns null. The target's
compiler-generated SEH/vector-constructor handler code and original class
identity are separate from the now-exact 206-byte public factory body.

`SecondarySpellStageOwned::~SecondarySpellStageOwned`
(40BE50, 317 bytes) releases each of the three follower VM
IDs at +878/+87C/+880 in order, zeroing each; it independently
unregisters chain pointers +8 and +C. Each non-null chain
removal checks runtime flags bit0x8000, enters the true runtime
critical section0 and increments its depth, unregisters,
**rechecks the runtime flag** and then leaves/decrements.
The original destructor clears global 4A8D6C before the
compiler-generated array destructor frees the two embedded VMs'
native storage400 pointers. This is naturally expressed by
the owning C++ destructor body and the member-array destructor,
not handwritten EH instructions or padding.

The adjacent 18-byte entry at 40C060 is the compiler-generated scalar deleting
destructor from the real owning class. The earlier hand-written
`DeleteSecondarySpellStageReturningPointer` source was removed.
`DestroySecondarySpellStage` at 40C080 is the separate 28-byte nullable
singleton release. Both entries, the factory and the 317-byte destructor
have their own canonical exact proofs below.

### Strict exact chain registration (0x40BD00, 256 bytes)

The source-level `SpellStageChainElement` constructor was corrected to
write its `priority` field *after* the three callback pointers, matching
the original's observed member initialization order. It still uses
ordinary C++ and the existing chain registration APIs; no bytecode,
padding, naked function or ASM wrapper was added.

In the scoped, real-caller VC9 /GL context, the complete
`RegisterSecondarySpellStageChains` PDB contribution is **256 bytes**
and has **all 76 native instructions aligned**. The selected,
independently cold-built strict linked-PE replay proves all
**256/256 bytes** equal to original Japanese TH11 v1.00a, with
seven individually reviewed native relocation fields:

| Target field offset | Relocation | Native destination |
| --- | --- | --- |
| +05 | REL32 | operator new at 45FCE4 |
| +42 | DIR32 | update callback at 40C630 |
| +53 | REL32 | AddToUpdateChain at 456B70 |
| +5D | REL32 | operator new at 45FCE4 |
| +97 | DIR32 | draw callback at 40C640 |
| +A8 | REL32 | AddToDrawChain at 456C10 |
| +DB | DIR32 | animation time scale at 4A7948 |

Strict result: `exact`, difference_count=0, with no mismatched
relocation. Run only this unit with
`scripts/repo-python scripts/replay-exact-units.py --unit register-secondary-spell-stage-chains`.
This is a canonical exact unit. Both callback owners, the 317-byte destructor
and the 206-byte factory have separate canonical proofs below.

## Scoped constructor and destructor codegen (2026-11-17)

The native 0x40BF90 spell-stage factory is **206 bytes / 65 decoded
instructions**. In the existing `secondary-spell-stage-factory-frontier`,
an out-of-line natural C++ `SecondarySpellStageOwned` constructor emitted
only 153 bytes and aligned 40/65 native instruction keys. Declaring and
defining that **real C++ constructor** `__forceinline` makes the compiler
inline its member-array construction, full-object memset and singleton
publication in the original function. The focused VC9 /GL result now
has **206 bytes and all 65/65 normalized instructions aligned**.

The reconstructed natural C++ now has **strict full-owner exactness**.
The candidate's eleven decoded 32-bit address operands were individually
verified; the original handler pointer at +03 targets native 0x48A9DB
and corresponds to the VC9 compiler-generated `Static symbols` entry
`__ehhandler$?CreateSecondarySpellStage@@YAPAUSecondarySpellStageOwned@@XZ`.
This compiler-generated CIL EH static entry is checked against the
actual MAP section and current source owner, not inferred or masked.
The independent selected cold replay proves 206/206 bytes with zero
differences; the handler function's own code remains a separate owner.

At this earlier checkpoint the complete destructor was emitted as
**317 bytes**. Preserving the three individually accessed VM IDs
through a `volatile unsigned int *` physical view keeps each
original zero store between releases and improves its normalized
instruction alignment from **74/79 to 75/79**. Only two remaining
load/push pairs use EAX where the native chooses ECX and EDX.
The original C++ destructor still owns genuine destruction of
both `StageEmbeddedVm` array members. Normal compiler probes
retain this behavior; no ASM, naked functions or padding were used.

The adjacent 256-byte `RegisterSecondarySpellStageChains` remains
**strict exact** after these changes: a separate selected cold replay
still reports zero differences in 256 bytes with all seven known
relocation fields reviewed. The factory has now passed its own strict proof;
the destructor was still the remaining nonexact lifecycle owner. The later
317-byte strict proof below resolves it.


### Strict exact spell-stage factory (0x40BF90, 206 bytes)

The dedicated `secondary-spell-stage-factory-frontier` unit has been
promoted from diagnostic to canonical, after successful selected cold
replay: **206/206 bytes exact, 0 differences, 65/65 native instruction
keys**. The real `new SecondarySpellStageOwned` C++ expression generates
a compiler-managed two-element VM constructor iterator, zero-initializes
the 0x924-byte object, sets the singleton and calls the exact registrar.

The original function body has **11 complete linked relocation fields**:
the owner-specific compiler EH handler at +03, security cookie +12,
operator new +29, embedded VM destructor +43 and constructor +48,
vector-constructor iterator +58, memset +6C, global singleton +78,
registrar +8B, owning destructor +99 and operator delete +9F.
The EH field is accepted only if the MAP `Static symbols` section
contains precisely one matching compiler-generated owner handler
from a CIL module. Regression tests in
`scripts/test-linked-eh-static.py` reject a false name, non-DIR32
field, wrong native target, falsified MAP provenance or duplicate
handler. Thus neither a hand-authored address override nor a
relocation wildcard can establish exactness.

Run just this selected unit:
`scripts/repo-python scripts/replay-exact-units.py --unit secondary-spell-stage-factory-frontier`.
The public factory body is exact. Its EH handler code remains unproved;
the destructor and callbacks now have separate canonical exact proofs.

### Exact natural scalar deleting destructor and global destroy (2026-11-17)

The 18-byte native owner at 0x40C060 is **not** an authored wrapper
that takes an ordinary C++ parameter and returns it. It is the native
VC9 scalar-deleting destructor generated automatically from
`SecondarySpellStageOwned::~SecondarySpellStageOwned`. The artificial
`DeleteSecondarySpellStageReturningPointer` source was removed; the
owning class and real `delete` expression now produce symbol
`??_GSecondarySpellStageOwned@@QAEPAXI@Z` through the compiler.
Selected pinned VC9 /GL cold replay proves **18/18 bytes exact**, with
the two complete native REL32 fields to the destructor at 0x40BE50 and
`operator delete` at 0x45FD49. The original class identity remains
unverified even though this complete generated function matches.

The independent 28-byte `DestroySecondarySpellStage` owner at
0x40C080 now also has selected **28/28-byte strict exact** proof.
It reads singleton 0x4A8D6C once, conditionally deletes it, and
returns; all three decoded fields resolve to the actual native
global, destructor and `operator delete` at offsets +03,+0D,+13.
Neither owner was reproduced with ASM or a hand-coded jump.

These two new exact receipts are separate from the 206-byte factory
and 256-byte registration receipts, which were rechecked after
the source change. The 317-byte destructor subsequently received its own
strict proof below. Use only the affected units with
`scripts/repo-python scripts/replay-exact-units.py --unit secondary-spell-stage-scalar-deleting-destructor`
and
`scripts/repo-python scripts/replay-exact-units.py --unit destroy-secondary-spell-stage`.

### Exact draw callback from the real downstream LTCG producer

A new bounded `secondary-spell-draw-callback` compilation includes
the genuine natural C++ 624-byte stage updater and 370-byte
`DrawSecondarySpellStage` in the callback's VC9 /GL producer.
This makes the ordinary C++ `__fastcall SecondarySpellDrawCallback`
compile into the original **seven-byte** tail transfer:
`MOV EAX, ECX; JMP DrawSecondarySpellStage`.

The selected strict cold linked-PE comparison proves **7/7 bytes
exact**, including the sole original REL32 field at +03 targeting
0x40C4A0, with zero differences. No user-authored machine-code
JMP, inline ASM, naked function, NOP or padding was introduced.
In the same wide producer the update callback now also has a strict linked
exact receipt (10/10 bytes), including its REL32 to the 624-byte native updater. The
updater itself is still nonexact, but its private receiver has moved to EDI and
its timer object is carried in ESI through the new natural member call. The
existing independently exact 256-byte chain registrar remains exact.

### Strict exact owning destructor (0x40BE50, 317 bytes)

Using existing `AnimationVmId` value objects, ordinary C++ references
to the three follower IDs, and **no compiler barriers**, the pinned
VC9 /GL producer emits the native 317-byte destructor with all
**79/79 instructions** in native order. The previously outstanding
load/push versus ID-zero-store scheduling differences disappear when
the three values are explicitly represented as typed references.
All original 317 bytes have been verified by selected **cold** strict
linked-PE replay; there are **zero differences** after exhaustive
relocation replay. The compiler-generated EH handler at +03 is
authenticated from the MAP Static symbols section against this
destructor's mangled name, not ignored or wildcarded.

The function is now canonical exact as
`secondary-spell-stage-destructor`. The original 0x924-byte
object's three animation IDs are each released and zeroed, the
two chain registrations are independently removed with the proper
critical-section checks, global 4A8D6C is cleared, and the
compiler itself invokes two `StageEmbeddedVm` member destructors.
This also preserves separate exact receipts for the 206-byte
factory, 256-byte registrar, 18-byte scalar deleting destructor
and 28-byte global destroy. Compiler-generated EH *handler code*
is still its own unproven function extent, not included in the
317-byte owner.

## Paired division narrows the complete checksum to 79/80 bytes

A new direct Ghidra review and independent PE decode confirm the entire
0x40BB50..0x40BB9F owner: 33 instructions, four signed IDIVs, no address fields
and one caller at 0x40C461. The caller tests all of EAX, as recorded in
`.analysis/spell-record-checksum-caller-boundary-20261201.txt`. The first divide by
100 supplies both quotient and remainder; the last divide by 100000 uses the
compiler's reciprocal multiplication. Evidence is
`.analysis/spell-record-checksum-{complete-review,independent-extents}-20261201.txt`.

The real `SettleSecondarySpellStageTime` caller and frame-clock implementation
are retained in these pinned VC9 `/O2 /Ob1 /EHsc /GL` primary-TU experiments:

| Source form | Complete bytes | Division pattern |
| --- | ---: | --- |
| Existing scalar arithmetic | 96 / 80 | First /100 uses reciprocal multiplication |
| Same source with /Os | 70 / 80 | All five divides use IDIV |
| Inline quotient/remainder pair, value divisor | 137 / 80 | Reciprocal multiplication throughout |
| Same pair, const-reference divisor | 79 / 80 | Native four IDIVs and final reciprocal divide |

The returned-pair form differs in `LEA EAX,[EDX+34]` instead of native MOV/ADD, and a
sum held in ESI instead of EDI. Explicit group accumulation and mutable pair
objects retain that complete 79-byte result. Both-reference parameters do too.
Using the helper only for the first pair or explicitly splitting scalar locals
makes other divisions and registers differ. These returned-pair forms were not
adopted; the output-pair helper below resolves the remaining instructions.
Best source: `.analysis/SecondarySpellRecordChecksum-divisor-reference-20261201.cpp`;
full comparison: `.analysis/spell-record-divisor-reference-full-replay-20261201.json`.
Trial logs use `spell-record-{linked,quotrem,div-reference,group-accumulation}-trials-20261201.log`
and `spell-record-{split-locals,first-pair-reference}-trial-20261201.log`.

Calling standard `div` is not a shortcut: this VC9 compiler reports C4163 for
`#pragma intrinsic(div)`, and the candidate retains four external calls. Its
selected libcmt div member is a 14-byte normal-COFF function, not LTCG IR.
A mixed-profile group-helper experiment also retains a real helper call,
which the complete field diagnostic rejects.

## Complete checksum through caller-owned quotient/remainder pairs

`CheckSecondarySpellRecordCode` now matches all 80 bytes and 33 instructions
at 0x40BB50..0x40BB9F. The inline helper writes both signed results into a
caller-owned `div_t` and retains the const-reference divisor. This reproduces
the four native IDIVs, MOV/ADD materialization and final EDI sum, whereas
returning each pair left a 79-byte body with LEA and a different sum register.
The integer arithmetic and signed remainder rules are unchanged.

The canonical `/O2 /Ob1 /EHsc /GL` context retains the real time-settlement
caller and frame clock. Its plain C++ pointer parameter naturally arrives in
EAX; the reviewed parent tests the complete EAX result. The primary public PDB
contribution spans the full 80 bytes, with zero address fields, no owned data
and no foreign interior entry. Target review is linked above; the private
output-pair source and complete comparison are
`.analysis/SecondarySpellRecordChecksum-output-pairs-20261201.cpp` and
`.analysis/spell-record-output-pairs-full-replay-20261201.json`.

Strict acceptance is
`.analysis/check-secondary-spell-record-code-strict-20261201.json`.
Only the new unit required cold replay: no previous exact context included
the changed source. The single cold context passed in 10 seconds:
`.analysis/spell-record-checksum-canonical-cold-20261201.log`.
Original helper identity and TU partition remain unknown.

## Adjacent code inspected before handoff

Direct Ghidra read-only review of 0x40BBA0..0x40BC6F decoded the complete
208-byte region, including CC gaps, with no recorded incoming references.
The first inspection left these entries unmapped. All nine now have complete
source mappings and exact units; the final three are documented below.
The code-setting arithmetic also appears inline in the settlement source.

| Entry | RET-terminated bytes | Observed operation |
| --- | ---: | --- |
| 0x40BBA0 | 47 | Encode seconds/hundredths and store stage+0x90C |
| 0x40BBD0 | 6 | Return input pointer+0x1070 |
| 0x40BBE0 | 10 | Read global 0x4A8D7C, then slot +0x40+index*4 |
| 0x40BBF0 | 9 | Read global 0x4A8D7C, then pointer +0x1C |
| 0x40BC00 | 13 | Clear bit 0 at primary stage+0x2FF0 |
| 0x40BC10 | 13 | Set that bit |
| 0x40BC20 | 21 | Increment signed field +0x80 only below 99,999 |
| 0x40BC40 | 21 | Increment signed field +0x84 only below 99,999 |
| 0x40BC60 | 11 | Return base+8+index*0x68D4 |

Evidence: `.analysis/spell-adjacent-inline-span-review-20261201.txt` and its
attested Ghidra log. The subsequent independent owner/field reviews and cold
proofs supersede that initial mapping state. Original class and authorship
remain indeterminate.

## Full-byte updater replay exposes the stack-layout gap (2026-12-01)

The current 624-byte updater has **12 differing bytes after all 16 address
fields are replayed**, not only the two Z-add instructions described in the
older normalized comparison. That comparison replaced every hexadecimal
operand with `IMM`, hiding the frame size and local offsets. The fresh complete
comparison finds `sub esp,0x28` instead of `0x20`, with the scaled vector at
+0x24/+0x28/+0x2C instead of +0x1C/+0x20/+0x24, as well as the commuted Z add.
The candidate remains nonexact.

Direct hash-attested Ghidra review again covers all 624 bytes, the preceding
padding, next owner and sole incoming call at 0x40C633; there are no external
interior references. Independent PE decoding confirms all 167 instructions.
The 16 fields include six call sites, both player reads, both renderer reads,
the stage/master/auxiliary globals and the 96, 128 and double 0.05 constants.
The alternate position member calls the real 0x4563A0 operation; it must not be
bound to the nearby accessor at 0x40BC70.

Const volatile references to either or both Z operands retain the complete
624-byte/12-difference result. Sequencing the scaled-Z read in a separate float
adds a spill and yields 632 bytes/76 differences. Removing the delta's explicit
8-byte alignment changes the frame and register-save placement throughout:
595 bytes/601 differences, or 601/602 with the sequenced Z read. None is adopted.
The next useful experiment is vector temporary/copy layout, preserving both
full extent and every stack operand in the comparison.

Evidence: `.analysis/spell-state-complete-review-20261201.txt`,
`.analysis/spell-state-{baseline,stored-z,rounded-z,both-z,sequenced-z,noalign,noalign-sequenced-z}-full-replay-20261201.json`,
and the matching semantic diffs. Reproducers are
`.analysis/spell-state-{trials,storage-trials}-20261201.py`; the first trial's
initial resolver omitted two constants, subsequently supplied in
`.analysis/spell-state-diagnostic-20261201.py` before the complete baseline replay.

## Six adjacent scene/record leaves are complete exact owners (2026-12-01)

The six entries at 0x40BBE0, 0x40BBF0, 0x40BC00, 0x40BC10, 0x40BC20
and 0x40BC40 now have complete strict normal-COFF proofs: **87 bytes total**.
The first two return the master object's indexed slot at +0x40 and first actor
at +0x1C. The next two clear/set primary-stage flag bit0 at +0x2FF0. The last
two increment signed record fields +0x80/+0x84 only below 99,999, preserving
negative values and leaving values already above the limit unchanged.

`SecondarySpellSceneAccessors.cpp` uses the existing master/stage physical
views and ordinary fastcall, no-argument and member boundaries. Each complete
single-function COMDAT matches its RET-terminated target; CC gaps are excluded.
The four address fields are independently bound to master 0x4A8D7C or primary
stage 0x4A8D60. Both counter branches stay inside their owners. Direct Ghidra
review of the entire 0x40BBE0..0x40BC5F region finds no external interior
references; independent PE decoding resolves every local branch and padding
gap. Original class/TU attribution remains indeterminate.

All six new units passed **one cold compilation in three seconds**; no existing
exact source context includes the new file. Evidence:
`.analysis/spell-scene-accessors-canonical-cold-20261201.log`,
`.analysis/spell-scene-accessors-{review,independent-review}-20261201.txt`,
and the six `<unit>-strict-20261201.json` files. The code setter, actor-position
pointer and large-record accessor from the earlier adjacent review remain open.

Further updater trials keep the canonical source unchanged. Giving the scaled
vector, rather than the delta, explicit 8-byte alignment emits 624 bytes with
19 differences; constructor-bearing delta/scaled locals, singly or together,
retain the 624-byte/12-difference result. Combining the real chain/updater definitions into one TU, in either source
order, also retains 624 bytes/12 differences; those reports use the
`spell-state-{chains-first,state-first}` prefixes. The vector-local reports use
`.analysis/spell-state-{align-scaled,class-delta,class-scaled,class-both}-full-replay-20261201.json`
prefixes, with reproducer `.analysis/spell-state-vector-storage-trials-20261201.py`.

## Timing settlement restores the full extent and floating prefix (2026-12-01)

`SettleSecondarySpellStageTime` now reproduces the native 368-byte extent and
all bytes through +0xF6 after address replay. The complete owner still has
**40 differing bytes**, confined to the tail's pointer loads, register choices
and replay-code store. It has a maintained `settle-secondary-spell-stage-time-frontier`
unit with all 16 fields declared, not an exact ledger entry.

The target stores raw elapsed time to +0x904 before `fmod`, then stores
elapsed-minus-residue before the half-tick test. Keeping the entire expression
in a local omitted those intermediate field writes. The source now retains
both writes and captures the record-table root once for the two mode branches.
It also uses the existing `GameInf::mode` view of global 0x4A8E88 instead of
introducing a separate pointer symbol for the same object.

The real `PresentRuntimeDevice` caller is necessary in this LTCG family.
The isolated checksum probe produced a dynamically aligned 64-byte stack and
380-byte stored-elapsed body. The actual presentation caller removes that
prologue, yielding 374 bytes; arranging the local elapsed store before the
field write preserves native floating scheduling. Capturing the record table
removes its duplicate absolute load and restores 368 bytes. A packed sample,
class/code-setter helper, captured mode and typed record-pointer forms do not
improve the final 40 differences. A volatile context read leaves 69 differences;
combining it with captured mode grows to 373 bytes/116 differences. A referenced
record index yields 374/73. These experiments remain private.

The open tail loads the game pointer early into EDI; target delays it until
after the completion-code LEA and uses EDX. Candidate loads the table before
the mode comparison; target places that load between CMP and JNE. In replay
mode the candidate uses EDX/EAX for the table entry/code, versus EAX/ECX natively.
Resolve these as one complete owner; retain the now-matching floating prefix.

Evidence: `.analysis/spell-settlement-canonical-frontier-full-replay-20261201.json`,
`.analysis/spell-settlement-{complete-review,independent-review,native-fields}-20261201.txt`,
and `.analysis/spell-settlement-*-trials-20261201.py` with per-case complete
reports and semantic diffs. Ghidra independently confirms all 368 bytes, all
three incoming calls, immediate following code at 0x40C480 and no external
interior references. The source edit affects only the existing checksum exact
family; its selected cold replay is
`.analysis/spell-settlement-affected-canonical-cold-20261201.log`.

## Complete 370-byte HUD through real callees and independent renderer inputs

`DrawSecondarySpellStage` has a complete 370-byte, 89-instruction match with
all **24 address fields** replayed. The owner draws both embedded VMs, looks
up its follower, prints score/currency and record counters, then restores the
ASCII style and alpha. The third print now reads `g_AsciiManager` again, as
the native does, instead of carrying the earlier manager pointer across calls.

The caller needs actual `AsciiManagerPrint`/append, VM lookup and renderer
bodies in its LTCG family to recover the native private argument registers.
With those bodies but only singleton-renderer calls, VC9 specializes away
both `DrawByMode` renderer loads and the lookup renderer load. The resulting
352-byte body otherwise aligns with all 89 native instructions; the missing
three loads account for exactly 18 bytes. A normal compilation probe with
independent renderer, VM and ID arguments keeps these real callee inputs
dynamic. It restores the three loads and complete owner, without source-level
register conventions or assembly. The old cached-manager form also saves EDI
and changes the print setup; its real-callee candidate is 354 bytes.

Direct hash-attested Ghidra again reviews the complete owner, sole caller at
0x40C642, next alignment bytes and zero external interior entries. Independent
original-PE decoding verifies all branches and the exhaustive field set:
six direct calls, fifteen absolute memory operands and three format-string
immediates. The three format strings and float constants were read from their
original target addresses, and all print calls name the actual 0x4015A0 owner.

Evidence: `.analysis/spell-draw-{complete-review,independent-review,native-fields}-20261201.txt`,
`.analysis/spell-draw-dynamic-context-full-replay-20261201.json` and
`.analysis/spell-draw-dynamic-context-semantic-diff-20261201.txt`. Recipes and
rejected narrower contexts are in
`.analysis/spell-draw-{callee-context-trials,dynamic-trial}-20261201.py`.

The canonical `draw-secondary-spell-stage` unit passes strict cold replay with
zero differences. Its six existing exact consumers also pass: color channel,
quad builder, both spell callbacks, front HUD and world VM draw. The affected
selection is **seven units in seven contexts, 107 seconds**, recorded in
`.analysis/spell-draw-affected-canonical-cold-20261201.log`. Strict new-owner
proof is `.analysis/draw-secondary-spell-stage-strict-20261201.json`.

Further timing-tail experiments retain its canonical source. Volatile mode
fields produce 369 bytes/109 differences, or 374/113 when the comparison is
captured. Adding the real frame-loop caller to the presentation family retains
368/40. Explicitly preserving a local completion code instead gives 368/77;
combining that local with a volatile game pointer gives 368/71, or 369/85 with
a volatile mode field. Full reports use the `spell-settlement-{volatile-mode-field,captured-volatile-mode-field,three-frame-callers,code-value,code-value-volatile-game,code-value-volatile-mode}`
prefixes under `.analysis/`. The `three-frame-callers` filename includes the
frame-loop/presentation/screenshot sources; it does not include the separate
adaptive-presentation TU.

## Complete 624-byte updater with contiguous interpolation values

`UpdateSecondarySpellStageState` now reproduces all **624 bytes, 167
instructions and 16 address fields**. Keeping the rounded difference and
scaled movement in a two-vector array restores the native 0x20-byte aligned
frame and +0x10/+0x1C vector starts. All six components are used by the actual
interpolation. The prior separate locals left an eight-byte gap in the frame.

The grouped values alone leave the Y/Z add operands commuted. Observing the
stored Y position through a double local and the rounded scaled Z through a
const volatile float reference followed by a double local recovers the native
x87 order. These locals add no instructions. Ordinary compound/reference
addition alternatives retain six or twelve differences; they are not mixed
with the accepted complete owner.

The old `FindSecondarySpellVm` adapter included an unused context parameter
solely to describe the register boundary. It has been removed. The updater
and position publisher now call the real two-input `FindAnimationVmById`
definition from `StageMesh.cpp`. The compilation probe retains the actual
callbacks/registration and independent renderer/ID lookup inputs, allowing
LTCG to select the native EDX renderer and stack ID naturally. The complete
624-byte zero-difference result survives this replacement.

Target boundaries, all branches/returns, sole incoming callback and neighboring
bytes remain covered by the direct hash-attested Ghidra review. Independent
PE decoding rechecks the complete 167 instructions and all sixteen fields:
six direct calls and ten absolute memory operands. The native timer and
position-publishing targets remain 0x459270 and 0x4563A0 respectively.

Evidence: `.analysis/spell-state-complete-review-20261201.txt`,
`.analysis/spell-state-{independent-complete-review,native-fields}-20261201.txt`,
`.analysis/spell-state-real-lookup-full-replay-20261201.json`, and
`.analysis/spell-state-{packed-vectors,paired-add,paired-double}-trials-20261201.py`
plus `.analysis/spell-state-real-lookup-trial-20261201.py`. The earlier
value-return/reference-scalar trials do not restore the frame: POD forms
remain 595 bytes/601 differences, class forms 616/596, and explicitly aligned
POD return 624/12. These private forms remain separate from the accepted source.

The canonical `update-secondary-spell-stage-state` proof is
`.analysis/update-secondary-spell-stage-state-strict-20261201.json`.
The final source, including the real lookup replacement, passes **three units
in three cold contexts, 104 seconds**: the new updater plus both existing
spell callbacks. Evidence:
`.analysis/spell-state-real-lookup-canonical-cold-20261201.log`. No other exact
context includes the changed updater source. The earlier successful cold run
with the legacy lookup adapter is retained as an intermediate source epoch;
it is not the final source/ABI evidence.

## Complete timing settlement through direct record receivers

`SettleSecondarySpellStageTime` reproduces the complete **368-byte,
94-instruction owner and all 16 address fields**. Small physical record views
expose the table's record pointer and the code at record+0x3C+index*4. Calling
these receiver methods directly on the global table in each mode branch
restores the native pointer lifetimes and register reuse. Caching the same
typed receiver, or using its combined table/code getter, retains the previous
40 differences. This is the same useful source pattern as the already exact
spell-finish statistics receivers.

The direct form restores the delayed game-pointer load into EDX, table-root
load between CMP and JNE, and replay record/code in EAX/ECX. Every byte of the
floating prefix and integer encoding remains preserved. No extra public ABI
or shared layout header changes are needed.

Moving the captured mode ahead of the index still leaves 368 bytes/40
differences. Reading the index only inside its branches gives 374 bytes/72
differences, with or without separate branch-local index variables. Those
forms remain private. Recipes and complete reports:
`.analysis/spell-settlement-{index-scope,record-receiver}-trials-20261201.py`,
`.analysis/spell-settlement-direct-record-receiver-full-replay-20261201.json`
and its semantic diff, which aligns all 94 instructions.

The final `settle-secondary-spell-stage-time` owner passes strict cold replay
with zero differences. The existing checksum consumer is the only affected
exact context and also passes: **two units in two contexts, 31 seconds**.
Evidence: `.analysis/spell-settlement-receiver-canonical-cold-20261201.log`
and `.analysis/settle-secondary-spell-stage-time-strict-20261201.json`.

## The initialization owner includes its switch table

The complete initializer owner is **1,808 bytes at 0x40C650..0x40CD5F**:
1,777 code bytes through the final RET8, three alignment bytes, and seven
four-byte switch cells. The earlier 1,777-byte ledger row described only the
code span. Its claim that adding the table would corrupt the comparison was
incorrect; both the target's owned data and the candidate's complete PDB
contribution must be retained.

Direct hash-attested Ghidra review finds exactly one reference to the table
base, from the indexed JMP at 0x40C9C1. Each cell at 0x40CD44..0x40CD5F
points to a reviewed instruction in this initializer; no other function owns
or references the cells. The seven table-to-case references reported as
external to Ghidra's sparse code body are internal to the complete owner.
Independent original-PE decoding covers all 468 code instructions and seven
cells, then the next function at 0x40CD60. The actual call is at 0x415BF1 in
the actor interpreter whose entry is 0x412E30.

A fresh pinned build of the existing narrow context still produces a complete
1,564-byte contribution, including its own seven trailing cells. Complete
field replay now compares that entire contribution against 1,808 target bytes:
77 fields and 1,626 differences. The old family remains preserved; this baseline
used `SecondarySpellStageInitializationFullOwner` as its output.
This changes reviewed coverage, not exact credit.

Evidence: `.analysis/spell-init-owner-review-20261201.txt`,
`.analysis/spell-init-independent-owner-review-20261201.txt`,
`.analysis/spell-init-full-owner-baseline-build-20261201.log` and the retained
`build/match-linked/SecondarySpellStageInitializationFullOwner` family.
The private `.analysis/spell-init-full-owner-replay-20261201.py` compares every
owned byte and field; only its instruction display separates trailing table
data from code. Target linear instruction decoding does not cover data cells,
so that diagnostic flag is not used as a boundary or acceptance assertion.

A private family with the real VM factory/lookup/binding, position publisher,
formatted-text and sound sources restores more call boundaries and moves the
initializer's stage receiver into EBP. Its complete contribution is 1,600
bytes with 78 replayed fields and 1,603 differences against the 1,808-byte
owner. Repeated record receiver expressions do not yet preserve the native
category reread after copying a name: that trial also owns 1,600 bytes but has
1,650 differences. Both still receive the name on the stack and end in RET12
rather than the native EAX-name/RET8 boundary. Keep these as whole-owner
frontiers, not matches. Evidence:
`.analysis/spell-init-{real-callees,record-receivers}-full-replay-20261201.json`,
`.analysis/spell-init-real-callees-trials-20261201.py` and its context source.


## Real initialization callees restore the name ABI and record accesses

The maintained initializer frontier now includes the actual VM factory,
lookup, reset/binding, position, formatted-text and sound sources. Its
compile-only caller keeps those operations' inputs independent. An intrinsic
`strcpy` for spell names restores the native name argument in EAX and RET8;
the natural three-argument stdcall declaration remains unchanged. The stage
receiver is EBP. The earlier real-callee trial's stack-name/RET12 result is
superseded by this source epoch.

Read `EventOwner()->file` at each binding call and retain explicit overlay
creation/return paths in the difficulty switch. Caching the file or merging
the overlay calls into a common tail omits native reloads or call sites.
The current source retains all eleven VM-creation sites and replays 101
address fields, including the seven owned table cells.

The record is physically 0x90 bytes, with its attempt count at +0x84. Use that
member for both count updates and observe character/shot separately after
the first unbounded name copy. This restores the native count receiver and
fifteen consecutive instructions from the selector reread through the shared
record address. A raw combined integer reference produces a different LEA
schedule. These observations are local to Japanese TH11 v1.00a and VC9 RTM
`/O2 /Ob1 /EHsc /GL`.

The previous narrow and dispatcher links reached 1,828 bytes with `RET 8`,
but reserved `0x3C` bytes for factory temporaries. The native initializer
reserves four bytes for the first four IDs, places the `0x95` result in the
expired duration home, and reuses the spell-index home for the six overlay
sites. Both links already carried the renderer in ESI across the two
positioned-VM lookups; the gap was in result storage.

A caller-owned `StageSpellIdSlot` now lets VC9 construct each factory result
in the same four bytes. Typed placement has no matching deallocator because
the initializer owns the storage. Standard pointer placement introduced an
extra exception frame, and distinct scoped slots still needed `0x14` local
bytes. The selected shape retains the native `PUSH ECX` frame, EAX name
argument, six `RET 8` exits, eleven creation calls and three lookups.

The complete 1,800-byte narrow contribution replays all 101 fields in the
diagnostic, with 1,091 differing byte positions against 1,808 native. The
cold dispatcher link also has 1,800 bytes, with 1,070 differences (previously
1,204). The first difficulty arm starts at native `+0x383`, but the later
arms still shift. VC9 reuses ESI over the second
and third calls instead of rematerializing the address, and it does not yet
place later results in the native argument homes. See the
`spell33-cold-primary/init-owner.txt`, `spell33-cold-*.log` and
`spell33-layout-residuals.txt` files in `.analysis/gpt-6.2-sol-dispatch/`.

The follower factories now read the animation document through
`g_AsciiManager->animation` at `0x4A8D58` and `+0x184AC`. The score formula
uses the shared difficulty at `0x4A5720`. Those three absolute operands
no longer refer to initializer-only aliases. The wide cold link preserves
all 1,800 initializer bytes after replaying the 101 fields, including the
seven switch cells. The complete dispatcher body and table are unchanged.
See `spell36-cold-init-binding-delta.log` and `spell36-cold-dispatcher-delta.log`.

The spell scene now uses the actual actor master at `0x4A8D7C`. The native
initializer uses it once for actor slot zero (`+0x1C`) and 24 times for the
animation file (`+0x48`). All 101 field offsets and seven table entries stay
fixed. After replay, the only two changed bytes belong to the score formula's
absolute operands, which are read in the opposite order. The extent remains
1,800 bytes, and the diagnostic has 1,069 differing positions against native.
See `spell41-cold-master-delta.log` and `spell41-cold-wide-fields.log`.

Whole-ID assignment leaves the earlier source's 1,463 differences unchanged.
A scalar-return inline ID wrapper changes register choices (1,114 differences)
but leaves the same frame and extent. A hand-written first-record copy also
retains that frame and lowers to an offset cursor, not the native two-cursor
loop (1,270 differences). These forms remain private; the maintained source
keeps direct factory expressions and ordinary intrinsic name copies.

Evidence: `.analysis/spell-init-canonical-record-members-build-20261201.log`,
`.analysis/secondary-spell-stage-init-frontier-full-replay-20261201.json` and
its semantic diff; recipes `.analysis/spell-init-{record-members-trials,object-assignment-trial,scalar-id-wrapper-trial,first-record-copy-trial}-20261201.py`.
The narrow output is `SecondarySpellStageInitializationCallees`; the wider
caller context is `ExecuteSecondaryActorInstructionFrontier`. The empty
selection in `.analysis/spell-init-affected-exact-selection-20261201.log`
belongs to that earlier trial. The master-binding checkpoint later replayed
seven affected exact units in six contexts (`spell41-cold-affected.log`).


A named inline ID-output helper and an inline four-byte ID receiver setter
also retain the 0x3C-byte frame. Both give 1,828 bytes, 101 fields and 1,289
complete differences. Neither resolves the native return-slot reuse. Evidence:
`.analysis/spell-init-id-store-trials-20261201.py` and its two full replay reports.

An isolated cold type control adds only an inline empty
`~AnimationVmId() {}` to the ID value class. The complete initializer remains
1,828 bytes with 101 fields and 1,202 target differences; its local frame is
still 0x3C. After exhaustive field replay, all 1,828 candidate bytes are
identical to the maintained baseline. An empty ID destructor therefore does
not recover the missing return-slot lifetimes in this context. Retain the
existing public ID type. Evidence:
`.analysis/spell-init-empty-id-destructor-unit-20261201.json`,
`.analysis/spell-init-empty-id-destructor-full-replay-20261201.json` and
`.analysis/spell-init-empty-id-destructor-owner-comparison-20261201.txt`.

## The case-1 fallthrough restores the entire initializer layout

Spell indexes below two take the case-1 `0x0B` overlay; the others take
`0x0A`. Test `spellIndex >= 2`, return from the `0x0A` branch, and leave
`0x0B` in the fallthrough path. This preserves the signed condition and
lets VC9 share the `0x0A` tail without moving case 1's `0x0B` call into it.
TH10's `EnemyGameStateView::StartSpell` uses the same predicate with different
script IDs. The narrow TH11 candidate grows from 1,800 to **1,808 bytes**,
and all seven switch entries reach their native offsets. The cold primary-TU
Oracle replays all 101 fields and reports **365 byte differences**; 303 are
before the first case.

The old masked frontier counted eight coincidental matches at displaced
instructions. Seven were zero bytes of a VM byte-store displacement that
lined up with the next script ID's immediate; the eighth was a byte of a
displaced call that lined up with the result-slot address. The aligned
candidate has 307 masked differences versus 802 before. Judge further
changes against the restored layout, not the old offsets.

Binding overlay results directly over the old scalar `spellIndex` can
match the complete case-6 and case-7 windows, but hoists the input load
into the prologue and worsens that trial to 418 strict differences. Reusing
the scalar duration likewise expands the body. The later
[four-byte request trial](#reuse-the-expired-spell-index-for-overlay-results)
fixes the index home without hoisting the load.

Evidence under `.analysis/gpt-6.2-sol-boss190/resume/`:
`spell1808-narrow-cold-oracle.json`, `spell-stage-full-window-replay.log`,
`spell-table-recovered-offset-audit.txt`, and `spell-stage-aligned-bind-bank.log`.
The clean `$HOME/th11-spell1808` snapshot also passed the cold replay of
all eight affected exact owners. Its wide link gives the 1,808-byte
initializer 344 differences after 101 fields; the dispatcher retains all
195 selector destinations and the same replayed body (200 differences,
770 fields). See `spell1808-affected-cold.log`,
`spell1808-in-wide-cold-fields.log`, and `spell1808-dispatch-digest.txt`.

Make the real binder a file member `AnimationFileView::BindAnimationScript(vm,
scriptId)`, as suggested by TH10's loaded-file method. With the same private
EDI file, EBX script, and EAX VM, VC9 now loads EBX before EAX at nine sites.
The case-2 window is byte-exact in the warm narrow diagnostic, and the full
initializer falls to **311 strict differences** after all 101 fields. A
script-first free function or a rearranged inline wrapper does not reproduce
that order. Separate scoped follower results restore the early call offsets
but expand the local frame and displace the late cases. VC9 folds the
TH10-style record copy back to a single advancing pointer, whereas retail
advances both, and the surrounding prefix worsens. See
`spell-stage-follower-binder-replay.log` and
`spell-stage-follower-binder-bank.log`.

Porting the member call to all 11 relevant translation units in the 170
wide dispatcher graph lowers the initializer to **290 strict differences**
with the same 1,808-byte extent, seven table offsets and 101 field roles.
The dispatcher replays to the same digest. The 17 represented exact
consumer entries retain their bodies and field targets in this warm relink.
That link eliminates seven of the eight displaced coincidences in the old
masked frontier. The one remaining offset, `+0x699`, is the case-7 result
home: VC9 uses `ESP+0x1C` instead of `ESP+0x24` after the three pushes.
Taking the scalar index's address adds 57 differing offsets in the narrow
graph; a separate result grows the body to 1,820 bytes.
See `resume/spell-direct-member-in-dispatch.log`,
`resume/spell-direct-member-consumer-audit.txt`, and
`resume/spell-binder-case7-home.log`.

The member binder itself stays at 191 bytes versus 204 native. C2 marks
it as inheriting an aligned caller (`0x200110`) rather than realigning
locally; the animation VM realigns itself (`0x180110`). Both debugger
links reproduce the actual linked bodies. Look at the caller-region
alignment and the early VM field publication order, not another public
signature change. See `resume/trace-spell-binder-alignment.log`.

### The final C2 pass transfers binder alignment to its callers

The missing local alignment can be traced through two C2 passes. Copying the
two-word prefix of the reset's preserved state separately in one direction
and copying the complete twelve-byte object in the other raises
`ResetAnimationVm`'s alignment weight from zero to one while preserving its
303 bytes and sole relocation. With the real interpreter as the other
weighted callee, `CgNewDoubleAlignDecision` gives the binder local alignment
(`0x180110`). `CgFinalDoubleAlignDecision` then makes it inherit alignment
(`0x300110`), because all the caller edges it sees end up in aligned regions.
The positioned factory in `MeshEffects.cpp` is the only unaligned incoming
region at final-pass entry in the wide control. The final pass marks its
region aligned before transferring alignment out of the binder. Omitting
that factory for diagnosis makes the binder inherit alignment already in the
first pass. Adding real callers from the stage, laser, effect, and gameplay
cleanup paths does not recover local alignment in the resulting links.
Copying the whole packed object in both directions gives weight zero again.

Reading the file ID before clearing the VM's mode bits recovers the native
early publication order, although the ID still uses AX rather than CX.
The warm links preserve all
101 spell and 770 dispatcher field roles and the non-field bytes, along
with the 11,956-byte interpreter candidate and its 415 fields. Keep these
as graph controls while identifying the missing unaligned caller path.
See `resume/binder-reset-typed-snapshot-replay.txt`,
`c2-bind-align-word-load-aggregate-store.trace`, and
`resume/binder-omit-positioned-parent-trace.log`. The native inbound owners
absent from the warm positioned-factory graph are listed in
`resume/binder-positioned-caller-owners.txt`.

## Read spell inputs through the shared game-state object

The initializer's selectors, difficulty, stage and progress are fields at
`+0x30`, `+0x34`, `+0x40`, `+0x48` and `+0x50` of the address-exposed game
state at `0x4A56E0`. Read them through that object rather than five detached
symbols. In VC9 RTM `/GL`, this puts both duration stores before the score
loads and restores the native compare and score-store schedule. Keeping the
existing selector rereads after the unbounded name copy also preserves the
order of the two score operands. Removing those rereads' volatile casts
reverses the loads, introducing a difference at `+0x316` after replay even
though the masked count is the same.

Cold narrow and dispatcher links agree on all 1,800 initializer bytes after
replaying the same 101 field roles. The maintained masked frontier falls
from 802 to **757**; in the full field-replayed comparison, **48 positions
are fixed** (1,089 to 1,041) with no new differences. The 185-byte run from
the first child-search loop through the `0x95` factory argument setup now
matches. The candidate is still eight bytes short and six table targets are
still displaced. The dispatcher retains its 196 strict differences and its
replayed digest. All eight affected exact owners pass in seven cold contexts.

In the separate 1,808-byte file-member-binder diagnostic, the same game-state
view gives **208 masked / 263 strict** differences, all seven native table
offsets and 101 fields. This removes 778 positions with no new differences
once address fields are replayed. In that diagnostic, `+0x699` still
breaks the masked frontier. A later one-word request removes that regression.

Evidence under `.analysis/gpt-6.2-sol-boss190/resume/`:
`spell-game-state-native-spans.txt`, `spell-gamestate-reads-field-replay.txt`,
`spell-gamestate-reads-strict-offset-diff.txt`,
`spell-gamestate-reads-dispatch-digest.txt`, `spell-gamestate-reads-affected-cold.log`,
`spell-real-game-state-fields.log` and `spell-request-layout.log`. The clean
source and cold receipts are in `$HOME/th11-spell-gamestate-reads`.

### The follower gap is stack interference, not a different factory ABI

The native factory preserves its hidden ESI result pointer, but the native
initializer reloads the same `ESP+0x1C` address before each of the first
four calls. This is not peculiar to spells: `UpdateMenuPage0A` rematerializes
the same result address at twelve sites. Its real VC9 menu link also emits
those twelve `LEA ESI` instructions and uses one four-byte stack color for
twelve distinct result temporaries. The menu, typed-spell diagnostic and
cold spell link have the same complete `CreateAnimationVmId` body and the
same three factory helper bodies after pairing their field symbols and
addends. The stack-color difference survives that control; look at the
caller's alias sets rather than changing the factory. See
`resume/spell-factory-spine-role-control.txt`.

The equivalent typed assignments in the initializer instead make the four
results interfere with one another and the later `created` slot before
`ColorStackElements` runs. The result temporaries have the same raw stack
flags as the menu's (`0x800604`), but occupy five four-byte locals, including
`created`, and grow the owner to 1,820 bytes. Removing `created` and using
ordinary discarded returns at every later site still makes the temporaries
interfere and grows the body to 1,828. Moving either or both name-copy regions
out of line does not recover the shared stack home. Inspect the packed
liveness inputs around the first factory block rather than trying more
scoped declarations or a different factory ABI.

A read-only watchpoint in the 1,820-byte link catches the first interference
edge in block 14: `ComputeLiveOnDef` at C2 RVA `0x10804D` passes the entire
live set (`0x7F`, slots 0–6) to `SbvOr` for a follower's conflict row.
Moving the preceding flag writes out of line repeats the same operation;
restricting the stage pointer also leaves the results in conflict.

The two operands with alias key `0xA0` are the volatile character and shot
reloads after copying the character-specific record name. The C2 tuples
feed the `0x68D4` row multiply and the attempt counter's `99999` comparison.
Both operands point to all five result slots, including `created`. With
ordinary selector loads, three of the four early results can share a stack
color. Spelling those selectors as separate globals instead of game-state
members gives the same interference graph. In the menu's straight-line
factory block each call has a separate key and sees only its own result
and two enclosing slots. The traced links reproduce the debugger-free
owners. See `c2-spell-id-home-{typed,ordinary-both,detached-all}-stack-origins.trace`
and `c2-spell-id-home-menu-stack-aliases.trace`.

With ordinary reloads, bind the first result to a block-scoped reference
before storing its ID, and discard the late `0x95` factory result. The warm
member-binder link now rematerializes `ESP+0x1C` for all four early factories
and uses `ESP+0x28` for the last. It retains all 1,808 bytes and 101 fields,
with 197 masked and 252 field-replayed differences. Without the scope, C2
adds the first two results' conflict at the second factory call. With the
scope, the first temporary changes from `0x800604` to `0x820204` and all four
can share one color. The second through fourth calls still start one byte
late: the first result reloads from its stack slot rather than through EAX.
See `resume/spell-native-result-home-control.txt`,
`c2-spell-id-home-ordinary-both-stack-origins-pair1-2.trace`, and
`c2-spell-id-home-first-scoped-stack-origins.trace`.

## Reuse the expired spell index for overlay results

Keep the spell index and duration as separate four-byte arguments. In the
best warm link, the caller reads and adjusts the index in a `SpellStartRequest`
union; the initializer uses its storage as the factory's result buffer only
after the last index read on each switch path. This restores the native
`ESP+0x24` overlay home after the three pushes without hoisting the index
load. It also retains the native EAX name and `RET 8`. Making one eight-byte
aggregate out of both arguments instead changed the dispatcher layout.

With case-1 fallthrough, the shared game-state view and the file-member
binder, two cold builds reproduce the warm result: **1,808 bytes, 200 masked /
255 field-replayed differences**, all in `+0x000..+0x382`. All 101 field roles
replay, and the 909-byte suffix from the first case through the table agrees.
The narrow probe and the real dispatcher link have the same replayed
initializer digest. The dispatcher retains all 195 selectors, 770 replayed
fields and its 196-difference digest. The cold candidate is in
`$HOME/th11-spell-member-candidate`; see `resume/spell-member-candidate-replay.log`
and `resume/spell-member-candidate-dispatch-strict.log`. Constructing the
request from a separate integer just before the call displaces two unrelated
dispatcher arms. Build it in place at the first integer reader instead.

The same request with the existing free binder reaches **254 masked / 309
field-replayed differences** in both cold contexts. It retains all seven
case offsets and 101 fields; cases 6 and 7 and the table match over the final
335 bytes. The other five cases account for 54 differences in the order of
loading the binder's script and VM arguments. The seven new raw offsets
against the short build were coincidental zero bytes: each old byte was the
end of a displaced `MOV [ESI+0x41C],AL`, not part of the original `MOV EBX,imm32`.
See `resume/spell-free-layout-coincidences.txt` and
`resume/spell-request-free-cold.log`.

The free-binder layout first landed from `$HOME/th11-spell-request-free-cold`
with 309 differences after replaying all 101 fields. All 55 affected exact
units passed in 45 cold contexts, including the actor position updater and
vector reset. See
`resume/spell-request-free-bound-unit-oracle.json` and
`resume/spell-request-free-affected.log`.

The file-member variant still needs the binder's alignment and field
publication order recovered; six representative exact factory and adapter
owners passed, but the header affects other exact contexts too.

## Discard the late animation result

Use ordinary selector loads and discard the `0x95` effect's returned ID.
VC9 uses the expired duration's word (`ESP+0x28` after the three pushes)
instead of rematerializing the earlier `ESP+0x1C` local. Naming difficulty and
level before the score expression restores both score-load destinations;
the two selector reloads after the name copy are unchanged.

In `$HOME/th11-spell-duration-cold` both cold links fix only `+0x35C` after
replaying all 101 fields: **253 masked / 308 strict differences**, with no
new offsets, and the dispatcher digest is unchanged. All eight affected
exact units passed in seven contexts. See `resume/spell-duration-cold.log`
and `resume/spell-duration-strict-offsets.txt`.

The ordinary loads also let a scalar `int spellIndex` supply the expired
storage for discarded overlay IDs. In `$HOME/th11-spell-scalar-cold`, the
scalar initializer has the same 1,808 replayed bytes and 101 bindings as the
union version, without the 14-byte forwarding overload. The dispatcher
digest is unchanged. Of the 55 affected exact units, 19 have unchanged cold
inputs and passed the strict Oracle against their existing receipts; the
remaining 36 passed fresh cold replay in 29 contexts. See
`resume/spell-scalar-affected.log` and
`resume/spell-scalar-normalized-equality.txt`.

The best artifacts are under the matching
`resume-spell-request-layout-union-single-kind-member-overlay-index-home/`
directories in `.analysis/gpt-6.2-sol-boss190/` and
`build/probe-ltcg/gpt-6.2-sol-boss190/`. The recipe is
`resume/spell-request-layout.py --single-word --union-index --caller=kind-member overlay-index-home`;
`resume/spell-natural-request-strict-replay.log` contains the complete comparison.

## Keep the destination returned by the record-name copy

Calling `strcpy` directly for the stage name repairs the first copy's SIB
byte. For the shared attempt record, use the destination returned by
`strcpy` to reach the record's counter. The native name begins at offset
zero in that record. This restores the second record's six remaining
loop bytes, including ECX as the cursor and AL as the byte. It also swaps
the later stage and difficulty loads; declaring the stage snapshot before
the difficulty restores their native order. Reversing only the addition
does not. The warm 1,808-byte initializer drops from 308 to 301 strict
differences, with all seven table slots and 101 fields paired. The linked
dispatcher still has 128 differences. See
`.analysis/dispatch-child/spell-{record-copy-return-128,record-score-128}.log`.

The ordinary factory-result control with a local scope for the first ID
reloads `ESP+0x1C` at all four early calls. It keeps the native extent but
reads the first result back through its stack slot instead of through EAX,
and moves some later publications. Giving the shared placement slot
separate names through union members emits the same 1,808 bytes as the
maintained source. See `.analysis/dispatch-child/spell-prefix-ordinary-all-scoped-value.log`
and `spell-301-result-union.log`.

Copying the position's X word separately from the Y/Z pair before routing
its animation brings the initializer to 298 differences across all 101
fields; the dispatcher remains at 124. It fixes four offsets but adds
`+0x283`: the second lookup's renderer field is still two bytes early, so
this offset holds `MOV` rather than the last byte of the native address.
Keep the original aggregate copy while fixing the earlier result setup.
See `.analysis/dispatch-child/spell-301-position-pairs.log` and
`spell-298-position-pair-delta.log`.

## Keep the follower handles typed through publication and lookup

Treat the three follower words as `AnimationVmId` objects, including the
ID passed to the name lookup. Use ordinary return values instead of the
shared placement buffer. A block-scoped first result lets all four early
factories reuse the native `[esp+0x1C]` return home, with an explicit `LEA ESI`
before each call. The first return is still read from its stack home rather
than through EAX, and the renderer lookup and position copy still schedule
differently. Converting the name-lookup ID back to a word loses most of the
improvement; the typed path matters beyond assigning the three results.

The candidate retains 1,808 bytes, all seven case offsets and 101 reviewed
fields. Strict differences drop from 301 to **195**: 115 disappear and nine
appear, including the two name-copy SIB bytes. Fourteen linked fields move
without changing roles. The narrow cold build and the warm link using the
maintained 13-difference dispatcher both reproduce the same normalized
initializer body. The cold dispatcher context reproduces that same initializer
and retains the dispatcher's full body and 770 fields. All eight affected exact
units passed in seven contexts. The typed handle source is now maintained;
the initializer is still inexact.

Evidence in `.analysis/dispatch-child/`: `spell-195-narrow-fields-cold.log`,
`spell-195-typed-clean-wide.log`, `spell-195-clean-prefix.txt`, and
`spell-native-followers-position.txt`.

## Remaining adjacent record operations match complete owners

The three remaining entries from the 208-byte neighborhood now match their
complete public primary-TU PDB contributions under VC9 RTM
`/O2 /Ob1 /EHsc /GL`. Ordinary stdcall declarations and a caller with
independent inputs naturally recover their private register contracts.

| Function | Address | Complete bytes | Instructions | Address fields |
| --- | --- | ---: | ---: | ---: |
| SetSecondarySpellRecordCode | 0x40BBA0 | 47 | 14 | 0 |
| SecondaryActorWorldPosition | 0x40BBD0 | 6 | 2 | 0 |
| SecondarySpellStatisticsGroup | 0x40BC60 | 11 | 3 | 0 |

The setter wraps the combined seconds/hundredths arithmetic in 32 bits,
adds the signed remainder of `(hundredths+33)/100`, then writes stage+0x90C.
The caller-owned `div_t` helper with a const-reference divisor, already useful
for the checksum, retains the target's signed IDIV rather than reciprocal
multiplication. VC9 places hundredths in EAX, seconds in ECX and stage on the
stack, ending in RET4. The other two functions return actor+0x1070 and
base+8+index*0x68D4. Their standard declarations leave the private EAX/ECX
allocation to LTCG.

Direct hash-attested Ghidra and independent PE review retain every byte of
each owner, exclude only the following CC padding and find no address fields,
owned tables or foreign interior references. All three pass strict cold
comparison in one isolated context; existing exact units include neither the
new source nor its header. Original class, authorship and TU remain unknown.

Evidence: `.analysis/spell-adjacent-three-owner-review-20261201.txt`,
`.analysis/spell-record-operations-independent-review-20261201.txt`,
`.analysis/spell-record-operations-canonical-cold-20261201.log` and
`.analysis/{set-secondary-spell-record-code,secondary-actor-world-position,secondary-spell-statistics-group}-strict-20261201.json`.

### Retained conditional timing dispatch (2026-12-14)

The independent 40C480 owner calls the actual time settlement only when
the stage spell singleton exists. The maintained natural wrapper links
the real settlement, checksum, clock and presentation producers. Its
15-byte candidate uses a conditional tail jump instead of the native
17-byte CALL bracketed by PUSH/POP ECX. The full span and two native
address fields remain declared; no exact credit is assigned. The
already canonical 368-byte settlement is unchanged.
Evidence: `.analysis/gpt-web-20261214m/timing-dispatch-final-diag.log`.

## One byte left in the initializer (2026-12-26)

`InitializeSecondarySpellStage` went from 164 differing bytes to one: the store
at `+0x122` is `[edx+ecx]` in native and `[ecx+edx]` in ours. It belongs to the
second spell-name copy, whose returned destination is kept for the attempt
counter. The changes that helped:

- `BindAnimationScript(file, vm, script)` parameter order removed nine swaps.
- The overlay file is the main runtime member at `+0x588`, not a global of its
  own. That restored the store and load order around the second follower.
- One helper creates an animation into an ID slot and one resolves a slot and
  clears it when the animation is gone. All four IDs then share a stack word.

The spell records are arrays: a `0x68D4`-byte block per character and shot with
174 records from `+0x66C`, and the totals over all players in block 6.

About 30 spellings of the last copy did not flip its operands: record pointers,
array expressions, inline name and counter helpers, and dropped locals. Using
the copy's result keeps the right registers; discarding it moves the source
pointer to EAX.

## Complete exact initializer

The canonical `secondary-spell-stage-init-frontier` unit closes that last
copy in the compile-only caller from `6c54316e`. The caller retains independent
inputs to the VM factory, reset and bind operations. The caller's constraints
and the `int` temporaries narrowed for the follower byte pair let C2 choose the
native copy registers. `6d403cdd` also restores the native difficulty-before-
stage read with one consistent binding for the selection-state global.

Cold replay of this one configured unit restored its missing local artifact
family and matched all 1,808 bytes, seven table cells and 101 linked fields.
Evidence: `.analysis/actor-last/spell-init-canonical-strict.json`.
