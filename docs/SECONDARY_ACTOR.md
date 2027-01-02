# Secondary actor construction, destruction and pair interpolation

Twelve new complete source mappings cover2,505 target bytes, including actor
construction699, EH-bearing destruction384, position update309 and pair
interpolation673. Six complete public primary-TU contributions pass327 exact
bytes and six independently reviewed address fields. Eighteen new boundary and
origin reviews remain indeterminate. Totals at this actor checkpoint were2,097 candidates,
403 reviewed boundaries,303 mappings and174 exact functions/22,445 bytes.
Origins are90 authored,301 indeterminate,10 exclusions and1,696 pending.

Later full4230-byte state source, the VM pointer-return correction and current
proof/gaps are recorded in [SECONDARY_ACTOR_STATE](SECONDARY_ACTOR_STATE.md).

| Owner | Address | Full target bytes | Current result |
| --- | --- | ---: | --- |
| SecondaryActorStateConstructor | 410440 | 126 | Exact;1 field |
| SecondaryActorConstructor | 4111C0 | 699 | Source706/442 diagnostic differences |
| CreateSecondaryHostActor | 4108F0 | 621 | 621-byte warm control, 13 differences after 14 fields |
| SecondaryActorDestructor | 411480 | 384 | Source390/327; EH acceptance open |
| SecondaryActorDeletingDestructor | 410420 | 31 | Generated30/20; aliases/ABI open |
| DetachSecondaryActor | 410B60 | 82 | Source79/74 |
| UpdateSecondaryActorPosition | 411610 | 309 | Exact; 2 fields |
| TrackSecondaryActor | 410660 | 21 | Exact;1 field |
| SecondaryActorReferenceStatus | 410690 | 32 | Exact;1 field |
| ReleaseSecondaryAuxiliaryThreads | 40FE80 | 45 | Exact;2 fields |
| ResetSecondaryMainThread | 40FED0 | 64 | Exact;0 fields |
| StepSecondaryPairTween | 4191F0 | 673 | Source673/352 |
| SecondaryPairTweenFactor | 419580 | 39 | Exact;1 field |

## Real member construction and complete actor lifetime

The actor is base103C plus appended state163C, total2678. The state view retains
unknown storage and asserts observed offsets; it does not recover original class
names. Four52-byte motion records precede ten observed animation-ID words.
Frame timer154, intrusive node168, vector tweens174/1C0 and six pair tweens20C
through338 explain the actual timer flag offsets164/1B4/200/23C/278/2B4/2F0/32C/368.
Eight214-byte records begin374 and end1414; timers1558/156C explain the final two
flag clears at1568/157C. The script owner is1614 and mesh pointer1618.

The former reset-only model of410440 was incomplete. An ordinary out-of-line
state constructor with an empty body naturally calls eleven timer constructors
and eight record constructors. Each record clears its214-byte observed storage
and sets208 to-1. All126 bytes, including the loop and receiver return, agree.
No manual vptr assignment, instruction bytes or padding appears in source.

Actor construction then clears the entire state, including those member defaults,
and explicitly initializes VM/current/head, owner, eight tween durations, motion,
node, timers and script lookup. Four native floating defaults at497F88 are24,
not1; the two values at497EF0 are32. Three counter words are cleared separately;
eight slot pairs receive-1 before their value words are cleared. Index158C is-1.
The master view preserves indexed storage beginning1C without inventing a slot
capacity or treating overlapping animation-file storage as actor pointers.

The first opaque-support constructor emitted766 bytes with extra EH. Including
the actual SecondaryScript source removes that EH naturally and gives706/442
against699. Separating VM endpoint assignments leaves706/442; moving their
initialization into a stack constructor gives704/493 and is not retained. Common
headers are unchanged. Current gaps include base/main address reuse, store and
register scheduling, and the effect-record address; no ABI/alignment workaround
is adopted.

Natural actor destruction unlinks the node, optionally clears the indexed master
reference, searches both renderer lists for ten IDs, marks found VMs/related
nodes, clears IDs, clears a tracked reference and256 physical records, releases
mesh bindings, deletes the mesh and invokes base thread destruction. The mesh
cleanup is the existing complete231-byte ReleaseVmBindingBlock at402300; it is
not a guessed new mesh routine. Full native384 includes real GS/EH registration
and inlined base cleanup; source390 remains non-exact. Native receiver placement,
base inlining, associated unwind8/handler27 and scalar/vector deleting aliases
remain open. Main-body similarity grants no EH exact credit.

The position updater matches all 309 bytes in the cold VC9 RTM `/GL`
family with real dispatcher callers. Form the sum and final local
displacement through output references so both reuse the native vector
home. The call to motion composition (`0x459590`) and the double `0.5`
load both replay exactly. The call binding does not establish exactness
of the motion-composition body.

## Pair interpolation and thread contracts

The complete673-byte pair interpolation has timer completion, mode7 incremental
addition, mode17 acceleration, mode8 Hermite and generic easing branches. Source
retains float intermediates, double Hermite coefficient arithmetic, timer flag
initialization, wrapped previous-frame subtraction and output publication order.
The target writes an eight-byte result buffer and returns its address. Source
models that physical buffer contract directly; the original vector class's
nominal return ABI remains unknown. The initial POD-by-value model incorrectly
returned in EDX:EAX. No invented vector constructor forces a hidden result.
The complete current673/352 candidate remains non-exact. Native product trees,
initial snapshots and publication/terminal order are now preserved; see
[SECONDARY_PAIR_MATH](SECONDARY_PAIR_MATH.md) for the current probes and CRT floor identity.

Factor39 divides fraction by duration, rounds to float, dispatches only unsigned
mode-1<=15 to the real easing function and returns float. Opaque easing support
adds a stack argument and emits40 bytes; the actual StageEasing source naturally
recovers native EAX dispatch and all39 bytes. Supported timer/easing/vector
owners gain no additional exact credit in this family.

Auxiliary release45 snapshots each next pointer before deleting the VM and node,
leaving the head untouched. Separate reset64 clears main flags bit0, time,
instruction and extra word, sets owner/id/current and reconstructs the head links.
It preserves stack cursors and program. Adding a head clear to release or cursor
clear to reset would change native behavior. Tracking21 checks only byte7C98
before publishing7C94. Status32 tests8BB4 and8BC4 bit1; neither adds a null guard
or claims an original player type.

## Wider origin and full-boundary review

Twenty-four complete owners were independently decoded, including six earlier
reviews and18 new reviews. New work covers pair673/factor39, transition561,
factory621, effect156, motion75/215, rotation86, quantization99, ID validation30/21,
animation position132/script switch36, global predicate28, tracking/status and
thread release/reset. Incoming references, returns, branches, actual neighbors
and tables were checked. Engine callers and generic math patterns do not
independently prove original authorship; all18 remain indeterminate.

Factory4108F0 owns621, not the automatic545-byte code extent. After545 code bytes
are3 native alignment bytes, a five-cell20-byte table and53 selector bytes.
Every table value targets a real arm and every selector is0..4. The five Ghidra
DATA references are internal to the complete owner; three CC bytes separate
410B5D..5F from unlink410B60. The full factory allocates2678, calls699 construction,
copies spawn payload, sets difficulty/timers/flags, runs state update4230 and
publishes the intrusive node. Allocation failure is not given an invented guard.
That initial review added no source or exact credit. A linear review_span attempt over
its mixed code/data failed; acceptance uses the successful attested code/refs
review plus independent complete PE/table/selector analysis, not that failed dump.

Transition561 includes both life-threshold and timed-slot selection, UI
seconds/hundredths calculation, timer resets and global state gates. Its role is
larger than a subroutine-name lookup. Motion215 retains polar/elliptic branches
and quantization;99-byte quantization's64-byte frame and math-helper identity
remain observations. Similar ID validators30/21 have different return contracts.
These source-open dependencies guide the full4230-byte actor-state implementation;
that owner is not replaced by a partial prefix or simplified update loop.

## Strict selected cold proof

Independent target fields are state constructor REL32 at80 to memset46A720;
tracking/status DIR32 at1 to reference global4A8EB4; auxiliary release REL32 at23
and29 to operator delete45FD49; factor REL32 at27 to easing459730. Reset has none.
The six complete contributions have unique public primary-TU ownership and pass
current source/header/support/tool/producer/PE/MAP/PDB receipts, exhaustive field
replay and every byte. Source was frozen before cold building three contexts.

The six new units passed affected cold replay.
Actual prior receipt dependencies intersect no changed source/header; no old
unit or full cohort was replayed. The first comparison ran before new source
mapping registration and correctly rejected the missing reviewed owner. After
registration, those unchanged cold artifacts/current receipts passed all six
comparisons; no redundant rebuild was needed. Build/Oracle tools are unchanged,
so no broad runtime or infrastructure suite ran.

## Complete factory source in the large host context

CreateSecondaryHostActor now has complete maintained source in
SecondaryActorCreation.cpp. The full621-byte boundary retains545 code bytes,
3 native alignment bytes,20 table bytes and53 selectors. Source keeps the captured
master, ordinary new2678/manager construction, spawn payload/difficulty/timer/flag
setup,4230-byte state update, effect remapping, render/script selection and both
intrusive-node publication paths. It adds no allocation-failure guard. Fresh
attested direct Ghidra code/constructor review and independent full PE/selector
replay agree with the existing reviewed boundary.

The canonical host family supplies real creation, lifetime, animation, state
update and script implementations under /GL. A natural state-subobject reference
now restores EBX spawn arguments and stack script/RET4. Complete source629/native621
still differs478 replayed bytes, versus prior625/545 with stack arguments/RET8.
Source retains a state base where native uses the whole-actor base. Constructor
706/native699 and full bytes remain open; no private ABI declaration is used.
An earlier equal621 extent still differs503 bytes. These are complete diagnostics,
not primary-TU acceptance, and add no creator exact credit. Both larger callers
40D600/1212 and420390/1149 have complete source. The `418460` bullet
callback also has [complete source](SECONDARY_HOST_BULLET_EFFECTS.md#actor-spawning-bullet-callback),
with the factory's private ABI still open.
See [SECONDARY_HOST_DISPATCH](SECONDARY_HOST_DISPATCH.md) for whole-host evidence
and [SECONDARY_GAMEPLAY](SECONDARY_GAMEPLAY.md) for the real caller/helper context.

The current receipt-verified host dispatcher link contains a 621-byte factory
contribution as a support object. All 14 native fields align, including the
selector address, table base, five jump targets, and the difficulty read at
`g_SecondaryHostSelectionState + 0x40`. The 53 selector bytes also match. The
only 13 differing bytes come from clearing the actor group (`unknown11c`)
after the final scene-bit `AND` and `XOR` instead of between the first `XOR`
and the `AND`. The same comparison reproduces in the smaller
`read-secondary-host-integer-value` graph (49 support sources, versus 121).
Moving the clear above the bitfield assignment shifts it too early (16
bytes differ); saving the incoming flag first places the clear after `SHL`
but still before the first `XOR` (21 differ). Explicit masked updates select
a register-held copy of the flags, and a shared struct view moves other
fields. Keep the tracked assignment and focus on the dependency between the
old flag word and the group clear. See `factory-scene-store-{first,second,third,view}.log`
in the same evidence directory.

Using an explicit word merge with `memset` or a copy of a zero integer for
`unknown11c` restores the entire native `SHL; XOR; clear; AND; XOR` sequence
at `+0xFD..+0x116`. C2 keeps the two accesses to the flag word separate,
unlike the direct scalar-clear variant. The complete 621-byte link still has
13 differences after all 14 fields, now at the update-call push and the two
render-default stores. Naming the update receiver or render phase ties this
control; a bulk render-default copy shortens the owner. Keep the byte-copy
control for exploring those later schedules. Evidence:
`.analysis/owner-fields-goal16/factory-scene-mask-{memory,tail,alias}-goal22.log`.

Advancing a local render pointer between the two default stores restores the
native order without changing the scene merge or selector table. The warm
621-byte contribution now differs by six bytes after all 14 fields: the
update receiver uses EAX instead of ECX, and the phase arithmetic uses ECX
instead of EDX. Carrying the pointer into script selection shortens the
contribution to 601 bytes. Keep the cursor local to the default stores;
naming the update receiver through an inline wrapper does not change it.
Evidence: `.analysis/owner-fields-goal16/{factory-phase-order-goal33,factory-default-cursor-and-update-goal33}.log`.

The rebuilt `CreateDirectPositionAnimationVmId` link also emits the full
621-byte factory as a support contribution. All 14 fields replay at the
native sites; only the 13 bytes at `+0x106..+0x114` differ. In this link the
maintained source already has the native state-update and render-default
registers. Use these verified support objects to retest the scene merge
before changing the render cursor. Evidence:
`.analysis/actor-creation-next/{rebuilt-caller-positioned-goal63,creation-registers-goal63}.log`.

The word merge alone moves the 13 differences to the update-call and
render-default window. Combining it with the render cursor recovers the
same six register differences as the smaller host graph, with all 14 fields
at native sites. Changing the merge helper, the group clear to a word copy,
or the effect-ID reference does not change those registers. Evidence:
`.analysis/actor-creation-next/{relink-creation-from-direct-position-goal63,scene-phase-input-epochs-goal64}.log`.

The two cold dialogue actor-caller links also retain the 13-byte scene
merge difference. In the six-byte control, reversing the phase operands,
assigning the group directly, and using a conditional expression for the
effect ID all leave the same six differences. Carrying one state reference
through the update and effect check changes the entry and shortens the
factory to 613 bytes. Evidence:
`.analysis/actor-creation-next/{creation-in-dialogue-start-cold-goal66,phase-value-after-dialogue-start-goal65}.log`.

The same link contains the 706-byte constructor with all 12 native field
roles, six at native offsets. Its vftable starts with the native execution
adapter and global-integer reader, confirming the constructor's vftable
store at `+0x19`. The fields for both owners are now declared. Evidence:
`.analysis/owner-fields-goal16/actor-lifetime-field-review.log` and
`actor-lifetime-fields.py`.

## Complete 156-byte actor effect finishing owner (2026-11-12)

`src/SecondaryActorEffectFinish.cpp` now implements the complete native
`FinishSecondaryActorEffect` at `0x4127E0..0x41287B` in ordinary C++.
The target is **156 bytes, 46 instructions, four call sites and one RET**.
The caller's actor has the full `SecondaryActorStateView` at +0x103C.
Its settings array at actor offsets **+0x2580/+0x2584/+0x2588** controls
independent sound, script and animation-file indices. When the sound index
is nonnegative, the original calls `QueueSecondaryActorSound` at `0x44A260`
with the horizontal world position; a nonnegative script index calls the
native `AnimationFileView::CreatePositionedVmId` (`0x455B10`) with layer 3 and the
animation file fetched from master `+0x40 + 4*fileIndex` (not a fixed file).

It then checks the ID at actor+0x2544; a positive ID triggers the real
`SpawnSecondaryPlayerDrop` (`0x424230`) with the original opaque color,
angle and speed. Independently of that ID, it calls the full **457-byte**
`EmitSecondaryActorEffects` (`0x4101D0`) with the same state record and
world position; it always clears that ID and returns 1. This deliberately
does not dispatch through the separate 58-byte `ResetSecondaryStateWithEffect`
entry, because the native caller inlines its own gate.

Four pinned VC9 RTM `/GL` primary-TU PE/MAP/PDB experiments retain **all
four calls**: an independent live argument caller yields **150/156 bytes**,
real emission producer **146/156**, real audio/positioned animation producers
**148/156**, and their combined context **147/156**. A second bounded family
uses the genuine **4230-byte** `SecondaryActorUpdate.cpp` caller and yields
**150/156**, **146/156** and **151/156** depending on available direct
producer TUs. The original 46-instruction scheduling and native private
register/hidden-result arrangement are still non-exact; **no strict match
credit** is claimed. Reproduce with
`.analysis/probe-secondary-actor-effect-finish-20261112.py` and
`.analysis/probe-secondary-actor-effect-finish-real-parent-20261112.py`
plus their logs; public producers under
`probes/secondary-actor-effect-finish*-context.cpp`. No unrelated full cold
replay was performed.

## Full 36-byte secondary animation script switch (2026-11-12)

`src/SecondaryAnimationScriptSwitch.cpp` now owns the complete natural source
of `ChangeSecondaryAnimationScript` at `0x456770..0x456793`. The original
Japanese PE has **36 bytes, 10 instructions, two calls, one RET4** and no
foreign interior entry. Both original callsites (`0x411A22`, `0x411A92`)
belong to the already source-backed **4230-byte**
`UpdateSecondaryActorState` boss. The small owner reads the animation ID
through its pointer, calls the existing independently exact
`FindAnimationVmById` (`0x4561E0`), then, only when found, calls the real
animation file/script binder (`0x44AE60`) with the VM's file pointer at
+0x3B0. No substitute VM handling or null recovery has been invented.

Four bounded VC9 `/GL` owner contexts compile the complete source at
40/36 bytes isolated, 33/36 with real lookup, 37/36 with real binder and
**30/36** with both, retaining the original **two calls and RET4**. Repeating
all four with the real 4230-byte parent yields the same respective output.
The native private interface moves the animation ID pointer in EAX and the
script on the stack, then prepares ECX script / EDX file for the binder;
our public signatures still differ at this optimization boundary.
This is maintained complete source, **not an exact function**. Reproduction:
`.analysis/probe-secondary-animation-script-switch-20261112.py` and
`.analysis/probe-secondary-animation-switch-real-parent-20261112.py` with
their logs. The previously exact VM lookup source was not changed.

## 2026-12-11: native actor-relative creation fields

Direct accesses through the allocated actor recover the native manager-relative
position, timer, flag, effect and node displacements instead of holding a
separate state-subobject base. Compute the new scene flag value before
clearing the group field and then publish it. The selected cold candidate
shrinks from 637 to 621 bytes (native 621). The stack request/RET8 remains
different from the native EBX request/RET4, so the owner remains non-exact.
The real bullet-to-actor callback is now present in the selected dispatcher
link. A mapped-text-attested review identifies seven native call sites
across four owners. The dispatcher retains 16,544 bytes, 4,017 instructions,
467 calls and all reader multiplicities. All 19 affected exact units passed
across 17 cold contexts. Evidence: .analysis/gpt-web-20261211-actor-creator/.

## 2026-12-11: whole-actor creation receiver

Use the actual actor member chain throughout the creator rather than
a persistent state-subobject alias. The selected VC9 /GL compilation
now retains EBP as the full actor base and writes the original
10A4/10A8/10AC position and 2528/252C/2530/2544 state displacements.
Compute the updated scene flag before clearing the group, then publish
the flags. This restores that ordering and the complete 621-byte
contribution (previously637); matching extent is not matching bytes.
The packet still arrives on the stack rather than EBX, and RET8 versus
RET4 remains open. All four directly reviewed native caller owners
are now present in the selected dispatcher context, including the
189-byte bullet-to-actor callback at418460. All 19 affected exact
units passed scoped cold replay in17 contexts. Evidence:
.analysis/gpt-web-20261211-actor-creator/.

### Factory master snapshot and flag-field recovery (2026-12-11)

The factory captures the master pointer before allocation, retains it
in a stack slot across construction and state update, and reloads it
for list publication. A layout-compatible bitfield view expresses
the observed bit-15 mirrored and bit-22 scene assignments. VC9 now
keeps the request in EBX for its field reads, saves the master in a
stack slot, and emits the native in-place XOR and conditional OR
updates for the scene flags. The 621-byte cold candidate still uses
a stack request argument and two RET8 exits (native RET4). Original
class and type spelling are unproved. Whole-member factory controls
retained the wrong argument passing and were rejected. All dispatcher
reader and call counts remain unchanged. The adapter and both fallback
reader exact units passed scoped cold replay; 16 other consumers remain
pending. Evidence: .analysis/gpt-web-20261211-resume5/factory-cold-disasm.txt,
factory-bitfields.log, factory-member.log and factory-affected.log.

### Exact actor detach (2026-12-11)

The master head and tail updates in 410B60 now access the original
manager-relative node fields directly, rather than through the
computed node pointer. The subsequent reciprocal links and two clear
stores retain the node-relative accesses. This restores the EDX actor
receiver, EAX node pointer, zero-register stores and complete 82-byte
body. A cold lifetime primary-TU comparison replays the sole master
DIR32 field with zero differences. All three existing lifetime exact
units pass. The wide dispatcher diagnostic agrees, but its exact
consumers still need cold replay. Evidence:
.analysis/gpt-web-20261211-resume7/detach-strict.json and detach-cold.log.

### Actor effect finish: real caller and late position capture (2026-12-14)

Read the sound from the manager-relative settings and the X coordinate
through the original manager, rather than keeping a derived position
pointer live across the first call. Capture the position and effect
pointers for the later drop/emission tail. The real state-update caller
and maintained sound, positioned-VM, drop and emission callees recover
156/156 bytes (previously 150) and six diagnostic differences instead of
115. All eight native linked fields replay at their original offsets.
The remaining differences are the script and kind loads into EAX rather
than ECX, and the drop position argument in ECX instead of EAX. All six
existing exact consumers pass scoped cold replay in five contexts.
Evidence: `.analysis/gpt-web-20261214-next16/finish-selected-cold.log`,
`finish-strict.json`, `finish-fields.txt` and `finish-*-cold.log`.
