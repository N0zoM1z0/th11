# Complete scene and secondary-object clearing

Seven complete source mappings cover 1,291 target bytes. Five owners are exact
(576 bytes). `ClearSceneProjectiles` is exact only in the wide link
(`probes/wide-context.cpp`); the others use the clearing family.
`ClearSceneProjectile` became exact once 455B10 was declared as the member
`AnimationFileView::CreatePositionedVmId`: native callers push the file
before the hidden result pointer, which is the member-function order. Scene
projectiles are the2000-record pool at global4A8D68+64/stride910; these are distinct
from the player's256 records of6C bytes. Original class/TU and game-versus-engine
origins remain indeterminate.

| Owner | Address | Full target | Current result |
| --- | --- | ---: | --- |
| ClearSceneProjectile |40AE90 |242 | Exact (clearing family); five fields |
| ClearSceneProjectilesInRadius |40AF90 |334 |328 bytes, 68/93 aligned (wide link) |
| ClearSceneProjectiles |40B5C0 |99 | Exact (wide link); three fields |
| SceneClearOutside |40B8A0 |93 | Exact; four fields |
| ClearSecondaryActorsInRadius |412990 |381 |375 bytes, 92/111 aligned (wide link) |
| ClearSecondaryObjectsInRadius |424FE0 |95 | Exact; one field |
| ClearSecondaryObjects |425040 |47 | Exact; one field |

Direct local mapped-text-attested Ghidra full reviews and independent complete
PE decoding establish all seven flows, references, neighbors and returns. Three
new reviews cover individual242/57 instructions, rectangle93/31 and actor381/111;
all have empty foreign-interior sets. Existing four boundary/origin decisions
remain unchanged. The47-byte traversal retains its three internal alignment bytes.

The scene record has flags0/kind4, VM8, position43C, width45C, timer464,
clear script4A4 and state4B2. Individual clear accepts states1/2, tests viewport8,
sets event1/state3, optionally creates a positioned VM at layer16 and resets the
timer. Outside records receive flag8. Allocation results receive no new guard.

Spell phases9E..A1 under active flag1 make whole-pool clear return early, whereas
radius clear rounds radius/3 to float and continues. The radius loop preserves
float dx/dy, rounded width/2+radius and float sum-of-squares. Its ordered greater
rejection leaves unordered comparisons on the clear path. The actor radius helper
instead accepts only ordered less/equal after radius+16, subtracts99999 through
the actual wrapped/scaled counter, and preserves the separate viewport2/drop gate.
Both use the real kind8 drop with colorFFFFFFFF/angle-1.5707964f/speed0.6f.

The secondary-object manager at4A8E94 has first18 and copied position45C/460/464.
Objects have next8/stateC. Both loops snapshot next before calling through the
actual virtual slot14 or1C and skip state1. Radius results accumulate with wrapped
32-bit addition; whole-list clear returns1. The abstract physical interface only
calls these reviewed slots; uncalled slots carry no original signature claim and
no fake method bodies are implemented.

A single combined bounds predicate recovers the native93-byte rectangle body;
four separate early returns give93/55 and are not adopted. Reordering the natural
pool iteration to pointer increment then countdown and retaining explicit actor
next locals gives current342/218 and378/70, with the native RET12. Every owner
agrees on all direct/virtual call multiplicities and return cleanup. Remaining
non-exact gaps include frame/save scheduling, allocator input registers and the
positioned factory's file/hidden-result stack order. No ABI workaround is used.

Strict cold VC9 /O2 /Ob1 /GL proof binds source/header/support/tool/producer and
PE/MAP/PDB receipts, complete unique public primary-TU ownership and all bytes.
Rectangle DIR32 fields14/29/51/67 bind doubles-192/192/0/448 at
497EC8/497EA0/497EC0/497EB8; all target/emitted8-byte payloads agree. The object
owners each have one DIR32 at1 binding4A8E94. Dynamic virtual calls add no absolute
field. All three owners pass235 bytes/six fields. Recursive input contracts select
zero affected prior units: only new source/header/probe files are introduced.
No full cohort, broad runtime or unchanged-infrastructure suite is run.

Canonical artifacts are in `build/match-linked/SecondaryClearing/`.

## Horizontal-band variant (2026-11-17)

`ClearStageAuxiliaryHorizontalBand` at 40B0E0 now has complete 300-byte
natural C++ in `src/StageAuxiliaryHorizontalBand.cpp`. It shares the
scene projectile pool and real clear/drop helpers above, but selects
a horizontal X interval and a downward Y threshold rather than a
radial distance. After the 2000-record scan it calls the separate
302-byte actor-band function at 412B10. This source addition is
non-exact and does not change the shared exact clearing producers.
See [STAGE_AUXILIARY](STAGE_AUXILIARY.md).

## Actor horizontal-band clearance (2026-11-17)

`src/SecondaryActorHorizontalBand.cpp` now owns the full native
0x412B10..0x412C47 extent (312 bytes: 302 instruction bytes and 10
in-function alignment bytes). It traverses the actual
`g_SecondaryMaster->first` actor list, retains the next pointer across
side effects, checks actor state flag 0x800, and accepts only an
**closed** X interval (ordered comparisons) and a strict Y-below-center test. These bounds
are not the radial formula used by `ClearSecondaryActorsInRadius`.

Accepted actors lose 99999 from their native counter; flagged counters
update their scaled field and recompute the integer result with signed
division by 7 and a baseline. An unflagged counter subtracts directly.
For eligible actors, an independent viewport helper at 419920 decides
whether the standard kind-8 drop can spawn. The helper is a real
thiscall member on the three-float point, separate from
`SceneClearOutside` at 40B8A0. This owner returns void using RET12.

The complete original code and two call targets were inspected; the
natural C++ compiles under pinned VC9. Its original TU and linked
machine-code equality remain open. The adjacent viewport leaf is a
separate owner.

### Exact native actor viewport member (0x419920)

The 93-byte viewport test called by `ClearSecondaryActorsInHorizontalBand`
is now recovered as natural C++
`SecondaryActorViewportPoint::IsOutside(float, float) const`.
Its native thiscall receiver arrives in ECX, the two half-extents are
stack floats, and both returns use RET8. It rejects positions whose
expanded bounds are outside `[-192,192] x [0,448]` using the observed
ordered inequalities. The synthetic layout-compatible class view
asserts no original source class identity.

Pinned VC9 RTM normal-COFF compilation plus strict cold replay of the
**complete 93-byte owner** gives 93/93 matching bytes. All four DIR32
fields match their reviewed native double literals: -192 at 497EC8,
192 at 497EA0, 0 at 497EC0 and 448 at 497EB8. No operand masking,
padding or assembly is used. Canonical match unit:
`secondary-actor-viewport-outside`. Native TU/type attribution remains
indeterminate despite the byte-exact codegen.

## Retaliating actor-radius postpass (0x412C50, 449 bytes)

`src/SecondaryActorRetaliationRadius.cpp` now restores the complete
449-byte target owner called by the mode-1 scene-projectile radius
routine `CullStageAuxiliaryActorsInRadius` (40B210). This is distinct
from the previously maintained ordinary `ClearSecondaryActorsInRadius`
at 412990.

The function iterates `g_SecondaryMaster->first` and snapshots the
next node before modifying an actor. Only state flag 0x800 allows an
actor. The distance test uses float-rounded X/Y deltas and accepts
**only ordered** `distanceSquared <= float(radius+16)^2`; this
differs from the scene-projectile pool's ordered-greater rejection.
An accepted actor loses 99999 from its native `SecondaryCounterView`,
preserving the wrapped/scaled division-by-7 path when flags bit0 is
active.

Before launching retaliation, the target performs four **inline**
viewport bounds tests on the actor's actual world position using the
native double value 2.0. It does not call the separate exact 93-byte
viewport member. If visible, it normalizes actor world.angle plus the
double encoding of float pi, writes the resulting float to the
game's descriptor at 4A3A50+14, calls the real
`SpawnSecondaryProjectile` with that descriptor and the live player,
then optionally spawns a kind-8 drop. It does not call the generic
actor clearing helper or a synthetic projectile factory.

Ghidra and independent PE decoding cover all 449 bytes, all direct
calls and the terminal RET12, with no external interior entry. VC9
source compilation succeeds. The owner is natural C++ with no
ASM/padding, but its linked /GL private register choices and
full relocation-aware equivalence are still open.

### Focused LTCG comparison of both retaliation-radius bosses

The new `auxiliary-scene-radius-frontier` and
`auxiliary-actor-radius-frontier` compile the real mode-1 caller
and the two radius source functions under pinned VC9 `/O2 /GL`,
without a full-game replay. Their current complete PDB contributions:

| Original owner | Native | Current candidate | Normalized native keys aligned |
| --- | ---: | ---: | ---: |
| 40B210 scene retaliation | 395 | 397 | 85 / 107 |
| 412C50 actor retaliation | 449 | 441 | 121 / 125 |

The scene owner no longer stores the orientation in an unnecessary
float temporary *before* adding pi; the native performs the addition
first, then rounds to float for `NormalizeAngle`. Its source directly
addresses the original projectile's position instead of holding a
long-lived position reference, preserving the native record-base
lifetime and improving 81/107 to 85/107 aligned keys.

The actor owner now references the containing actor directly, avoiding
an extra long-lived `state` alias and recovering the native +0x25BC
flags addressing. Its viewport expression uses the native negated
`<= / >=` disjunction, so unordered/NaN components do not trigger
any of the four rejection comparisons. This is different from a
conjunction of `> / <`, which rejected NaNs. The revised source
improves alignment from 114/125 to 121/125.

A diagnostic link adding both real `SecondaryPattern.cpp` and
`SecondaryPlayerDrop.cpp` made the actor candidate 419 bytes and
116/125 aligned keys, a poorer result; it was not retained in the
manifest. Exact codegen remains open, especially the original
private register passing for spawning projectiles and drops.

## Full 537-byte scene boundary-effect scan (2026-11-17)

`src/SceneProjectileBoundaryEffects.cpp` now restores
`UpdateSceneProjectileBoundaryEffects` (40B3A0..40B5B8).
This large function is not a simple offscreen predicate: it tests
up to 2,000 scene-pool projectiles against a live scene rectangle,
can mark each accepted projectile, optionally spawn a drop, publish
a new positioned VM and choose its sprite.

The pool header has scene center at +44/+48 and dimensions at
+50/+54. Both halves are calculated with the original double 0.5,
then float-rounded for the rectangle boundaries. Each active
projectile (state neither zero nor three) supplies its center
at +43C/+440 and dimensions +45C/+460. Unlike the region halves,
the projectile half extents remain in wide x87 intermediates until
the final float-rounded minimum/maximum coordinates. The native
ordered separation tests reject only strict separation, not unordered
coordinates. The whole scan
returns immediately during spell phase 0x9E..0xA1 if flag bit0
is active.

On intersection, the function sets the projectile's flag bit3.
When effects is nonzero, it spawns the standard kind-8 drop
before creating a positioned VM from the scene file at pool+46D674,
script 0x5D, layer 0x16. It looks up the new VM in the
renderer, reads the original projectile sprite pointer at +3B4,
and chooses one of the native index tables: +4A5670 for sprite
width up to 16, +4A56B0 up to 32, +4A56D0 above 32. The signed
table index is the projectile's short at +90E; the chosen value
is written to the new VM's spriteIndex at +374. Finally the
projectile's +4BC field is zeroed. The existing VM lookup
is not replaced by a fake null-safe function.

Ghidra and independent PE decoding support the complete 537-byte
owner (147 native instructions), all three external calls and
the original return. Pinned VC9 /GL compilation succeeded.
Its original translation unit, private allocation and strict byte
equivalence are open, so this adds source coverage but no exact credit.

### 2026-12-11: scene boundary arithmetic and call ownership

The scene pool is captured once before the spell gate and is also the
source of the animation document at +46D674. Compute both minimum
coordinates before the maximum coordinates, retaining the unrounded
projectile half products and the native ordered rejection. Passing the
positioned VM result directly to the lookup recovers the dereference of
the hidden result pointer. Advancing the projectile pointer before
decrementing the count restores the native loop-tail instructions.

The selected cold dispatcher context includes the real player-drop
implementation and its existing independent variable-input probes.
The scene scan improves from 552 bytes to 538 (native 537); it has
147 instructions and three call sites, matching the native counts.
Stack allocation remains 0x38 versus native 0x3C, and private drop and
VM argument allocation and sprite-table scheduling remain unresolved.
This is not a byte match. The two existing exact consumers, record
emission and host-vector reset, pass cold replay. Evidence:
.analysis/gpt-web-20261211-next/scene-cold-disasm.txt, scene-trials*.log,
scene-affected-emission.log and scene-affected-vector.log.

### Actor radial displacement storage (2026-12-11)

The 412990 actor radius helper now groups the two rounded displacement
components in a SecondaryVector2. The native X/Y homes at stack+14/+18
and reused expanded/distance slot at +10 are recovered in the real
drop-producer context. The complete cold primary owner is 377 bytes,
110 instructions (native381/111); six more operand-sensitive instruction
keys align than in the scalar-local control. The actual dispatcher
link has the same six-key improvement, with unchanged owner metrics.
The receiver allocation, frame size and drop-call ABI remain open.
All four exact units in the existing clearing context pass; other
shared-source consumers remain pending. See .analysis/gpt-web-20261211-resume13/
radius-cold-disasm.txt, radius-wide.log and radius-affected.log.

### Retaliation-radius displacement and real clearing calls (2026-12-14)

The pool base is read before testing the spell's radius reduction, as in the
native 40B210 entry. Both radius owners keep their two rounded displacement
components in the existing SecondaryVector2 layout, as does the ordinary
actor radius clearer. The scene owner's angle is the already reviewed
BulletBoundaryView::angle at +458, rather than a fresh untyped offset.

The two focused contexts now link the real ClearSceneProjectile,
SceneClearOutside and NormalizeAngle implementations. In the same current
operand-sensitive diagnostic, the scene owner improves from 397 bytes and
72/107 aligned instructions to 391 and 93/107 (native 395); the actor owner
retains 441 bytes and improves from 108/125 to 116/125 (native 449).
Both retain 18 decoded address fields. The remaining spawn/drop private
conventions and stack slots prevent exact replay. The common exact auxiliary
effect dispatcher passes its complete affected cold replay.
Evidence: `.analysis/gpt-web-20261214f/auxiliary-*-radius-frontier-selected-diag.log`
and `radius-affected-cold.log` in the same directory.

### Horizontal-band clear: full manager-relative owner (2026-12-14)

Use the full actor-manager receiver for the state flag and world-position
access, rather than retaining a derived state-base reference. The native
manager-relative offsets and loop entry/exit now survive LTCG. The focused
context links the real player-drop body and the independently exact ordinary
viewport member. The cold contribution is 312/312 bytes (previously 297),
with 139 masked residuals rather than 256; 129 old differences are cleared
and 12 new positions recorded. Both calls and six of seven linked fields
have their original offsets. The angle constant is displaced by three bytes.
The full owner remains nonexact: the ordered X comparisons, point register,
and private drop argument allocation still differ. No existing exact unit
includes this source. Evidence: `.analysis/gpt-web-20261214-next10/band-selected-cold.log`,
`band-direct.log`, `band-new-residuals.txt` and `band-strict.log`.

### Scene band clear: real actor postpass and ordered rejection (2026-12-14)

The scene-pool owner at 40B0E0 now calls the maintained void
`ClearSecondaryActorsInHorizontalBand` rather than the former incompatible
int-return declaration. Its three bounds comparisons reject ordered
out-of-range coordinates; unordered values are not rejected there, unlike
the strict ordered acceptance in the actor postpass. Capture the pool and
center before the mode-dependent width adjustment and retain the rounded
stack width. With the real scene-projectile, viewport, drop and actor
callees, the cold candidate improves from 292/300 bytes and 214 masked
residuals to 294/300 and 131. All 11 native fields are reviewed, eight at
their native offsets. The opening mode adjustment is aligned; the row
comparison/loop and drop-call argument scheduling still differ. Nine
existing exact consumers pass across seven scoped cold contexts. The
remaining extent gap precludes exact credit. Evidence:
`.analysis/gpt-web-20261214-next10/parent-selected-cold.log`,
`parent-fields.txt`, `parent-new-residuals.txt`, and the three
`parent-affected-*-cold.log` files.

### Actor band boundary correction (2026-12-14)

The two native X tests use TEST AH,41h followed by JP, accepting the
single C0 or C3 bit (ordered less/equal) and rejecting greater and
unordered. The Y test uses TEST AH,41h followed by JNE, accepting
only ordered greater center Y. Restore inclusive X bounds and strict
Y in C++. Both X masks now match the native instructions; one residual
position clears (312 bytes, 138 residuals). The scene-band caller
remains 294/300 bytes with 131 residuals after a cold rebuild. Evidence:
`.analysis/gpt-web-20261214-next11/band-closed-cold.log` and
`band-parent-cold.log` in the same directory.
