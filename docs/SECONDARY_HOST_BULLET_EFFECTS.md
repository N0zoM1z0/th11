# Secondary host bullet effects

`UpdateSecondaryBulletReversalField` at **0x418290..0x418451** is complete
primary exact: **450 bytes, eight fields, zero differences** under the pinned
VC9 RTM `/O2 /Ob1 /EHsc /GL` profile. Its natural source is in
[SecondaryHostBulletEffects.cpp](../src/SecondaryHostBulletEffects.cpp).
The canonical unit is `secondary-host-bullet-reversal-field`.

The native callback cell at 4A3D78 points to this ECX host-state interface.
Direct Ghidra review covers the contiguous body, four call targets, all branch
flows and neighbors. Independent PE decoding agrees with every one of its
119 exported instructions, including the owned three-byte loop alignment at
41837D. There are no foreign interior references or owned tables; fourteen
CC bytes separate the next owner. Evidence:
`.analysis/secondary-projectile-field-review-20261202.txt` and
`.analysis/secondary-bullet-field-native-review-20261202.json`.

The callback reads the existing host world's position at +34 and a parameter
view within +124..+143: movement mode at +124, diameter at +134 and speed at
+140. When mode is 1, it normalizes the planar displacement from the player to
the host, scales by a captured speed, adds that displacement to the player's
position and calls the existing XY quantizer at 410580.

It then scans 2,000 bullets at pool+64 with stride 910. Eligible records have
active flag 1, state 1 and a signed type whose definition selects script 0x22.
Each receives negative configured speed and a polar velocity using its existing
angle. It clears those whose float-rounded squared XY distance is strictly
below `diameter * diameter * 0.25`; unordered and equal comparisons skip the
clear. This specific player/bullet-script rule establishes its game-authored
role, independently of the exact-codegen proof.

## Source and compiler findings

A motion subview made VC9 retain a second induction pointer to the bullet's
angle field, adding an EBX loop counter. Direct speed assignment and polar
member invocation remove that pointer and recover the native 450-byte extent.
Reusing one displacement vector across player movement and the bullet loop
then recovers the 0x28-byte frame and native temporary slots, reducing the
complete comparison from 41 differences to four. Both the reference-returning
in-place scale helper and output-pointer addition helper are needed to restore
the remaining x87 stores and operand order. A value-returning scale helper
instead gives a 466-byte body.

The callback-address probe retains the observed fastcall interface. Its small
linked context supplies the actual quantizer, clear routine and VM producers;
the ECX/two-stack-float polar member at 4197B0 remains declaration-only here.
Its separate 30-byte body receives no exact credit from this caller proof.

The current affected cold context passes in 23 seconds:
`.analysis/secondary-host-bullet-beam-affected-cold-20261202.log`.
The complete primary owner, PE/MAP/PDB identity and all eight field bindings
pass strict replay in
`.analysis/secondary-host-bullet-reversal-field-strict-20261202.json`.
Private source controls are recorded in
`.analysis/secondary-host-bullet-field-trials-20261202.log` and
`.analysis/secondary-host-bullet-field-trials2-20261202.log`.

## Actor-spawning bullet callback

The `418460` callback at table cell `4A3D7C` scans the 2,000 ordinary bullet
slots, excluding the sentinel. It selects active state-1 bullets whose type
record names sprite script `0x40`. For each, it supplies the bullet position,
the host's 48-byte parameter block, and fixed spawn values `10, -2, 10` to
the actor factory for script `MBossCard2_at2`. The aligned 80-byte argument
packet is zeroed once before the scan.

The complete native owner is 189 bytes with five address fields. The
current cold candidate is 187 bytes with all five field identities. Passing
the packet on the stack rather than in EBX shifts the bullet cursor to EBX
and changes the saved registers and frame. Linking real actor construction,
state update, and gameplay/debug callers still produces the stack call.
See `.analysis/secondary-bullet-actor-field-controls-20261204.log`.

## Complete source for the 921-byte beam callback

`UpdateSecondaryBulletBeamField` at 418520..4188B8 now has complete natural
source in the same TU. Its current cold contribution is **875/921 bytes**,
with all **30 diagnostic fields resolved and 717 differing bytes**:
`.analysis/secondary-host-bullet-beam-cold-20261202-full-replay-20261201.json`.
The canonical frontier is `secondary-host-bullet-beam-field`; strict owner
checking rejects its size gap. The 450-byte reversal callback remains exact
in the changed cold context.

The reviewed native owner contains 244 instructions. Ghidra's two body ranges
cover 914 bytes; the full 921-byte span also owns the seven-byte loop alignment
at 418799. All ten calls to five callees, internal branch targets, callback
cell 4A3D80 and seven following CC bytes are reviewed. Evidence:
`.analysis/secondary-host-bullet-beam-review-20261202.txt`,
`.analysis/secondary-host-bullet-beam-full-span-20261202.txt` and
`.analysis/secondary-host-bullet-beam-native-review-20261202.json`.

This callback interprets +124 as a signed bullet subtype, +128 as an emission
period, +134 as angle and +138 as length. It forms a polar endpoint in host
record 0, tests X against ±184 and Y against 32/432, and selects a replacement
length through the observed cosine quotients. It emits record 0 whenever the
frame remainder is zero, and additionally at remainders 3/6 when the endpoint
is within 24 pixels of the player. The emission temporarily installs the host's
float at +1590 as the projectile scale, then resets that scale to zero.

Its 2,000-record scan selects active state-1 bullets by signed subtype. It
rotates host-minus-bullet XY displacement by the float-rounded negation of
`angle - double(3.1415927f)`, then rejects X >295, Y >8, X <0 or Y <-8 before clearing. These ordered rejection
tests accept unordered coordinates; the decompiler's positive inside-bounds
predicate would change that behavior. The earlier circular field instead uses
an ordered strict distance test.

The current source already has the native 0x30-byte frame. Naming only the
squared-distance result removes the earlier component spills and recovers that
frame size. Temporary locations still differ, as do the float 184 comparison
and per-branch length/trigonometric rounding stores. The tested math wrappers
do not recover those stores. `/fp:fast` gives
725 bytes and `/fp:strict` 895; neither closes the owner. Source controls:
`.analysis/secondary-host-bullet-beam-trials2-20261202.log` through
`.analysis/secondary-host-bullet-beam-trials5-20261202.log`.

Value-class controls also leave the missing rounding unresolved. A length
wrapper retains 875 bytes/717 differences; vector addition through constructors
gives 923/794, and a sine/cosine coefficient class gives 875/721. Evidence:
`.analysis/secondary-host-bullet-beam-types-20261202.log`.

## Complete radial and angular conversion callbacks

`UpdateSecondaryBulletRadialConversion` at **4189D0..418CEF** owns **800 bytes**:
757 code bytes, three alignment bytes and two five-entry switch tables.
`UpdateSecondaryBulletAngularConversion` at **418D20..4191E3** owns **1,220 bytes**:
1,139 code bytes, one alignment byte and four five-entry tables. The initial
Ghidra inventory omitted every trailing table. All ten/twenty apparent external
interior references originate in these owned tables. Independent PE decoding
agrees with all 167/234 Ghidra instructions, every branch and table destination.
Callback cells are 4A3D8C/4A3D94. A separate 33-byte callback begins immediately
following the radial tables at 418CF0; twelve CC bytes follow the angular tables.

Review evidence:
`.analysis/secondary-host-bullet-conversion-review-20261202.txt`,
`.analysis/secondary-host-bullet-conversion-native-review-20261202.json` and
`.analysis/secondary-host-bullet-conversion-next-owner-20261202.txt`.
Complete natural source is in
[SecondaryHostBulletConversion.cpp](../src/SecondaryHostBulletConversion.cpp).
Both callbacks first execute the VM pointer read from 4C343C, then scan 2,000
active state-1 bullets. The conversion state is the integer at bullet+4C0.

The radial callback compares float-rounded squared XY distance with the square
of `double(meshProgress) - 32.0`, where meshProgress is host+1620. Outside or on
the radius, a converted bullet changes to type1 and maps subtypes 1→6, 3→13,
otherwise 2. Inside, an unconverted bullet plays positional sound24, changes to
type28 and maps subtypes 6→1, 13→3, otherwise 0. Its collision size multiplier
is `double(1.2f)`.

The angular callback first overwrites the bullet type with the subtype6/1
classification. It selects reference angle host+134 for that group and +138
otherwise, then compares the float-rounded absolute wrapped angle difference
against +13C. Ordered differences above the threshold restore type1 with
subtype6/2. The other path installs type28, subtype1/0 and collision multiplier
`double(1.6f)`. Unordered comparisons take this conversion path too; a positive
`distance <= threshold` predicate would lose that behavior. Both callbacks
reset and rebind the embedded VM, restore its sprite callback/closure, select
the clear script through the type's five-way rule and publish VM event2.

The radial callback is now **primary exact: 800 bytes, 34 fields and zero
differences**, including both switch tables. Strict proof authenticates the
complete public primary-TU PDB contribution and every code/data field:
`.analysis/secondary-host-bullet-radial-exact-strict-20261202.json`.
The current seven-support family cold-replays the radial and event3 owners in
16 seconds: `.analysis/secondary-host-bullet-angular-vm-affected-cold-20261202.log`.
The radial strict report for this changed source is
`.analysis/secondary-host-bullet-radial-angular-vm-strict-20261202.json`.
The angular callback is also **exact over 1,220 bytes and 60 fields**,
including all four switch tables. [Final proof](#exact-angular-conversion-through-one-float-workspace-2026-12-04).

The initial context only called positional sound with constant24, letting
LTCG specialize away its integer argument. Including the existing dynamic
sound probe restores the native EDI sound input, EDI host/EBP bullet allocation
and separate switch exits. The radial body then becomes796/800 bytes.
An inline float-returning squared-distance helper restores the native x87
product order and complete800-byte extent, leaving29 differences. Capturing
the type1 collision size before clearing the flag restores the native float
load and VM-argument scheduling, closing the owner. Evidence:
`.analysis/secondary-host-bullet-conversion-dynamic-sound-20261202.log`,
`.analysis/secondary-host-bullet-radial-vector-20261202.log` and
`.analysis/secondary-host-bullet-radial-close-20261202.log`.
Naming a double radius adds an unwanted aligned frame; keeping its expression
in the comparison preserves the radial prologue.

The angular source's explicit double `fabs` expression restores the native
aligned0x10 frame. Capturing the unsigned subtype and retaining classification
in an unsigned integer, narrowed for its stores and zero tests, recovers the
native classification instructions. Early collision-size snapshots fix both
flag/VM preparation blocks. Assigning type28 before subtype0 recovers the
native zero/type registers. The resulting diagnostic had a three-way stack-slot
permutation: at the loop's ESP, native scalar/host/count slots are 14/18/1C,
versus 1C/14/18 in that candidate. Ordinary while/do loops, counter types,
named or output-pointer magnitude helpers, scalar classes and predicate wrappers
did not fix it. Private controls:
`.analysis/secondary-host-bullet-angular-word-20261202.log`,
`.analysis/secondary-host-bullet-angular-layout-20261202.log`,
`.analysis/secondary-host-bullet-angular-final-shape-20261202.log` and
`.analysis/secondary-host-bullet-angular-stack-20261202.log`.

## Adjacent VM event callbacks

Two callbacks omitted by the original inventory now have reviewed complete
source in the conversion TU. `QueueSecondaryBulletFieldVmEvent3` at
4189B0..4189C4 is **primary exact: 21 bytes, one field, zero differences**.
It writes event3 to the global VM and returns0. Its five instructions, callback
cell4A3D88, eleven following CC bytes and lack of interior entries/tables agree
between direct Ghidra and independent PE review. Strict proof:
`.analysis/secondary-host-bullet-vm-event3-strict-20261202.json`.

`ExecuteSecondaryBulletFieldVmEvent2` at418CF0..418D10 is now **exact**:
33 bytes, eight instructions, two DIR32 reads of the mutable VM pointer
and one REL32 call. The direct pointer form emitted 26 bytes by reusing
the first pointer across the event store. An explicit volatile reference
to the shared pointer slot retains the two observed reads without changing
the VM object type; the original source declaration remains unknown.
All four units in the affected family (including the 800-byte radial and
1,220-byte angular conversions) passed cold replay. Evidence:
.analysis/gpt-web-20261211-web-resume/event-strict.json and event-affected.log.

Boundary evidence: `.analysis/secondary-host-bullet-vm-stop-review-20261202.txt`,
`.analysis/secondary-host-bullet-conversion-next-owner-20261202.txt` and
`.analysis/secondary-host-bullet-vm-native-review-20261202.json`.

## Exact 227-byte bullet relay callback

`UpdateSecondaryBulletRelayField` at **4188C0..4189A2** is complete primary
exact: **227 bytes, 56 instructions, four fields and zero differences**.
The callback cell is 4A3D84. All five branches and the sole emission call are
reviewed; there are no tables or foreign interior entries, and thirteen CC
bytes separate the following callback. Independent PE review agrees with
all exported Ghidra instruction bytes:
`.analysis/secondary-host-bullet-beam-review-20261202.txt` and
`.analysis/secondary-host-bullet-relay-native-review-20261202.json`.

On frame multiples of the period at host+128, it scans 2,000 active state-1
bullets whose signed type selects script0xBF. Each bullet's position plus the
host's local record1 offset becomes host record1's position at58C. It emits
that record with the host's float at1590 temporarily installed as projectile
scale, then resets scale to zero.

The first same-sized source had20 differing bytes. A concrete host view places
the record at588 and scale at1590, allowing the scale load before the final
record-Z store and leaving12 differences. A second physical view begins at
bullet position-Z (+444) and includes state/type at relative6E/4C8. Advancing
that view with the bullet pointer restores the native EBP base and puts its
initialization before the stack counter store, closing the complete owner.
Ordinary do/while/count placement and vector wrappers did not close it;
explicit position-only cursors changed the pointer allocation. Private controls:
`.analysis/secondary-host-bullet-relay-views-20261202.log`,
`.analysis/secondary-host-bullet-relay-order-20261202.log`,
`.analysis/secondary-host-bullet-relay-local-20261202.log` and
`.analysis/secondary-host-bullet-relay-tail-z-20261202.log`.

Canonical unit: `secondary-host-bullet-relay-field`. The affected family cold
replays both this owner and the existing450-byte reversal callback in18 seconds:
`.analysis/secondary-host-bullet-relay-affected-cold-20261202.log`.
Their strict reports are `.analysis/secondary-host-bullet-relay-field-strict-20261202.json`
and `.analysis/secondary-host-bullet-reversal-relay-strict-20261202.json`.
The beam remains875 bytes/30 fields/717 differences in that same cold artifact:
`.analysis/secondary-host-bullet-beam-relay-family-cold-20261202-full-replay-20261201.json`.

## Exact marked-host master-list actions

Three callbacks omitted by the initial inventory now pass complete cold strict
comparison in one new context:

| Callback | Native owner | Bytes | Fields |
| --- | --- | ---: | ---: |
| DamageSecondaryMarkedHosts | 418170..4181F3 | 132 | 1 |
| ActivateSecondaryMarkedHosts | 418200..418235 | 54 | 1 |
| ReleaseSecondaryMarkedHosts | 418240..418282 | 67 | 1 |

Each returns0 and traverses `g_SecondaryMaster->first` at4A8D7C/+68, caching
`node->next` before modifying the actor state. Only states marked0x400 are
changed. Damage subtracts99999 with 32-bit wrapping. When counter flag1 is set,
it also preserves the scaled-counter formula with baseline and signed division
by7. Activation writes1 to parameter+128. Release replaces flag0x400 with0x100.
The natural source reuses the existing physical host/node/counter layouts in
[SecondaryHostMarkedActions.cpp](../src/SecondaryHostMarkedActions.cpp).

Independent PE decoding agrees with all43/16/19 Ghidra instructions and every
branch. The release owner includes its four-byte loop alignment at41824C.
Callback cells are4A3D6C/70/74; twelve/ten/thirteen following CC bytes separate
the owners. Ghidra's combined span has two interior references, both to the
reviewed starts of the second and third callbacks. Individual owners have no
foreign interior entry or table. Evidence:
`.analysis/secondary-host-marked-actions-span-20261202.txt` and
`.analysis/secondary-marked-host-native-review-20261202.json`.

The one-support family cold build is recorded in
`.analysis/secondary-marked-host-first-cold-20261202.log`.
Strict reports are `.analysis/secondary-marked-host-{damage,activation,release}-strict-20261202.json`.
All three complete public primary-TU PDB contributions and their sole DIR32
binding to the master global have zero differences. Existing exact contexts
have unchanged inputs.

## Complete circular sampling and oriented collision source

Three more complete owners have natural source in
[SecondaryHostCircularSampling.cpp](../src/SecondaryHostCircularSampling.cpp).
The new nine-support family cold-builds independently of existing exact units:
`.analysis/secondary-host-circular-three-checkpoint-cold-20261202.log`.

| Owner | Native bytes | Current bytes | Resolved fields | Differences |
| --- | ---: | ---: | ---: | ---: |
| SampleSecondaryHostArcDamage,417EF0 | 348 | 348 | 12 | 0 (exact) |
| SampleSecondaryHostArcCollision,418050 | 284 | 284 | 12 | 0 (exact) |
| CheckSecondaryOrientedFieldCollision,432520 | 680 | 683 | 7 | 668 |

The damage sampler is now exact over its complete 348-byte primary-TU
contribution and all 12 fields. A local `float &arcSpan = vm->rotation.x`
followed by the existing double-to-float assignment recovers the native direct
VM store and subsequent reloads. It removes the extra stack rounding slot,
recovers the loop entry and also fixes this owner's Y-add operand order.
Strict proof: `.analysis/sample-secondary-host-arc-damage-span-final-strict-20261202fn.json`;
cold family build: `.analysis/circular-span-final-cold-20261202fn.log`.
The same cold family leaves collision sampling at 284 bytes/six differences
and the oriented helper at 683 bytes/668 differences. Complete diagnostics:
`.analysis/{sample-secondary-host-arc-collision,check-secondary-oriented-field-collision}-span-final-20261202fn-full-replay-20261201.json`.
The changed source selects no pre-existing exact consumer:
`.analysis/circular-span-existing-exact-consumers-20261202fn.log`.

A returned `float&` store helper also reaches full 348-byte equality in a
private diagnostic; void stores through a reference/pointer, a float parameter
and a reference getter retain 362 bytes/260 differences. The local reference
is the smallest source change. These are pinned VC9 RTM `/O2 /Ob1 /GL`
observations, not an assertion about the original C++ spelling. Recipes and
results: `.analysis/circular-span-store-controls-20261202fm.{py,log}`.
Separate scalar Y-store/reference controls leave the 284-byte sibling at six
differences, or reverse Z too and leave twelve:
`.analysis/circular-scalar-store-controls-20261202fl.{py,log}`.

The284-byte owner passes all 12 fields in strict complete-owner replay; six bytes
remain in the Y-add operand order at4180FD..418102:
`.analysis/sample-secondary-host-arc-collision-extent-strict-20261202b.json`.
The earlier affected family cold-build is
`.analysis/secondary-circular-extent-affected-cold-20261202b.log`; the348/680-byte
owners then retained their362/683-byte complete contributions and260/668 differences
in `.analysis/UNIT-extent-cold-20261202b-full-replay-20261201.json`.
The other strict comparisons reject their complete contribution sizes. Full
field-resolved diagnostics use `.analysis/UNIT-full-replay-20261201.json` for
the three canonical names `sample-secondary-host-arc-damage`,
`sample-secondary-host-arc-collision` and `check-secondary-oriented-field-collision`.

The348-byte callback sets VM flag4 and derives its arc span from the host counter
ratio using double representations of float-rounded15π/8 andπ/8. It samples31
polar points, applies16-by16 actor damage extents and folds the accumulated
32-bit damage through the observed30/70/80 caps. The284-byte callback samples32
points over the same arc, with counter-derived height `value*16.0/maximum+4.0`
and fixed width12. Both use VM rotation-Z as the center angle, rotation-X as
span, scale-Y as radius, a1/64-span initial inset and1/32-span angle steps.
The native polar helper only writes XY; neither callback initializes the local
position's Z before adding the world position. Source retains this behavior.

The680-byte helper takes the point in EAX and three float stack arguments,
with seven RET12 paths. Including its real ordinary-stdcall source restores
this private interface at the284-byte caller. Ghidra's inferred thiscall
signature has an unused ECX input and misses the actual EAX point input.
The helper rotates player-relative XY displacement by negative angle. It first
tests bounds expanded by16 times the player's half-size, then normal half-size.
Outer rejection returns0; outer-only overlap returns2. Inner overlap passes
nullable HUD, player mode2/4/3, flag2 and positive status-timer gates before
calling the real collision transition and returning1. Ordered outside rejection
accepts unordered coordinates. The decompiler's positive final outer-Y test
would reject those values and is not used.

Direct Ghidra and independent PE review agree on all 112/82/221 instructions,
branches, calls, returns and actual neighbors. The284-byte span owns three
loop-alignment bytes at4180CD omitted by Ghidra's sparse281-byte body. None
owns a table or has a foreign interior entry. Evidence:
`.analysis/secondary-host-neighbor-fields-review-20261202.txt`,
`.analysis/secondary-host-arc-collision-full-span-20261202.txt`,
`.analysis/secondary-circular-region-review-20261202.txt` and
`.analysis/secondary-host-circular-native-review-20261202.json`.

The renderer lookup needs the existing dynamic renderer probe: otherwise LTCG
specializes its renderer input to the global and removes the native EDX setup.
An output-pointer vector sum removes the value-returning sum's integer copies.
A double span intermediate restores the348-byte owner's aligned frame and
flag scheduling; a separate result scope restores its clamp registers/returns.
The VM-span reference above closes the damage sampler's former store/reload
and loop-entry gaps. The collision helper still has stack-alignment,
trig/bounds-rounding and FPU-stack-lifetime gaps. Float trig overloads recover extra native rounding stores. Vector
parameter/return forms alone leave the earlier284-byte slot gap; `/Oy-` and `/fp:strict` do
not recover the native shapes. Controls are in
`.analysis/secondary-host-circular-trials-20261202.log`,
`.analysis/secondary-host-circular-shapes-20261202.log`,
`.analysis/secondary-host-circular-flow-20261202.log`,
`.analysis/secondary-host-circular-add-forms-20261202.log` and
`.analysis/secondary-oriented-scalar-types-20261202.log`.

A two-component collision extent `{height, 12.0f}` recovers all 11 stack-displacement
bytes in the284-byte callback. Although the width folds into an immediate call
argument, VC9 retains an eight-byte extent color. A read-only C2 trace allocates
position at -12, extent at -20, step/next-angle at -24 and angle/normalization scratch
at -28. The previous scalar height had only four bytes and left a different hole
at the frame bottom. Both sources use the same aligned28-byte frame.

The color-sort call is skipped in this small function: the breakpoint at C2
RVA 108F07 is never reached, while 108F0C is. The backend allocates these colors
in reverse creation order. Weight ratios therefore do not explain this slot
permutation. The debugger/ordinary control links have identical 8,982-byte text.
Evidence: `.analysis/compiler-vc9/circular-collision-stack-20261202.txt`,
`.analysis/compiler-vc9/circular-collision-extent-stack-20261202.txt` and
`.analysis/compiler-vc9/circular-collision-extent-stack-run-20261202.log`.
Extent controls are in `.analysis/secondary-circular-extent-20261202b.log`.
Float/double Y sums, component helpers and precise-mode controls retain the
six-byte operand-order gap; value-return/copy sums add unwanted copies.

The angular conversion owner also skips `QSortColors`. Its three four-byte
colors contain the host pointer, loop count and a shared group of six floating
temporaries. Reverse creation order puts the shared group at -4, count at -8 and
host at -12; native needs count/host/shared at -4/-8/-12. An ordinary member-function
entry with an address-taken member callback retains all 16 displacement differences,
so that interface change is not adopted. The read-only debugger/ordinary control
reproduces all 5,254 text bytes. Evidence:
`.analysis/compiler-vc9/angular-conversion-stack-20261202.txt`,
`.analysis/compiler-vc9/angular-conversion-stack-run-20261202.log` and
`.analysis/secondary-angular-member-20261202b.log`.

For the 680-byte oriented helper, three-component displacement, scaled half-size
and bounds temporaries recover the native `SUB ESP,34h` allocation, but retain
an unaligned prologue, overwrite the incoming angle and add float-rounding
stores. In-place rotation, implicit narrowing, vector constructors, float scale
parameters and output-pointer operations do not close the complete comparison.
These remain private controls in `.analysis/secondary-oriented-{vector3,shape3,outputs}-20261202b.log`.
The player half-size is already a physical three-component vector; native
12-byte XY slot spacing is useful evidence for the temporary shape, while the
alignment and FP lifetime gaps remain open.

After closing the damage sampler, local point/world/component references and
an explicit vector addition leave collision sampling at 15 or 21 differences.
Changing the existing sum to return a vector reference, a void result or an
output reference retains six differences. Every diagnostic keeps the complete
348-byte damage sampler exact. None is adopted. Controls:
`.analysis/circular-collision-local-reference-controls-20261202fo.{py,log}` and
`.analysis/circular-vector-reference-controls-20261202fp.{py,log}`.

## 2026-12-11: exact collision sampler read order

The complete 284-byte collision sampler now replays all 12 fields with
zero differences. The shared sum explicitly reads sample Y into a double
before reading world Y, through const volatile references to the two
observed locations. VC9 RTM /GL emits the native FLD sample / FADD world
sequence; the final float store and all other instructions remain intact.
A single qualified reference to either operand alone retained six
differences. The original source qualifiers are unknown. The existing
348-byte damage sampler remains exact in the same cold family. Evidence:
.analysis/gpt-web-20261211-web-resume/circular-strict.json,
circular-damage-strict.json and circular-affected.log.

## Angular host spill isolated by a traversal-state control (2026-12-02)

A local `{host pointer, remaining count}` record reduces the complete angular
owner from sixteen differing bytes to two, with all 60 fields resolved. The
only remaining differences are its host save at `0x418D3B` and reload at
`0x419168`. The private candidate uses the original parameter's slot eight
bytes below native; all loop-counter and floating slots now agree. Its complete
800-byte radial sibling remains equal over all 34 fields.

The read-only C2 trace explains the result: it keeps the eight-byte record
for the counter but propagates its host member back to the input parameter.
The record is allocated at -8, floating temporaries at -12, and the separate
parameter spill at -16. Keep this source private while that storage identity
remains unresolved. Debugger and ordinary links have identical complete
5,254-byte text. Evidence:
`.analysis/compiler-vc9/angular-conversion-stack-20261202hx.txt` and
`angular-conversion-walk-stack-run-20261202hx.log`.

Host references/getters, a constructor, initializer reference, const host,
compiler debug records and a coherent void-context callback do not remove those
two differences. Adding a scalar field instead leaves seventeen differences.
Size optimization outlines helpers; forcing them inline still changes the
complete owner to 812 bytes/25 fields. At this stage the maintained source still differed in sixteen bytes. Controls are
`.analysis/angular-conversion-{walk-state-controls-20261202hw,host-field-controls-20261202hy,host-qualifier-debug-controls-20261202hz,generic-context-controls-20261202ia,size-sort-controls-20261202ic,size-inline-controls-20261202id}.log`.
The backend sort gate compares an accumulated measure with `0x80`, then tests
context/function flags; it does not always sort small functions by color weight.
Read-only gate disassembly: `compiler-vc9/stack-color-sort-gate-20261202ib.txt`.

## Exact angular conversion through one float workspace (2026-12-04)

Use one local float for both angular-distance results and all four collision-size
snapshots in `UpdateSecondaryBulletAngularConversion` (`0x418D20`). The values
have disjoint lifetimes. Naming only the magnitude had left the stack layout
wrong; sharing the local across both roles restores native scalar/host/count
slots at ESP+14h/18h/1Ch without changing the loop or adding a traversal record.
Declaring the counter before the VM call leaves sixteen differences; an inline
adapter changes the body size. See `.analysis/angular-conversion-slots-20261204.log`.

Cold VC9 RTM `/GL` matched all 1,220 bytes and 60 fields, including twenty
switch-table entries. The same build preserved the exact radial and event-3
owners. Proof: `.analysis/secondary-host-bullet-angular-exact-strict-20261204.json`.
Replay with `scripts/repo-python scripts/replay-exact-units.py --file src/SecondaryHostBulletConversion.cpp`.
