# Complete secondary HUD update

**Current warm baseline:** 4,716 bytes and 106 linked field roles. The
occupied-list renderer load at `+0x9EF` instead of `+0x9F5` prevents strict
replay. Replaying that field at its emitted site leaves 23 differences
(19 masked in [frontiers.toml](../config/frontiers.toml)). The configured
cold receipt is stale; the refreshed warm image is listed in
[RE_HANDOFF.md](RE_HANDOFF.md#saved-evidence).

UpdateSecondaryHud at41B380 now has complete natural C++ source. Its full owner
is4716 bytes, including the seven-cell stage table. Source presence, reviewed
boundaries and compiler observations are separate from exact acceptance; this
function remains non-exact. Original class identity and TU partition are open.

## Restore the title loops with the current dialogue input

The dialogue renderer-lvalue change altered HUD codegen in the same LTCG
link. With unchanged HUD source, swapping only the dialogue object grew the
HUD from 4,716 to 4,860 bytes, removed two `g_RenderBatch` load sites in the
title paths, and raised replay differences from 23 to 3,254. The earlier
23-byte comparison still reproduces with the pre-change dialogue object.

Snapshot the title's renderer before the visibility branch and refresh it
only after a nonempty badge loop. Search both lists with a shared node cursor
for the title. Together with publishing the nonempty badge tail through
its active registry, this recovered the 4,716-byte cold extent and all 106
field roles. The 695 differences in that checkpoint included the ESI/EDX assignment
in the title loops and a merged empty-list tail store in the badge publisher.
The companion dialogue and actor dispatch controls stay at 2,877 replayed
and six masked differences, respectively.

Evidence: `.analysis/hud-next/{dialogue-lvalue-hud-fields,title-snapshot-cold-fields,title-snapshot-frontier-consumers}.log`.

The current C2 trace assigns ECX to the original registry (priority 140),
active registry join (132), and old tail (76). Naming the initial tail
slot or changing which registry spelling writes the first node does not
make those lifetimes interfere. Writing the empty tail before the head
also leaves the store merged. The four mismatches before `+0x563` are
branches to the same later join, now at `+0xAE7` rather than `+0xAE9`;
leave the gauge logic alone while recovering that layout. Evidence:
`.analysis/hud-next/title-snapshot-c2-registers`, `title-snapshot-remaining-edges.log`,
and `badge-head-read-active-write.log` in the same directory.

A warm relink with the current player-movement object reproduces all 106
bindings and the 695 differences. Sharing the renderer's temporary with the
badge cursor does not restore ESI in the title loops. Returning the inserted
node from an inline splice or passing its tail slot by reference likewise
leaves the empty-list store merged. Making the dialogue support object opaque
also fails: both title forms grow to 4,748 bytes and add two sound-queue loads.
Keep the dialogue visible while isolating the renderer reads at its lookup
sites. Evidence: `.analysis/hud-next/{renderer-cursor-and-publish-receiver-warm.log,opaque-dialogue-title-control.log}`.

## Pass the renderer value through an accessor

An inline accessor returning `g_RenderBatch` by value at the eight dialogue
lookup sites lets the HUD use the shared `Signal` routine again. With the
original badge receiver rebind, the current support graph then reproduces the
4,716-byte HUD and all 106 linked field roles with 23 positioned differences.
They all belong to badge publication: EDX and ECX are exchanged before the
join, and the renderer reload is six bytes early. Splitting the adjacent
node-link operations into an inline helper ties this result. Casting the
renderer expression to the same pointer type does *not* reproduce the
accessor effect: the shared title routine then produces 4,860 bytes with two
missing renderer loads.

The accessor also takes `RunSecondaryDialogue` back from 2,877 to 3,684
positioned differences at the same 6,980-byte extent. Reading the ID and
renderer inside the dialogue lookup helper, without binding the global
slot, reproduces the same pair of residuals. Retaining even the first of the
eight global-slot references brings back the 4,860-byte HUD and loses two
renderer loads in the shared title routine. Changing the evaluation order
inside the remaining seven lookups cannot isolate the two owners this way.
Keep the pair private while recovering the dialogue wait arm or the title
loops independently.

Evidence: `.analysis/hud-next/{dialogue-value-title-fields,dialogue-accessor-consumer-fields,accessor-badge-tail-fields,dialogue-local-lookup-pairs}.log`.

### Keep the near-native dialogue and HUD in one image

With the table-aligned dialogue control, passing `RequiredVm`'s renderer by
value restores the title loops without a separate accessor. Testing the
signed wait count as `< 1` restores the dialogue arm widths in that same
link. The complete dialogue-frontier image now gives **719 positioned
differences in `RunSecondaryDialogue`** and **23 in `UpdateSecondaryHud`**
after replaying their 457 and 106 fields. Dialogue keeps all 46 switch
destinations and the matching 669-byte stage-clear arm. The badge publisher
still exchanges ECX and EDX and loads the renderer before the last two link
stores. Returning the occupied-list receiver from a separate helper did not
improve it.

Reproduce the pair in the dialogue-frontier image. The configured HUD graph
repeats the 23-byte HUD result but specializes the dialogue stage-clear arm,
so it is not interchangeable. Evidence:
`.analysis/hud-next/{paired-literal-one-roles,paired-literal-one-arms,paired-badge-registry-join}.log`.

The C2 trace reproduces both ordinary warm bodies byte for byte. In the
23-difference form it assigns the joined registry ECX (priority 148) and the
old tail EDX (76). Returning the registry from both insertion branches puts
the old tail in native ECX and moves the reload after the link stores, but
merges the empty-list tail store and assigns the joined registry EAX
(priority 112). Naming the ID counter does not separate those stores. Keep
the empty-list store distinct while recovering the occupied path's register
and reload order. Evidence:
`.analysis/hud-next/{c2-paired-badge-byte-check,c2-paired-badge-pair,c2-paired-badge-separate-empty-slot,paired-badge-counter-homes.log}`.

Assigning the returned registry in an explicit empty-first `if` preserves
native ECX and EDX through the occupied splice, but still sinks the empty
path's tail store into the join. The complete body remains 4,716 bytes with
662 differences after field replay. Publishing the ID separately in each
branch loses seven renderer loads elsewhere in the HUD. Keep one ID
publication after the branch. Evidence:
`.analysis/hud-next/{badge-branch-id-publication,badge-registry-observation,badge-counter-first-increment}.log`.

Routing the empty writes and the occupied tail read through the working
registry instead of the initial snapshot leaves the same 23-byte window.
Moving the splice into an inline registry member, with or without ID
publication, leaves 30 differences. Passing the old tail slot by reference
is not isolated to the splice: it adds eight renderer loads in the title
loops and grows the owner by 116 bytes. Keep the value-based splice and its
complete paired comparison when testing the reload order. Evidence:
`.analysis/hud-next/badge-receiver-epochs.log`.

### Restore the shared title loops without the dialogue overlay

Passing the renderer by value and spelling the signed wait gate as `< 1`
keeps the tracked dialogue's layout while letting the HUD share `Signal`
between title and badge events. Passing the renderer by value alone moves
more of the dialogue switch. Setting the stage-6 flag before binding the HUD
pointer and initializing the bonus before the first award call restores EDI
for that receiver. Together with the ordinary badge registry rebind, the
cold comparisons give 23
positioned differences in the complete HUD and 2,852 in the complete
dialogue interpreter, without moving the damage routine or changing the
speech handlers. Both HUD link graphs reproduce the 23 differences. The only
field displaced in the HUD is the occupied-list renderer reload: it is at
`+0x9EF` rather than `+0x9F5`.

Taking a reference to the global renderer slot from the badge publisher
undoes the title improvement: it removes two renderer loads and grows the
HUD to 4,860 bytes. Reusing an untyped cursor, writing the two list edges
directly in the loop, and using a value-returning renderer accessor at the
occupied append all tie the 23-byte residual. Returning the ID through an
output reference or chaining the two empty-list assignments also ties it.
Rebasing the registry to its list subobject loses three fields; keep the
full registry view (`.analysis/hud-next/badge-list-view-cursor.log`).

All 42 directly affected exact units passed. The rebuilt actor dispatcher
retains the same six differing bytes after replaying its 770 fields. Evidence:
`.analysis/hud-next/{hud-title-stage6-cold-hud-fields,hud-title-stage6-cold-dialogue-fields,hud-title-stage6-scoped-cold}.log`
and `.analysis/actor-last/hud-title-stage6-consumer-strict.json`.

Replacing only the movement support object with the verified object from
`add-secondary-integer-pair` retains the 4,716-byte owner and all 106 field
roles at 23 positioned differences. Returning the initial or reloaded
registry by reference puts the initial root in native EDX and reloads after
both link stores, but merges the empty and occupied tail stores. Passing the
local registry as an output reference preserves the distinct stores, but
ties the 23-byte comparison. Returning the counter reference instead shrinks
the owner to 4,700 bytes. Keep the layout and look for the register change
without simplifying the two stores. Evidence:
`.analysis/hud-next/{badge-append-publication-argument,badge-append-publication-branch-reference-side,badge-append-publication-output-ref}.log`.

The frontier now records all 106 native sites, including the seven-cell
stage table. Strict replay rejects the shifted occupied renderer load;
replaying that field at its emitted site reproduces the 23-byte residual.
Naming the occupied tail slot by address or member pointer leaves the
reload at `+0x9EF` but changes the empty-list receiver, raising the residual
to 30. Keeping the reference-return branches but sourcing either tail value through
the published edge does not compose. Evidence:
`.analysis/hud-next/{reviewed-hud-field-layout,badge-occupied-tail-slot,badge-reference-tail-value}.log`.

With the current movement object, separating the empty-list receiver from
its tail store still shifts later code: the empty-only assignment gives
645 positioned differences, even though all 106 field roles still pair.
Qualifying the first or tail store in the reference-returning branch leaves
688 differences. A typed head test or a reference for the initial registry
ties the 23-byte warm control. Keep the ordinary receiver rebind while
investigating its allocation, rather than changing tail publication again.
Evidence: `.analysis/hud-next/{badge-root-and-tail-register-goal,badge-branch-store-liveness-goal}.log`.

A separate full-offset head view and a typed badge ID value still do not
isolate the late reload. The head view leaves 27 positioned differences;
with the late reload it leaves 35, including the earlier gauge and title
result homes. Publishing the tail from the installed link adds a read and
leaves 111 differences; copying the renderer slot removes two renderer
loads from the title loops. Storing the backlink through the predecessor's
`next` ties 23, with the renderer load still early. Evidence:
`.analysis/hud-next/{badge-head-tail-views-goal,badge-typed-splice-result-goal}.log`.

Copying the empty list's two endpoints together leaves 38 differences with
all 106 roles paired. Publishing the occupied backlink through the linked
node with a late renderer reload leaves 31. It moves the renderer field
back to its native site, but strict field replay still rejects the earlier
gauge load's new position. Binding the preceding title's returned ID as a
reference or a scalar does not restore that layout. Evidence:
`.analysis/hud-next/{badge-endpoint-initialization-and-title-scope,badge-current-exhaustive-emitted-sites}.log`.

The late-backlink control exchanges the gauge's independent `FILD` and
master load. Qualifying only the master read leaves that order unchanged;
qualifying the gauge count as well adds 16 bytes. Moving the master snapshot
after the first UV store still ties the 31-difference control. Evidence:
`.analysis/hud-next/{badge-backlink-gauge-fild-goal8,badge-gauge-ordered-observations-goal9}.log`.

Passing the badge registry as the first publisher argument ties that late
reload control. Using a reference to its ID counter preserves all 106 roles
but shifts the surrounding code, leaving 626 positioned differences. Neither
recovers the native entry, which loads the initial registry into EDX and
copies it to ECX for the empty-list arm. Evidence:
`.analysis/hud-next/{goal12-baseline-and-backlink-windows,badge-registry-entry-and-counter-goal12}.log`.

The 42-support `SecondaryHudCore` link retains `SecondaryHudOwnersProbe@12`
and the same MAP owners for all 45 named linked-field symbols. The fresh
cold body is 4,716 bytes: all 106 field roles pair, with 23 positioned
and 19 masked differences. Keep `StageMesh`, `MeshEffects`, and
`SecondaryPauseEntry`: omitting them routes the VM lookup, sound queue,
and continue-menu calls to diagnostic aliases. Strict replay rejects the
occupied-list reload at `+0x9EF` instead of `+0x9F5`. ID snapshots and a separate tail reference in the
late-backlink control did not improve the owner. Evidence:
`.analysis/hud-next/{hud-core-cold-roles-goal40,hud-core-cold-owner-check-goal40,hud-owners-graph-goal40,badge-tail-and-id-publication-goal40}.log`.

Warm-linking the current dialogue and interpreter objects together
preserves the 23 positioned differences and all 106 field roles. The
late-reload control restores the occupied splice from `+0x9DD` through
`+0xA03`. Its 88-byte splice still has six wrong bytes: ECX gets the
original registry and EDX gets the working copy, the reverse of native.
Fourteen other saved late-reload spellings give that same local result.
The full late-reload control remains at 31 differences, including a master
load that moves ahead of the earlier gauge conversion. Work on the
registry entry separately from the occupied link stores.
Evidence: `.analysis/hud-next/{badge-occupied-tail-and-node-goal56,retained-badge-splice-controls-goal91,late-badge-entry-six-bytes-goal91}.log`.

Moving the integer width before the gauge conversion or constructing the
texture step does not put `FILD` before the master load in the late-reload
control. Both leave 38 positioned differences. All five cold actor-caller
links retain the 4,716-byte HUD and the same early badge reload.
Evidence: `.analysis/hud-next/{gauge-width-and-conversion-epochs-goal67,hud-in-current-actor-caller-graphs-goal67}.log`.

Relinking `SecondaryHudCore` with verified current dialogue, interpreter,
and pause-entry objects preserves all 4,716 diagnostic-replayed bytes. A
word copy for the backlink is identical too. Naming the working registry's
fields or the gauge VM receiver does not improve the late-reload control.
That control still trades 17 recovered splice bytes for 25 differences
elsewhere, including the gauge master load, title ID slot, and final ID
publication. Evidence:
`.analysis/hud-next/{current-pause-donor-full-hud-shape-goal168,badge-late-external-byte-budget-goal167,badge-link-and-gauge-receiver-goal168}.log`.

The joystick, host-vector copy, and debug-script cold replays with the
movement transition patch reproduce that same HUD body byte for byte after
all 106 fields are replayed. No badge, gauge, or title site changes between
these caller graphs. In the joystick context, binding head and tail slots
by reference does not change the badge splice; its only effect is seven
new differing bytes in the exit code. Saving the following node by value
instead displaces the splice and increases the whole residual to 653.
Evidence: `.analysis/hud-next/{current-movement-hud-equivalence-goal206,badge-wide-slot-byte-audit-goal206}.log`.

In the verified host-vector link, naming either the inserted node or the
reloaded registry produces the same seven exit differences as the head
and tail references, without changing the splice. An inline node
initializer keeps the late reload at `+0x9F5` and the same six local
register differences, but raises the whole residual to 42. Copying the
node as an aggregate grows the owner by 100 bytes. Keep the field stores.
Evidence: `.analysis/hud-next/{badge-node-initialization-receiver-goal226,badge-node-initialization-audit-goal226}.log`.

Capturing the empty-list predicate before the node's link stores adds 16
bytes when the occupied splice uses the late reload. Capturing the head
pointer instead retains the 4,716-byte extent and pairs all 106 fields, but
moves enough code to leave 644 positioned differences. Keep the emptiness
check after setting both links to zero.
Evidence: `.analysis/hud-next/badge-empty-snapshot-and-publication.log`.

## Keep the tracked-VM zero alive across lookup

Bind `trackedActive` by reference, then snapshot its value before looking up
`tracked`. Test the snapshot and the returned VM separately before clearing
both fields. VC9 now compares the returned EAX against the existing zero in
ESI at `+0xD2`, without reversing the dialogue timer's x87 operands. A direct
snapshot without the field binding had reversed those operands.

With the previous dialogue input, the cold owner was 4,716 bytes. All 106
fields paired with native, leaving 23 differences after replay. These were
all in the badge publisher: the original/active registry and tail registers
and the renderer reload before the final node stores. See
`.analysis/hud-next/tracked-guard-cold-roles.log`.

## Restore the gauge mask and dialogue timer order

Store the gauge width before marking it dirty in source. VC9 still schedules
the flag updates as in the target, now using EAX for their shared mask `8`.
Snapshot the timer's scale pointer after storing `previous`. This restores the
scale-first x87 addition in the dialogue tick without changing the final HUD
tick. A separate snapshot of the tracked-VM guard fixes that comparison in
isolation but reverses the dialogue operands again when combined with these
changes.

The complete cold body remains 4,716 bytes. Replaying all 106 fields leaves 25
differing bytes: two in the tracked-VM zero comparison and 23 in the badge
publisher. The renderer load is still at candidate `+0x9EF` instead of native
`+0x9F5`; the other 105 fields, all 27 calls and all stage-table targets align.
See `.analysis/hud-next/gauge-tick-cold-{binding-review,windows}.log`.

## Keep the badge registry receivers separate

Keep the original registry for the list insertion and the active registry for
publishing the new ID. VC9 retains the separate empty-list tail store and
aligns the badge loop exit with native. Accumulating the crop delta in two
steps also restores the x87 UV load and store order. All 27 calls and the
seven stage table targets now land at their native offsets.

At this checkpoint, replaying all 106 linked fields left 32 differing bytes.
Badge publication accounted for 23: the early ECX/EDX allocation was reversed,
and the renderer reload moved ahead of the final two node link stores. The
other sites were the tracked-VM null comparison (two bytes), gauge dirty-bit
register (three), and dialogue timer operand order (four). See
`.analysis/hud-next/distinct-cold-{ranges,roles,windows}.log`.

## Restore the badge layout and dialogue release registers

Create retained badges before the removal arm in the emitted layout and skip
the clear for an already empty removed slot. Keep tail publication after the
list insertion branches. All three call sites at the start of badge creation
now land at their original offsets; the unlock call is still ten bytes early.
The HUD link now includes the real `ResetAnimationVm`, restoring the pool
allocator's 177-byte shape without changing the HUD bytes in the same control.

Distinguishing a standalone VM from a related tree during dialogue release
restores the renderer in ESI and the retirement mask in EDX. The separate
complemented boss-visibility tests and the timer's scale snapshot also restore
the native tail. All 106 linked field roles pair, the stage table is at its
native base, and `+0xC8A` through the end matches after field replay (1,506
bytes). The complete body still differs at 700 bytes after that replay. Most
remaining differences are in badge publication and the first dialogue release.
See `.analysis/hud-next/tree-case-cold-{ranges,roles,windows}.log`.

## Bind the digit sprites to their actual owner

The two digit updates call `SpriteBindingFileView::BindAnimationSprite`
directly, as in the original. The previous spelling used a five-byte forwarding
function. The direct call restores EBX as the later HUD pointer. Passing the
tracked ID as an existing value object restores its push before the renderer
load; its following NULL comparison still differs. The two right-hand UV
stores and the width update now share one dirty-bit write.

A slot pointer advances through the ten badges. Clearing removed badges before
handling the occupied and empty retained slots restores the missing renderer
load. All 106 linked field roles pair, the first 18 call offsets agree, and all
seven stage-table destinations are at their native function offsets. The
candidate lays out the badge-removal path before creation, unlike the original.
Replaying the fields at their candidate positions leaves 2,230 differences.
See `.analysis/hud-next/direct-guard-cold-{roles,windows}.log`.

## Restore the renderer and master lifetimes

The eight dialogue releases use one renderer pointer captured before the
sequence. The previous source reloaded the renderer before both list scans
on every release, adding fifteen absolute operands. Badge insertion reloads
the registry before publishing the tail of the nonempty list, and the HUD
reloads the master after the badge loop even if there is no dialogue.

These changes recover 152 bytes relative to the previous cold control.
`self` is back in EDI in the early HUD code. Both 32-bit immediate clears
of bit 0 now match at `+0x55` and `+0x1D2` without changing either expression.
At this checkpoint all 27 calls kept their order, including the two digit
calls that still used a forwarding function. The complete candidate had 103
paired linked fields; three native renderer loads in the badge/title paths
are still missing. Replaying the fields at their candidate positions leaves
3,290 differences, including the extent gap.

Evidence: `.analysis/hud-next/badge-release-cold.log`,
`badge-release-cold-roles.log` and `badge-release-cold-windows.log`.

## Complete boundary and entry

Direct mapped-text-attested Ghidra review, full disassembly and independent PE
control-flow/reference/neighbor checks establish:

| Component | Bytes |
| --- | ---: |
| Reachable code:1302 instructions | 4647 |
| Internal alignment | 39 |
| Pre-table alignment | 2 |
| Stage1..7 table at41C5D0 | 28 |
| Complete owner41B380..41C5EB | 4716 |

The automatic4686-byte bounding span ended at41C5CD. Its seven apparent foreign
DATA references are owned table cells; no foreign interior entry remains. Four
CC bytes separate the table from41C5F0. All27 direct/imported calls to17 targets
are reviewed. Native stack alignment is8, local frameC, stack self, EAX1 and two
RET4 paths. The decompiler's extra integer/float parameters and eight-byte return
are hypotheses contradicted by the actual entry/caller/returns.

The missed41CFB0/7 callback passes ECX as the stack HUD pointer and forwards EAX.
Its registration reference is41A442, adjacent CC gaps are6/9, and its complete
span has no foreign interior entry. The maintained ordinary fastcall callback
is needed for this real owner context, without an independent leaf acceptance
unit or proof of original TU separation.

## Complete source operations

The physical HUD view retains nine primary VMs at10, two digits at25E4, four
gauges at2E4C and the boss indicator at3F1C. Title4380, ten badge IDs4384,
tracked43BC/active43C0, timer43C8, files43EC/444C, boss values43F0/43F4/43F8,
badge count43FC, four bars4400, flags4420, transition timer4424, dialogue4438,
seconds4440/previous4448 and clear fields4450/4454 are observed offsets. These
are physical views, not a recovered allocation size or original array types.

The complete function maintains:

- Transition timer and clear-frame180 screen effect, then frame380 menu/runtime
  selection. The allocation guard, initializer mode5 and draw priority0x43 are observed. The
  0x44-byte allocation has a real StageTimer at30; member construction precedes
  whole-object clearing and flags2. Initializer448A90 now has a complete1168-byte
  reviewed owner and source, including nine table cells; it passes the canonical
  linked Oracle with zero differences after54 fields replay.
  See [screen initialization](SCREEN_EFFECT_INITIALIZATION.md).
- Tracked-ID disappearance and all three update loops of9/2/4 VMs; player
  position gates switch gauge events3/2, with the original null checks.
- Wrapped signed gauge percentage, all four event bands7..10 after timer20,
  digit geometry/flags, original float stores and double literal widths.
- Boss timer events9/8/7, sounds24/1B and two sprite updates through44AB40.
  This binds sprites rather than replacing animation scripts.
- Boss ratio/smoothing, player-coverage events, all seven stage/title choices,
  ten badge slots, renderer locking/depth changes and ID publication. Both
  title and badge allocation use portraitFile444C. The title calls4556E0;
  badge publication is inline, including intrusive links and zero-ID skipping.
- Real RunSecondaryDialogue call, elapsed timer advancement on result0, otherwise
  a fresh dialogue-pointer read and eight ordered releases40/44/48/4C/50/54/58/5C,
  related-VM flag propagation04000000, deletion and pointer clearing.
- Boss indicator state thresholds700/400/200 versus2000/1000/400 while a spell
  is active, event7..10 transitions, one VM update and position/alpha calculation.
  The final HUD timer advances on every path and returns1.

This caller proves the previously unknown dialogue member4 is a StageTimer.
The interpreter's timers18/2C are separate. Both inline advances retain the
scale-window fast path and wrapped current increment. Renderer searches retain
the two ordered lists and unchecked node payloads; no new allocation/player/
required-VM guards are introduced.

The alpha conversion is naturally a signed-char conversion, producing the
native inline x87 control-word/FISTP sequence without a third ftol call. The
native threshold compares distance>=64 for the FF path, with unordered values
taking the conversion path. A superficially equivalent ordered distance<64
source condition has a different unordered edge and is not retained. Integer
and float phantom return values from the decompiler are not modeled as APIs.

## Compiler comparison

The diagnostic /GL primary family contains the real HUD/dialogue/gameplay/debug/
host/actor cycle and existing animation, timer, sprite, sound and text support.
Only the real HUD/gameplay callbacks and diagnostic entry use ordinary COFF.
The entry calls the HUD callback; it does not directly call the interpreter to
hold its ABI. This context is a compiler experiment, not a linked game or runtime
harness. ExecuteAnimationVm44B4B0 now has a complete12056-byte owner and source;
HUD calls that existing integer-returning interface. Its full dependency family
retains HUD4652/frameC/4101 and all27 calls. Screen initializer448A90 now has
complete source; its1168-byte owner is canonical linked exact after54 fields
replay. The public cold context retains the same HUD4652/frameC/4101 measurement. See
[screen initialization](SCREEN_EFFECT_INITIALIZATION.md) and
[ANIMATION_EXECUTION](ANIMATION_EXECUTION.md).

Initial class-outside constructor spelling leaves an extra constructor call.
A normal class-inline definition exposes its observed memset operation and
recovers all27 per-callee call counts. The first full inline candidate is4668
bytes, frameC/two RET4,1305 reachable instructions,4565 code+75 alignment+28
owned table bytes. Its104 reviewed address/table fields replay completely;
4069 bytes still differ; its ordered alpha guard has a wrong unordered edge.

The maintained candidate is4652/frameC:1299 reachable instructions,4549 code+75
alignment+28 table bytes,104 reviewed address fields and4101 full differences.
All27 per-callee physical call counts agree. Static CFG comparison retains loop
reentry and gives equal abstract call/return languages across27 product states;
constant propagation gives1 at both RET4 points. Branches are nondeterministic
in this check: predicates, real loop bounds, aliases, arithmetic and runtime
behavior are not established.

An explicit life-value snapshot restores the native register-to-stack FILD
input before the HUD write. Reordering the actual gauge sum also restores its
x87 operand evaluation order. The complete49-instruction position/alpha region
agrees after erasing branch addresses and the six references to its distance
float slot (nativeESP10/sourceESP14). Registers, x87 operations, literal widths,
comparison masks and control-word/result slots are retained by that comparison.
This local diagnostic grants no cropped or whole-function exact credit.

A further state-machine spelling moves state extraction inside each spell
branch and reads the counter directly in each threshold condition. It recovers
native memory CMPs but expands the whole owner to4812/4264, with added HUD-pointer
reloads through unrelated cleanup paths; it is rejected. Remaining full-owner
gaps include early selfEBX/nativeEDI, the source's long-livedEDI=-2 mask, memory/
register flag comparisons, list/store scheduling and distance slot14/10. Full
byte equality remains the criterion; size and matching call graphs grant no
exact credit.

## Linkage and source forms (2026-12-23)

The frontier now links the screen-effect exact context plus the renderer
dispatch and pause-entry sources, so every direct callee is a real owner. A
smaller graph left four callees as data anchors, and with too few callers the
screen-effect initializer took `self` in a register where the original pushes
all six arguments.

These forms match the original and are in the source:

- the badge script is an `int`, the selection test is `>= 24`, and the badge
  loop bound is the unsigned array count (`jb`);
- the percentage is `value >= 10000 ? 100 : value * 100 / 10000`, and the bar
  width uses a signed `tens * 4`;
- the two gauge quads are written through inline setters that receive the VM;
- the boss flags are read as one-bit fields, which gives two separate tests;
- the indicator stage is an `if`/`else if` chain, not a `switch`;
- the displayed boss bar clamps with `displayed > target`.

With register names normalized, differing instructions fell from 529 to 250.

One cause now dominates the allocation. The candidate keeps the constant `-2`
in EDI for the effect timer's `flags &= ~1` and the later
`self->flags &= ~1u`, so `self` loses EDI until the second half. Removing
either clear in a diagnostic build makes the first 0x322 bytes follow the
original. Bit-field members, `reinterpret_cast` bit views, bit-field setters,
signed or `long` flag types, `volatile` and wider constant forms all keep the
shared constant. Byte or word clears remove it but emit the wrong width. The
remaining question is which source form keeps a 32-bit immediate at both
sites.

The pinned C2 trace assigns `-2` to EDI at signed priority −53, then splits
`self` between EBX and EDI. In the guarded-XOR control, the `-2` candidate
vanishes and the main `self` range gets EDI. The prefix through the screen
initializer then has the native instruction order, including the timer's
memory `AND` at `0x41B3D5`. The control is not a replacement: it emits `XOR`
at the second site, where `0x41B552` also needs `AND`. Shifts, XOR with the
masked input bit, copies through `memcpy`, and conditional construction all
return to the same baseline. The next useful change must preserve both native
memory clears while preventing C2 from sharing their immediate.

## Drawing owner

The separate complete2,378-byte drawing owner41C660 now has maintained source.
Its current full2,395-byte candidate retains all27 calls and141 fields, with
2,236 full differences. Explicit score branches and five renderer input loads
now reproduce their reviewed target forms. The actual499-byte rectangle dependency is canonical linked exact;
time decoding and callback register placement remain open. See
[SECONDARY_HUD_DRAW](SECONDARY_HUD_DRAW.md).
