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
owner. Pattern bodies remain separate declarations; this source does not
substitute implementations for them.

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
| Manager 0x408D00 | 256 / 256 | 6 | 2 |
| Record 0x408900 | 1,000 / 1,019 | 34 | 912 |

Nine real existing callee TUs restore manager-in-ESI and the callback's exact
entry. Reading the positional sound's signed-short record before calculating
pan, then scanning its queue through a pointer, restores that callee's sound
argument in EDI and the bullet record in native EBX. An indexed 2,000-record
loop also recovers the manager's timer-address induction and initialization
order. Its only remaining differences are offsets 200/202: native loads the
timer fraction then adds the scale; VC9 loads the scale then adds the fraction.
Compound assignment, a float local, explicit double arithmetic and small
timer helpers leave the same two bytes. A direct expanded timer body grows to
293 bytes. These trials are retained in
`.analysis/bullet-update-final-idiom-trials-20261201.*`,
`.analysis/bullet-timer-add-trials-20261201.*` and
`.analysis/bullet-timer-pointer-inline-trials-20261201.*`.
Per-record pattern calls still use their external conventions rather than
native private registers; further work belongs in those actual bodies and
the existing collision/VM call graph.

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
`.analysis/bullet-manager-sound-order-full-replay-20261201.json` and
`.analysis/bullet-record-sound-order-full-replay-20261201.json`;
private context trials are `.analysis/bullet-update-context-trials-20261201.*`
and `.analysis/bullet-update-generic-sound-trial-20261201.*`.
