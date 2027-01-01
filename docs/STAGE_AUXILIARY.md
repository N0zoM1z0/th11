# Auxiliary stage instance, chains and lifetime

The Japanese TH11 v1.00a target has a separate 0x4A0-byte auxiliary stage
instance, published at global 0x004A8D64. It is **not** the primary 0x3158-byte
stage. The complete native bodies and references were inspected with direct
Ghidra, including the two callback targets missing from its provisional
function inventory.

| Native owner | Bytes | Reconstructed C++ |
| --- | ---: | --- |
| 4061B0 | 173 | RegisterStageAuxiliaryChains |
| 406260 | 477 | StageAuxiliaryView destructor |
| 406440 | 105 | CreateStageAuxiliary |
| 4064D0 | 7 | StageAuxiliaryUpdateCallback |
| 4064E0 | 6 | StageAuxiliaryDrawCallback |
| 4064F0 | 28 | DestroyStageAuxiliary |

These **796 complete target bytes** now have natural C++ definitions in
`src/StageAuxiliaryLifecycle.cpp`. They are source reconstructions, not
exact-codegen matches. The original source class and TU boundaries remain
unknown. The current C++ class is a verified physical-layout view; its
construction and destruction should be checked under a proper VC9 /GL caller
context before claiming original code generation. In particular, the destructor
has an SEH prologue and still needs full EH ownership validation.

`DestroyStageAuxiliary` (4064F0) is exact as `destroy-stage-auxiliary`
(2026-12-14) in the auxiliary storage constructor context: the global load,
the destructor call and operator delete replay with zero byte differences.
The other four definitions now have measured `-backlog` frontiers in
`config/frontiers.toml`.

## Construction and callbacks

The two timers at +14 and +28 have their initialization flag at +24 and +38.
The 0x434-byte embedded VM begins at +48 and has its own real constructor.
Creation first constructs those members, then clears **all 0x4A0 bytes** of
the instance, sets flag bit 1 and publishes the global pointer. That reset
overwrites VM constructor state; do not "repair" it in the reconstruction.
The factory calls the registration helper even after a null allocation.
Any nonzero registration result causes destruction and deallocation.

The registration helper allocates two 0x24-byte chain elements with the
observed seven-field initialization, sets flags `|=3`, installs callbacks
at 4064D0 and 4064E0, and registers priorities **17 and 33**. The callbacks
are respectively a 7-byte ECX-to-EAX tail adapter into 406620 and a 6-byte
constant-one return. The stage pointers are stored at +8 and +C after
registration; null chain allocations are not preemptively guarded.

## Destruction

When +3C is nonzero and the character/partner index condition is 5, the
destructor first releases animation ID +40, zeros it, and calls
`AddRuntimeGamePower(10)` at 420A00. It then unconditionally releases +40 and +44 in
order and zeros each. The releases use the existing exact
`ReleaseSecondaryAnimation(AnimationVmId)` implementation at 4562E0.

The update chain +8, draw chain +C, and auxiliary overlay chain +49C are
unregistered in order. Each removal captures the chain manager, conditionally
enters runtime critical section 0 when flag 8000 is active, unregisters, and
**retests** the flag independently before leaving. A helper can change this
flag between the two tests. The stage singleton at 4A8D64 is then cleared,
the binding block at +480 is released and deleted, cached data +47C is freed,
and the embedded VM destructor frees its storage pointer at **+448**
(VM offset +400). The conditional free/zero order is significant.

The 28-byte global destroy entry captures the current singleton once, checks
for null, then destroys and deletes it. The resource allocation size and
member offsets are enforced in `StageAuxiliary.hpp`.

## Next work

Reconstruct the other six mode-specific updater bodies and their original
/GL owner context before refining private register allocation for these lifecycle
functions. Build locally only the affected source; do not conflate native
semantics, exact code generation, and complete executable closure.

## Main auxiliary update, 0x406620 (2026-11-17)

The update callback at 4064D0 copies ECX to EAX and jumps to **406620**.
Ghidra did not promote the entry to a function. A direct original-PE
Capstone decode establishes a complete 232-byte owner: 208 code bytes at
406620..4066EF and the six 32-bit jump-table entries at 4066F0..406707.
CC alignment follows; there are no externally owned table entries.

The natural C++ `UpdateStageAuxiliary` now preserves the native state
machine. Inactive state (+3C == 0) returns 1 immediately, without advancing
the timer. State 1 dispatches six modes by
`g_MeshEffectSelection0 * 3 + g_MeshEffectSelection1`. A mode-specific
nonzero return clears +3C and returns 1; a zero return, an out-of-range
index, or a non-one active state advances the timer at +14 before returning 1.
Only mode 0's callee, `UpdateSecondaryEffect` at 45DE30, is source-present;
the other five calls remain legitimate external source boundaries.

The physical singleton is the **existing** `g_MeshEffectEnemy` at 4A8D64,
not a newly allocated independent global. The auxiliary constructor,
destructor, and global destroy have been revised to use this established
owner, and the character/partner selection names now reuse the already
maintained secondary-gameplay globals. This addresses semantic ownership,
not exactness. Native private EAX/EBX/EDI call registers and the generated
jump table still need a realistic original VC9 /GL producer comparison.

## Two recovered medium-sized mode updates (2026-11-17 continuation)

Both paths now live in `src/StageAuxiliaryModeUpdates.cpp`, after direct
Ghidra review of the complete target spans (zero foreign interior xrefs,
independent RET/CC boundaries). Both use the *existing* actor singleton,
renderer VM-ID lookup at 4561E0, and the real
`EndSecondarySpecialState(40)` function. Missing VM lookup sets animation
ID +40 to zero, **still invokes the state transition**, then returns -1.

- **Mode 1 (0x407AC0..0x407B2C, 109 bytes).** With a live VM, it
  updates the effect via the native 407B50 boundary. When timer +18 reaches
  200, it plays sound 0x26, queues the additional sound pulse and signals
  the animation at the address of the ID +40 *once*, before adding the
  growth step +494 to radius +490. Subsequent frames continue radius growth
  without repeating the once-only actions.
- **Mode 4 (0x4071A0..0x40720A, 107 bytes).** Every tenth timer frame
  strictly inside 1..50, it queues positional sound 0x26 using origin.x at
  +484. It always calls the existing 4073B0 effect boundary with a live
  VM, and then copies the VM's float scaleY (+40) to radius +490.

The auxiliary physical layout now gives semantic names to origin +484,
radius +490, radiusStep +494 and transitionActive +498, retaining size
0x4A0 and all field offsets. These are **source-complete but not exact**
linked-machine-code owners. Their mode-effect callees 407B50 and 4073B0
remain separate restoration tasks.

## Mode 3 mesh jitter (0x406D10, 356 bytes)

`src/StageAuxiliaryMode3.cpp` reconstructs the complete 356-byte native
mode-3 updater. The native first resolves animation ID +40. An absent VM
clears that ID and returns -1 **without** releasing the mesh; this is
distinct from mode 2. After frame +18 exceeds 90, it signals the current
animation at its ID's address, releases/deletes binding +480 when present,
zeros it and returns -1.

During earlier frames it updates the X coordinates of **two distinct mesh
rows**: for each column `i` strictly before `mesh.columns-1`, it samples
the original text RNG twice and updates vertex
`[mesh.columns+i]` and vertex `[2*mesh.columns+i]`, respectively,
from the parallel source-position X coordinates. The randomness is an
unsigned 32-bit value transformed by `sample * 2^-31 - 1`, rounded to float,
then multiplied by 8 and rounded to float again. It does **not** perturb
Y/Z, and it does not reset vertices from scratch. The separate 212-byte
mode-3 collision/effect helper at 406F90 runs after the loop. Original
signed/unsigned bounds are retained without adding null checks.

Direct Ghidra review covers the complete 406D10..406E73 body, six callees,
all returns, zero external interior references, and following CC bytes. The
VC9 source compiles; its private EBX/ESI allocation and exact byte equality
are still open.

## Mode 2 radial deformation boss and two radius-clearing leaves

The 665-byte `UpdateSecondarySpecialMode2` at 407D10..407FA8 now has
natural C++ in `src/StageAuxiliaryMode2.cpp`. Two separate 84-byte helpers,
`UpdateStageAuxiliaryMode5Effect` at 4079C0 and
`UpdateStageAuxiliaryMode2Effect` at 408010, live in
`src/StageAuxiliaryRadiusClearing.cpp`.

Mode 2 looks up animation ID +40 and **always** calls the existing
`EndSecondarySpecialState(40)`, including on VM lookup failure. A missing
VM releases and deletes binding +480 when non-null, clears that field and
returns -1. A live VM copies the real player position (+87C at the global
player owner 4A8EB4) to the auxiliary origin +484, then calls the genuine
VM position publisher and the 408010 radius-clearing helper. The mode
subsequently stores the VM's scaleY at +40 into auxiliary radius +490.

The grid's working radius is `float(radius + 0.5*radius)`. Its center
is `(origin.x+224, origin.y+16, origin.z)`, and reset bounds start at
`(origin.x-radialRadius-20, origin.y-radialRadius-20)`, with square side
`2*radialRadius+40`. The source retains the observed separate position
pointer capture before reset and vertex pointer capture afterward.

Each mesh point computes rounded XY distance and remaining radius.
Negative **or unordered** remaining distances clear vertex alpha.
Inside points use full vertex color **0xFFFF4040**, proven by the native
`MOV` (Ghidra reports an ambiguous `-NAN` instead). The normalized
three-component displacement is scaled by
`float((remaining/radiusSquared)*64)`, applied to vertex X/Y, and both
position and vertex Z are set to zero. No extra guards are introduced for
zero radius or unusual floating-point inputs.

The two distinct 84-byte clearing helpers each read
`(~spell.flags)&1`, call `ClearSceneProjectilesInRadius` using the
current radius and filter 1, **re-read** spell flags after that call,
and pass the new mask to `ClearSecondaryObjectsInRadius`.
The native keeps these two separate owners; they are not collapsed into
one compiled symbol. These 833 bytes have natural source and VC9 source
compilation, but no full linked byte-exact claim.

## Mode 5 stage-fade and player-spell boss (0x407720, 636 bytes)

`src/StageAuxiliaryMode5.cpp` restores the complete mode-5 native
owner, with 191 instructions, 13 distinct call targets, all returns and no
foreign interior xrefs. It checks animation ID +40 but updates stage-primary
tint +2328 **before** testing whether the VM is missing:

- With the second timer +2C above 1, grayscale is
  `(timer * 96)/30 + 32`.
- Otherwise, age +18 at least 890 uses
  `((age*3 - 2670)*32)/30 + 32`.
- Age below 30 uses `128 - (age*96)/30`. The remaining active
  window sets color `0xFF202020`.

The grayscale uses the observed OR/shift packing with opaque alpha, **not**
a saturating byte pack; signed integer division truncates toward zero.
A missing animation clears player flags bit2, queues positional sound 0x33
using the real player X position, awards 10 power and refreshes the player
emitters using a fresh player-root read, returning -1.

With an active VM the function copies the real player position to the
auxiliary origin and calls the existing animation-position helper. It starts
the transition if player bit2 is clear or player mode is 4 or 2: update
spell state, increment the shared event counter, set player mode1, then
lazily initialize the second timer from zero to frame1. That branch queues
sound0x26 and creates a real damage region at the origin with radius32,
growth20, frame30 and damage75.

While the second timer is positive it clears player bit2, signals the
current animation, executes the now-source-present 84-byte mode-5 radius
clearing, adds radiusStep to radius, advances **that** timer and sets
secondary special state40. Only afterward does it test if the timer
exceeds30. Completion clears player bit2 again, releases animation
ID+40, zeros the ID and returns -1; the outer auxiliary update owner
then clears effectActive. Otherwise mode5 returns0. This preserves
the native order and does not suppress repeated timer/flag side effects.

The VM, spell and timer calls reuse existing maintained C++ contracts.
`MeshEffectEventView` retains its original global symbol type through a
local physical counter view; no second global or synthetic VM pool was
introduced. Private native LTCG ABI and byte equality remain non-exact.

A warm link with the current verified emitter reset still gives 636 bytes
and 21 differences after replaying all 26 field roles at their emitted
sites. Adding the real item updater as another reset caller does not change
the mode-5 receiver from EDI to native EBX. The first tint still loads the
stage root at `+0x48` instead of `+0x49`.
Evidence: `.analysis/mode5-next/mode5-native-emitter-caller-goal39.log`.

## Mode-1 and mode-4 effect postpasses (475 bytes)

Two more previously source-less call targets are now natural C++:
`UpdateStageAuxiliaryMode1Effect` (407B50, 85 bytes) and
`UpdateStageAuxiliaryMode4Effect` (4073B0, 390 bytes).

The mode-1 effect first invokes the real 395-byte stage-actor clearing
boundary at 40B210 with the auxiliary origin, radius **96** and current
spell flag mask `(~flags)&1`. It **reloads** the flag after that call,
then invokes `ClearSecondaryObjectsInRadius` with the 96-unit radius,
`mask|2` and final filter 1. The 40B210 callee retains independent,
source-open ownership; no invented body or ASM proxy is supplied.

Mode 4 reads the externally maintained five-ID table at native 4A3DFC:
initially `{48,50,52,54,56}`. For each ID it looks up the auxiliary
animation through the renderer's two real VM-ID lists and starts traversal
from the root VM's **embedded drawNode at +0x10**, *not* the bound-VM
`related` pointer at +0x14. A matching **signed** 16-bit child script
ID triggers a three-vector sum at +3DC/+3E8/+3F4, then subtracts
(224,16) from X/Y before clearing scene projectiles at the child VM's
Y scale (+40). A separate spell-mask read follows that first call
before clearing secondary objects. The table remains an external,
writable global rather than being hardcoded into the source.

The original mode-4 owner is 390 bytes, comprising 387 classified Ghidra
body bytes plus three internal alignment bytes. The source adds no
alignment/padding instructions. Native null-VM and null-child behavior is
not "repaired" with guards that would change its control flow. Full
linked VC9 /GL codegen and dependency closures remain open.

## Mode-3 clearing and area dispatch (0x406F90)

The 212-byte mode-3 postpass, now implemented in
`src/StageAuxiliaryMode3Effect.cpp`, runs three separate clear passes:
a 48-unit projectile-radius pass (40AF90), a 32-unit horizontal-band
pass (40B0E0), and a second 48-unit object-radius pass (424FE0).
The native function reloads the spell's `(~flags)&1` mask between
calls rather than reusing a potentially stale value.

It next passes the auxiliary origin with **224 subtracted from Y** to
the 114-byte area dispatcher at 424F30. The accompanying extent
vector stores X=32 and Y=448. The native 406F90 body does **not**
initialize the third float component, although the downstream
dispatcher reads it. The source leaves that component unspecified
instead of inventing a Z value. The area-dispatch target is a
separate source owner, not part of this 212-byte function.

The direct Ghidra review covers all 212 bytes, four call targets,
the final return and following alignment, without foreign interior
references. The VC9 source compiles; original /GL private ABI and
exactness are not established by this local compile.

## Area virtual dispatch (0x424F30)

`src/StageAuxiliaryAreaDispatch.cpp` now covers the complete 114-byte
region dispatcher used by mode 3. It reuses the **existing** secondary
clear manager at global 4A8E94, publishes the origin to +45C/+460/+464
and the three-float area extent to +468/+46C/+470, then walks the
manager's linked list at +18, saving each next pointer (+8) before
calling a subscriber. Objects with state +C equal to 1 or a zero
enabled byte at +69 are skipped.

The eligible object's **native virtual slot +18** receives
`(origin, extent, effects, 1)` as a C++ member call; its signed
return value contributes to the wrapped 32-bit sum. The original
function ends with `RET 4` and never clears the manager's published
area. The local physical C++ subscriber view declares the observed
virtual slots but does not implement imaginary functions or introduce a
second global storage owner. The existing shared
`SecondaryClearObjectView` remains unchanged so its six exact scoped
owners are not perturbed.

Full native boundaries, caller, return and adjacent CC were reviewed,
and the natural VC9 source compiles. This is 114 additional bytes of
source coverage, not a strict original /GL codegen match.

## Horizontal-band scene-projectile clearing (0x40B0E0)

The complete 300-byte target function at 40B0E0..40B20B is now
`ClearStageAuxiliaryHorizontalBand` in
`src/StageAuxiliaryHorizontalBand.cpp`. The source reuses the
existing `SceneClearProjectileView` at +64 in the 2000-entry pool
with native stride 0x910, instead of creating another projectile
layout. An active spell in phases 0x9E..0xA1 divides the supplied
half-width by 3.0 and rounds it back to float.

Only live, non-3 state projectiles with kind zero can qualify.
The native accepts those whose X is in
`[center.x-halfWidth, center.x+halfWidth]` and whose Y is at or
below the supplied Y threshold. Qualified entries call the real
`ClearSceneProjectile`, then conditionally spawn the standard kind-8
drop if the 2-unit viewport test accepts and effects are requested.
After visiting all 2000 records, this function calls the separate
302-byte actor-band owner at 412B10 with the original center,
possibly reduced width, and effect mask. It returns zero via RET12.

The full Ghidra body, call graph, return and subsequent alignment
were reviewed. The pinned VC9 source compiles, but byte exactness
remains open. The actor-band callee at 412B10 is the next source-open
dependency in this chain.

## Retaliating scene-projectile radius clear (0x40B210)

The formerly source-less 395-byte game function at 40B210..40B39A
now has natural C++ source in `src/StageAuxiliaryRadiusActors.cpp`.
This is the companion to the horizontal-band clearer, but it also
**spawns a new secondary projectile on each visible hit**.

It scans all 2000 source projectile records, skipping state 0/3
and nonzero kind. In the active 0x9E..0xA1 spell phase, the radius
is divided by 3 and rounded to float before scanning. For each
eligible record it compares rounded XY squared distance to
`(float(width*0.5 + radius))^2`, preserving the native ordered
greater-than rejection (unordered comparisons remain on the
clearing path). Accepted records call `ClearSceneProjectile`.

If the original 2x2 viewport gate accepts, the function reads
the original projectile's float orientation at +458, adds the
double-precision value of float pi, rounds, and normalizes through
`NormalizeAngle`. It writes the resulting float to the angle
field of the real game descriptor at **4A3A50+14 = 4A3A64**.
Then it invokes the genuine `SpawnSecondaryProjectile` with that
descriptor, the real player at global 4A8EB4, the original point,
and context zero. Only *after* the spawn, when effects is nonzero,
does it also produce a kind-8 drop. The updated descriptor and
spawn order are not interchangeable with an ordinary radial
bullet-clear implementation.

The function finally calls the separate 449-byte enemy/actor
radius owner at 412C50 with the (possibly reduced) radius and
effects, and returns zero via RET8. The original span contains
392 classified code bytes and three alignment bytes; natural
source adds no padding. Full /GL register allocation and
relocation-aware equality remain to be established.

## Corrected mode activation and fifth-mode initialization (2026-11-17)

Native 406510 is the 268-byte six-way special activation switch
(including the internal jump table). Its receiver comes from
**4A8D64** (`g_MeshEffectEnemy`), and every initialization branch
receives that **auxiliary-stage object**, not the player at 4A8EB4.
The existing natural C++ had incorrectly used the player pointer for
both the owner state and each dispatch argument. That is now corrected
in `src/SecondaryPlayerSpecialActivation.cpp`. The positional
sound at 406596 separately samples the real player's X coordinate.
Neither the player object nor the global storage owner has been
duplicated. Original switch register allocation and matching remain
open, not byte-exact.

The mode-five initializer at **407680..40771E (159 bytes)** now has
real C++ in `src/StageAuxiliaryMode5Initialization.cpp`. It receives
the already selected auxiliary owner (native ESI), stores radius=32
and radiusStep=10, copies the player's three-float +87C position to
auxiliary origin +484, and sets timer+28 to frame -1 through the
existing real timer view. It calls the game's genuine
`AnimationFileView::CreatePositionedVmId` with that origin,
script 0x3A and layer 0x16, stores the resulting ID at +40, and sets
bit 2 of the **player** flags at +8BC4. It returns 0.
Direct Ghidra review covers the entire contiguous 159-byte body,
one VM factory call, one caller, and no foreign interior references.
Pinned VC9 source compilation succeeds; the source's external
signature and original /GL register allocation remain to be verified
in its wider producer context.

## Mode-one and mode-four activation leaves (2026-11-17)

The previously source-open initializers at **407A40 (125 bytes)**
and **407130 (103 bytes)** now live in
`src/StageAuxiliaryMode14Initialization.cpp`.
Both take the real auxiliary stage receiver from the 406510
six-way dispatcher. They set radius=32, step=10, and copy the
player's position at global 4A8EB4+87C into auxiliary +484.
Both use the existing game factory
`AnimationFileView::CreatePositionedVmId`, pass the origin
rather than fabricating an animation ID, and update the shared
spell state and event counter at master+14.

Mode one queues sound 0x31 before creating animation script
0x21 on layer 0x16. Mode four has no extra sound and creates
script 0x2F on the same layer. The real spell-state helper at
4068C0 is shared; neither owner is substituted with a stub.

Direct Ghidra review covered the complete 125- and 103-byte
owners, original calls, return instructions and following CC
bytes, with no foreign interior entries. They both compile
under the pinned VC9 toolchain; register allocation, wider
LTCG ownership and byte-exact status are still open.

## Mode one and four activation bodies (2026-11-17)

`src/StageAuxiliaryMode14Initialization.cpp` now reconstructs both
source-open initialization owners in the six-way activation switch:

- `InitializeSecondarySpecialMode1` at 407A40..407ABC (125 bytes)
  receives the existing auxiliary owner (native EBX). It stores radius
  32, radiusStep 10 and the player's position, queues sound 0x31, then
  creates a positioned VM using player file+10, script 0x21/layer 0x16.
- `InitializeSecondarySpecialMode4` at 407130..407196 (103 bytes)
  receives that auxiliary owner in native ESI, initializes the same
  radius and player-origin values, but creates script 0x2F/layer 0x16
  without playing the initial sound.

Both call the already reconstructed `UpdateMeshEffectSpellState`
and increment the event counter at global 4A8D7C +14. They keep
the real player singleton at 4A8EB4 separate from the auxiliary
object at 4A8D64, and each returns zero. Their original register
allocation and source TU still need local codegen validation;
the complete natural C++ owners have compiled but are not byte-exact.

## Scoped LTCG initialization comparison (2026-11-17)

Mode-one and mode-four initializers retain the **original player-pointer
snapshot** obtained before the optional sound and VM-factory calls; an
intermediate refactor already restored this, and should not be replaced
with a helper which reloads global 4A8EB4 during each call.

Mode-five's 407680 owner does the opposite at one important boundary:
after its positioned-VM factory call it **reloads 4A8EB4** before
setting player flag bit2. The maintained C++ now makes that reload
explicit. No hidden fake registration object is used.

Two new focused `frontier=true` build units compile the real six-way
activation caller with the newly restored mode-one/four/five code:
`stage-special-activation-frontier` and
`stage-special-mode5-initialization-frontier`. The first emits a
244-byte PDB code owner versus 241 native code bytes plus three
alignment bytes and a 24-byte dispatch table (268 total); normalized
instruction-key alignment is 65/88 code instructions. The second
emits 158 bytes versus 159 native and 25/40 instruction keys aligned.
Both retain their full source and are **not exact proofs**. The
original compiler's private receiver registers and full jump-table
ownership remain open.

The preexisting 132/214-source wide exact-context families list
`SecondaryPlayerSpecialActivation.cpp` as a support input. They have
**not** been fully cold-replayed after the receiver fix; do not
describe their older receipts as fresh validation of these changes.
The scoped compile is the relevant local progress record.

## Independent six-mode effect dispatch at 4067A0

The 120-byte owner discovered in the gap inventory has 96 code bytes and
six absolute jump-table cells at 406800..406817. It tests effectActive
at +3C, selects character*3+partner, invokes the corresponding effect
body, and returns zero. It does not advance the timer or clear the
active flag like the separate updater at 406620.

The natural switch in StageAuxiliaryEffectDispatch.cpp, with the six
real callee bodies, first produced all 120 bytes and all 15 fields but
used ESI instead of EDI (12 differing bytes after field replay). Adding
the other actual mode callers did not change that result. Linking the
maintained scene and object clearing, actor-radius/band, area-dispatch
and VM-binding implementations in the same focused context restores
the native EAX entry and EDI saved receiver. All 120 bytes, including
the six local table entries, and all 15 reviewed fields now pass cold
strict replay. Other exact recipes are unchanged. Evidence:
`.analysis/gpt-web-close-20261213/aux-dispatch-final-strict.json`,
`aux-dispatch-cold.log` and `aux-effect-callee-refs.txt`.

## Independent retained constructor at 406180

The native construction operation is also inlined at 406454..40647F
inside CreateStageAuxiliary. All member offsets, the embedded VM call,
whole-object clear and singleton store correspond. The actual existing
StageAuxiliaryView constructor, retained by two independent placement-new
calls, emits its standalone ESI receiver and complete 47-byte body.
All three original address fields pass cold strict comparison. No existing
source or exact recipe needed to change. Evidence:
`.analysis/gpt-web-origin10-20261213/stage-aux-ctor-strict.json`.

### Retained ANM placement helpers (2026-12-14)

The independently bounded 115-byte owner at 407560 adds the three
AnimationVmView position vectors (+3DC, +3E8 and +3F4) and writes a
caller-supplied vector. The adjacent 4075E0 entry reads scale.y at +40.
Both match the fields consumed by the mode-4 auxiliary effect and
secondary special damage sampler, although neither retained entry has a
recovered incoming call or a proven original nominal class/TU.

The vector owner reproduces the native 24-byte frame, ECX VM, EAX output,
two rounded vector temporaries and the final three-word result copy with
a natural nested inline vector addition. Expanded aggregate expressions
produce 14 differences after operand commutation; explicitly naming the
first inline addition reduces that to eight. The nested value expression
gives zero differences over all 115 bytes. The 4-byte scale accessor also
passes in the same cold family. Neither owner contains address fields.
Evidence: `.analysis/gpt-web-20261214/retained-position-helper-chain-strict.json`
and `retained-scale-final.json`.

### Real mode-five positioned-VM call (2026-12-14)

Link the actual positioned animation factory, allocation, publication,
registry lookup and scene execution producers in the mode-five
initializer context. Its complete contribution improves from 158 to
159 bytes (the full native extent). All six independently decoded
native address fields now have explicit replay entries. The remaining
15 diagnostic differences are confined to the ECX/EDX permutation in
the player and timer lifetimes and the hidden-result argument setup.
Named ID values and file snapshots do not improve the retained source.
Only this frontier's context changed.
Evidence: `.analysis/gpt-web-20261214q/mode5-real-factory-diag.log`
and `mode5-selected-strict.json`.

### Mode 3 live mesh reads and rounded jitter (2026-12-14)

The mode 3 owner now links the actual auxiliary dispatcher, VM lookup,
signal, binding release and RNG bodies. The native EBX receiver is
retained. Each random draw precedes a fresh read of the mesh's columns
and source array; both the centered sample and the scaled displacement
are read at their float rounding boundaries. These changes retain the
356-byte extent and reduce the masked residual from 296 to 28 bytes. All
seven call roles agree; the first VM lookup field remains displaced by
two bytes. Other residuals are entry/loop register scheduling. The sole
existing exact consumer, dispatch-stage-auxiliary-effect, passes scoped
cold replay. Evidence: `.analysis/gpt-web-20261214ae/mode3-final.log` and
`mode3-affected-cold.log`.

Four independent normalized-angle operations at 405AE0, 405F60, 405F80
and 433BC0 now pass their complete 20/30/30/20-byte cold comparisons. The
ordinary source assignments, additions and subtractions retain the float
rounding boundary and call the real NormalizeAngle at 458ED0. All four call
fields replay. Original nominal ownership is unknown. Evidence:
`.analysis/gpt-web-20261214ae/angles-cold.log`.

### Exact mode 3 clearing postpass (2026-12-14)

The complete 212-byte owner at 406F90 is exact in the real mode 3 caller
and clearing context. Independent clearing arguments retain the native
private register interfaces rather than constant-only specializations.
The four real calls, four spell-root references and six float/double
literal references are verified. The existing uninitialized third extent
component is preserved, not assigned an invented value. Scoped cold
proof: `.analysis/gpt-web-20261214af/mode3-effect-cold.log`.

Both 84-byte mode 2 and mode 5 radius postpasses (408010 and 4079C0)
now pass the strict cold oracle using their own primary TU and the real
clearing context. Each preserves its separate spell flag reload across
the two calls. Both complete linked field sets are verified; no shared
body or original TU identity is asserted. Evidence:
`.analysis/gpt-web-20261214af/radius-effects-cold.log`.

### Mode 4 child selection and rounded translation (2026-12-14)

The real clearing context now retains the native script table cursor,
zero-ID branch, two VM lists and second child-pointer read after matching
the script ID. The local/position sum rounds before the translation sum,
which is copied into the clearing center. These separate values recover
the native 0x24 frame. The original signed 32-bit script table address
comparison is retained. The full 390-byte owner at 4073B0 replays all ten
fields and leaves four strict residual bytes at F8, FB, FC and FF, where
VC9 interchanges the Z addition and Y copy. Previously 349/390 bytes
with 331 masked residuals. The sole existing exact dispatch consumer
passes cold replay. Evidence: `.analysis/gpt-web-20261214af/mode4-strict.json`
and `mode4-affected-cold.log`.

### Mode 1 and 4 updates in the real sound context (2026-12-14)

The shared mode-update source now links the real auxiliary dispatcher,
VM lookup, timer transition, clearing routines and independently supplied
sound arguments. Mode 1 at 407AC0 matches all 109 bytes and seven linked
fields. Mode 4 at 4071A0 retains its original IDIV when the ten-frame
cadence is expressed as a local variable. Its 105/107-byte candidate has
40 masked residuals (previously 127/107 bytes and 109 residuals); the compiler
still merges the two frame bounds into a single unsigned range check.
Both the new exact mode 1 owner and the existing dispatch consumer pass
scoped cold replay in `.analysis/gpt-web-20261214af/mode14-affected-cold.log`.
The remaining mode 4 update is not exact.

### Mode 2 live mesh dimensions and displacement value (2026-12-14)

The radial update at 407D10 now uses the actual stage dispatch and
VM/timer/mesh callees. The position cursor is captured before mesh reset,
the vertex cursor afterward, and the row and column limits reload the
current binding. A separate rounded subtraction value and normalization
input, with the observed Z scaling retained, recover the native 0x44 frame
and complete 665-byte extent. The selected cold candidate has 368 masked
residuals (previously 621/665 bytes and 562 residuals). All eight direct
call identities pair; the first six retain their original offsets, while
ResetStageMesh and D3DXVec3Normalize remain displaced. The exact dispatch
consumer passes scoped cold replay. Remaining differences concern position
cursor and loop-counter allocation, argument preparation and x87 scheduling.
Evidence: `.analysis/gpt-web-20261214ag/mode2-final.log` and
`mode2-affected-cold.log`.

The existing EndSecondarySpecialState (406860, 93 bytes) and mode 1
clearing postpass (407B50, 85 bytes) now pass their independent cold
comparisons in the real mode-update and clearing context. All eight
linked fields replay with zero differences. The state transition preserves
its timer initialization guard and signed frame publication; mode 1
preserves the independent spell-mask reads between the two calls.
Evidence: `.analysis/gpt-web-20261214ag/finish-state-mode1-cold.log`.

### Mode 2: next-column lifetime and radial squares (2026-12-14)

The complete `UpdateSecondarySpecialMode2` (407D10) now has 53 strict residual
bytes, down from 368 masked differences. The next column index is computed
once, published after advancing both mesh cursors, and reused for the loop
condition. The stack-backed counter reproduces the native EBX position
cursor, ESI vertex cursor and 0x44 aligned frame. Plain float snapshots of
the already rounded difference X/Y, rather than repeated volatile loads,
recover the native x87 square/add chain. Expressing the diameter as twice the
radius also restores the native x87 operand encoding.

The complete cold owner is 665 bytes. All 17 fields now replay at native
offsets, including ResetStageMesh and D3DXVec3Normalize, the two previously
shifted calls. The remaining differences are the initial position-copy
registers, vector temporary copy scheduling, normalization argument registers,
one Y addition, and mesh-limit registers. The sole affected exact dispatch
owner passes cold replay. No exact credit yet. Evidence:
`.analysis/gpt-web-20261214-next2/mode2-selected-strict.json` and
`mode2-affected-cold.log`; the trial logs in the same directory retain the
rejected loop and floating-point variants.

### Mode 3: null lookup result and complete field replay (2026-12-14)

The failed VM lookup clears its ID by converting the null result to the
32-bit ID value. Keeping that data flow separate from the zero-valued column
counter restores the original lookup and early-return register scheduling.
The complete 356-byte cold contribution now has all 18 independently reviewed
linked fields, including seven call fields. Strict replay leaves 19 bytes,
down from 28 masked differences. The loop-entry saved-register schedule,
row-stride temporary and final column-limit registers remain open.

The seven affected exact units pass in six cold contexts. Evidence:
`.analysis/gpt-web-20261214-next3/mode3-selected-strict.json`,
`mode3-affected-cold.log` (first four completed contexts),
`mode3-affected-mode1-cold.log` and `mode3-affected-radius-cold.log`.

### Exact mode 4 update (2026-12-14)

`UpdateSecondarySpecialMode4` at 4071A0 now retains both signed frame
bounds following the signed remainder test. Express the final lower bound
as a direct read of the timer field rather than of the cached frame value;
VC9 reuses the loaded frame but no longer collapses the two comparisons
into an unsigned range test. This restores the native 107-byte extent and
the positional sound argument preparation. All five reviewed fields and
all bytes replay exactly. The mode 1 sibling and the other three directly
affected exact owners pass cold replay. Evidence:
`.analysis/gpt-web-20261214-next4/mode4-selected-strict.json`,
`mode14-cold.log` and `mode4-affected-cold.log`.

### Mode 5: real power award, timer initialization and full call graph (2026-12-14)

The missing-VM path at 40784D calls the independently exact
`AddRuntimeGamePower(10)` at 420A00, not the earlier provisional
ResetSecondaryStageEffect declaration. It reloads the player singleton after
that call before resetting the emitters. The active path retains the ID
address across signaling and release. Directly initialize the second timer
when its flag is clear, then publish fraction/current/previous as 1/1/0.
This avoids the redundant zero stores from the old SetFrame sequence.

Link the maintained mode dispatcher, animation lookup and positioning,
clearing, timer, damage-region, power-award and emitter-reset bodies, with
independent caller inputs. Capturing the live stage root before the first
gray packing calculation recovers the full 636-byte extent with 19 masked
residual bytes (previously 551 bytes and 535 residuals). All 13 actual call
identities and offsets pair; 25 of 26 reviewed linked fields have their
native offsets. The first stage-root operand is at +48 instead of +49, so
strict field replay rejects the nonexact owner. Remaining differences are
first-tint register allocation, emitter reset receiver and release argument
staging. The affected exact auxiliary dispatcher passes scoped cold replay.
Evidence: `.analysis/gpt-web-20261214-next5/mode5-field-review.txt`,
`mode5-final-cold.log`, `mode5-capture-volatile.log`, and
`mode5-affected-cold.log` in the same directory.

Passing the stored `AnimationVmId` by value at the final release, rather than
constructing a temporary from its word, restores `mov ecx,[esi]; push ecx`.
The complete exit now agrees. The 636-byte owner still has the same 26 field
roles and one displaced tint field; replay at the candidate sites reduces
23 to 21 differing positions (19 to 17 masked). Both affected exact units
pass cold replay. See `.analysis/mode5-next/{stored-id-configured-fields,stored-id-native-exit-side,stored-id-affected-cold}.log`.

Binding the stage object by reference puts the frame load in native EAX,
but delays the stage-root load until after the color packing and grows the
owner to 637 bytes. Linking the real animation executor and initialization
bodies keeps 636 bytes and the same 21 positioned differences; it does not
restore EBX for the emitter reset. Adding the factory grows the owner to
638 bytes. Evidence: `.analysis/mode5-next/{tint-publication-boundaries.log,tint-stage-reference-home.log,emitter-renderer-visibility.log}`.

### Auxiliary destructor: actual power award and real callees (2026-12-14)

The call at 4062B7 is the same independently exact AddRuntimeGamePower
owner at 420A00 used by the mode-five missing-VM path. The destructor now
uses its real declaration rather than the obsolete effect-reset alias.
A separate frontier context links the maintained animation release, power
award, chain removal and binding cleanup bodies without changing the
constructor's canonical compilation family. The complete candidate grows
from 467 to 473 bytes (native 477), and masked residuals fall from 237 to
201. The first special release/award path now retains its native offsets
and receiver. The new residual positions are explicitly recorded in the
frontier; the original binding-pointer capture and cached critical-section
exit pointer remain unresolved. Local capture trials did not improve the
selected candidate. Strict extent comparison still rejects this owner.
All seven directly affected exact owners pass in four cold contexts.
Evidence: `.analysis/gpt-web-20261214-next5/lifecycle-real-cold.log`,
`lifecycle-new-residuals.txt`, `lifecycle-local-cold.log`,
`lifecycle-player-debug-cold.log` and `lifecycle-runtime-cleanup-cold.log`.

### Exact six-mode auxiliary update dispatcher (2026-12-14)

The complete `UpdateStageAuxiliary` at 406620 now matches all 232 bytes,
including the six-entry compiler jump table. A zero-activity guard followed
by a switch on the activity field reproduces both native comparisons. Each
mode independently clears activity and returns on nonzero completion,
rather than collecting a result and sharing a cleanup tail. The other paths
advance the first timer. Link the maintained six mode bodies and their real
callee context used by the mode-five frontier. This recovers the native
private caller interfaces and every branch; the earlier standalone candidate
was only 156 bytes with 162 masked residuals. All 16 fields, including the
six local table cells and the table reference, pass strict replay. The
seven affected exact consumers pass in their existing five cold contexts.
Evidence: `.analysis/gpt-web-20261214-next6/update-final-strict.json`,
`update-cold-first.log`, `update-affected-mode14-cold.log`, and
`update-affected-radius-cold.log`.

### Mode-one/four real initialization context (2026-12-14)

Store the radius before taking the player snapshot, as the native entries
at 407A40 and 407130 do. The shared focused primary context now links the
real activation, positioned-VM, event, and sound bodies with an independent
sound argument. Mode four emits its full 103-byte contribution with just
two register differences at +52/+54 (returned ID loaded into EDX instead
of EAX); all six fields strictly replay. Mode one emits 127/125 bytes with
94 masked residuals, down from 114/125 and 97. Its sound is no longer
specialized to a single constant, but its native EBX owner and save order
remain open. All seven mode-one field identities and six mode-four fields
are reviewed. Both remain nonexact. No existing exact unit consumes the
changed TU; the mode-five initialization and activation frontiers retain
their baselines on cold rebuild. Evidence:
`.analysis/gpt-web-20261214-next14/mode14-selected-cold.log`,
`initialize-secondary-special-mode4-backlog-strict.log` and the two
`*-reviewed-fields.txt` files in that directory.

### Exact mode-four initialization (2026-12-14)

Capture the player's animation file in a local before the positioned VM
factory. The native EAX returned-ID load now survives LTCG; the earlier
member-access expression used EDX at +52/+54. The cold 103-byte owner
at 407130 and all six linked fields replay exactly. The equivalent
named-result assignment also matched in the diagnostic context. Mode one,
mode five initialization and activation retain their recorded frontier
baselines on cold rebuild. Evidence:
`.analysis/gpt-web-20261214-next15/mode4-final-strict.json` and
`mode4-final-cold.log` in the same directory.
