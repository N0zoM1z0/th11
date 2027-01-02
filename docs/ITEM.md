# Items (item.cpp)

The item manager (`item.cpp:60 ItemInf`, global 0x4A8E90, also
`g_SecondaryAttractionItems`) is a 0x265E70-byte object holding 0x896 items of
0x478 bytes from +0x14; update and draw chain elements sit at +8/+0xC. Each
item starts with its `StageEmbeddedVm` and has a `StageTimerView` at +0x450.
Lifetime and drawing source: `src/Item.{hpp,cpp}`, context
`build/match-linked/ItemManager`. Update source: `src/ItemUpdate.cpp`, context
`build/match-linked/ItemUpdate`.

Exact (2026-11-28): the implicit item constructor and destructor (0x423220,
0x423240, called through the vector iterators), `InitializeItemManager`
(0x423270, update priority 21, draw priority 25), `ItemInf::~ItemInf`
(0x423330), `CreateItemManager` (0x423440) and `ItemManagerUpdateCallback`
(0x424090). The destructor and the create function need `/EHs`; see
KNOWLEDGE_BASE, "item.cpp needs /EHs, not /EHsc". The manager constructor is
inlined into the create function: members first (the vector constructor
iterator), then `memset`, flag 2 and the global publication.

`ItemManagerDrawCallback` (0x4240D0) is exact too. The complete 336-byte draw
loop at 0x423F40, immediately after the update owner's tables, is now exact
with all 15 fields. Calling the existing file-binding interface instead of
the VM-member facade recovers both native EDX document loads; the earlier
facade calls emitted 334 bytes. Primary `/EHs /GL` and support profiles are
unchanged. Item fields used there are position +0x434, state +0x464 and type
+0x46C; the VM uses position +0x3DC, alpha byte +0x377 and sprite marker
+0x39C. Items above the playfield top (y < 8 after the +16 offset) are drawn
as an arrow at y 24 with alpha `distance / 32 * 255`,
written as `static_cast<unsigned char>(static_cast<int>(...))`, which VC9
compiles to an inline truncating `fistp`. Writing the position through a
`CameraVector &` and the alpha test as `distance >= 32.0f` were needed for the
native shape.

Direct Ghidra review decodes all 336 bytes through RET 0x42408F, with one
callback tail entry at 0x4240E8, no foreign interior reference and no owned
table. Raw absolute-byte hits inside two OR instructions and adjacent float
constants are not references. Evidence is
`.analysis/item-draw-file-binding-span-review-20261201.txt`,
`.analysis/item-draw-file-binding-extents-20261201.txt` and
`.analysis/item-draw-file-binding-registration-20261201.log`. Related cold
proof passes all ten units in two contexts (24 seconds), recorded in
`.analysis/item-draw-file-binding-affected-cold-20261201.log`.

Context notes: `DrawByMode` needs `AnimationVmRendererOwner.cpp` compiled with
`/DANIMATION_VM_RENDERER_OWNER_MATCH` (a support profile) and a probe call
with a generic renderer; otherwise it stays an anchor or LTCG drops its
renderer argument.

`ConvertItemsToDrops` (0x4240F0, EBX manager) turns the first 150 live items
of kind (+0x468) 1, 4, 10 or 11 into kind-9 drops moving up (angle -pi/2,
speed 2.2) and plays effect script 0x73 at each. Native keeps four separate
result temporaries for `CreatePositionedVmId`, so the source is an if/else
chain with four identical bodies, not a switch (a switch becomes a jump
table). The existing `SecondaryControllerDropManager` is this item manager.
Its separate `convert-items-to-drops` frontier now adds the real VM, VM
factory and emitter publisher TUs to the existing item context. This recovers
the complete **308-byte** owner, EBX manager, all four independent result
slots and the native positioned-VM call sequence. All eight fields replay;
**48 byte positions differ**, confined to the argument setup at four
`SpawnSecondaryPlayerDrop` calls. Native passes position in EAX, kind in ECX
and manager in EDX; the candidate uses kind/position/manager respectively.
The ordered-clamp/file-lifetime/history-counter allocator update restores EDX
manager and saves four differing bytes across these calls. See
[the allocator finding](SECONDARY_PLAYER_CONTROLLER.md#drop-allocator-ordered-clamps-and-file-lifetime-2026-12-02).

The fields are float 2.2 at 0x498430, float -pi/2 at 0x49842C, four REL32
calls to 0x424230, the actor-files root at 0x4A8D68 and the positioned file
member at 0x455B10. Complete extent and incoming-reference review remain
`item-convert-boundary-2026-11-28`; neither source nor those boundaries changed.
Canonical artifacts are `build/match-linked/ItemConversion`, separate from
the accepted item lifetime/draw family. Build and full comparison:
`.analysis/item-conversion-final-cold-20261202fi.log` and
`.analysis/convert-items-to-drops-checkpoint-20261202fi-full-replay-20261201.json`.

Bounded private trials retain this gap with a manager member, a generic
reset/bind caller, `/EHsc` supports or `/Ob2`. Reversing the allocator's
ordinary/special branch order also keeps the caller gap, although it changes
the allocator body. Adding natural C++ polar code changes the caller to
304 bytes and a stack manager argument; retaining real effect callers does
not repair that. A cdecl allocator gives 311 bytes. Kind-first free/member
interfaces reduce register-selector differences but still fail full equality;
none is adopted. Recipes/results are `.analysis/item-conversion-*-trials-20261201.*`
and `.analysis/item-conversion-drop-layout-trial-20261201.*`.

`DeleteItemManager` (0x423530) is exact with the local-and-test delete form.

The standalone `ItemInf::ItemInf` at 0x4231E0 is also exact (57 bytes/five
fields). It first constructs 0x896 `ItemData` objects of 0x478 bytes through
the EH vector constructor iterator, then clears the full 0x265E70-byte manager,
sets flag 2 and publishes `g_ItemManager`. This owner was missing from the
inventory; direct Ghidra span review and independent PE decoding retain all
16 instructions and the seven following INT3 bytes, with no observed incoming
or foreign interior reference or owned table.

Its separate `item-manager-constructor` unit uses the existing `Item.cpp`
with `/Ob0 /EHs /GL` to emit the inline constructor independently; support
sources retain their existing profiles. The five fields bind both ItemData
callbacks, the EH vector constructor iterator, `memset` and `g_ItemManager`.
Existing `/Ob1` item units use their unchanged contexts. This emission setting
does not establish the original TU's inlining setting. Cold-replay the new
unit for an emission-profile change; shared source/probe changes also require
their existing consumers. Evidence is
`.analysis/item-constructor-review-20261201.txt`,
`.analysis/item-constructor-extents-20261201.txt`,
`.analysis/item-constructor-complete-strict-20261201.json` and
`.analysis/item-constructor-cold-20261201.log`.

The complete update owner at 0x423550 spans 2,544 bytes through
0x423F3F: 2,478 code bytes, two alignment bytes and sixteen jump-table DWORDs.
The default inventory stopped at RET 0x423EFD. Tables at 0x423F00/0x423F2C
have eleven/five entries, guarded by bounds ten/four; every entry targets the
same owner. The second table's five entries all target 0x423C98. Preserve the
complete tables in future source comparisons. Ghidra's sixteen apparent
outside references into the code all come from these owned tables; no foreign
interior entry was found. The next owner is the draw at 0x423F40.

Evidence is `.analysis/item-update-code-span-review-20261201.txt`,
`.analysis/item-update-table-roots-review-20261201.txt` and
`.analysis/item-update-complete-extents-20261201.txt`. Code and tables were
reviewed separately: linear instruction decoding of the table bytes stops at
0x423F3B.

### Recover the VM binding registers and movement intermediates

The item loop pushes the VM at `0x423E9D`. Compiling `AnimationExecution.cpp`
as ordinary COFF support for the item frontier preserves that stack call and
keeps the interpreter's other callers out of VC9's allocation of
`BindAnimationScript`. The delayed activation block then uses the native EBX
script, EDI file and EAX VM, and the item loop keeps its current record in EDI.
The exact animation interpreter's own `/GL` recipe is unchanged.

Use references to the physical position and velocity vectors in the movement
helper, and to position when building the pickup bounds. This retains the
scaled movement components in separate rounded float stores instead of
carrying the updated Y in an x87 register into the boundary test. The cold item
frontier reaches 2,556 bytes with 1,137 differing offsets, down from 1,799 at
2,488 bytes. The complete public contribution retains both tables, all 40
calls, and their 18 distinct targets. There are 118 candidate address fields,
one more absolute operand than native. The frame, attraction branch layout
and later comparisons remain open.

Private evidence: `.analysis/item-next/` (`native.txt`, `frozen-cold.log`,
`binding-context.log`, `position-flow.log`, `fields.log`).

### Restore the power-item switch destinations

The native pickup table at `0x423F00` sends kind 6 to the max-power arm
at `0x423A90`, and kinds 1 and 10 to `AddRuntimeGamePower(1)` at
`0x423B34`. The earlier source swapped those labels. Keep both handlers and
correct the labels, rather than merging their call sequences.

Take the attraction branch before falling through to normal state-1
movement. Put the item's maximum X on the left of the first ordered
pickup rejection. Both retain the original tests and improve block layout.
Linking the actual animation factories also restores the EBX manager at
`ConvertItemsToDrops`. The cold owner emits 2,552 bytes with 1,017 differing
offsets; both tables and all 40 calls remain, including the corrected power
arguments. The extra absolute operand is in the shared gauge updates: the
candidate emits a sixth load/add/store where native shares a tail.

Evidence: `.analysis/item-next/` (`power-table.log`, `power-frozen-table.log`,
`power-frozen-cold.log`, `power-frozen-fields.log`, `reset-call-combined.log`).

### Preserve the attraction movement's X operand order

Form the rounded movement vector in each attraction branch, then add it to
that branch's position. VC9 emits the native X load/add order in state 3
at `+0x374`, without changing the falling paths. The cold owner still emits
2,552 bytes versus 2,544 native, with 1,013 masked differences instead of
1,017. Its 40 calls, 16 table cells and 118 candidate field positions are
unchanged. The attraction vector homes and Y/Z operand orders still differ.
The four movement vectors start at native `+0x20/+0x2C/+0x38/+0x44`, but VC9
spaces them 16 bytes apart in the candidate. That accounts for the shift of
the later pickup bounds. A shared movement local, output-reference scaling
and a two-component pickup box did not recover the native frame. Test a
three-float constructor to see whether it changes temporary alignment.

The native small-power branches compare independently before sharing the
conditional jump at `0x423AD2`. Sharing only the gauge label in source also
merged earlier code, losing 52 bytes from that checkpoint's owner. See
`.analysis/item-next/{attraction-movement-cold-frontier,attraction-movement-cold-fields,power-pickup-tail}.log`.

### Recover both pickup tables and the gameplay focus input

Put the common collected-item exit in the max-power arm and send both failed
power updates directly there. VC9 then joins the two successful power paths
at the conditional jump and drops the extra gauge load. Use constructed
three-float movement results in the two falling arms and state 4, but retain
the aggregate in state 3 for its shorter x87 multiply. The all-constructor
control reached the native `0x5C` frame but lengthened that multiply. The
selected mix leaves a `0x64` frame, down from `0x6C`.

The focus check reads `g_InputState + 0x118`, the replay/gameplay `current`
mask, not the UI cell at the base. Reading it directly through
`ReplayInputRepeatView` preserves the shorter multiply; naming the replay
view in a separate local did not. The complete cold owner is now 2,544 bytes,
with all 16 table destinations at their native offsets, 388 masked differences
and 410 after diagnostic replay of all 117 fields. Remaining gaps include the
frame, pickup position in EBX instead of ESI, and the focus-box x87 paths.
See `.analysis/item-next/{mixed-width-cold-fields,mixed-width-diagnostic-replay,replay-focus-field-forms}.log`.

### Recover the native frame and focus-branch layout

Snapshot the full gameplay key word, then test bit `8` separately in the
focused and unfocused bounds checks. VC9 keeps all four bounds live through
the focused checks and restores their common failure path and x87 cleanup.
The focus mask and player base still use ECX/EDX instead of native EDX/ECX.

Write the state-3 movement vector through an output reference, using a
`double` scale and rounding each product to `float`. The output-reference
form with a `float` scale recovered the frame but added four bytes to the
first multiply sequence. The `double` form restores the `0x5C` frame and
the 2,544-byte extent together, including all 16 table destinations. Reading
the delayed sprite script before the animation file also restores the setup
at `+0x93`. The cold owner has 141 masked differences, or 144 after diagnostic
replay of all 117 fields. See
`.analysis/item-next/unmasked-focus-{cold-frame,cold-tables,diagnostic-replay}.log`.

### Bind the pickup bounds and the attraction stores

Binding the two pickup bounds as references restores the falling arms' X
loads. An inline expiry operation taking the state and gauge by reference
clears state before loading and subtracting from the gauge, as native does.
Keep state 3's rounded sum in its own inline helper. This restores both its
X and Y loads but reverses state 4's X load. Writing the initial attraction
speed before setting state in C++ gives VC9 the native order: load the
configured speed, set state 4, divide, and store the new speed.

The 2,544-byte cold owner now differs in 89 bytes after all 117 fields
replay. The frame and all table destinations remain unchanged. A C2 trace
of the bounds-reference control assigns the common pickup-position address
to EBX after coloring the score locals in ESI; native uses the opposite
roles. Reusing the position across all phases made the function shorter
instead of restoring those registers. See `.analysis/item-next/{item-state-order-cold-diagnostic.log,item-state-order-strict.json,item-bounds-c2-registers,item-pickup-through.log}`.

### Clear X before Y when attraction stops

Clear X and then Y in both attraction states. VC9 still shares the stop
path and now emits the native `fst [ebx]` followed by `fstp [edi+0x444]`.
Changing just one arm broke the shared layout. The complete cold owner
keeps its 2,544-byte extent and all 16 jump targets; replaying all 117 fields
leaves 82 differences, down from 89. See
`.analysis/item-next/shared-stop-cold-fields.log`.

The state-1 falling path enters pickup with its existing player pointer.
Keeping that snapshot in source restores the player in ECX there and in the
focus tests, but VC9 hoists an x87 zero and a register-held `1` into the loop.
The same-size boolean-flag control differs in 1,781 bytes. The real pause,
slot-reset, wrap and replay caller links, including the aligned emitter-body
control, still use EDI for the reset receiver. See
`.analysis/item-next/{retain-falling-player-for-pickup,falling-snapshot-and-bounds-scope,native-slot-reset-family,aligned-emitter-reset-receiver}.log`.

### Isolate the emitter reset receiver

The standalone emitter link and the real game startup both pass the player
in EBX. Adding the startup caller to the item link leaves EDI. The difference
comes from the normal-COFF `AnimationExecution.cpp` in the item graph, not
from the choice of emitter caller or renderer owner. Anchoring only the VM
execution call instead restores EBX for all three resets, ESI for the pickup
position, EBX for the score, and the native ECX/EDX roles at the focus check.
Keeping the real executor under `/GL` also restores the reset receiver but
changes more of the item body.

In the opaque control, explicit player reloads recover all eight player
reads and all 117 field roles, including the 40 calls at 18 destinations.
The frame stays `0x5C`, but the owner is 2,536 bytes and most table targets
start six bytes early. A separate state-2 motion expression restores 2,544
bytes without restoring those positions. Keep the 82-byte cold baseline and
work on state 2's velocity-X load before the scale load; the current control
folds velocity X into `FMUL` instead of keeping both operands live for `FMULP`.

Evidence: `.analysis/item-next/{remaining-reset-real-callers,live-reset-renderer-bisection,opaque-executor-field-audit,opaque-executor-data-field-bindings,opaque-executor-tracked-movement-shapes}.log`.

### Keep the native state-2 products and reset arguments

Link the real executor with its pinned `/GL` profile and its two ordinary-COFF
callers. This keeps the item's stack VM argument and all three emitter reset
receivers in EBX. In state 2, binding the velocity X and time scale as references
retains the native `FLD`/`FMULP` sequence. The plain player lookup on that state's
attraction transition uses native EDX; the other phases still reload the player
at their separate checks. The original power comparisons then recover all
16 table destinations without an extra load of the maximum.

The cold owner is **2,544 bytes**, frame `0x5C`, with **54 differences** after
replaying all 117 fields. The remaining gaps are mostly x87 addend order in
motion states 1–4, plus two late popup argument schedules. Evidence:
`.analysis/item-next/{state2-reference-and-executor-cold-fields,state2-reference-and-executor-tables,item-plain-state2-power-guard}.log`.

### Preserve the falling Y reads and the attraction scale reference

Read the two falling Y destinations through volatile lvalues and pass the
state-3 scale by reference. VC9 then keeps the native state-3 Y/Z addition
order and the state-4 motion sequence. Either falling Y change on its own
fails to recover that schedule. The state-2 Z operands now differ, but the
complete residual falls from 54 to **41 bytes**. The cold comparison still
covers all 2,544 bytes and 117 fields, with all 16 table destinations unchanged.

Evidence: `.analysis/item-next/{falling-reads-and-scale-cold-fields,falling-reads-and-scale-tables,item-clock-reference-minimal-composition}.log`.

In state 2, move the volatile destination read from Y to Z. This restores
`fld position.z; fadd motion.z` without changing state 3's Y/Z order or
state 4. The cold residual drops to **32 bytes**; all 117 fields and 16 table
destinations remain. Keep state 1's Y read: replacing it with a plain sum
worsens both attraction states. Making the state-3 X step volatile fixes
its add but reverses the state-4 Y operands, for a net regression.

The strict frontier binds all 117 fields: 40 calls, 59 nonlocal data
operands, both table roots, and all 16 entries. Passing the state-2 rounded Y
step and position as ordinary references restores the native addend order
at `+0x25B` and removes nine differences. It also reverses the state-4 X
addition (four new differences), leaving **27** in the complete cold
comparison. State 4's native sum loads the rounded X step from the stack
before using the position as its memory addend. Read that step through a
volatile lvalue, which restores those four instruction bytes without adding
a load or changing any field. The resulting cold comparison has **23
strict differences** across 2,544 bytes and 117 fields; all 16 table
destinations still match, and all seven affected exact units passed. Passing
the whole movement by reference instead moves the state-2 Y sum, and widening
either X addend ties the old result.
Evidence: `.analysis/item-next/{state4-step-cold-strict.json,state4-step-cold-tables.log,state4-step-scoped-cold.log,state4-vector-add-boundary.log,axis-precision-and-ownership.log}`.

The state-1 in-bounds edge should reuse the controller already in ECX at
`+0x486`. A conditional root snapshot or splitting the motion branches
reproduces that reuse only in larger builds: both insert a `fldz` at the
loop head and its pop on the state-5 edge. A vector half-size or a signed-zero
sum with the shared receiver still leaves the owner four bytes too long.
See `.analysis/item-next/falling-hitbox-zero-lifetimes.log`.

Making position the popup's first formal parameter restores the quotient
and push order at both remaining call sites. The popup still uses EAX for
value and keeps its 225-byte body, but the updater now holds position in EBX
instead of ESI and has 59 differences. Reusing the bounds reference at the
call sites does not restore ESI. Keep the current signature while isolating
that register change (`popup-formal-parameter-windows.log`,
`popup-position-register-followup.log`).

All seven affected exact units passed the state-2 Y change. Evidence:
`.analysis/item-next/{tracked-y-reference-strict.json,tracked-y-reference-affected-cold.log,item-rounded-attraction-accumulation.log,pickup-snapshot-provenance.log}`.

Binding either popup quotient to a `const int &` leaves the popup signature
and both stack arguments intact, but shrinks the updater to 2,540 bytes.
The four-byte loss is in state 4, where VC9 replaces `FLD`, `FMULP` and
`FXCH` with a memory `FMUL` sequence. Binding both quotients restores 2,544
bytes but reverses state-2 Y again, leaving 45 differences after all 117
fields. Explicit references for the state-4 product do not recover the
missing instructions. With the earlier 27-difference baseline, neither
quotient reference improved the complete owner. Keep the popup calls
unwrapped.
Evidence: `.analysis/item-next/{popup-quotient-reference-boundary.log,popup-single-reference-structural.log,state4-scale-and-popup-composition.log,after-reset-position-checkpoint-strict.json}`.

Using the rounded-component reference helper for state-4 X keeps its wrong
addend order and reverses state-1 X as well, raising the strict difference
count to 36. A value-returning helper ties 27. Both retain all 2,544 bytes
and 117 fields. See `.analysis/item-next/state4-rounded-x-result.log`.

On the 23-byte baseline, reading the rounded state-3 X step first removes
five differences, but reverses the state-4 Y add (six new differences).
Passing that Y add through the reference helper restores it and reverses
the state-1 X add instead. Reading the state-1 X position first then moves
the mismatch to Z. This is not an isolated change to the state-3 sum.
Evidence: `.analysis/item-next/{current-falling-and-attraction-order,attraction-order-and-falling-x}.log`.

Holding the falling movement vector by reference and spelling out its Y/Z
sums recovers the state-1 Y add, but reverses state-1 X and state-2 Y;
it leaves 32 rather than 23 differences after all 117 fields. Swapping the
first state-3 multiply operands, including through a named X reference,
leaves the 23-byte baseline unchanged. Direct Ghidra review confirms the
state-1 jump at `0x423751` lands after the player load, at `0x4239D6`.
Evidence: `.analysis/item-next/{falling-vector-and-attraction-scale.log,goal-native-update.txt}`.

An inline sum taking the rounded Y step by volatile reference recovers the
state-1 Y addition, but exchanges the Z addends and changes other x87 choices.
The complete 2,544-byte comparison has 41 differences after 117 fields.
Putting states 2–4 in the `else` of the falling branch and loading the pickup
receiver there instead of on the falling edge grows the body to 2,552 bytes.
Reordering arguments in an inlined reward wrapper leaves the popup pushes
unchanged. Keep the 23-byte baseline. Evidence:
`.analysis/item-next/{item-goal-rounded-component,item-goal-operand-boundaries}.log`.

The state-1 mismatch at `+0x172` is the Y add (`position.y` at item `+0x438`),
not the following Z add. Rewriting Z alone does not restore Y and can reverse
the gravity add. Constructing the state-3 movement as a rounded aggregate also
leaves the first multiply unchanged and reverses earlier sums. Keep the
23-byte control and its separate state-3 scale helper.
Evidence: `.analysis/item-next/{depth-step-and-attraction-product-goal,attraction-vector-construction-goal}.log`.

Rebuilding only `ItemUpdate` with the current emitter reset reproduces all
117 field sites and the same 23 differences. Passing the rounded movement
vector into a state-1 Y helper recovers the Y add, but exchanges the Z
addends and leaves 41 differences. Neither constructing nor assigning the
hitbox components separately removes the extra zero load on the controller
carry path. Evidence: `.analysis/item-next/{goal-verified-current-strict.json,rounded-motion-and-pickup-join-goal.log}`.

Binding the state-1 rounded Y step and its destination to separate lvalues
recovers the native Y add, but changes the attraction sums. Reading the old
state-3 Z position first restores the affected Z and state-4 sums. The cold
comparison corrects exactly nine bytes (`+0x173..+0x17B`) without introducing
new differences: **14** remain across all 2,544 bytes and 117 fields, with all
16 table destinations unchanged. Passing the state-1 operands directly to
the same helper does not recover the Y add. Volatile X operands in state 3
shrink the owner by four bytes; ordinary references there leave X unchanged.
Evidence: `.analysis/item-next/{falling-height-attraction-depth-cold-goal6.json,falling-height-attraction-depth-scoped-goal6.log,state3-x-after-falling-height-goal6.log}`.

Changing state-3 position and movement parameters to pointers leaves the
14-difference control unchanged. Returning the vector by value loses four
bytes, and passing the three velocity fields separately adds four. The
falling controller carry still adds eight bytes when the pickup bounds use
double zero, signed zero or inline component helpers. Evidence:
`.analysis/item-next/{state3-x-movement-scope-goal7,retain-falling-controller-goal7}.log`.

In the 14-difference family, reading the rounded state-3 X step first and
binding the state-4 Y operands separately restores the state-3 X add at the
native extent. It moves the Y addends in states 2, 3 and 4, leaving 30 strict
differences. Keep that control, not its source. Ordinary controller reads at
the pickup join can change field resolution without improving the comparison;
new popup quotient wrappers leave both pushes unchanged. A scalar output
helper for the X product (or all three products) also ties the 14-byte
control; narrowing the scale before multiplication displaces field sites. Returning the rounded step by reference directly to the sum
helper, or naming the X/Y sums before publication, also leaves all 14
positions unchanged. Requiring both loads through volatile step lvalues
shortens the owner; enabling FP exception semantics on the scale helper
changes other lanes. Neither is a usable product-order control.
Evidence: `.analysis/item-next/{state3-step-x-state4-separate-hunks-goal13,falling-pickup-ordinary-load-goal13,popup-quotient-and-color-order-goal13,state3-component-rounding-goal19,state3-product-chain-goal22}.log`.

Publishing only the rounded state-3 X product through a volatile store or a
four-byte copy keeps the full 2,544-byte contribution and all 14 residual
bytes. Copying both X and Y sums back into the position adds 12 differences
in state 4. This points away from the X store itself and toward the lifetime
of the scale at the first multiply. Naming a double scale for all three axes
or just Y and Z shortens the owner to 2,540 bytes. Naming the popup position
and quotient before both calls leaves the push order unchanged and reverses
the Y addends in states 1 and 2. The cold control still has 14 differences
after 117 fields. Evidence: `.analysis/item-next/{state3-rounded-store-boundary-goal36,attraction-scale-and-popup-snapshot-goal41}.log`.

Warm-linking the updated dialogue object into `ItemUpdate` preserves all
117 field sites and the same 14 differences. The falling jump still lands
at `+0x480` before a redundant controller load; the target lands at
`+0x486`, reusing ECX. Carrying the earlier controller and branching directly
to the animation tick for mode 2 adds another `FLDZ` to the loop entry.
Naming a shared zero for the falling tests and pickup box leaves that load
in place even when it reduces the width excess from eight to four bytes.
The state-3 X helper with the step as its first formal parameter ties the
14-byte control. Keep the existing source.
Evidence: `.analysis/item-next/{current-dialogue-and-pickup-edge-goal47.log,falling-snapshot-early-mode-tick-goal47-side.log}`.

Putting the popup color before the position, with the value in any of the
three formal slots, leaves all 117 field sites at the same offsets but
moves the position into EBX and leaves 87 differing bytes. Keep the
maintained signature. Evidence: `.analysis/item-next/popup-tail-order-goal56.log`.

Keeping that ABI, an implicit quotient conversion leaves the same popup
pushes and adds nine differences to state 2's Y sum. Packaging the whole
request moves the color push away from its native position as well. The
14-difference control remains best. Evidence:
`.analysis/item-next/popup-quotient-value-objects-goal67.log`.

Replacing only the stale dialogue object with the verified shared-clear
object reproduces all 117 field sites and the same 14 differences. Keeping
the falling controller as an optional value still introduces the extra
`FLDZ` and emits 2,548 bytes. Copying just the rounded state-3 X operand
before the sum leaves the multiply unchanged, introduces integer moves,
and emits 2,552 bytes. Keep the 2,544-byte warm control. Evidence:
`.analysis/item-next/{relink-item-after-shared-clear-goal78,optional-falling-player-and-x-input-goal78}.log`.

Warm-linking both current dialogue and emitter objects into `ItemUpdate`
keeps all 117 field sites and the same 14 differences. This also holds with
the dialogue object from the movement patch's cold replay. Binding each
popup color and divisor as template arguments, with the amount by value or
by reference, reproduces every rebased byte of that control. Changing state 3's
scale to a float reference grows the owner to 2,548 bytes and still does
not recover the native X multiply. A double scale object or a movement
member for the X sum leaves the two state-3 mismatches in place and removes
four bytes from the following state-4 lane. Use the current two-object
link for further diagnostics rather than replaying unrelated units.
Evidence: `.analysis/item-next/{scale-object-current-dependencies-goal139,scale-object-instruction-shifts-goal139,popup-static-argument-equivalence-goal200}.log`.

Passing the item record to an inline ratio helper restores both position
pushes without changing their ESI input. It does not restore the whole call
setup: VC9 moves each color push after the first quotient instruction.
The trade recovers six bytes and adds 15, with all 117 fields still at
native sites. Supplying the color as a value instead of a template argument
produces the same bytes. Copying the state-3 velocity before scaling adds
20 bytes; binding the rounded X step and destination separately ties the
14-difference baseline. Evidence:
`.analysis/item-next/{rounded-motion-and-record-popup-goal227,record-popup-byte-budget-goal227}.log`.

## Standalone item activation

`ActivateSecondaryPlayerDrop` at 0x424590..0x4245D2 is exact across all 67
bytes and three fields. It sets state 2, computes `kind + 0x60`, captures the
gameplay animation file, resets the VM, writes bytes +0x41D/+0x41C to 0x10
and binds the selected script. It returns zero. Maintained source is
`ItemActivation.{hpp,cpp}`, with `probes/item-activation-context.cpp`.

Direct Ghidra and independent PE review cover all twenty instructions and
the thirteen INT3 bytes before 0x4245E0. There are no observed incoming or
foreign interior references, raw absolute entry/body hits or owned tables.
The gameplay state, script selection and resource root identify authored
item glue; the original nominal class is unresolved. Evidence is
`.analysis/item-activation-review-20261201.txt` and
`.analysis/item-activation-extents-20261201.txt`.

The pinned `/O2 /Ob1 /EHsc /GL` family links the existing `AnimationVm.cpp`
and an independent generic binding probe. The three native fields bind the
resource root at offset 11, VM reset at 36 and script binding at 57. The
current cold receipt and complete Oracle pass are retained in
`build/match-linked/ItemActivation` and
`.analysis/item-activation-canonical-cold-strict-20261201.json`. No existing exact
unit consumes these new source files. Reproduce with
`scripts/repo-python scripts/replay-exact-units.py --unit activate-secondary-player-drop`.

This helper supplies the same operation as the updater's delayed activation
block. Its natural standard declaration yields the native private EAX item
input and EBX-script/EDI-file/EAX-VM binding call. Use that independently
verified sequence when resolving the larger updater's allocation differences.

## Earlier update frontier and retained behavior

The earlier `/O2 /Ob1 /EHs /GL` context yielded 2,512/2,544 bytes and 2,271
positioned differences after replaying 111 fields. The [current cold
comparison](#preserve-the-falling-y-reads-and-the-attraction-scale-reference)
has the full 2,544 bytes, 117 fields and 23 strict differences. The five
entries in the second table share one target.

The source covers inactive slots, delayed activation, falling, both attraction
states, pickup rewards, VM/timer updates and the final power-item conversion.
State 5 decrements +0x474 and skips normal VM/timer updates, even when it
activates a slot. Manager +0x265E64 counts normal active updates. The counter
at +0x265E6C is cleared here and incremented by spawning, so the legacy
`historyCount` field is a per-update spawn sequence, not a lifetime total.
Slot +0x470 is the float attraction speed.

Preserve the staged reward arithmetic: divide the product by 100, then
truncate to a multiple of ten. Acceleration uses `double(0.03f)` and
`double(0.2f)`, not the corresponding double literals. The first candidate's
ordinary inline motion helper remained out of line and gave 1,996 bytes;
explicitly inlining the vector arithmetic restores all four movement blocks.
The remaining gaps include EBX versus native EDI for the item, script binding's
ECX versus native EBX script parameter, float spills and the final conversion
call. A private file-member binding trial keeps the binder at 197/204 bytes
and does not close the updater.

Current evidence is `.analysis/item-update-bounds-vectors-public-build-20261201.log`
and `.analysis/update-item-manager-bounds-vectors-full-replay-20261201.json`.
After the popup publication and renderer-call dependency changes, the updater
is cold-built and all 111 fields replay again with the same measurements:
`.analysis/item-update-popup-renderer-dependency-{build,diagnostic}-20261201.log`
and `.analysis/item-update-popup-renderer-dependency-full-replay-20261201.json`.
Rebuild only this frontier when changing its source or probe:

```bash
scripts/repo-python scripts/build-match-unit.py --unit update-item-manager
```

Existing exact item lifetime/draw contexts do not include `ItemUpdate.cpp`.
Adding this separate frontier changes none of their executable inputs.

Private incremental motion trials reused the verified `ItemUpdateInlinedMotion`
support objects. Reversing the y/z additions produces the same 2,508-byte
owner and the same 2,273 differing positions. Returning an aggregate sum
instead expands the stack frame from 0x5C to 0x9C and gives 2,580 bytes.
A three-pointer vector-add helper and an unrolled float-array loop both give
2,440 bytes. The pointer helper removes the extra cached position-y value in
the first falling block, but its operand order, later floating-stack handling
and register allocation still differ. None replaces the maintained source.
All four comparisons retain the full owner, both tables and all 111 fields;
their sources, recipes and results are under
`.analysis/item-update-motion-trials-20261201.*` and
`.analysis/item-update-{aggregate-add,pointer-add,array-add,reverse-yz}-*`.

The maintained collision bounds now use two `CameraVector` values. Native
stores minimum x/y at ESP+0x50/+0x54 and maximum x/y at +0x5C/+0x60;
the unused z slots explain the twelve-byte spacing. The candidate reproduces
the four floating stores, their order and the later reload sequence, with
slots eight bytes higher. Its frame is 0x64 rather than native 0x5C. A two-float
array trial has the same 2,512-byte length but loses the native spacing.
The cold public owner remains nonexact, with both complete tables and all
111 fields included. Original vector class identity is unresolved.

Output-parameter scaling gives twelve-byte movement temporaries instead of
the sixteen-byte slots produced by aggregate returns. Combined with vector
bounds it gives 2,508 bytes and a 0x54-byte frame; the cached position-y value
and register gaps remain. Member vector operators give 2,440 bytes, while
expanding four named motion locals gives 2,504. Keep these trials private.
Evidence: `.analysis/item-update-{bounds,output-motion,class-motion,local-motion}-trials-20261201.*`.
`/fp:strict` gives 2,440 bytes and leaves the interpreter's private EBX argument;
`/fp:fast` replaces the native division by three with a float reciprocal,
so its address fields cannot all bind to the target.
See `.analysis/item-update-float-profiles-20261201.log`.

## Point-item base-value dependency

The existing `SecondaryDialogueClearValue` in `SecondaryDialogue.cpp` is
0x41F510, also called twice by the item updater. It reads game-state +0x10,
divides by 100 and removes the signed remainder modulo ten. Direct Ghidra
review retains all 37 bytes, four entry calls and eleven following INT3 bytes;
there are no foreign interior references or owned tables.

The new `secondary-dialogue-clear-value` frontier keeps `/O2 /Ob1 /GL` and
its ordinary pointer interface. Its complete cold primary owner is 43 bytes,
with no address fields and 22 differing byte positions: native uses `IDIV`
for the final remainder, while this source uses multiplication. `/Os` and
`/O1` trials emit 24 bytes and change both divisions. Source presence earns
no exact credit. Evidence is
`.analysis/item-hud-point-value-span-review-20261201.txt`,
`.analysis/secondary-dialogue-clear-value-extents-20261201.txt` and
`.analysis/secondary-dialogue-clear-value-full-replay-20261201.json`.

`div`/`ldiv` trials introduce external CRT calls (48 bytes for remainder,
44 for quotient), rather than the native inline `IDIV`. Ordinary and forced
inline generic rounding helpers still emit the same 43-byte multiply-based
owner; a size pragma on the inlined helper does not change it. Recipes and
results are `.analysis/clear-value-{div,helper}-trials-20261201.*`.

Late cross-TU inlining also retains the 43-byte owner: an `/Ob2` caller with
a separate generic rounding TU gives the same multiplication under either
speed or size optimization on that TU. Evidence:
`.analysis/clear-value-late-inline-trials-20261201.log`.

## Activation reuse and emitter-dependency trials

Inlining the verified activation operation locally preserves the complete
2,512-byte updater and its 111 fields, with 2,266 differing positions rather
than 2,271. The item remains EBX and the binder's script argument remains
ECX. Calling the standalone owner instead gives 2,496 bytes and 113 fields;
a declaration-only cross-TU force-inline trial fails to emit that public
callee. The maintained activation owner and updater stay unchanged. Recipe:
`.analysis/item-update-activation-reuse-trials-20261201.py`.

The updater's linked emitter reset takes the player in EDI, whereas native
uses EBX. Adding the actual emitter and general VM factories changes that
reset from 2,520 to 2,412 bytes and grows the updater to 2,648 bytes with
117 fields. An independent generic emitter-factory probe leaves the same
result. This does not recover the native caller registers. Evidence:
`.analysis/item-update-real-emitter-factories-trials-20261201.*`.

The existing game-state address probe leaves the updater's comparison
unchanged. Extending it to the actual gauge and power-unit fields changes
four more differing positions. Combining those exposed fields with the real
factories prevents the new gauge hoist but still gives 2,620 bytes and 121
fields. The narrow context remains the maintained frontier. Evidence:
`.analysis/item-update-game-state-visibility-trials-20261201.*`.

### Exact dialogue clear-value rounding (2026-12-11)

The 41F510 stage-clear base conversion now uses a signed quotient and
remainder pair to remove the final decimal digit of the hundreds
value. The const divisor reference retains native IDIV and the
remainder subtraction instead of a reciprocal multiplication.
The complete 37-byte cold primary owner matches without address
fields. Dialogue text decoder and both fallback reader exact
consumers pass; other shared-source contexts remain pending.
Evidence: .analysis/gpt-web-20261211-resume16/clear-value-strict.json,
clear-value-cold.log and clear-value.log.
