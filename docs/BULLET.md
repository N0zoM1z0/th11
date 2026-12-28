# Bullets (bullet.cpp)

The bullet manager (`bullet.cpp:453 BulletInf`, global 0x4A8D68, also
`g_SceneClearPool` and `g_SecondaryActorFiles`) is a 0x46D678-byte object:
chain elements at +8/+0xC, a bullet cursor at +0x10, 0x7D1 bullets of 0x910
bytes from +0x64 (the last one is a sentinel whose state stays 5) and the
`bullet.anm` document at +0x46D674. A bullet has flags and kind, its VM at +8,
timers at +0x464 and +0x478, eleven 0x34-byte pattern records from +0x680 and
a timer at +0x8F0; `SceneClearProjectileView` is an older view of it.
Source: `src/Bullet.{hpp,cpp}`, context `build/match-linked/BulletManager`
(`/EHs`, like item.cpp).

Exact (2026-11-28): the implicit bullet constructor and destructor (0x4083D0,
0x408410), `InitializeBulletManager` (0x408450, EDI this; update priority 20,
draw priority 29), `ResetBulletManager` (0x408550), `BulletInf::~BulletInf`
(0x4085F0) and `CreateBulletManager` (0x408710). All six matched on the first
build with the laser/item template.

`DeleteBulletManager` (0x408800) is exact with the local-and-test delete form
(KNOWLEDGE_BASE, "Manager lifetimes share one template").

Both chain callbacks are now exact. The former 0x408EDE inventory row was
an interior block of the complete 40-byte update entry at 0x408EC0 and has
been replaced. The manager and per-bullet update bodies have complete source
and remain nonexact frontiers, as described below.
Unreferenced copies: the manager constructor 0x408390 and small getters
0x408350..0x408380.

## Exact viewport and boundary methods

Five complete owners now have maintained natural C++ and strict cold proof:

| Method | Address | Bytes | Fields |
| --- | --- | ---: | ---: |
| `BulletViewportPoint::IsOutsideExtendedArea` | 0x408820 | 103 | 5 |
| `BulletViewportPoint::IsOutsidePlayfield` | 0x408890 | 103 | 5 |
| `BulletBoundaryView::ReflectLeft` | 0x40A7F0 | 94 | 4 |
| `BulletBoundaryView::ReflectRight` | 0x40A850 | 94 | 4 |
| `BulletBoundaryView::ReflectBottom` | 0x40A8F0 | 64 | 1 |

The viewport methods take full width and height and halve them with double
0.5. Their X limits are -192/192 and bottom is 448; the extended top is -64,
the playfield top 0. Keep the height calculation inside the short-circuit
expression: computing both half-extents before the first test still emits
103 bytes but moves the height multiply before the X checks, leaving 31
diagnostic differences. The direct expressions recover the native lazy order.

Reflection uses physical bullet X/Y at +0x43C/+0x440 and heading at +0x458.
Left reflects strictly below -192; right reflects at or above 192 and bottom
at or above 448. Horizontal reflection calls the actual `AddAngles` owner
at 0x458E30 with a float-rounded `-angle - double(float(pi))` and zero.
Bottom negates heading and retains the double `(448 - y) + 448` order.
Reflection does not trigger on NaNs; changing `>=` to `>` loses the equality
behavior and changes the native comparison mask.

Direct hash-attested Ghidra review records the full contiguous bodies, both
RET tails in each, callers, no external interior entries and adjacent bytes:
`.analysis/bullet-neighbor-leaf-review-20261201.txt`. Independent PE replay
checks every branch, all **19 fields** and eleven constant encodings in
`.analysis/bullet-boundary-and-viewport-target-field-review-20261201.txt`.
The source views establish physical layout; original nominal class and
library/game origin remain indeterminate.

`BulletViewport.cpp` uses the normal-COFF lane with `/O2 /Ob1`.
`BulletBoundary.cpp` uses a public primary-TU `/O2 /Ob1 /EHsc /GL` family
with variable receiver/angle inputs and the existing `AngleMath.cpp` as
normal-COFF support. Keeping angle math in its established lane also avoids
the private pi-data field produced when its TU joins `/GL`; no shared source
or established owner profile changed. Complete canonical proofs are
`.analysis/bullet-{viewport-extended,viewport-playfield,reflect-left,reflect-right,reflect-bottom}-strict-20261201.json`.
Both new compilation contexts were cold-built, and all five complete strict
comparisons pass. Viewport's two cold comparisons are recorded in
`.analysis/bullet-boundary-and-viewport-affected-cold-20261201.log`; the
registered boundary family passes all three in four seconds in
`.analysis/bullet-boundary-registered-affected-cold-20261201.log`.
Reproduce only these inputs with:

```bash
scripts/repo-python scripts/replay-exact-units.py --file src/BulletViewport.cpp --file src/BulletBoundary.cpp --keep-going
```

## Exact layer drawing and draw-chain callback

`BulletDrawing.cpp` reproduces the complete 150-byte layer draw owner at
0x408E20 and the previously uninventoried 44-byte callback at 0x408EF0.
The manager's six heads start at +0x14. Each linked record supplies XYZ at
+0x43C, heading at +0x458 and next at +0x4B8; its VM starts at +8. Drawing
retains the ordered double X+32+192 and Y+16 translation, copies Z, optionally
sets rotation Z to `AddAngles(heading, pi/2)` for flag 0x08000000 and dispatches
the actual `ImmediateVmView::DrawByMode` body at 0x451EF0. The callback skips
all six layers while GameInf flag2 is set and returns 1.

A nested VM reference emitted 157 rather than 150 bytes: VC9 retained a second
VM address in EDI and hoisted the flag test before position stores. A partial
physical view naming draw position, rotation and flags directly leaves only
the record pointer live; the VM address is formed at the renderer call. This
recovers all 150 bytes, including the loop alignment, without extra storage.
The retained failed form is `.analysis/BulletDrawing-nested-20261201.cpp`,
with `.analysis/bullet-drawing-embedded-trial-20261201.*`.

The callback's first direct-call probe allowed LTCG to replace its fixed ECX
input, emitting 41 bytes. Exposing its function address retains the real draw
chain's callback boundary and all 44 bytes. The target registers that address
at 0x408527; the probe also keeps layer, renderer and VM inputs variable.
The renderer retains its existing `/GL` owner and angle math its normal-COFF
support lane. No existing shared source changed.

Direct Ghidra layer review and explicit callback-span review are
`.analysis/bullet-neighbor-leaf-review-20261201.txt` and
`.analysis/bullet-callback-explicit-spans-20261201.txt`. The callback has one
registered entry, a complete RET at 0x408F1B and four following INT3 bytes;
neither owner has a foreign interior entry or owned data. Independent PE
review checks all **nine fields** in
`.analysis/bullet-drawing-target-field-review-20261201.txt`.

Canonical units are `draw-bullet-layer` and `bullet-manager-draw-callback`,
both in `build/match-linked/BulletDrawing`. The one new cold context passes
both comparisons in five seconds:
`.analysis/bullet-drawing-affected-cold-20261201.log`. Full primary-TU
PE/MAP/PDB and field proofs are `.analysis/draw-bullet-layer-strict-20261201.json`
and `.analysis/bullet-manager-draw-callback-strict-20261201.json`.

## Complete update source and exact reset/update entry

`BulletUpdate.hpp` describes the physical 0x910-byte record and the manager's
six head/tail pairs at +0x14/+0x2C. `BulletManagerUpdate.cpp` clears those
chains and the +0x5C count, scans the 2,000 ordinary records and appends live
survivors by their +0x4CC layer. GameInf freezeTime together with flag10 skips
the per-record update while preserving drawing and clear-time advancement.
The 2,001st sentinel is not scanned. The original timer fast path tests the
float-rounded 0.99 double and float 1.01, then increments the integer frame
and adds double 1.0 to its fraction.

`BulletRecordUpdate.cpp` retains the complete state switch: states 2/3 move
at half speed, and state 2 can re-enter active state 1 after the VM variable
changes. Active state dispatches each pattern flag separately, moves the
bullet, checks rectangular/radial player collision and publishes hit/graze
effects. The common tail wraps, checks the extended viewport, decrements
grace/countdown values and executes the VM. Retirement calls the real reset
owner. Nine motion-pattern bodies now live in `BulletMotionPatterns.cpp`,
with wall bounce and both wrap owners in `BulletBounceWrap.cpp`. The command
interpreter now has complete source in `BulletCommands.cpp`.

The record updater's graze branch reads the difficulty-indexed table at
`0x4A7950`. Its five values match the actor table at `0x4A79D4`, but the
addresses are distinct; neither is the laser table at `0x4A7A68`. The
maintained source now declares a separate bullet table. A diagnostic relink
with the changed TU, verified unchanged support objects and the same anchor
address shows exactly one changed binding in the complete 1,026-byte record
owner (35 fields). The 258-byte manager and 40-byte callback retain all
instructions and field roles. This incremental comparison is not a cold
exact proof. The subsequent cold replay below covers all twelve affected
exact units in four contexts. Evidence: `.analysis/gpt-web-20261213/bullet-incremental.log`.

The natural retirement block now follows the VM's nonzero return rather than
placing the zero-result exit first. This restores the native `JE` to the success
exit and the explicit `XOR EAX,EAX`. The viewport failure still joins the same
retirement block. The complete candidate is 1,028 bytes (previously 1,026;
native 1,019), with all 35 field roles preserved and 207 versus 203 aligned
operand-sensitive instruction keys. Before the tail, only the short branch
into the relocated retirement block changes. The manager, callback and
command interpreter are unchanged after field replay. Reversing the move
operands or using state fallthrough did not change the candidate. Removing the
probe's direct record call regressed the manager frame to 266 bytes and the
updater's register/stack layout, despite reducing its extent to 1,020 bytes.
The original probe context is retained. The canonical callback context passes
a cold replay and reproduces the diagnostic trial. All remaining eleven exact
consumers in three contexts also pass. Together the twelve affected exact
units pass in four contexts, with no full-cohort replay. Evidence:
`.analysis/gpt-web-20261213/bullet-{trials,probe-trials,retirement-cold-delta,retirement-cold-callback,retirement-cold-remaining}.log`.

The reset at 0x408270 is now **exact across 162 bytes and two fields**.
It disables the record and applies the existing `SetFrame(-1)` contract to
timers +0x464/+0x478: current/fraction become zero, previous becomes -1,
and an uninitialized timer acquires the real scale pointer at 0x4A7948.

The complete update-chain callback at 0x408EC0 is **exact across 40 bytes and
two fields**. It skips on GameInf flag0 or flag2, tolerates a missing game
and otherwise enters the manager with native ESI. Its address registration
is at 0x4084D2. The old ten-byte 0x408EDE candidate is reached by two internal
branches and is not another function. Ghidra's private database is retained;
the maintained inventory now records the complete entry.

Current complete frontiers under VC9 RTM `/O2 /Ob1 /EHsc /GL` are:

| Owner | Candidate / target bytes | Replayed fields | Differing positions |
| --- | ---: | ---: | ---: |
| Manager 0x408D00 | 258 / 256 | 6 | 160 |
| Record 0x408900 | 1,026 / 1,019 | 35 | 742 |

Nine real existing callee TUs restore manager-in-ESI and the callback's exact
entry. Reading the positional sound's signed-short record before calculating
pan, then scanning its queue through a pointer, restores that callee's sound
argument in EDI and the bullet record in native EBX. An indexed 2,000-record
loop also recovers the manager's timer-address induction and initialization
order. Before adding the command interpreter, its only remaining differences
were offsets 200/202: native loads the
timer fraction then adds the scale; VC9 loads the scale then adds the fraction.
Compound assignment, a float local, explicit double arithmetic and small
timer helpers leave the same two bytes. A direct expanded timer body grows to
293 bytes. These trials are retained in
`.analysis/bullet-update-final-idiom-trials-20261201.*`,
`.analysis/bullet-timer-add-trials-20261201.*` and
`.analysis/bullet-timer-pointer-inline-trials-20261201.*`.
The complete command graph currently gives the record updater an EAX input
with an extra EBX save, rather than native EBX. This adds a two-byte move in
the manager. The interpreter's EBX input versus native ECX is a concrete next
ABI gap; floating temporaries and control flow remain different too.

The positional sound owner itself remains nonexact at 145/148 bytes, with
12 fields replayed and 100 differing positions. Its remaining loop-bound and
block-layout gaps are recorded in [SECONDARY_DAMAGE](SECONDARY_DAMAGE.md#positional-sound-read-order-recovers-the-bullet-register).
The shared sound edit and manager loop change pass all seven affected exact
units in six cold contexts (1,450 seconds):
`.analysis/bullet-sound-order-affected-cold-20261201.log`.

Direct Ghidra evidence is `.analysis/bullet-reset-complete-review-20261201.txt`,
`.analysis/bullet-manager-update-complete-review-20261201.txt`, the untruncated
`.analysis/bullet-record-full-span-20261201.txt` and
`.analysis/bullet-callback-explicit-spans-20261201.txt`. Independent full PE
extent/field checks are `.analysis/bullet-update-owned-extents-fields-20261201.txt`.
Neither update owner contains owned data or a foreign interior entry.

Canonical units are `reset-bullet-record`, `bullet-manager-update-callback`
and the `update-bullet-manager` / `update-bullet-record` frontiers. Cold proof
passes both exact units in two affected contexts (20 seconds), recorded in
`.analysis/bullet-reset-update-callback-affected-cold-20261201.log`.
Full strict results are `.analysis/reset-bullet-record-strict-20261201.json`
and `.analysis/bullet-manager-update-callback-strict-20261201.json`.
The current frontiers' complete diagnostic reports are
`.analysis/bullet-manager-spawn-full-replay-20261201.json` and
`.analysis/bullet-record-spawn-full-replay-20261201.json`;
private context trials are `.analysis/bullet-update-context-trials-20261201.*`
and `.analysis/bullet-update-generic-sound-trial-20261201.*`.

## Six exact motion patterns and three complete frontiers

`BulletMotionPatterns.cpp` reconstructs nine complete owners covering 2,090
target bytes. Six now pass strict comparison under VC9 RTM
`/O2 /Ob1 /EHsc /GL`, across **1,459 bytes and 30 fields**:

| Owner | Address | Exact bytes | Fields |
| --- | --- | ---: | ---: |
| UpdateBulletAcceleration | 0x40A300 | 274 | 6 |
| UpdateBulletRepeatedRelativeTurn | 0x40A4C0 | 262 | 4 |
| UpdateBulletRepeatedAbsoluteTurn | 0x40A5D0 | 256 | 4 |
| UpdateBulletRepeatedAimTurn | 0x40A6D0 | 280 | 6 |
| UpdateBulletHomingTurn | 0x40ABA0 | 189 | 8 |
| UpdateBulletPositionDrift | 0x40ADC0 | 198 | 2 |

The three repeated-turn owners use the third 0x34-byte pattern record:
timer +0x71C, speed/angle +0x730/+0x734 and duration/limit/count
+0x744/+0x748/+0x74C. At expiry they optionally queue sound, increment the
repeat count, set the next heading/speed and lazily reset the timer. The
assignment `speed = self->speed = pattern.speed` preserves the native float
store order. Reversing the assignments omits a four-byte store and shifts
the remainder of each owner. Holding a separate pattern reference also
hoists its address and shortens native full-record displacements.

Homing keeps the existing angle-difference owner at 0x40B830 in `/GL`.
Nesting aim, angle addition and shortest-angle difference preserves the native
argument placement and x87 return flow. The previous angle stays on the stack
across aim and addition; angle difference consumes two floats with RET8.
Explicit float intermediates add spills. `AddAngles` retains its normal-COFF support
lane; the separate 0x40B9D0 polar setter remains a declaration.

Position drift resets timer +0x888 on **every call**, including the active
path. Its expired branch clears mask **0xA**, rather than its dispatch flag
0x08000000. The direct PE instructions confirm both behaviors. The owner at
0x40AC60 is now named `UpdateBulletVelocityTween`: it calls the embedded
vector tween at record +0x8C0, subtracts the previous position, derives heading
from nontrivial XY velocity and always zeros Z velocity. Expiry restores the
saved position and speed from pattern nine.

Two complete primary-TU frontiers remain:

| Owner | Candidate / target bytes | Fields | Differences |
| --- | ---: | ---: | ---: |
| Initial speed 0x40A280 | 121 / 120 | 5 | 119 |
| Velocity tween 0x40AC60 | 370 / 352 | 5 | 354 |

Initial speed needs the polar callee's register-preservation information;
native keeps the record in EDX, while the candidate saves it in ESI.
Velocity tween retains extra return copying, frame and saved-register gaps.
Its current frame is unaligned again after removing the acceleration's explicit
alignment annotation; the later rounded-result section explains the exact
acceleration form. Angular acceleration is now exact through a stored-angle
read, as described below. The initial speed boost must round `5 - fraction * 5 * 0.0625` to float before adding base speed.

Direct Ghidra evidence is
`.analysis/bullet-motion-patterns-complete-review-20261201.txt`. Independent
PE checks cover every byte, branch target, return and following boundary in
`.analysis/bullet-motion-patterns-independent-extents-20261201.txt`; all nine
owners have no data or foreign interior entry. All 24 exact fields are checked
in `.analysis/bullet-motion-patterns-target-fields-20261201.txt`.

The five initially exact `update-bullet-*` units share the cold
`build/match-linked/BulletMotionPatterns` context. Reset and update callback
also pass after the header/callee changes. Three affected contexts were
cold-built in 50 seconds; the initial strict run needed the new reviewed
owner rows registered before comparison. All seven complete comparisons
then passed against those unchanged cold inputs:
`.analysis/bullet-motion-patterns-cold-strict-20261201.log` and
`.analysis/update-bullet-*-motion-strict-20261201.json`.
The four frontier diagnostics are
`.analysis/update-bullet-*-motion-canonical-full-replay-20261201.json`.
Source trials are retained in
`.analysis/BulletMotionPatterns-{draft,direct-v2,direct-v3}-20261201.cpp`.

## Motion expression trials retain the aligned-frame gap

The following private VC9 RTM `/O2 /Ob1 /EHsc /GL` trials compare complete
274-byte acceleration and 352-byte velocity-tween owners. Each report replays
every candidate address field; none of these forms is adopted.

| Source form | Acceleration bytes / fields / differences | Velocity tween bytes / fields / differences |
| --- | ---: | ---: |
| const reference to tween result | 284 / 7 / 248 | 370 / 5 / 354 |
| inline vector-valued addition/subtraction | 292 / 6 / 262 | 370 / 5 / 354 |
| explicit double math arguments | 276 / 7 / 240 | 362 / 5 / 347 |
| direct tween component writes | unchanged | 348 / 5 / 326 |
| inline vector-member heading | 278 / 6 / 241 | 370 / 5 / 354 |

A const reference does not remove the extra tween-result copy. Direct component
writes shorten the body but replace the native aggregate store sequence with
cached x87 values. Vector-valued addition materializes another result. Explicit
double arguments bypass VC9's float math overloads and remove the native float
atan2 return round-trip, without recovering the aligned frame. The member-heading
form merges the acceleration tail but still caches XY values where native reloads
memory. Putting the angular speed increment inside the polar-call argument also
leaves its 161 bytes, six fields and 78 differences unchanged.

Sources are `.analysis/BulletMotionPatterns-{const-tween,vector-returns,double-math,components,member-heading}-20261201.cpp`.
Complete comparisons are `.analysis/bullet-motion-<form>-<owner>-full-replay-20261201.json`
with adjacent semantic diffs and unit files. Cold build logs are
`.analysis/bullet-motion-expression-trials-20261201.log`,
`.analysis/bullet-motion-followup-trials-20261201.log` and
`.analysis/bullet-motion-member-heading-trial-20261201.log`.

## An aligned heading result recovers the acceleration frame

Before the stored-float fix below, a direct-heading trial used a live
`__declspec(align(8)) float` result, following the existing
`SecondaryAngleMath.cpp` result contract. Heading math is also direct in the
tween owner. Under VC9 RTM `/O2 /Ob1 /EHsc /GL`, acceleration reproduces the
native 0x14-byte aligned frame and movement slots. Its first 33 complete
instructions agreed; the first differing byte was +0x80, inside the first velocity
store. That complete contribution was a frontier at 290/274 bytes, seven
replayed fields and 153 differences. Native stores then reloads XY velocity;
the candidate spills to a temporary, writes the record and retains x87 values.
Its resulting live values also duplicate the timer-advance tail.

The complete tween changes to 375/352 bytes, five fields and 331 differences.
It now realigns its stack but retains the frame-size, saved-register and returned
vector copying gaps. Initial speed remains 121/120 bytes/five fields/119
differences; angular acceleration remains 161/159/six/78.

An aligned member Heading implementation was not inlined. Keeping the old
shared heading helper while aligning only acceleration, or adding an inline
accumulation helper, instead emitted extra fabsf/atan2f calls. Native contains
inline FABS and the x87 CRT atan2 intrinsic. Those configurations were rejected;
their unresolved reports are in
`.analysis/bullet-motion-{aligned-heading,aligned-accumulate}-trial-20261201.log`.
The earlier dual-aligned direct draft remains
`.analysis/BulletMotionPatterns-direct-aligned-heading-20261201.cpp`.

The earlier direct-heading comparisons are
`.analysis/bullet-{acceleration,tween}-direct-math-source-full-replay-20261201.json`
and their adjacent semantic diffs. Initial/angular comparisons have
`bullet-{initial-speed,angular-acceleration}-direct-math-source` prefixes.
All ten affected exact units pass four cold contexts: the five primary motion
owners in 219 seconds, then update callback, three bounce/wrap owners and sprite
transform in 291 seconds. Logs are
`.analysis/bullet-acceleration-direct-math-primary-cold-20261201.log` and
`.analysis/bullet-acceleration-direct-math-consumers-cold-20261201.log`.

## Exact acceleration through stored float velocity and a rounded work result

`UpdateBulletAcceleration` is now exact at **0x40A300..0x40A411: 274 bytes,
72 instructions and six fields** under the existing VC9 RTM
`/O2 /Ob1 /EHsc /GL` profile. The complete owner has two RETs, no owned data
and no foreign interior entry. It scales scalar speed and XYZ acceleration,
keeps heading for tiny XY velocity and advances its timer on both paths.

Heading explicitly reads the float velocity already stored in the record.
A read-only volatile view prevents x87 cached values from replacing those
observed memory loads. An ordinary volatile float work variable preserves the
absolute-value and atan2 stores/reloads. Double math inputs avoid the additional
float-argument temporaries introduced by the CRT float overloads. The work
variable has no explicit alignment annotation: adding one reserves eight extra
stack bytes and shifts all movement slots by eight, leaving exactly seven byte
differences. Removing it lets VC9 naturally emit the native aligned 0x14-byte
frame. Scoping or predeclaring the work value, using a qualified view of its
storage, or disabling GS did not remove those seven differences.

Complete target and six-field review is
`.analysis/bullet-acceleration-target-fields-20261201.txt`, corroborating the
cached direct Ghidra/full-extent reviews above. The final private proof is
`.analysis/bullet-motion-natural-rounded-result-acceleration-full-replay-20261201.json`.
Seven-difference forms and other failed trials are retained as
`.analysis/BulletMotionPatterns-{rounded-velocity,shared-rounded-result,scoped-rounded-result,rounded-double-inputs,qualified-result-view,predeclared-result,scaled-result}-20261201.cpp`,
with matching `bullet-motion-<form>-acceleration-full-replay-20261201.json`
reports. The GS comparison is
`.analysis/bullet-motion-shared-result-gsminus-acceleration-full-replay-20261201.json`.

All ten existing affected exact units pass four cold contexts in 237 seconds:
`.analysis/bullet-acceleration-rounded-canonical-cold-20261201.log`.
The acceleration unit then passes strict comparison against
the same cold primary image:
`.analysis/update-bullet-acceleration-rounded-strict-20261201.json`.
Current remaining frontiers are `.analysis/bullet-{initial-speed,angular-acceleration,tween}-rounded-source-full-replay-20261201.json`.
Their complete measurements are 121/120/five/119, 161/159/six/78 and
370/352/five/354, respectively. Original source qualifiers and TU/class identity
remain unknown.

An isolated application of the same rounded math to velocity tween leaves
acceleration exact, but emits 376/352 bytes, five fields and 207 differences.
Its frame grows to 0x3C versus native 0x2C, and the extra returned-vector copy
remains. That form is private, not adopted:
`.analysis/BulletMotionPatterns-rounded-tween-20261201.cpp` and
`.analysis/bullet-motion-rounded-tween-velocity-tween-full-replay-20261201.json`.

## Exact wall bounce and horizontal/vertical wrapping

`BulletBounceWrap.cpp` recovers three complete public primary-TU owners,
**609 bytes and 21 fields**, under VC9 RTM `/O2 /Ob1 /EHsc /GL`:

| Owner | Address | Exact bytes | Fields |
| --- | --- | ---: | ---: |
| UpdateBulletWallBounce | 0x40A930 | 281 | 7 |
| WrapBulletHorizontal | 0x40AA50 | 153 | 8 |
| WrapBulletVertical | 0x40AAF0 | 175 | 6 |

Wall bounce first tests the center against the playfield. Pattern-four side
bits select top, bottom, right and left reflection. A configured speed above
-990 replaces the current speed, and polar velocity is recomputed even if no
selected wall reflected. Only an actual reflection increments the count and
queues sound; reaching the limit clears flag 0x100. The local reflection
result must be an `int`: `bool` emits byte BL operations and shortens the
owner to 269 bytes. Its physical count/limit/side fields are +0x778/+0x77C/+0x780.

Wrapping first checks the complete sprite rectangle, then moves a center
beyond X +/-192 or Y 0/448 by sprite width plus 384 or sprite height plus 448.
Each crossing subtracts 1.0 through the real scaled-timer owner and optionally
queues sound. Timers +0x7B8/+0x7EC track the remaining crossings; an exhausted
timer toggles flag 0x20000/0x40000 on the outside path.

Keeping timer/sound handling in each directional branch lets VC9 merge the
shared instructions into the native layout. Factoring them into a common
source tail instead saves ESI later and changes the vertical branch layout:
the failed owners are 153/153 with 64 differences and 175/175 with 109.
Horizontal accesses use the position view; vertical accesses retain the full
record base. The real viewport body is compiled with `/GL` in this context,
preserving point ECX and sprite EDX across its call. Its existing standalone
normal-COFF proof remains separate.

Direct full Ghidra review is
`.analysis/bullet-bounce-wrap-complete-review-20261201.txt`. Independent
complete PE extent, branch, neighbor and field checks are
`.analysis/bullet-bounce-wrap-owned-extents-fields-20261201.txt`.
All three owners have no owned data or foreign interior entry. Failed and
successful source forms are retained as
`.analysis/BulletBounceWrap-{initial,integer,structured}-20261201.cpp`.

Canonical units `update-bullet-wall-bounce`, `wrap-bullet-horizontal` and
`wrap-bullet-vertical` share `build/match-linked/BulletBounceWrap`. All three
and the affected update callback pass two cold contexts in 57 seconds:
`.analysis/bullet-bounce-wrap-affected-cold-20261201.log`.
Full strict proofs are `.analysis/update-bullet-wall-bounce-strict-20261201.json`
and `.analysis/wrap-bullet-{horizontal,vertical}-strict-20261201.json`.
Before adding the interpreter, the complete record updater contributed
1,023/1,019 bytes, with all 35
fields replayed and 775 differing positions. Its native early retirement
branch is restored, but movement temporaries, control flow and the remaining
command boundary still differ. The manager retains only its two floating-add
operand differences.

## Complete command interpreter, emission loop and exact sprite callback

The interpreter at 0x409700 owns **2,796 bytes through 0x40A1EB**. Ghidra's
default 2,670-byte extent stops at the final RET, omitting two alignment
bytes, three five-entry jump tables and 64 selector bytes. All fifteen apparent
external interior references come from those owned tables. Reviewing every
trailing byte finds only references from this interpreter; four CC bytes
separate it from the independent emission loop at 0x40A1F0.

`BulletCommands.cpp` implements the complete 18-record dispatcher. Each record
is the existing 24-byte `SecondaryHostPattern`: two floats, two integer
arguments, opcode and execution gate. The gate is a raw integer test, rather
than a floating comparison. Commands configure all eleven pattern records,
change bullet appearance, alter heading/speed, set VM flags, manipulate the
command index and emit child bullets. Appearance keeps the original full-width
type lookup for size/script and the later signed-short type lookup for clear
behavior. Its table stride is 0xD0: script at zero, 48 sprite indices at +4,
collision size at +0xC4 and clear kind at +0xCC.

Child emission consumes the next command too and fills the existing
0x214-byte `SecondaryHostRecord`. Packed argument bytes select type, signed
subtype, kind and auxiliary flags; the next command supplies angles, count
and flags. The whole 18-command array is copied. The command index advances
twice on ordinary emission and three times when the high bit also requests
clearing. `BulletEmission.cpp` implements the actual signed-short row/column
loops and captures player aim once; spawner result 1 stops emission before
optional positional sound. The underlying 0x408F20 spawner now has complete
source in `BulletSpawn.cpp`.

`BulletSpriteTransform.cpp` is **exact across all 59 bytes and both fields**
at the previously unlisted 0x40B7D0 entry. Its published fastcall receives VM
in ECX and sprite in EDX. The VM's +0x430 closure points to the bullet; signed
type/subtype are at +0x90C/+0x90E. A negative first sprite preserves the input;
otherwise it returns `sprites[sprite + 3 * subtype]`. An `int` type local
recovers the single native MOVSX; a short local adds MOVZX plus MOVSX and
emits 62 bytes.

Current complete frontiers are:

| Owner | Candidate / target bytes | Fields | Differences |
| --- | ---: | ---: | ---: |
| ExecuteBulletPatternCommands | 2,692 / 2,796 | 67 | 2,541 |
| EmitSecondaryHostRecord | 132 / 136 | 4 | 133 |

The interpreter's provisional `/GS-` profile reproduces the absence of a
cookie in the target's aligned 0x220-byte frame. The initial default-GS build
has a cookie and a 0x228-byte frame. This observation does not identify the
original TU flags or record declaration. Ordinary support contexts apply
`/GS-` only to this new interpreter TU. Other remaining differences include
EBX versus native ECX input and angle temporaries. Inspection of the complete
comparison confirms that VC9 already duplicates the post-switch event store
into the native appearance-case exits. The emitter reproduces TEST-zero/CMP-one
status handling, but uses four bytes of local storage instead of eight.
Switch-based status handling emits SUB instructions instead; adding unused
storage would not explain the original source.

Target evidence is `.analysis/bullet-command-interpreter-review-20261201.txt`,
`.analysis/bullet-command-table-references-20261201.txt`,
`.analysis/bullet-command-owned-code-tables-20261201.txt` and
`.analysis/bullet-sprite-transform-explicit-span-20261201.txt`.
Independent helper extents and callback fields are in
`.analysis/bullet-command-helpers-extents-fields-20261201.txt`.
Canonical complete diagnostic reports are
`.analysis/bullet-{commands,emission}-spawn-full-replay-20261201.json`;
the interpreter comparison includes every table and selector byte.

Canonical `transform-bullet-sprite` and the affected update callback pass
two cold contexts in 43 seconds:
`.analysis/bullet-commands-affected-cold-20261201.log`.
Full callback proof is `.analysis/transform-bullet-sprite-strict-20261201.json`.
The interpreter and emitter are separate frontier units
`execute-bullet-pattern-commands` and `emit-secondary-host-record`.

## Interpreter input and indexed-loop trials

A private record-member implementation leaves the complete interpreter at
2,692/2,796 bytes, with all 67 fields replayed and the same 2,541 differences.
It still receives the record in EBX. Declaring a natural member alone does not
recover native ECX input under the current LTCG graph.

A second trial checks the initial bound before a do/while loop, reads opcode
through the captured index and advances that index on non-recursive paths.
It emits 2,696 bytes and 2,569 differences across the same 67 fields. It neither
recovers the native register allocation nor improves the complete owner.
Neither source form is adopted. Recursive child emission retains fresh memory
index updates after the call; a cached pre-call index would change behavior.

Retained sources are `.analysis/BulletCommands-{member,indexed-do}-20261201.cpp`.
Cold contexts, full comparisons and instruction diffs are
`.analysis/bullet-command-{member,indexed-do}-unit-20261201.json`,
`.analysis/bullet-command-{member,indexed-do}-full-replay-20261201.json` and
`.analysis/bullet-command-{member,indexed-do}-semantic-diff-20261201.txt`.
Build output is `.analysis/bullet-command-input-trials-20261201.log`.

## Complete 2,004-byte bullet spawner

`BulletSpawn.cpp` reconstructs the complete 0x408F20 owner through 0x4096F3.
Its 1,945-byte code bounding span includes six loop-alignment bytes omitted
from Ghidra's sparse 1,939-byte body. Three more alignment bytes and 9/5-entry
jump tables complete the **2,004-byte** owner. All fourteen apparent external
interior references originate in those owned tables; every trailing-byte
reference comes from the spawner. Twelve CC bytes precede the interpreter.

The source scans at most 2,000 records from the manager cursor and wraps at
state-5 sentinel entries. VC9 RTM `/O2 /Ob1 /EHsc /GL` naturally unrolls this
ordinary loop five times, matching the native search structure. Pool exhaustion
returns 1 before reading the emission kind. Nine modes cover alternating fans,
aimed/absolute rings, half-step rings, random angle, random speed and both.
The RNG uses the real unsigned 32-bit owner and distinct calls for each sample;
the unit and range product round separately before adding the lower bound.

Position-offset polar conversion uses the normalized heading, while initial
velocity uses the original heading argument. Z is then forced to float 0.1.
Manager +0x60 holds the squared player cutoff. A positive cutoff rejects a
nearby bullet with -1 after writing speed/angle/position, before activation,
timer/VM initialization or cursor advancement. The squared distance rounds
once after the complete expression; materializing separate float differences
adds native-absent rounding stores.

Successful setup preserves both lazy timer resets, signed type/subtype,
animation callback/closure and binding, clear behavior, draw layer, sound,
ten-frame outside grace and the optional state-2 four-velocity backstep.
It copies all 18 commands, retains the original flags, clears active patterns,
loads the initial command index, runs commands and executes the VM before
advancing the cursor. The type table's formerly unnamed +0xC8 field is now
`drawLayer`.

An early kind-load trial improves register-save placement but moves a record
read before successful pool acquisition; that form was rejected. The retained
source preserves the native read order. Passing random bounds by reference
removes extra copies. An actual `AnimationExecution.cpp` support trial leaves
spawner and emission-loop sizes unchanged, so that larger context remains
private. The existing unresolved VM call stays declared in this family.

The canonical frontier contributes **2,000/2,004 bytes**, with all **59 fields**
replayed and **1,549 differing positions**. Remaining differences include
ESI save/restore placement, the unsigned RNG conversion's double 2^32 constant
versus native float 2^32, binding argument-load order and cursor-exit layout.
The original simple draft emitted 2,048 bytes; reference bounds and unsigned
kind handling reduced it to 2,012, while the direct distance expression and
native branch structure reduced it to 2,000. The four-byte size gap is not an
exact match.

Target evidence is `.analysis/bullet-spawn-complete-review-20261201.txt`,
`.analysis/bullet-spawn-table-references-20261201.txt` and
`.analysis/bullet-spawn-owned-code-tables-20261201.txt`.
Complete source trials and comparisons are retained under
`.analysis/bullet-spawn-{rounding-trials,idioms-trial,real-vm-trial}-20261201.*`.
Canonical `spawn-bullet-from-record` remains a nonexact frontier; its full
comparison includes both tables in
`.analysis/bullet-spawn-canonical-full-replay-20261201.json`.

The existing update and sprite callbacks both pass their affected cold
contexts in 105 seconds:
`.analysis/bullet-spawn-affected-cold-20261201.log`.
No exact total is added for the spawner's source or near-sized contribution.

## Exact unlisted XY squared-length owner

The previously uninventoried entry at **0x40B810..0x40B825** computes the
float-rounded value `x*x + y*y`. Its complete owner is **22 bytes**, with one
RET, no calls, branches, data or address fields. Five preceding and ten
following CC bytes separate the adjacent sprite callback and angle-difference
owners. Direct Ghidra explicit-span review finds no recovered caller or
foreign interior entry. The arithmetic establishes the physical two-float
input, while original class, TU and game/library authorship remain unknown.

`BulletPlaneMath.cpp` retains the final float local and return reload;
`bullet-plane-math-context.cpp` keeps the pointer variable. VC9 RTM
`/O2 /Ob1 /EHsc /GL` naturally assigns the vector to native EAX and reproduces
all 22 bytes as a unique public primary-TU contribution. Canonical unit is
`bullet-plane-length-squared` in `build/match-linked/BulletPlaneLengthSquared`.
Target evidence is `.analysis/bullet-plane-length-squared-review-20261201.txt`
and `.analysis/bullet-plane-length-squared-independent-review-20261201.txt`;
the cold log and strict proof are
`.analysis/bullet-plane-length-squared-affected-cold-20261201.log` and
`.analysis/bullet-plane-length-squared-strict-20261201.json`.

The emission-loop frame gap remains open. A record-member implementation
with an inline compatibility wrapper, an outer-scope status variable and
outer-scope loop counters each remain 132/136 bytes, four replayed fields
and 133 differences. None is adopted. Sources and full comparisons are
`.analysis/BulletEmission-{member,outer-status,outer-counters}-20261201.cpp`,
`.analysis/bullet-emission-member-trial-20261201.*` and
`.analysis/bullet-emission-scope-trials-20261201.*`.

A double-precision aim local does not explain the frame either:
it emits 144 bytes with a 16-byte local frame, qword aim storage and another
float conversion before the spawner call. Native retains dword storage and
eight local bytes. This failed form is
`.analysis/BulletEmission-double-aim-20261201.cpp`, with its complete
`.analysis/bullet-emission-double-aim-full-replay-20261201.json`.

The all-float division form `float(RandomNext32(...)) / 4294967296.0f` also
leaves the complete spawner at 2,000/2,004 bytes, 59 fields and 1,549 differences.
It retains the same double-width 2^32 conversion constant and is not adopted.
Evidence is `.analysis/BulletSpawn-float-division-20261201.cpp` and
`.analysis/bullet-spawn-float-division-full-replay-20261201.json`.

## Exact 407-byte weighted proximity query

`CountNearbyBulletWeight` in `BulletProximity.cpp` matches the previously
unlisted **0x40B630..0x40B7C6 owner: 407 bytes, 139 instructions and five
constant fields** under VC9 RTM `/O2 /Ob1 /EHsc /GL`. Its RET4 at 0x40B78B
precedes several width-dependent tails; the final backward branch ends the
owner. There are no calls, owned tables/data or foreign interior entries.
Nine CC bytes separate the sprite callback at 0x40B7D0. Original caller,
nominal class and TU remain unknown.

The query scans 2,000 bullet slots and skips state zero or three. It squares
the float radius, constructs four XY corners and skips only if **all four
float-rounded squared distances exceed the radius squared**. Equality is
included; an unordered distance prevents that skip. This is the observed
corner test, rather than a general circle/rectangle intersection algorithm.
The VM pointer at record +0x3B4 supplies sprite width at +0x38. Missing sprites
contribute nothing; widths at most 8/16/32/64 contribute 1/1/4/10, respectively.
Larger or unordered widths contribute nothing.

Corner construction matters to exact codegen. Preserve the first left and
right corners, then move the two original Y coordinates by the full height.
This reproduces the native float stores/reloads and reuse of each X-distance
square. A first draft initialized/copied whole vectors and used an incorrect
strict-inside test, producing 479 bytes. Correcting the bound and assigning
all corners after both bounds produced 397 bytes. Interleaving the preserved
corners with the original mutations gives the complete 407-byte match.
The natural free-function boundary becomes native manager ECX, point EDI
and stack radius through LTCG.

Direct Ghidra review is `.analysis/bullet-proximity-score-review-20261201.txt`;
independent complete extent/field review is
`.analysis/bullet-proximity-independent-review-20261201.txt`.
Private drafts and complete comparisons are
`.analysis/BulletProximity-{corners,mutating}-20261201.cpp` and
`.analysis/bullet-proximity-{corners,mutating}-full-replay-20261201.json`.
Canonical `count-nearby-bullet-weight` cold-built its new two-TU context in
41 seconds: `.analysis/bullet-proximity-canonical-cold-20261201.log`.
That log's first comparison stopped before the new reviewed ledger row existed;
strict comparison of the same cold image passes after adding the row:
`.analysis/count-nearby-bullet-weight-strict-20261201.json`.
No existing executable input changed, so there are no affected older contexts.

## Five exact VM and vector leaves in the bullet neighborhood

Five previously unlisted owners in 0x40B950..0x40B9CA now match complete
public primary-TU PDB contributions under VC9 RTM `/O2 /Ob1 /EHsc /GL`.
Their 92 owned bytes exclude the intervening CC separators. Each has one RET,
no branches/calls, no owned data/address fields and no foreign interior entry.

| Source function | Complete target span | Bytes |
| --- | --- | ---: |
| ClearBulletVmBlendMode | 0x40B950..0x40B957 | 8 |
| SetBulletVmAdditiveBlend | 0x40B960..0x40B972 | 19 |
| SignalBulletVmEvent2 | 0x40B980..0x40B98C | 13 |
| SubtractBulletVector | 0x40B990..0x40B9A8 | 25 |
| BulletPlaneDistanceSquared | 0x40B9B0..0x40B9CA | 27 |

The first two replace VM blend bits4..6 with zero/one, as also seen in the
interpreter's 0x10000000 command. The renderer uses this field as its blend
selector; one selects source-alpha/additive destination blending. The event
leaf writes word2 at VM+0x37C. A plain **void** assignment naturally emits
`MOV EAX,2` followed by the AX store, so that register value alone does not
establish an integer return contract. The vector subtraction updates XYZ in
place; squared distance uses only XY, rounding the completed sum once. No
original caller, nominal class/TU or game/library authorship was recovered.

Source is `BulletInlineLeaves.cpp`, with a variable-input probe in
`probes/bullet-inline-leaves-context.cpp`. No existing compilation input was
modified. Direct Ghidra review covers the complete 123-byte neighborhood,
including its separators:
`.analysis/bullet-inline-leaves-review-20261201.txt`.
Each owner is independently decoded in
`.analysis/bullet-inline-leaves-independent-review-20261201.txt`.
The private complete comparisons are
`.analysis/bullet-inline-{clear-blend,additive-blend,event2,subtract,distance}-full-replay-20261201.json`.
All five canonical units pass **one cold context in seven seconds**:
`.analysis/bullet-inline-leaves-canonical-cold-20261201.log`.
Their individual `<unit>-strict-20261201.json` proofs remain under `.analysis/`.

## A class-valued tween result reproduces the complete bullet caller

An isolated VC9 RTM `/O2 /Ob1 /EHsc /GL` experiment reproduces all **352 bytes
and five fields of 0x40AC60** when the tween actually returns a 12-byte vector
value class and subtraction is its inline member operation. The class derives
from the existing physical CameraVector and has ordinary float-component and
base-copy constructors. Both the caller and the complete tween implementation
are compiled with this return type; the original implementation remains a
separate inspected baseline. The extra returned-POD copy disappears, and the
native 0x2C-byte aligned frame and saved-register placement follow naturally.
Acceleration remains 274/274 bytes with zero differences.

A member subtraction view alone leaves the old 370/352-byte caller unchanged;
with rounded math it leaves 376/352 unchanged too. The return-value class is
the effective difference. Copying CameraVector fields through float assignments
in its conversion constructor makes the tween implementation 887/883 bytes,
with FLD/FSTP replacing native integer copies. Initializing its CameraVector
base through the ordinary copy constructor restores the full 883-byte extent.
Only four bytes then differ: +0x166/+0x169/+0x170/+0x173, where mode17's second
control update commutes the Y/Z add operands. An explicit class copy constructor
does not change these observations.

This is a diagnostic caller match, not a canonical exact addition. The shared
return interface remains unchanged until the complete callee and affected
consumers are preserved. At that source epoch, a StageScript.hpp interface edit
reached 404 exact units in 180 output families; the historical private
scope plan is `.analysis/bullet-value-interface-affected-plan-20261201.txt`.
Original nominal class and TU identity remain unknown.

Retained sources are
`.analysis/BulletMotionPatterns-{member-subtraction,member-rounded-subtraction,value-return,copy-value-return,base-copy-value-return}-20261201.cpp`.
Complete caller/callee/acceleration reports are
`.analysis/bullet-tween-base-copy-value-return-{caller,callee,acceleration}-full-replay-20261201.json`.
Logs are `.analysis/bullet-tween-member-subtraction-trials-20261201.log`,
`.analysis/bullet-tween-value-return-trials-20261201.log` and
`.analysis/bullet-tween-base-copy-value-return-trial-20261201.log`.
Changing addition spelling leaves the same four callee differences; volatile
operand helpers fix some operand choices but change stack slots and other
floating operations. Those failed reports use
`bullet-tween-{ordered-value-return,commuted-value-return,right-read-value-return}-callee`
prefixes under `.analysis/`. Further compound/class-valued addition trials are
recorded in `.analysis/bullet-tween-value-addition-trials-20261201.log`.

## Paired value-return boundaries and the remaining four callee bytes

The single-algorithm experiment places the real value-return implementation in
a private copy of StageTween.cpp and forwards the existing CameraVector API
through an ordinary inline C++ value conversion. The bullet calls the value
function directly. This still gives a complete 352-byte/five-field caller match,
274-byte acceleration match, and an 883-byte callee differing only at the same
four mode 17 operand bytes. Thus retaining the old implementation as a separate
baseline was not the cause. The corrected private diagnostic removes the
wrapper binding after the final name fallback; the measured bullet caller
references the actual value kernel.
Sources and complete reports use the `integrated-value` prefixes under `.analysis/`,
with log `.analysis/bullet-tween-integrated-value-trial-20261201.log`.

Making only mode 17's previous value a class object reproduces its whole branch:
the first 128 complete instructions agree. It shifts the remaining gap into
Hermite evaluation, however: an early X load and an extra FXCH yield 887/883 bytes
and 262 differences. The base-copy form remains the closest complete callee at
883/883 bytes and four differences. Keep both epochs rather than mixing their
instruction ranges. Relevant reports are
`.analysis/bullet-tween-typed-previous-value-return-callee-full-replay-20261201.json`
and `.analysis/bullet-tween-base-copy-value-return-callee-full-replay-20261201.json`.

A class-typed result local emits 907 bytes; method receivers emit 883 bytes with
67/77 differences; a value-class state view emits883 with 105 differences.
Compound additions and promoted arithmetic retain the four-byte gap. Volatile
operand/read forms add spills or change unrelated slots; class-valued addition
or scaling changes other return/copy scheduling. Scalar reference arguments and
switching the target's scale-helper order leave the Hermite gap unchanged.
Calling the existing coefficient helper instead yields 882 bytes/320 differences.
All these are rejected private forms; canonical sources and credit are unchanged.
Logs are `.analysis/bullet-tween-{value-addition,four-byte,hermite-value,scalar-argument,method-value}-trials-20261201.log`
and `.analysis/bullet-tween-{typed-local-value-return,typed-previous-value-return,typed-state-value-return,sampled-control-value-return,coefficients-value}-trial-20261201.log`.
The next unresolved question is which value/temporary semantics preserve both
mode 17's operand choice and the native Hermite schedule in one complete owner.

### Observed control operands preserve Hermite but move the temporary (2026-12-02)

A dedicated inline addition helper taking a `const volatile CameraVector &`
left operand reproduces all three native control2-add operand orders without
changing the Hermite branch. The complete value-return callee is 883/883 bytes
with all four address fields replayed. Its six remaining differences are the
three temporary stores and their corresponding integer reloads: candidate
ESP+14/18/1C instead of native ESP+20/24/28. This is a second useful frontier
beside the original four operand differences, not an exact addition.

Evidence is `.analysis/bullet-control-left-volatile-20261202-full-replay-20261201.json`
and its sibling semantic diff; the recipe and results are in
`.analysis/bullet-tween-control-value-trials-20261202.{py,log}`.
Passing either vector by value introduces copies (911 bytes), both by value
yield 935 bytes, and the compound value form yields 907 bytes. Assignment and
`memcpy` conversion constructors retain the original four differences; a
class-typed previous local with the latter still yields the 887-byte Hermite
gap. See `.analysis/bullet-tween-copy-constructor-trials-20261202.log`.
The next useful comparison is the second addition's temporary lifetime and
slot reuse in these two complete 883-byte owners.

## Exact angular acceleration through a stored-angle read

`UpdateBulletAngularAcceleration` at 0x40A420..0x40A4BE matches all 159 bytes
and six fields under the pinned VC9 RTM `/O2 /Ob1 /EHsc /GL` family. Native
writes the float result of `AddAngles` to record +0x458 before updating speed,
then reloads the angle for the polar setter. The ordinary inline velocity
helper retained the angle across that update, producing 161 bytes. A local
const volatile reference to the stored angle preserves both operations and
closes the complete owner without changing the shared helper.

The prior direct Ghidra and independent PE boundary review covers all 39
instructions, both returns, no owned data and no foreign interior entry.
The six independent target fields are in
`.analysis/bullet-angular-acceleration-target-fields-20261201.txt`: timer calls
at +32/+152 to 0x459270, time-scale reads at +50/+103 to 0x4A7948,
`AddAngles` at +76 to 0x458E30 and the polar setter at +141 to 0x40B9D0.
The private complete comparison is
`.analysis/bullet-stored-angle-update-bullet-angular-acceleration-full-replay-20261201.json`.
Strict acceptance is recorded in
`.analysis/update-bullet-angular-acceleration-stored-strict-20261201.json`.
All 12 affected exact units passed four cold contexts in 139 seconds:
`.analysis/bullet-angular-stored-canonical-cold-20261201.log`.

Further paired value-return experiments preserve the earlier tween gap.
An in-place control2 update shrinks the complete callee to 859/883 bytes.
Class-valued previous locals in both incremental branches yield 887/883 bytes;
a class previous only in mode 7 retains the four original differences. A class
copy of control2 yields 907/883 bytes. Removing the previous-Y volatile view
from the typed-previous experiment retains its 887-byte Hermite gap; removing
the control volatile view also changes the first incremental add and ordinary
interpolation. These are complete owner comparisons, with no source adoption.
Sources and reports are under
`.analysis/bullet-tween-{inplace-value-trial,value-locals-trials,value-observation-trials}-20261201.{py,log}`
and their per-case full-replay JSON files.

## An inline conversion cannot forward the POD tween result

Keeping the actual `StepStageVectorTween` implementation and return declaration
unchanged, an inline function that genuinely converts its POD result to
`BulletTweenVectorValue` still leaves the bullet caller at 376/352 bytes, five
fields and 207 differences. Native uses a 0x2C-byte frame and reads the tween
result through the returned pointer. The conversion instead reserves 0x3C
bytes, reloads XYZ into integer registers and copies the result before the
subtraction. Both exact acceleration owners remain unchanged. This rules out
that narrower conversion as a way to adopt the 352-byte caller while retaining
the existing return interface.

Source and complete comparisons:
`.analysis/BulletMotionPatterns-inline-conversion-20261201.cpp`,
`.analysis/bullet-tween-inline-conversion-trial-20261201.{py,log}` and
`.analysis/bullet-inline-conversion-update-bullet-velocity-tween-{full-replay-20261201.json,semantic-diff-20261201.txt}`.
The source includes the newly exact angular-acceleration change. The opposite
conversion direction in the earlier integrated experiment still needs the
actual value-class callee's four remaining bytes resolved.

Using value-class returns consistently in all four vector helpers produces a
complete 863-byte callee with 308 differences; also making the algorithm's
locals class-valued produces 883 bytes with 434 differences. Neither preserves
the native temporary-copy and Hermite schedules. Complete epochs are in
`.analysis/bullet-tween-complete-value-trials-20261201.{py,log}` and
`.analysis/bullet-tween-class-{helpers,locals}-callee-full-replay-20261201.json`.

The maintained initial-speed and velocity-tween frontiers were also compared
against the new canonical cold family: they retain 121/120 bytes/five fields/119
differences and 370/352/five/354, respectively. Their current reports are
`.analysis/bullet-{initial-speed,tween}-stored-angle-source-full-replay-20261201.json`.

An explicit class copy constructor using the same ordinary base copy also
retains exactly the original four differences, at +0x166/+0x169/+0x170/+0x173.
Its actual callee definition and header are retained separately in
`.analysis/StageTween-explicit-base-copy-20261201.cpp` and
`.analysis/bullet-tween-explicit-base-copy-20261201.hpp`; the complete comparison
is `.analysis/bullet-tween-explicit-base-copy-callee-full-replay-20261201.json`.

Returning a class value from the addition helper through a POD intermediate
preserves 883 bytes but leaves 52 differences: mode 7 scheduling, all three
control2 add operands and Hermite temporary slots. Its complete report is
`.analysis/bullet-tween-add-conversion-callee-full-replay-20261201.json`, produced
by `.analysis/bullet-tween-add-conversion-trial-20261201.py`. The original
883-byte/four-difference callee remains the closest complete paired result.

Explicitly constructing all class-valued tween returns leaves the same complete
883-byte/four-difference callee. Naming a class return object only in mode 17
instead leaves 883 bytes with 77 differences, including mode 7 and Hermite
scheduling. Evidence: `.analysis/bullet-tween-return-construction-trials-20261201.{py,log}`.
A volatile float aim in the emission loop retains the 132/136-byte frontier;
`.analysis/bullet-emission-volatile-aim-trial-20261201.{py,log}` rules out that
qualifier as the explanation for its native eight-byte local frame.

A later resolver audit found that the integrated diagnostic's early wrapper
exclusion could be undone by its generic function-name fallback. The corrected
`.analysis/bullet-tween-integrated-no-wrapper-diagnostic-20261201.py` excludes
it after that fallback and asserts the absence of a wrapper binding. The
existing cold StageTween family exercises that negative case: its wrapper had
been rebound. Complete receipt-verified rechecks leave four differences in the
883-byte callee after replaying its four fields. The 352-byte caller and 274-byte
acceleration have zero differences after all five and six fields are replayed.
The caller's field names the actual class-valued kernel. New reports use
`.analysis/bullet-tween-integrated-no-wrapper-{callee,caller,acceleration}-full-replay-20261201.json`;
no compilation inputs or canonical exact claims changed.

Writing mode 17's control addition into a caller-owned vector temporary does
not transfer the checksum result to this floating-point owner. Both aggregate
and field-writing output helpers retain 883 bytes but leave 43 differences:
the original mode-17 operand gap plus changed Hermite scheduling. Neither is
adopted. Retained sources/recipes and reports use the
`.analysis/bullet-tween-output-add-{aggregate,fields}-callee` prefixes and
`.analysis/bullet-tween-output-add-trials-20261201.{py,log}`. Their build caches
are archived as described in [ARTIFACTS](ARTIFACTS.md).

## 2026-12-11: exact record emission in the real dispatcher context

The original `40A1F0` is now exact across its complete 136-byte body.
Replace the smaller bullet-update diagnostic context, which emitted 132
bytes, with the actual secondary-instruction dispatcher family. Retain
`BulletEmission.cpp` as primary /GL source and link the dispatcher as a
support producer. This restores the private ESI record receiver and
eight-byte local frame, with no change to the natural nested emission
loops. Review the four native fields independently: bullet manager
4A8D68 (+7), player angle 431D90 (+16), record spawn 408F20 (+63),
and positional sound 44A260 (+123). The cold linked comparator verifies
all four bindings and zero byte differences with unique primary-TU
PE/MAP/PDB ownership. The 2,004-byte individual spawn owner and the
16,556-byte dispatcher remain separate non-exact frontiers. Evidence:
.analysis/gpt-web-20261211-dispatch-resume/emission-compare.json.

## 2026-12-11: native cutoff comparison and shared bullet polar helper

The source comparison `cutoff > distance` in 408F20 recovers the
native x87 distance rejection sequence: load the cutoff before the
two squared products, round their sum to float, reload, FCOMPP, and
use the original ordered TEST AH,5 / JP branch. This preserves
comparison semantics including unordered inputs. The canonical
primary-TU spawn contribution is now 2,008 bytes versus native 2,004,
with 59 diagnostically replayed fields and 1,287 differing positions
(previously 1,549). It remains non-exact.

The direct native helper 40B9D0 writes XY only, with thirteen calls
across ten owners. BulletPolar.cpp supplies the existing common
BulletPolarVector member using natural C++ double-argument cos/sin
and final float stores. Its 38-byte normal-COFF body retains the
thiscall boundary, but paired FSINCOS remains unmatched. All twenty-one
configured bullet consumer units include the real producer. All
fourteen affected exact units pass in six cold contexts.

The selected dispatcher additionally links the actual VM reset and
bullet sprite transform. Compile the reset support TU as normal COFF
in this diagnostic context: its LTCG trial duplicated the 111/115
float-reader tail. The separate exact reset primary unit is unchanged.
The selected dispatcher retains 16,544 bytes, 4,017 instructions, 467
calls, 135 entries, and all reader multiplicities. Evidence:
.analysis/gpt-web-20261211-bullet-spawn/.

## 2026-12-13: common position-vector addition and positioned-factory arguments

The complete record-update owner now uses the same typed three-component
addition in its active and half-speed paths. Keep the two rounded vector
temporaries in the half-speed path, and use the active position reference
for movement, collision tests, effects and sound. The earlier candidate
repeated record-relative Y/Z accesses despite retaining the position address.

The previous link specialized the positioned factory to layer 22, dropping
the native stack layer argument at both collision effect sites. The independent
variable-input caller in `probes/bullet-positioned-vm-context.cpp` preserves the
general factory interface (the native game also calls it with other layers).
Only the record frontier context adds that probe.

The selected cold primary-TU contribution is 1,020 bytes versus 1,019
native and 1,028 before this change. It retains all 25 direct calls and
all 35 ordered link-resolved symbol identities; 211 of 266 target instruction
keys align versus 207 previously (addresses normalized, other operands
retained). This is a diagnostic, not exactness. The strict comparator rejects
the extent; private EBX receiver, stack homes, register roles and x87
scheduling remain open. A position-reference-only variant was 1,016 bytes
with 191 aligned keys; it was not selected. All twelve affected exact
consumers passed cold replay in four contexts. No full cohort was replayed.
Evidence: `.analysis/gpt-web-20261213b/bullet-{shared-add-diagnostic,selected-fields,shared-add-affected}.log`.

### Independent top-edge reflection (2026-12-13)

The gap at `40A8B0..40A8E3` is a separate 52-byte boundary method. When
Y is strictly below zero (not unordered), it negates the heading and Y,
then returns one; otherwise it returns zero. The inherited physical view
uses the existing Y/angle offsets 440/458 without altering shared headers.
The complete normal-COFF VC9 `/O2 /Ob1` contribution matches without
relocations or byte differences. The explicit Ghidra span finds neither
incoming nor foreign interior references; the following 12 CC bytes and
preceding three CC bytes separate the neighbors. This is the independent
copy of the top reflection, not a replacement for the already matched
inlined top test in the bounce owner. Evidence:
`.analysis/gpt-web-20261213v/bullet-top-{review.txt,strict.json,cold.log}`.

### Command appearance reloads after VM reset (2026-12-13)

The 2,796-byte command interpreter reads the full-width type from the
command again after resetting the VM in both appearance arms (0x800 and
0x1000000). Pass the command pointer to the shared appearance helper,
not a cached type/subtype pair. This retains the native reload and separate
collision-size/script table address calculations. The current cold owner
improves from 2,692 to 2,716 bytes and from 264 to 323 of 598 normalized
operand-sensitive instruction keys, retaining 67 linked fields and 26
physical relative transfers. Both affected exact consumers pass cold replay.

A private fastcall trial with an independently compiled ordinary caller
restores the native ECX argument, EBP receiver, and four saved registers.
Combining that context with the appearance reload and captured command
index reaches 2,744 bytes and 506/598 aligned keys, but has 68 linked
fields and 27 relative transfers. The shared calling-convention declaration
would affect 29 existing exact units in 15 contexts, so retain the validated
ordinary source signature for now rather than changing the established
caller graph without replay. Neither owner is exact.
Evidence: `.analysis/gpt-web-20261213x/bullet-{base,reload-selected,index-and-reload}-diag.log`
and `bullet-reload-affected-cold.log`.

### Native command interpreter entry and child record fields

The ordinary fastcall caller restores ECX at entry, the four register
saves, EBP as the record pointer and the native aligned 0x220 frame.
Capture the command index before dispatch, preserve the opcode lvalue,
and use the actual low-byte views of the packed child record arguments.
The child branch uses the captured index before the recursive emission;
its later increment still reads current storage. Explicit vector copies
of both zero-valued tween control points retain the original six global
component reads. All 71 native address fields, including the three
five-entry jump tables, are declared in the canonical frontier.
The complete candidate is 2736/2796 bytes with 598/598 instruction
counts, 547/598 operand-sensitive aligned keys and 71 fields (27 calls).
The remaining 60-byte extent gap is not exact. The earlier committed
stdcall candidate had 2716 bytes and 323 aligned keys. All 29 affected
exact units passed scoped cold builds in 15 contexts; on resume their
current source/tool/producer receipts and full comparisons were checked
again, with 29/29 passing. Evidence: `.analysis/gpt-web-20261213y/`
`bullet-abi-selected-diag.log`, `bullet-native-fields.log`,
`bullet-abi-*-cold.log`, and `bullet-abi-receipt-check.log`.

### Command record advance and direct tween initialization (2026-12-14)

Use the embedded StageVectorTween through a typed accessor rather than
holding a separate long-lived pointer for its initialization. The compiler
then stores its vectors and parameters relative to the bullet record,
as in the native 0x2000000 arm. The 0x800000 and 0x8000000 arms set their
constant bits explicitly. In the two-record emission arm, advance the
command pointer to the second record and retain the high-bit retirement
mask across the real emission call.

In the same pinned context, the complete interpreter improves from
2736/2796 to 2788/2796 bytes and from 547/598 to 567/598 aligned
operand-sensitive native instruction keys. All 71 address fields and
27 calls remain, including the three jump tables. The candidate has
599 instructions against 598 native; strict comparison still rejects
the extent. Both affected exact consumers pass cold replay.
Evidence: `.analysis/gpt-web-20261214g/bullet-accessor-masks-child-diag.log`
and `bullet-affected-cold.log`.

### Shared command array type (2026-12-14)

Use the existing SecondaryHostPatterns for the complete 18-record command
array and for the child emission's pattern assignment. This replaces the
raw pointer and byte copy with the same typed aggregate used by the host
record. The complete candidate retains 2788 bytes, 567/598 aligned keys,
71 fields and 27 calls. Capturing command fields in separate locals reaches
2796 bytes but adds two instructions and reduces alignment to 566 keys;
the value-opcode and other pointer lifetime controls likewise regress.
Both existing exact consumers pass the affected cold replay.
Evidence: `.analysis/gpt-web-20261214h/bullet-selected-diag.log`,
`bullet-child-locals-diag.log` and `bullet-affected-cold.log`.

## 2026-12-22: `ExecuteBulletPatternCommands` is exact

All 2,796 bytes of `0x409700` now match (strict linked comparison, unit
`execute-bullet-pattern-commands`, `/GL /GS-`). The source facts that mattered:

- The command pointer is formed first and `opcode` is a reference through it.
- The emit case declares a `SecondaryActorRecord`, whose constructor clears the
  record and sets `value208 = -1`.
- Field order is kind, type (byte two), subtype (byte one), the detach bit in
  its own `int` tested as `detach == 0`, then the low byte through a signed mask
  (`static_cast<int>(packed) & 0xff`), which gives `AND EAX,0xFF`.
- `packed &= 0x80000000` yields `JNS` instead of the original `AND`/`JE`.
- The absolute-aim branch goes through an inline helper taking the offset as
  `double`; that alone reproduces `SUB ESP,8` and the reload for `AddAngles`.
- Case `0x2000000` sets the literal flag, which keeps `EAX`.
- The self-relative offset is added through `AddBulletVector(to, const by&)`;
  written inline, VC9 loads the position before the vector for X.
- The tween target reads the vector through `self->patterns[9]`; through the
  `Pattern(self, 9)` reference helper the initial Z store is scheduled earlier.

The last two are worth trying elsewhere: when only operand order or a store
schedule differs, change the access path of one operand, not the arithmetic.

### Caller context for `UpdateBulletRecord` (2026-12-22)

Without an outside caller, LTCG gives `ExecuteBulletPatternCommands` and
`AddSecondaryCollisionValue` private register conventions, which shifts the
whole update and spawn owners. Linking their normal-COFF caller probes keeps
the native ECX and stack arguments. Writing the player rectangle check with two
XY corners and `double` half extents then lets its callers keep the position in
ESI. That checkpoint reached the 1,019-byte extent with 43 differences,
down from 474.

### Keep full- and half-speed addition operands separate

In the half-speed helper, snapshot the scaled Y and Z components before
adding them. This recovers the displacement-first loads in state 2. At full
speed, write through the position pointer in the same helper that computes
the displacement; this recovers the position-first Y load. Using a separate
addition helper for full speed loses that order when composed with the
half-speed change.

State 3 needs its own clearing-movement helper. Pass the Z destination and
its rounded displacement by reference to the addition. Keep the original
vector-based half-speed helper for state 2: using the clearing form there
reverses its Z addition. Factoring the two scaling steps into another
shared helper also brings back the state-3 Z difference.

`update-bullet-record` is exact across the complete 1,019-byte cold primary-TU
contribution, with all 35 fields replayed (25 calls or jumps and ten absolute
reads). All 18 affected exact units passed in ten cold contexts. Evidence in
`.analysis/bullet/`: `record-exact-strict.json`, `record-exact-affected.log`
and `record-half-speed-final-composition.log`.
