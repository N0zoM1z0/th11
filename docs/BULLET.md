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

Open: the update
callback 0x408EC0 overlaps a bogus inventory row at 0x408EDE; the draw
callback 0x408EF0 draws six layers through 0x408E20 (EAX this, ECX layer).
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
