# Secondary emitter reset and VM factories

`ResetSecondaryPlayerEmitters` at `0x432CC0` has complete source in
`src/SecondaryEmitterReset.cpp`. The native 2,508-byte extent includes 2,457
code bytes, three alignment bytes and two six-entry switch tables. The
configured cold owner keeps that extent and all 79 native field roles.
The manifest binds 41 direct calls and 38 absolute fields, including both
table roots and all 12 cells. Strict comparison still rejects shifted field
sites. [Publishing the case-4 pending position as a pair](#publish-the-pending-position-as-a-pair-in-case-4)
brings the cold diagnostic to 1,235 positioned differences (1,112 masked).

## Target observations and source

Power divided by the actual power unit selects the emitter count. Maximum-power
processing runs before the same-slot early return: it releases/recreates each
auxiliary ID B4 using the primary-list prepend factory455BC0. Below maximum it
signals event1 to all eight auxiliary IDs without clearing them. A zero slot also
normalizes owner angle8C14 before the equality test.

The main loop preserves the native unclamped count. Each E4 record gets owner
integer coordinates, release/clear of main ID B0, its index and one of six
configuration paths. Remaining records are disabled and signaled; their IDs
remain intact. The owner slot is updated and all eight refresh fields become1.
No blanket record/callback clear or new bounds guard is substituted.

Raw instructions correct several decompiler hypotheses:

- Configuration branch3 reads its focused pair at base148, not78.
- Branch4 writes **seven** integer pairs at64..9B. Its configuration bases are
  28,28,28,78,C8,118,168; the three initial reads are preserved. Only pending54/58
  receives the selected offset; actual5C/60 retains the common owner position.
- Branch2 writes two float pairs at1C/24 and then uses the existing integer
  offsets. It does not initialize those offsets first.
- Dynamic script expressions in branches3/4 remain full32-bit, without the
  decompiler's apparent short truncation. Integer positions use wrapped32-bit
  addition, and each float-to-integer conversion uses the observed double128
  multiplication and truncation.

The containing records remain eight objects at7570..7C8F; coordinate prefix75CC
is record+5C. New physical fields preserve the E4 stride, D0 index, D4 refresh,
DC update/E0 draw callbacks, owner integer position888/88C and angle8C14. Movement
review corrects orbit/aim publication to DC; see [PLAYER_MOVEMENT](SECONDARY_PLAYER_MOVEMENT.md).
Original C++ class and
header identities remain unknown. Callback entries433690/4337A0 are declared
from their actual ECX publication/call contexts; their private helpers are not
assigned fabricated register signatures.

The earlier 2,428-byte frontier had the native 30 integer conversions, five
auxiliary factory calls and two angle normalizations, but merged the four
main factory sites into one. A single straight caller, a row pointer for
the offset table, and a
named double orbit angle recover `and esp, -8` and the native `0x40` allocation
in a private control. That control emits 2,540 bytes and five main factory
calls, so it is not a replacement for the frontier. The native main loop
walks `offsets[0].y` (`+0x68` in each emitter record); the aligned control's
cursor is `position.y` (`+0x60`). See
`.analysis/emitter-next/aligned-{control-fields,main-factory-windows}.log`.
The 24-byte slot wrapper at `0x4355F0` is exact.

Advance each auxiliary loop through the `idB4` field. Guard the max-power
pass with `count > 0`, then decrement to nonzero instead of testing
`remaining > 0` on every iteration. VC9 emits the native memory subtract
and `JNZ`. Both field cursors and the guarded countdown leave a private
2,524-byte owner with 1,682 masked differences. Sharing the main factory tail
on that control cuts it to 2,492 bytes but shrinks the frame from native
`0x40` to `0x38`. The main scan already reloads the renderer for the
secondary list; its cursor still points at `position.y`. See
`.analysis/emitter-next/aligned-countdown.log`.

### Keep the slot read on both sides of angle normalization

Compile the real `AngleMath.cpp` as ordinary COFF support in the aligned
control. The native `NormalizeAngle` call passes a stack float and returns
through x87, as in its exact COFF unit. With LTCG visibility, VC9 caches
`patternSlot` in ESI. Without it, the caller compares the slot in memory
before the call and reads it again for the count comparison. This restores
`+0x226..+0x263` except for the two forward branch distances. The full
2,524-byte control keeps the `0x40` frame and drops from 1,682 to 1,539
masked differences without changing its call counts.

Combining the opaque angle call with the shared factory tail and inactive-ID
cursor gives a 2,516-byte control with all four main factory calls and 1,447
masked differences. Its frame is still `0x38`, and the inactive cursor spills
instead of staying in EDX. Writing out the inactive renderer scan restores
the 2,508-byte extent but worsens the comparison to 1,826 differences. Evidence:
`.analysis/emitter-next/{opaque-angle-slot-window,slot-reload-and-main-cursor,inactive-vm-scan-registers}.log`.

The real `PauseSecondaryGameplayPlayer` caller at `0x40D190` reproduces
both opaque-angle controls. The horizontal-wrap, replay-stage, and controller
callers each reach reset from multiple sites. In those three links VC9 drops
the aligned frame and folds the main factories to a single call, even with
`NormalizeAngle` opaque. Use the pause caller to investigate the main cursor
without losing the native frame. See
`.analysis/emitter-next/{native-reset-callers.txt,reset-real-single-caller.log,reset-real-caller-shape.log}`.

### Recover the aligned frame in the configured link

Keep the configuration-table row pointer and the double orbit angle, and
bind the auxiliary ID cursor only after the positive count test. Both loops
walk the ID at `+0xB4` relative to each emitter record. In the existing
configured link this recovers the native `0x40` frame and both instructions
that start the maximum-power pass. Keeping `AngleMath.cpp` opaque in this
one linked family preserves the native slot reads around normalization.

At that checkpoint the cold extent grew from 2,428 to 2,524 bytes and
masked differences fell from 1,965 to 1,531. All 79 native field roles were
present; the 80th field was one extra main factory call. Replaying all 80
fields at their emitted positions left 1,734 differences. The family's complete 24-byte slot
wrapper still passes both fields. The same layout is reproduced by the
real pause entry with either the animator or actor dispatcher kept live
as a dynamic factory caller. The pause entry alone drops the fixed layer
argument from auxiliary calls, so its 2,508-byte result is not preferable.

The replay-stage caller now aligns its stack too, growing from 389 to 401
bytes. The horizontal-wrap frontier remains 499 bytes and goes from 418 to
412 masked differences; item, movement, controller, death, draw, and
special-mode diagnostics keep their recorded residuals.

Evidence: `.analysis/emitter-next/{owner-relative-aux-cursors-cold-fields,pause-with-real-factory-consumers,aligned-emitter-consumer-residuals}.log`.

### Share only the aim and final placement paths

The previous link merged case 0's factory path with case 5. The target
merges case 2 with case 5 for position setup, and case 3 joins later at the
factory call. Sharing just the case 2/5 placement in source gives cases 0
and 1 their native widths. The cold owner is now 2,508 bytes with both
switch tables at their native bases and frame `0x40`. Diagnostic replay of
all 80 fields leaves 1,404 differences versus 1,734 before the split. The remaining
extra call is case 3's, and the main cursor still starts eight bytes early.
Moving case 3 into the shared factory tail in the tested form reduced the
frame to `0x38`; keep the separate result homes while resolving that join.

Evidence: `.analysis/emitter-next/{aim-last-shared-cold-fields,aim-last-main-case-layout,emit-selected-offset-and-factory}.log`.

Binding the fixed coordinates by reference leaves the cursor at `position.y`
and preserves the 2,508-byte extent; advancing a full emitter pointer or an
owner-relative Y cursor makes the function larger. Naming the dynamic factory
result also preserves the extent but does not merge the two call sites. The
cursor and factory join need separate controls. See
`.analysis/emitter-next/{main-offset-row-cursor,dynamic-main-factory-publication}.log`.

The mode-5 caller reproduces the configured link's layout. It does not
restore `0x40` when case 3 explicitly jumps to the shared factory label.
An inline result-reference helper keeps `0x40` and emits four calls, but
it merges case 0, not case 3. Putting placement inside the file argument
moves the layer/script pushes and result address before placement, as in
native, but still merges the wrong case. In the target, case 3 sets up its
own result address before joining the file load at `+0x867`. Compare that
edge and the two result homes rather than just counting calls.

Evidence: `.analysis/emitter-next/late-factory-call-shape-findings.md`.

### Make the unfocused offset the alternate branch

In `PositionEmitter`, initialize the offset to `&emitter->offsets[1]` and
select `offsets[0]` in an explicit `if (!owner->focused)`. In the configured
VC9 link this folds **case 3**, not case 0 or 1, into the final factory path.
Case 3 selects its own result buffer before jumping past placement to the
file load. The owner keeps its full 2,508-byte extent, both table bases,
and the `0x40` frame. Case 4's factory call and case 5's table entry also
return to their native positions.

Publishing the two coordinates with the existing `SecondaryIntegerPair`
assignment reduced the initial warm link to 1,190 masked differences, or
1,321 after replaying all 79 native field roles. The earlier scalar form
had five primary factory calls and 1,404 positioned differences. VC9 still
makes the layer and script pushes common rather than leaving them on the
incoming edges.

Evidence: `.analysis/emitter-next/{offset-branch-publication,offset-branch-replay}.log`
and `build/probe-ltcg/vr/reset-secondary-player-emitters-backlog/emitter-focus-pair-publish.cpp`.

Naming the main switch's selection before dispatch makes the case-3 X and Y
loads start from the selected offset pair. With these three changes in
source, the configured cold owner matches the warm control across all 2,508
bytes after field replay. All 79 roles agree, including the four primary
factory calls. The six auxiliary table entries and main case 5 have native
destinations; the other five main entries are still displaced. The cursor
still uses `position.y`, and the old VM ID loads before both coordinate
stores. Giving `ReadFixedPoint` the actual Y member did not move the cursor
and restored the unwanted fifth call. Compare the opening stores and ID read
at `+0x26C..+0x281` before changing the factory arms again.
Evidence: `.analysis/emitter-next/{position-pair-configured-cold-fields,position-pair-owner-anchors,position-pair-affected-cold,position-pair-movement-consumer,main-position-before-id-clear}.log`.

A whole-position copy does not delay the old ID read. With `memcpy`, VC9
instead rebases EDI from `position.y` to the ID slot (`+0x7620` from the
owner); the typed movement pair chooses `position.x`. Both grow the owner
from 2,508 to 2,524 bytes, losing one of the seven matching switch entries.
Two independent coordinate copies reproduce the 1,318-difference control
with all 79 fields. Combining the whole-position copy with a separate offset
cursor grows to 2,572 or 2,588 bytes. Keep the scalar stores for now.
Evidence: `.analysis/emitter-next/{main-center-copy-before-id-fields,main-center-copy-before-id-side,main-center-copy-components-fields,main-center-copy-and-offset-cursor}.log`.

A private explicit guard on the typed `AnimationVmId` slot delays the old ID
read until after both scalar position stores. It retains the four factory
calls and all 79 fields, leaving 1,312 positioned differences. A guard on
the raw word is unchanged. An explicit offset-Y cursor still lowers to
`position.y` and gives 1,316 differences. Passing a Y field by reference
reintroduces the fifth factory call. Returning the fixed-point pair by
value or sharing the offset-row pointer with placement also grows the full
owner, to 2,556–2,748 bytes. Keep the typed guard and the existing output
pointer as the comparison for the remaining cursor work. Evidence:
`.analysis/emitter-next/{main-release-guard-and-slot-boundary-fields,typed-release-with-offset-bases-fields,typed-release-offset-publication}.log`.
Giving the fixed-point helper separate X and Y lvalues, or passing placement's
two outputs directly, leaves the 2,508-byte extent but worsens the masked
comparison from 1,181 to 1,204–1,267. Keep the pair receiver.
Evidence: `.analysis/emitter-next/main-fixed-offset-pair-receivers.log`.

The auxiliary slot's clear can be forced ahead of both selection loads by
making all three accesses volatile. It then lands at `+0xD0` rather than the
native `+0xCF`, and the arithmetic uses ECX for the scaled sum instead of EDX.
That control widens the mask residual to 1,492 bytes. A volatile clear alone
leaves the store after the loads; putting the clear into the selection helper
also leaves their order unchanged. Keep the maintained source and first
recover the earlier count spill (`+0x3C`) before comparing the clear again.
Evidence: `.analysis/emitter-next/{auxiliary-slot-epoch-goal,auxiliary-slot-store-order-goal}.log`.

### Walk inactive emitters by their ID

Compute the remaining slot count before taking the inactive ID address. This
lets VC9 use EDX for the `idB0` cursor and clear state at `cursor - 0xB0`.
The load, clear and zero test now align at `+0x8C0`; the address calculation
before them still differs. In the main loop, a typed guard keeps the old ID
load after both position stores. A plain word guard leaves the earlier load.

The cold owner retains 2,508 bytes, all 79 field roles and seven aligned
table cells. The inactive cursor and guard remove a net 58 masked differences,
with seven newly differing positions in the placement and cursor setup.
All 35 affected exact consumers passed scoped cold replay in 21 contexts.
The main loop still uses `position.y` instead of `offsets[0].y` as its base,
and the initial table and count stack slots are still four bytes high.
Evidence: `.analysis/emitter-next/{inactive-id-cursor-cold-fields-goal,inactive-id-cursor-wrapper-cold-goal,inactive-id-cursor-consumers-goal,main-guard-and-inactive-start-fields-goal,emitter-stack-homes-goal}.log`.

Passing the first fixed-point result by its Y member still gives the
`position.y` loop base and the same 1,252 positioned differences. Advancing
an explicit Y-member cursor grows the owner to 2,556 bytes and drops a
renderer reload and a factory call. Naming the factory's returned IDs does
not shift the table home down by four bytes without changing the owner
extent or call topology. Keep the current cursor and result storage.
Evidence: `.analysis/emitter-next/{main-offset-member-cursor,factory-temporaries-and-main-induction,table-row-and-inactive-tail}-fields.log`.

The current active loop has five displacement-free uses of `position.y`;
the native loop has five of `offsets[0].y`. For either loop's existing
EDI operands, shifting the cursor by eight bytes would exchange those
five operands without saving any displacement bytes in total. The candidate
also has eight fewer EDI-relative uses, concentrated in the offset pairs.
Recover the focused-pair accesses before trying another cursor spelling.
Evidence: `.analysis/emitter-next/emitter-active-cursor-operands-goal133.log`.

### The aim and final paths need separate result homes

The native frame uses 16 distinct words after accounting for argument pushes
and callee cleanup. The maintained VC9 body has 15 colors and rounds its
60 bytes to a `0x40` frame. It has six auxiliary and five main factory result
homes; the original has six in each phase. The extra leading four bytes in
the maintained frame shift the count, table, countdown and auxiliary result
homes. A read-only C2 relink reproduced the entire ordinary `.text` section
and identified the 11 result colors by their single address use.

Giving aim (case 2) and the final case separate factory expressions restores
all 16 words, including the count store at `+0x3C`, with all 79 address roles.
That control grows to 2,572 bytes because C2 duplicates placement. Moving
placement into each file argument or returning the result from an inline
factory does not combine the two placement bodies. Sharing placement but
selecting the result afterward either grows the body or merges two other
factory sites. Keep the maintained layout and use the split control to
separate the result-slot setup from the common placement edge.
Evidence: `.analysis/emitter-next/{goal9-c2-stack-colors,goal9-normalized-frame-words.log,goal9-split-result-frame-words.log,aim-and-final-result-homes-goal9-fields.log}`.

Tracing all six cells in the current cold image confirms that cases 2, 3,
and 5 reach the same factory at `+0x86F` (native `+0x86B`). The remaining
problem is the incoming placement and result-address setup, not the call
count. In case 2 the polar-pair setup is 77 bytes in both bodies. The native
28-byte tail selects the focused offset, pushes the two arguments and takes
a result-slot address before joining case 5's coordinate adds at `+0x84A`.
The cold tail is ten bytes: it loads the script in EDX and jumps to the
common focus selection. Separate selection from coordinate publication when
testing that join. Evidence: `.analysis/emitter-next/aim-case-shared-tail-goal127.log`.
Explicitly sharing the case-3 factory in source still reaches one
call but loses one native table destination; assigning through a selected
result pointer grows the owner to 2,524 bytes. Placement construction
introduces C++ EH references absent from this owner. Keep the current join.
Evidence: `.analysis/emitter-next/{main-factory-edges-current-goal37,case3-shared-factory-result-roles-goal37,case3-shared-factory-result-selection-goal37}.log`.

In case 3 the first conversion pair is 56 bytes in both bodies. The second
pair is 11 bytes longer: native keeps the input point in ESI across the X
conversion, whereas the cold link spills it, reloads it, and computes the
focused output address in ESI before converting Y. That early address saves
three bytes in the following focus test. The placement and script setup save
four more, leaving the arm four bytes long overall. Cases 0 and 1 show
that same 11-byte growth before the focus test. Their focus-to-factory
windows are four bytes shorter, so each arm grows by seven. Test the second
pair's input lifetime before moving the common factory. Evidence:
`.analysis/emitter-next/{case-three-factory-join-goal128,case-zero-one-widths-goal129}.log`.

In the cold pending-pair link the first main arm starts one byte early.
The six arm widths then differ from native by `+7, +7, -18, +4, +1, +4`
(measuring case 5 to the common call). This leaves that call four bytes
late even though case 5 starts in place. Pair a case-2 join change with the
later conversion fixes when assessing the complete layout; changing just
one arm can move the rest of the switch without changing their code.
Evidence: `.analysis/emitter-next/main-arm-width-balance-goal130.log`.

Direct construction into the selected automatic ID slot gives a second
control for the missing frame word. A non-allocating placement overload
with a typed destination avoids the cleanup fields seen with generic
placement new. Running the placement update as part of the factory's file
argument preserves all 79 roles and the four main factory calls. Its
207-byte prefix through `+0xCE` now matches after field replay, including
the count spill at `+0x3C`. Case 5 starts four bytes late and adds four more before the factory call.
The conversion prefix is one byte longer and the coordinate stores one
shorter. The net growth is all in argument setup: moving `0x27` into EDX
and pushing it later takes six bytes instead of the native two-byte push.
The inactive setup itself is two bytes shorter, but it ends at `+0x8C4`,
too late for the native
`+0x8C0` loop head. VC9 emits a jump and aligns the head to `+0x8D0`,
accounting for ten extra bytes beyond native alignment. Recover the earlier
factory layout before tuning the inactive cursor. The complete 2,524-byte
body is a frame control, not the maintained source.
Making the auxiliary clear and selector loads volatile loses the native
count spill again. Naming the two placement coordinates or moving the
inactive cursor setup does not recover the extent.
Evidence: `.analysis/emitter-next/{selected-local-result-prefix,selected-local-result-construction-edges,factory-and-inactive-lanes-goal81,case-five-factory-byte-budget-goal127,auxiliary-selection-with-native-count-home-fields,inactive-id-advance-with-native-count-home-fields}.log`.

Using three automatic result slots at the shared factory call retains all 79
roles and the 2,508-byte extent, but grows the frame to `0x48` and leaves
1,552 positioned differences in the better control. A two-slot array grows
both the extent and the field count. The result slots need distinct lifetimes,
not simply distinct addresses. Separately, snapshotting the active index or
naming the inactive record leaves the maintained 1,252 differences unchanged;
advancing the index at loop entry loses a call and grows the owner to 2,716
bytes. Evidence: `.analysis/emitter-next/{automatic-result-shared-factory,selected-factory-automatic-slots,active-and-inactive-index-epochs}-goal59-fields.log`.

### Publish the pending position as a pair in case 4

The seven offset conversions stay unchanged. Construct the pending integer
pair from the selected offset and the owner's Y/X coordinates, then publish
it together. The warm result recovers 17 bytes and introduces none.
The cold slot-wrapper link reproduces all 2,508 diagnostic bytes after
replaying 79 paired fields, with 1,235 positioned differences and the same
seven matching table cells. The case-4 tail is still 73 bytes and the
factory stays at `+0x7B9`. Layer/script setup and the hidden result address
now line up; the active cursor and pending coordinate registers do not.
All 35 affected exact units, including the slot wrapper, passed in 21 cold
contexts. In the 220-byte inactive suffix, all 13
branch edges and all but one byte match after field replay. The remaining
byte is the stack displacement of the final count load (`+0x957`). The
saved native-frame control fixes that byte too: all 220 bytes match at
shift `+0x10`, once its earlier factory layout moves the loop. Keep the
inactive loop and resolve the frame and factory setup. The rebuilt draw
link's reset support body is only 2,400 bytes: it drops two main factory calls and one renderer
load, so it is not a substitute for the slot-wrapper link.
Evidence: `.analysis/emitter-next/{emitter-position-pair-selection-goal125,case-four-pending-window-goal126,case-four-pending-pair-affected-goal125,case-four-pending-pair-affected-goal125.same-byte-shape,wide-emitter-missing-roles-goal129,inactive-tail-complete-window-goal132}.log`.

Writing the case-4 pending pair's Y then X components recovers six more
bytes and introduces one in a warm link, leaving 1,230 positioned
differences. Keep that control for a later combined source change.
Separating focus selection from placement either grows the owner or ties
its layout without improving the comparison. Changing only case 3's
focused conversion does not improve the complete owner either.

Replacing the pause link's LTCG angle implementation with the verified
normal-COFF object moves all six main entries and their factory sites three
bytes later, but leaves the reset at 2,492 bytes. The pause wrapper still
matches all 31 bytes. Use the 2,508-byte slot-wrapper recipe for emitter
work; hiding the angle implementation alone does not make the pause link
a substitute. Evidence:
`.analysis/emitter-next/{pending-then-y-x-byte-audit-goal134,focused-conversion-and-factory-join-goal134.fields,after-case-four-main-edges-goal134,pause-opaque-angle-goal134}.log`.

Passing the full emitter to the focused conversion lets VC9 keep the input
point in ESI across the X conversion in cases 0, 1 and 3. Each prefix to
its focus test drops from 11 bytes over native to one byte over. The same
result comes from two component output references. By itself this folds
case 1's factory into the shared call. Capturing case 1's file before
placement restores its distinct call and all 79 roles. Cases 0 and 1 then
have native widths, one byte early, while the owner is 16 bytes short.

Doing focus selection before the script assignment on both routes to the
shared placement restores the 2,508-byte extent. In that control the
case-2 arm is three bytes short, case 3 has native width, and the shared
factory is one byte late. It still has 1,465 positioned differences with
Y-then-X pending publication; keep it as a conversion control, not the
maintained source. The active cursor is still based at `position.y`, so
its displacement-free first Y store makes case 0 start one byte early.
The pointer-induction, offset-view and position-pair forms tested here do
not recover this entry without changing the factory layout or extent.
Evidence: `.analysis/emitter-next/{focused-conversion-window-goal145,focused-point-case-one-factory-goal146.edges,focused-conversion-aim-join-goal147.fields,focused-conversion-aim-join-goal147.edges,recovered-focused-conversion-active-base-goal149.edges}.log`.

Combining pre-join focus selection with separate aim and fixed result slots
also keeps the 2,508-byte extent and all 79 roles. The first 207 bytes now
match after role replay, including the original count and table homes.
Eight cells align, including cases 3 and 4. The aim lane is 106 bytes
instead of 105: saving its result address before the join helps, but it
still loads the script with a five-byte `MOV` instead of pushing both
immediates. In case 4 the first two conversions land at their native sites;
the first Y store is one byte longer, shifting the next twelve conversion
calls by one. Spelling the offset-Y induction explicitly does not recover
that byte. Keep the separate-result link as a frame and factory control:
its best 1,358 positioned differences still trail the maintained source.
Evidence: `.analysis/emitter-next/{aim-focus-and-result-slots-goal151.fields,aim-result-slots-positioned-windows-goal151,native-frame-aim-edge-goal152,native-frame-case-four-lanes-goal152,aim-result-slots-active-offset-base-goal152.fields}.log`.

Sharing one configuration point for the first two or three offsets in
case 4 retains all 79 field roles but shortens the later conversion lanes.
The first X store and Y-source reload stay in the same order. Binding the
Y source just after the X conversion, without sharing the lookups, ties
all 2,508 rebased bytes of the maintained owner. Evidence:
`.analysis/emitter-next/{case-four-shared-input-goal209.roles,case-four-shared-input-goal209.side,case-four-late-y-view-equivalence-goal209}.log`.

## Publisher and factory review

All thirteen following owners (1694 bytes/427 instructions) received direct local
Ghidra full mapped-text attestation plus independent PE instruction/branch/return/
neighbor review. Each
is contiguous, has one return, no owned table and no external interior entry.
The three missed entries were independently separated from the explicit448-byte
455E60..45601F export by their complete returns and CC bookends. That export is
not treated as one function.

| Address | Bytes | Observed role |
| --- | ---: | --- |
| 455760 | 118 | Primary-list prepend publisher |
| 4557E0 | 123 | Secondary-list append publisher |
| 455860 | 118 | Secondary-list prepend publisher |
| 455A70 | 153 | Positioned primary append, explicit layer |
| 455BC0 | 112 | Primary prepend, explicit layer, initialize171 |
| 455C30 | 151 | Positioned primary prepend, layer8 |
| 455CD0 | 167 | Offset-position primary prepend, layer8 |
| 455D80 | 105 | Secondary append, no layer write, initialize171 |
| 455DF0 | 112 | Secondary append, explicit layer, initialize171 |
| 455E60 | 151 | Missed positioned secondary append, layer0 |
| 455F00 | 167 | Missed offset-position secondary append, layer0 |
| 455FB0 | 105 | Missed secondary prepend, no layer write, initialize171 |
| 456020 | 112 | Secondary prepend, explicit layer, initialize171 |

Primary head/tail are renderer7B562C/30, secondary head/tail7B5634/38. All three
publishers link embedded node4 and use shared unsigned counter7BD888, incrementing
again at zero. Prepend retains the observed node.next test after node reset.
The offset-position factories add double32 then192 to x and double16 to y;
these operations are not reassociated. Positioned factories call the distinct
204-byte `BindAnimationScript`44ACD0 directly, preserving position. The171-byte
`InitializeSceneAnimationVm`456910 used by other wrappers clears position and
calls191-byte `BindAnimationFileScript`44ADA0. These contracts are not conflated.

All thirteen owners above now have canonical exact units. In particular,
the publishers at `0x455760` and `0x455860` match all 118 bytes, the
primary-list factory at `0x455A70` matches all 153, and `0x455C30` and
`0x455CD0` match in the dispatcher family. The dated sections below describe
intermediate experiments. Refer to `config/functions.csv` for the current
origin classifications and `config/match-units.toml` for the proof recipes.

The primary prepend and secondary append publishers are in
`src/SecondaryEmitterAnimation.cpp`. The secondary append takes the VM node
in EBX and the hidden result in EAX, with no stack arguments. The secondary
prepend is in `src/SecondaryDrawFrontAnimation.cpp`. The factory at `0x455DF0` is in
`src/SecondaryDrawPublisher.cpp`. The default-layer append factory remains
in `src/PauseContinueMenuSupport.cpp` because the pause/continue menu uses it.
The positioned factories have their own owners and field lists.

## Initial scoped proof and related work

The first four exact units were `reset-secondary-pattern-slot`,
`create-secondary-emitter-animation-vm-id`, `create-secondary-draw-animation-vm-id`
and `publish-secondary-draw-animation-vm`: 371 bytes and 25 reviewed fields.
The affected emitter-prefix, loader and projectile callback units also passed
at that checkpoint.

Linking real sound support for the 853-byte spawn owner at `0x433F90` emitted
846 bytes with 733 differences; adding independent RNG produced 856 bytes
with 690 differences. Neither probe was adopted. The
[controller checkpoint](SECONDARY_PLAYER_CONTROLLER.md) supplies the complete
2,888-byte controller's source and the exact refresh and angle helpers.

## Direct-position primary factory source (2026-11-12)

`CreateDirectPositionAnimationVmId` (455A70, complete 153 bytes) now has
maintained C++ in `src/AnimationVmPositioned.cpp`. It locks runtime critical
section 9 conditionally, allocates a VM, writes the caller's layer to the
field at `+0x20`, sets bit `0x40000000` and copies the supplied position into the
persistent vector at 0x3E8, then calls the **direct** `BindAnimationScript`
(44ACD0) and the primary append publisher (4556E0). The distinct initializer
at 456910 would erase this position and is deliberately not used.

A scoped VC9 `/GL` link with the real `StartMenuTransitionOverlay` producer
at 40FCA0 and its stack-constructed position gives a complete **135-byte
primary TU diagnostic** against the native 153-byte owner, both with five
calls. Its caller specializes script/layer values and the factory's private
position/return ABI, so this is **source-only**, not a strict match. The
bounded build and PE/MAP/PDB comparison script are retained privately under
`.analysis/probe-positioned-vm-20261112.py`; the public producer context is
`probes/animation-vm-positioned-context.cpp`. Native boundary and caller
reviews remain as documented above.

The wide dispatcher family now matches the full 153-byte owner. Case `110`
passes layer 8 and `StartMenuTransitionOverlay` passes layer 22, preventing
VC9 from specializing the layer. Making the factory a file-view member
recovers EAX position and the file/hidden-ID stack order. The position copy
via `memcpy` restores the native scheduling around the flag write. The cold
`create-direct-position-animation-vm-id` primary contribution matches all
11 address fields and every other byte (`.analysis/gpt-6.2-sol-dispatch/positioned12-canonical-strict.json`).

## Positioned primary prepend factories (2026-11-12)

`src/SecondaryEmitterPositioned.cpp` now implements both formerly source-open
factories with complete flow: 455C30 (151 bytes) and 455CD0 (167 bytes).
Both conditionally enter runtime critical section 9, allocate one VM, enable
bit 0x40000000 and fix layer 8. The first copies the caller's complete XYZ
position to VM+0x3E8; the second adds double 32 then 192 to X, double 16 to Y,
and preserves Z. Both then use **BindAnimationScript 44ACD0**, not the
position-clearing initializer, and publish to the primary prepend list at
455760 before conditionally releasing the lock. This is distinct from the
112-byte zero-position factory at 455BC0.

A scoped pinned VC9 `/GL` PE/MAP/PDB comparison, including the real publisher
source and dynamic position/script arguments, yielded **138/151** and
**156/167** bytes, with five calls in each candidate and target. Register and
private producer scheduling remain non-exact, so neither is admitted to the
strict match ledger. Private comparison details are under
`.analysis/probe-secondary-emitter-positioned-20261112.py` and the public
producer context is `probes/secondary-emitter-positioned-context.cpp`.

## Exact 105/112-byte secondary-front factories (2026-11-12)

The formerly source-open secondary **head-prepend** publisher at 455860
and its 455FB0/456020 factories now have natural C++ in
`SecondaryDrawFrontAnimation.cpp`. The publisher inserts VM+4 at the
secondary chain head (renderer+7B5634), setting the tail at +7B5638 only
for an empty list, and publishes the wrap-avoiding ID at +7BD888.
Its complete native owner is 118 bytes, 33 instructions and one renderer
DIR32 field. The current scoped publisher is **111/118 bytes**, 32
instructions, with a different counter-zero branch; this remains
**non-exact**, independent of its two accepted callers.

The no-layer factory at 455FB0 (105 bytes) and explicit-layer factory at
456020 (112 bytes) each conditionally enter critical section 9, allocate a
VM, set bit 0x40000000, call the **position-clearing** initializer at
456910, publish through 455860 and release the critical section if enabled.
The explicit-layer owner additionally writes VM+0x20. These differ from the
position-preserving factories at 455C30/455CD0.

An opaque initializer initially generated stack calls and left 5/8 nonfield
byte mismatches, even though both factory extents matched. Adding the actual
`AnimationVmFactory.cpp` TU and `SecondaryEmitterAnimation.cpp` producer to
the dynamic factory caller restores native EAX/EDX register arguments. The
strict **complete primary-TU** VC9 `/GL` family reproduces **105/105 and
112/112 bytes** with **24/24 and 26/26 instructions**, respectively; each
has five calls. All **22 relocation/address fields** were individually
compared to the original Japanese 1.00a mapped PE: for each function,
DIR32 fields to runtime flags (+590), critical section 9 (+8E8), depth
byte (+939) and the Win32 Enter/Leave IAT, plus REL32 calls to allocator
4569C0, real initializer 456910 and publisher 455860. Complete cold linked
PE/MAP/PDB, unique public primary-TU ownership and full field replay return
**zero differing bytes** for both independently registered exact units.

Canonical units: `create-default-front-secondary-draw-animation-vm-id` and
`create-front-secondary-draw-animation-vm-id`; recorded proof
`.analysis/front-draw-vm-strict-20261112.log` and independent full JSON
comparisons under `.analysis/front-draw-*-strict-20261112.json`. Only these
and the directly affected existing header consumers need cold replay, not
the full cohort. The unresolved 118-byte publisher continues as a separate
full-extent codegen target.

## Secondary drawing append factories and exact default owner (2026-11-12)

Two more independently reviewed **full** owners now have maintained C++ in
`src/SecondaryDrawPositioned.cpp`: `CreatePositionedSecondaryDrawAnimationVmId`
at 455E60 (151 bytes) and `CreateOffsetSecondaryDrawAnimationVmId` at 455F00
(167 bytes). Both allocate under conditional runtime critical section 9,
set bit 0x40000000 with **layer zero**, retain XYZ through direct
`BindAnimationScript` 44ACD0, and publish with the **secondary append**
owner at 4557E0. The offset version preserves distinct double `+32`, `+192`
and `+16` additions with native float stores; it is not a reassociated
`+224` float operation.

The initial free-function source matched both complete extents and
instruction totals but reversed the file and hidden-result stack slots.
Its two differing bytes were +0x0E/+0x5A for the 151-byte owner and
+0x0E/+0x6C for the 167-byte owner. Conditional, stored-output and sequential
result consumers retained the same gap. That baseline repeats with current
sources in `.analysis/secondary-draw-positioned-member-trial-20261201.log`.
The file-member finding below identifies the source interface that removes
those differences.

The neighboring `CreateDefaultSecondaryDrawAnimationVmId` at 455D80
(previously source-present in `PauseContinueMenuSupport.cpp`) is now
**canonical strict exact: 105/105 bytes, 24/24 instructions and five calls**.
The native initializer's private ABI only reappeared with genuine
`AnimationVmFactory.cpp` and secondary append publisher source in an
independent live script caller. Its unique primary-TU PE/MAP/PDB owner and
all **11 independently reviewed fields** match. These include runtime flags,
critical section/depth, two Win32 lock IAT entries, the original allocator
4569C0, initializer 456910 and append publisher 4557E0. The cold receipt
and complete zero-difference field replay are retained in
`.analysis/default-secondary-draw-strict-20261112.log`; canonical unit
`create-default-secondary-draw-animation-vm-id`. The changed shared factory
header is checked only against its exact direct consumers, not the full
cold cohort.

## Front publisher counter scheduling experiment (2026-11-12)

The still-open 118-byte secondary head-prepend publisher at `0x455860`
produces 111 bytes/32 instructions with ordinary unsigned increments. Its
exact native first 0x55 bytes and tail differ at the ID counter: native
emits `ADD [EDX+0x7BD888], ECX; CMP [EDX+0x7BD888],0; POP ESI; JNE; ADD`,
whereas VC9 reuses the add flags and folds the wrap-recovery write to a
single `MOV`. Eight natural C++ counter variants were compiled under the
same real initializer/publisher-producer context. Ordinary `+=`, a named
one-constant and testing the returned increment all kept **111/118** bytes.
Making the counter member/reference `volatile` emitted an extra saved
register and produced **119/118**, 35 instructions, rather than the native
33. The current 118-byte target remains **non-exact**. Crucially, both
independently accepted 105/112-byte front factories stayed zero-difference
through every experiment; no established canonical source was replaced.
Private script and evidence:
`.analysis/try-front-publisher-counter-20261112.py` and its log.

## File-owned positioned factories recover the native stack order

The file is now the receiver of both routines in
`SecondaryDrawPositioned.{hpp,cpp}`. Native keeps position in EAX, with file,
hidden result and script in successive stack slots; the ordinary C++ member
interface reproduces that arrangement under VC9 RTM `/O2 /Ob1 /EHsc /GL`.
The old free APIs forward to the members. The probe supplies variable file,
position and script values and consumes both results.

Complete canonical cold replay reproduces all 151 and 167 bytes, including
all five calls in each owner. They replay 11 and 14 fields respectively:
runtime flags, critical section 9, depth byte 9, Enter/Leave IAT, allocator,
direct script binding and secondary append publisher. The offset form also
binds the double constants 32, 192 and 16; their additions remain ordered.
Independent target checks are
`.analysis/secondary-draw-positioned-members-field-review-20261201.txt`.
Original nominal class and library/game origin remain indeterminate.

Canonical units are `create-positioned-secondary-draw-animation-vm-id` and
`create-offset-secondary-draw-animation-vm-id` in
`build/match-linked/SecondaryDrawPositioned`. Their public primary-TU proofs
are `.analysis/secondary-draw-positioned-{151,167}-strict-20261201.json`.
The two new units and six existing consumers pass all eight comparisons in
six cold contexts (1,161 seconds):
`.analysis/secondary-draw-positioned-members-affected-cold-20261201.log`.
Reproduce only the affected scope with
`scripts/repo-python scripts/replay-exact-units.py --file src/SecondaryDrawPositioned.cpp --keep-going`.

## Exact file-owned primary prepend factories (2026-12-12)

`SecondaryEmitterFileView` owns the 151-byte `455C30` and 167-byte `455CD0`
factories. Direct Ghidra finds two calls to each, all in dispatcher cases
`107` and `111`. Both take position in EAX, followed by three stack slots
for file, hidden result, and script; both return with RET12.

The real dispatcher, with `BindAnimationScript` linked from `AnimationVm.cpp`
as `/GL`, recovers that argument order and the early EBX/ESI saves. The smaller
member link reproduced the sizes but delayed those saves, leaving 54 byte
differences in each owner. The full dispatcher family keeps the aligned
atan2 and motion-quantizer bodies as normal-COFF support; their independent
exact owners stay `/GL`. See the [C2 alignment finding](KNOWLEDGE_BASE.md#explicit-alignments-can-disable-ebx-parameter-passing-throughout-a-vc9-link-2026-12-12).

Cold primary-TU comparisons in `build/match-linked/SecondaryEmitterPositionedFileOwners`
resolve all 11 and 14 address fields with zero differences, including the
primary publisher at `455760` and the three ordered double constants in
`455CD0`. Evidence: `.analysis/gpt-6.2-sol-dispatch/positioned-canonical-replay.log`
and `positioned-factory-native-review.txt`. These proofs do not close the
caller at `412E30`.

## Positioned and offset front-secondary draw factories (2026-12-13)

Two omitted adjacent owners complete the positioned front-draw family:
0x456090..0x456126 (151 bytes) and 0x456130..0x4561D6 (167 bytes).
Unlike the existing secondary append factories, both call the actual
head-prepend publisher at 0x455860. Under the renderer lock they allocate
a VM, set scene flag 0x40000000 and layer zero, write the position, bind
the requested script directly, publish the ID and conditionally unlock.
The first copies XYZ unchanged; the second preserves the two double
additions X+32+192 and Y+16 before rounding, with Z unchanged.

The natural member implementations in SecondaryFrontDrawPositioned.cpp
use the established sibling layout without altering shared headers.
The scoped dynamic caller and real bind/prepend sources preserve the
private EAX position, stack file/result/script and RET12 convention.
The pinned linked primary-TU contributions reproduce all 151 and 167
bytes and 11/14 reviewed fields respectively. Both pass the same
cold context. The allocator remains the independently mapped external
call boundary in this comparison. No observed entry references or
foreign interior references were found for either complete span.
Original nominal class and TU provenance remain unknown.
Evidence: `.analysis/gpt-web-20261213f/front-{positioned,offset}-review.txt`
and the two `create-*-front-secondary-draw-animation-vm-id-strict.json`
reports in that directory.

## Emitter focus transition (2026-12-13)

The omitted 218-byte owner at 0x4339B0..0x433A89 reads the player's
focus word at +8D20 and compares its zero/nonzero state with the
emitter's saved word at +CC. Leaving focus signals event 6 to
the emitter's B0 VM and unmarked related VMs, then saves the
position at +5C/+60 into +6C/+70. Entering focus signals event 3;
while focused the saved pair is copied into pending +54/+58.
Both paths publish the actual focus word, not a normalized Boolean.
The complete span has two RET paths, CC neighbors, and no observed
entry or foreign interior references.

Using the stored AnimationVmId by value and a common last-focus
assignment reproduces the original private ESI receiver, both
call setups and both epilogues. The cold scoped VC9 /GL context
links the real FindAnimationVmById producer. The 233-byte first
candidate became 218 bytes with all 64 instruction keys aligned
and all five reviewed fields replayed, yielding zero differences.
The shared sources are unchanged. Evidence:
`.analysis/gpt-web-20261213g/emitter-focus-review.txt`,
`emitter-focus-strict.json`, and `emitter-focus-cold.log`.
