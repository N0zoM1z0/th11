# Pattern relocation, emitter records and complete callbacks

Later work closes both complete orbit/aim helpers and their real callback
entries; see [SECONDARY_EMITTER_MOTION](SECONDARY_EMITTER_MOTION.md).

Sixteen new complete source mappings cover1,564 target bytes, including399-byte
long homing,132-byte gravity and the real spawn callers. Sixteen new complete
boundary/origin reviews remain indeterminate; ten omitted entries are added.
The source follows the hash-pinned Japanese1.00a image, direct local full mapped-text
attested Ghidra and independent complete PE instructions/flow/data review.

## New physical evidence replaces earlier limits

The earlier75CC view was a coordinate prefix, not a complete emitter object.
Draw431BC0 starts its eight callback slots at7650 and passes slot minusE0 as ECX.
This establishes eight E4-stride containing records beginning7570 and ending
exactly7C90. Reset432CC0 independently writes all eight refresh fields at recordD4;
position publication435630 agrees. Coordinate prefix75CC is first record+5C,
angle is recordA8, ID is recordB0, and draw callback is recordE0. Movement review
later distinguishes the DC update callback and corrects reset's orbit/aim
publications; see [PLAYER_MOVEMENT](SECONDARY_PLAYER_MOVEMENT.md). The shared physical
view now represents these eight records. It introduces no original C++ constructor,
class identity or claim about the complete player owner.

This corrects the previous restriction based solely on placing eight whole
records at75CC, which would indeed overrun the known block. The independently
established containing base7570 resolves that uncertainty. Existing prefix-returning
helpers433F30/14 and433F40/16 retain their actual addresses and byte proofs.

Descriptor bytes0/1 are signed period/phase, replacing the opaque first short.
Native frame emission uses signed frame%period, and negative period ends the list.
No period0 guard or bounds clamp is added. Damage2 and all following offsets stay
fixed. The70-byte acceleration initializer independently corroborates float64;
parameters remain68. A source offset assertion checks our view after these native
observations; it is not itself evidence for native layout.

## Complete caller chain and file relocation

Loader431C70 preserves the failed-load return-1 after publishing null. It reads
unsigned16 pattern count at file+2 and eight-byte entries beginning268. Only the
first word of each entry is rebased by the loaded image base. Each34-byte descriptor
then resolves fields24/28/2C/30 through tables4A3A28/4A3A3C/4C3244/4C3248 until
its signed period is negative. Table bounds and complete file size remain unknown;
field2C retains its raw word representation rather than an invented prototype.

Ghidra's no-argument hypothesis misses two actual inputs. ESI is the receiver;
ECX supplies the filename to the existing LoadResourceFile contract, with null
size and fromDisk0 on the stack. Independent filename/size/disk probe inputs retain
that real resource API through LTCG. All162 bytes include14 native alignment bytes
outside the sparse148-byte Ghidra body; no shorter prefix is registered.

Frame dispatch142 divides signed power by its unit, selects normal/focused/selection4
configuration with wrapped32 arithmetic, and passes the actual frame word into
spawn when frame%period equals signed phase. Update183 preserves mode/track reset,
fire count99/input gates, negative-time reset, changed-frame emission, rewind by14,
release reset-1 and real timer advance. Render130 updates the embedded VM using
separate double x+32+192/y+16 operations, preserves the early renderer capture and
calls eight actual emitter callbacks. Independent renderer probe input retains the
existing draw API's receiver; a global-only context had specialized it away.

The pattern loader and timer now use `build/match-linked/SecondaryPatternLoad`;
the emitter draw uses `SecondaryEmitterDraw`. Cold rebuilding these two
contexts no longer overwrites the wider `SecondaryPatternDispatch` proof.
The loader and wide dispatcher pass strict replay, and the emitter draw
still needs its native receiver setup and full 130-byte body.

## Full callback source and checkpoint diagnostics

| Owner | Address | Full target | Current result |
| --- | --- | ---: | --- |
| DrawSecondaryPlayerEmitters | 431BC0 | 130 | Cold 129 bytes; 67 masked differences |
| LoadSecondaryProjectilePatterns | 431C70 | 162 | Exact;5 fields |
| EmitSecondaryPatternFrame | 4342F0 | 142 | Source140/30 |
| UpdateSecondaryPattern | 434380 | 183 | Source166/138 |
| InitializeSecondaryProjectileTarget | 434E20 | 12 | Exact |
| InitializeSecondaryProjectileAngle | 435210 | 59 | Exact;3 fields |
| InitializeSecondaryProjectileAcceleration | 435250 | 70 | Exact;6 fields |
| UpdateSecondaryProjectileHomingLong | 435080 | 399 | Source397/309 |
| UpdateSecondaryProjectileGravity | 4352A0 | 132 | Source134/100 |
| PositionSecondaryProjectileFromEmitter | 435330 | 112 | Source109/19 |
| DetachSecondaryProjectileTargets | 4353A0 | 59 | Source52/50 |
| SpawnSecondaryFixedProjectile | 4353E0 | 31 | Source29/10 |
| SecondaryPatternTimerChanged | 4355E0 | 13 | Exact |
| GetSecondaryPatternMultiplier | 435610 | 12 | Exact;1 field |
| SetSecondaryPatternMultiplier | 435620 | 12 | Exact;1 field |
| RewindSecondaryTimer | 4355C0 | 20 | Exact;1 field |

Initialization434E20 clears target54; it is not an empty callback. Angle59 reads
the selected emitter ID, performs real VM lookup and normalizes VM3C4 without a
new null guard. Its RET4 and following CC bookend establish59 bytes independently;
a size extending into padding/the next initializer is not accepted.

The actual file relocation tables prove the shared onSpawn owner/record/context
and onUpdate owner/record signatures, including the unused inputs in individual
callbacks. Long homing399 has only an observed EDX input and no proved registration;
its ordinary one-input source leaves the nominal original ABI open. It preserves
state/target flags, wrapped angle, speed limits, age240 and release at age>=120.
The earlier >120 description was wrong. Target detach59 likewise introduces no
dummy owner to force its observed EDX input.

Gravity132 retains active-enemy-dependent double(float0.6/0.38), acceleration64,
rounded direction/normalization and squared-speed root. Emitter112 snapshots all
coordinates before position publication, preserving native read/store order.
Its remaining gap is the native descriptor-pointer reload after X publication.
Fixed31 is a real spawn caller using descriptor4A3A50 and angle4A3A64, ECX position
and context0. Rewind20 performs wrapped integer NEG before float conversion.

## Natural compiler exploration

An independent RNG input prevents false global-only state specialization and
restores the native ESI RNG argument. Acceleration initially becomes70 bytes with
one opcode difference: double versus float2^32 unsigned correction. Explicit float
conversion gives the native FILD/FADD-float sequence; VC9 retains x87 precision
until the signed-unit sample's actual float store. It does not insert an earlier
rounding store. Multiplication by double(float0.002) then closes all70 bytes.
The two complete spawn draws adopt the same observed conversion contract.

Source spawn now snapshots the emitter float3 before publication, correcting its
earlier interleaved reads/stores. Real frame/fixed callers give849/733 in the final
context, against the full853-byte target. A real-only context with independent RNG
gives859/690 before the final spelling; its private inputs still differ. No source
signature is fabricated to demand EAX/ESI/EDI, and no padding fills the extent.
Later actual positional-sound support produces846/733; real-only with independent
RNG produces856/690. Both remain non-exact. The Sound experiment is completed,
not an untried next step; see [SECONDARY_EMITTER_RESET](SECONDARY_EMITTER_RESET.md).

Selection branch order and a local timer reference improve frame/update diagnostics.
Renderer capture/field-iterator variants keep the full target extent open; no inert
NOP is introduced to fill a one-byte size gap. Explicit double atan2, expression
and conditional forms, a general position-offset helper and opaque NormalizeAngle
context do not close gravity/emitter owners and are not adopted. Full target calls
and original TU ownership remain separate from normalized diagnostic similarity.

## Expanded boundary and origin review

Reset432CC0 owns2508=2457 code+3 alignment+two six-entry tables through43368B.
The sparse2442-byte body omits15 internal alignment bytes. Both indexed jumps,
all12 table targets,696 instructions and the return are independently checked;
all twelve apparent foreign case refs are owned table data. Complete maintained
source now exists and remains non-exact at2444/1967; see
[SECONDARY_EMITTER_RESET](SECONDARY_EMITTER_RESET.md). Power/max gates,
VM release/signal/create, six configuration layouts,
fixed-point values, focus, callbacks, slot and eight refresh writes are reviewed.

Later controller work closes both player-relative angles101/106 and refresh54,
and recovers update/draw callbacks431C50/7 and431C60/10; see
[SECONDARY_PLAYER_CONTROLLER](SECONDARY_PLAYER_CONTROLLER.md).

The reviews at this checkpoint cover render130, loader162, player-relative angles101/106,
rectangle collision366, aim callback4337A0/12 and nine missing initializer/target/
timer entries. All16 origins remain indeterminate. Their game/format/math roles
cannot establish original game versus reused-library authorship.

Forty-three Ghidra DATA refs into4355E0..43562F are actually register-relative renderer
member displacements: independent native decoding checks the nonzero base and
matching displacement at every source instruction. The additional49353C ->435246
claim is the literal ASCII FRC in neighboring pointer/label records. These are
neither foreign entries nor grounds to discard complete native owners. Ghidra DB
memory remains unchanged.

A fresh complete call audit checks19 source owners, including spawn and the two
existing emitter helpers: every direct-call target/multiplicity and indirect-call
count agrees. Return counts are recorded separately; this audit grants no exact
credit to the remaining codegen gaps.

## Historical selected proof

Eight new and ten affected old exact units are selected from actual current receipt
dependencies. The old affected families are SecondaryDamageSupport,
SecondaryProjectileMath and SecondaryPattern; the two new families are
SecondaryPatternDispatch and SecondaryProjectileCallbacks. All18 strict cold proofs pass1,141 bytes/33 fields: new8 pass360 bytes/17 fields,
and old10 pass781 bytes/16 fields. Every owner has unique complete public primary-TU
PDB ownership, current source/header/support/tool/producer/PE/MAP/PDB receipts,
exhaustive independent field replay and zero full-byte differences. Four constant
payloads independently agree across28 bytes. Source hashes remain frozen throughout
final compilation. No full cohort, broad behavior
suite or Oracle/infrastructure regression is run for these source changes.

Canonical contexts are declared in `config/match-units.toml`.

## Complete 366-byte player rectangle owner (2026-11-12)

`src/SecondaryPlayerRectangle.cpp` now contains the full native owner
`CheckSecondaryPlayerRectangle` (`0x431E00..0x431F6D`). The pinned Japanese
PE and direct Ghidra confirm **366 bytes, 112 decoded instructions,
three returns and one call** to `BeginSecondaryCollision` at `0x432A90`,
without tables or foreign interior entries. The function is called from
one independently reviewed native entry at `0x408900`; original register
lifetime is private (EAX dimensions, EDX position).

The source first computes four floating AABB edges around the supplied
position using dimensions times **double 0.5**, preserving rounded
single-precision edge stores and the native left/top/right/bottom test
order. A rectangle hit returns 1 only if the HUD's `+0x4438` dialogue
pointer is absent, player modes are not 2, 4 or 3, and player flag bit 2
is clear; an expired status timer conditionally invokes the actual
`BeginSecondaryCollision` before returning 1. A miss instead tests a
**separate double 24.0** proximity rectangle against the same player
bounds, returning 2 on that near-hit, otherwise zero. The two paths have
independent early conditions; no new clamp, guards or epsilon was inserted.

Two scoped VC9 RTM `/GL` PE/MAP/PDB diagnostics compile the entire natural
source: **355/366** bytes with an independent live argument caller, and
**356/366** with real `SecondaryCollision.cpp` and gameplay support.
Both preserve all **three native RETs and the one genuine callback**, but
emit 114 rather than 112 instructions and remain **non-exact**. Five further
float-expression probes (temporaries, 32-bit and 64-bit half-extents,
reordered axes, center locals) produced 355–406 bytes without strict
improvement; canonical natural source was not replaced by an inferior
variant. Reproduction:
`.analysis/probe-secondary-player-rectangle-20261112.py`,
`.analysis/try-secondary-rectangle-float-20261112.py`, and their logs;
public caller `probes/secondary-player-rectangle-context.cpp`.

This adds the full **366-byte source owner**, not 366 bytes of strict
match credit. The original authored/class provenance remains indeterminate.
No unrelated full cold replay was run.
