# Mesh effect initialization and VM deformation

Six complete functions now have source in `src/MeshEffects.cpp`, covering2,125
reviewed target bytes. The original gameplay class names and provenance remain
indeterminate. Direct local hash-attested Ghidra reviews cover full contiguous
bodies, references and neighbors; the998-byte function's final instructions
were independently decoded beyond the query's250-instruction display limit.
There are no embedded tables or external interior references in these owners.

| Function | Address | Target bytes | Current source | State |
| --- | --- | ---: | ---: | --- |
| UpdateMeshEffectSpellState | 4068C0 | 91 | 91 | Exact |
| InitializeColumnMeshEffect | 406920 | 998 | 998 | Exact |
| InitializeSquareMeshEffect | 407BB0 | 342 | 340 | Non-exact; all 19 native fields bound |
| SquareMeshVmCallback | 408070 | 398 | 398 | Exact |
| SoundManagerQueueView::QueueEffect | 44A1E0 | 125 | 125 | Exact |
| AnimationFileView::CreatePositionedVmId | 455B10 | 171 | 171 | Exact in the dispatcher family |

These are complete compiler contributions. Both initializers use real C++
allocation cleanup. The linked oracle binds the owner-qualified EH handler
address; that does not prove the separate handler body.

## The queue at 44A1E0 is a sound manager member

`SoundManagerQueueView::QueueEffect(int)` writes the manager at 4C3E80: the
record value goes to the 128-entry table at +408 and the request to the
12-slot effect queue at +620. LTCG passes `this` away entirely and the sound
index in ESI. Modeling the queue and value table as separate globals gave a
126-byte body, and it also let callers keep `g_InputState` cached across the
call. With the member form the body is exact and callers reload input state as
native does.

## Physical storage and initialization

The controller view has ID+40, mesh pointer+480, origin vector+484, and scalar
parameters+490/+494. Its actor dependency supplies file+10, position+87C and
an existing timer at+8BB0. Globals bind to4A8EB4 (actor),4A8D6C (status),4A8D64
(active-state dependency),4A8D7C (event counter), and selections4A5710/4A5714.
These are partial views, not recovered complete original objects.

Column initialization sets32/10, copies the actor position and subtracts32 from
Y, then creates script2B at layer16. A separate origin shifts X by-60 and Y by64.
It releases the captured old mesh pointer before deleting that same pointer,
then creates four rows with `(int(origin.y)+32)/32+2` columns and alternate mode1.
Reset receives X=shifted origin X, Y=0, width120 and height=shifted Y+32.

For each column, four RNG calls perturb the four rows' position X values by a
signed unit sample scaled by4. The two inner vertex rows receiveFFFF8080 until
the final column, which receivesFFFFFFFF. The function updates the status flags,
sets the actor timer's previous/current/fraction to119/120/120, increments the
event counter and returns0. Position and vertex buffers retain distinct roles.

Square initialization sets the same32/10 scalars, copies the actor position,
queues sound31, creates script25 at layer16, resolves its ID and installs the
408070 callback at VM+428. It replaces the old mesh with13 by13 normal-mode
storage, resets around origin-17 with width/height34, calls the status updater,
increments the event counter and returns0. VM+428 is distinct from the mesh's
existing publication callback at+414.

## Deformation, ID creation and sound queue

The VM callback computes phase/(pointCount-1). For each segment it makes four
RNG calls and perturbs X/Y of two consecutive vertices by samples scaled by8.
It closes the strip by copying its first two complete28-byte vertices into the
last pair, with both final V coordinates set to the preceding V plus the phase
increment, then returns0. Capturing each vertex's Y address before the X sample
restores the native x87 load/add schedule and closes all398 bytes.

RNG sampling first uses the compiler's unsigned-to-float conversion, then
`sample*2^-31-1`, a float rounding point, and the scale with another float
rounding point. A double parameter in the inlined helper introduced an unwanted
8-byte stack alignment. A constant template parameter removes it. An inline
coordinate updater reduces callback differences22 to12. Capturing the Y
address before each X sample removes the final12; postincrement alone did not. The standalone RNG probe keeps input states
independent so LTCG does not specialize every call to the one global state.

Positioned ID creation locks section9 conditionally, allocates/flags the VM,
stores layer and position at+3E8 (X+32+192, Y+16, unchanged Z), then calls the
existing44ACD0 reset/bind routine and publishes the ID. Shared lock flags are
re-read at exit. With `src/MeshEffects.cpp` as the primary TU, the cold
VC9 `/GL` dispatcher family restores the ECX stack pair and early EBX/ESI
saves. All 171 bytes agree after replaying 14 reviewed fields. The narrow
mesh, clearing and real-dispatcher caller-only controls still produce 169
bytes. See `.analysis/gpt-6.2-sol-dispatch/positioned11-mesh-wide-proof.log`.

The sound queue preloads a signed16-bit setting from its8-byte record table,
then searches twelve slots. An existing slot appends a zero frame while its
pending count is below128. A new slot records the sound/setting, clears its
first frame and increments its existing pending count. The partial queue at
4C44A0 has slots+0, pending counts+30 and frame rows+60; records start4A34F6 and
settings4C4288. Register allocation, loop form and store scheduling remain open.

## Exact proofs and current context

When status flag1 is set, age>=60 clears value+8E4 and flags22. Otherwise, an
active dependency and `selection1+3*selection0 != 5` set flag20. Other paths
leave status unchanged. The separate91-byte body has four reviewed absolute
bindings: status pointer4A8D6C, active pointer4A8D64, and the two selections.

The canonical unit is `update-mesh-effect-spell-state`, with MeshEffects.cpp
primary, `probes/mesh-effects-context.cpp` and real mesh/VM/factory/RNG/binding
sources as support. Entry is `MeshEffectsProbe@40`; profile is
`/TP /O2 /Ob1 /Gy /MT /Isrc /EHsc /GL`. Cold pinned VC9 /GL proof verifies
the complete91-byte public primary-TU PDB contribution and all four fields.
`square-mesh-vm-callback` shares that family and verifies the complete398-byte
public contribution and24 RNG/call/float-constant bindings. Current receipts,
PE/MAP/PDB identity, ownership and every byte agree. The handoff checkpoint
cold-replayed only these two units, both passing.
The context also supplies independent positioned-factory, sound and RNG inputs.
No behavioral/failure/random regression suite is part of this work.

## Current initializer comparisons

The column initializer's 998-byte owner matches after replaying all 49 fields
in `build/match-linked/ColumnMeshEffect`. Its wider entry graph previously
shared the narrow `MeshEffects` output. The separate cold builds reproduce
both the column proof and the three exact narrow owners. Evidence:
`.analysis/mesh-effects-goal12-output-split-cold.log`.

The native square initializer has 19 address fields (10 `DIR32`, nine `REL32`),
including its owner-qualified EH handler, the VM callback, and the calls to the
positioned factory, lookup, mesh constructor and reset. The attested Ghidra
listing, independent PE decode and both linked contexts agree on the field
roles. Both cold graphs produce the same 340-byte owner. Keeping the factory's
returned ID object live through VM lookup gives 342 bytes and improves the
warm diagnostic from 317 to 266 positioned differences, but only four field
sites match. The candidate still uses one local word where native reserves two
and swaps EBX/EBP for the origin and actor. Retain the source and keep the
`square-goal12-positioned-id-local` control. Evidence:
`.analysis/square-mesh-next/native-complete.txt` and
`{decoded-native-and-linked-fields,review-field-bindings}.log` in the same directory.

## Earlier column experiments

The maintained column initializer now samples RNG before selecting each row's
position address. The prior coordinate-reference form selected the destination
before RNG; it produced1,022 bytes/498 diagnostic differences. The promoted
sample-first form produces the complete998-byte owner with269 diagnostic
differences in the current canonical family. Sampling is explicit and the
conversion/rounding/scaling helper remains natural C++. Four samples still
perturb the four row X values in their original order.

The promoted-expression and sampling-order probes independently reached this
codegen result. Remaining gaps include a20-byte versus native24-byte local frame
and positioned-ID argument/return placement. Initializer EH ownership is open.

Only the directly affected `update-mesh-effect-spell-state` and
`square-mesh-vm-callback` exact units were cold-replayed for this source change;
both remain exact. The complete998-byte initializer was inspected from the same
cold output; no full-cohort replay or behavioral regression suite was run.

## Sound traversal in the audio-menu context

The sound-slot scan now advances both its integer index and actual slot pointer.
This follows the native pointer traversal and recovers private ESI sound input
in the audio-menu /GL context; the former indexed spelling selected EDX. That
interface restores the real menu's sound/event register flow. The complete queue
remains124/native125 bytes, with101 field-rebased diagnostic differences in the
current menu context; no new queue exact unit is claimed. Only directly affected
canonical compilation families are cold-replayed after this source change.

### Column row sampling and cursor lifetime (2026-12-14)

The column initializer at 406920 now keeps each signed RNG sample's float
rounding separate from the subsequent row-address lookup. The first row
retains its earlier coordinate-add helper, while the final row captures its
address and advances the position cursor before the rounded scale/add.
This recovers the native loop scheduling without changing RNG count or
vertex/color semantics. The complete VC9 contribution is 998 bytes, with
86 masked residual bytes versus the recorded 253. The new offsets
1DF, 230, 281, 292-294, 29F-2A1 and 2B4 are explicitly retained in the
updated frontier. The 49 linked fields have been inventoried; the last
row's scale constant is shifted from native +2A0 to candidate +2A2, so
full strict replay is not yet possible. Remaining differences include the
initial positioned-ID store and local frame allocation. Both exact owners
in the MeshEffects context cold-replay successfully; the additional wide
positioned-ID consumer build was terminated and remains pending. Evidence:
`.analysis/gpt-web-20261214w/column-selected-final.log` and
`column-final-cold.log`.

The loop now advances the vertex pointer before incrementing the column
index, matching the last two native latch instructions at +2F4/+2F7.
The 998-byte candidate retains 82 masked residuals (down from 86), and
both same-context exact owners pass cold replay. Other tested local and
positioned-ID lifetime variants were unchanged or regressed; retain the
current 24-byte frame. The shifted final-row constant and wide positioned-ID
consumer remain open. Evidence: `.analysis/gpt-web-20261214x/column-selected.log`
and `column-cold.log`.
