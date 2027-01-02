# Lasers (laser.cpp)

The target's RTTI names the laser classes: base `LaserDataInf` (vtable
0x494A0C) and derived `LaserLineInf` (0x494A64) and `LaserInfiniteInf`
(0x494ABC), each with 20 slots. The `.rdata` tags `laser.cpp:115 LaserInf`,
`laser.cpp:235 LaserLineInf` and `laser.cpp:244 LaserInfiniteInf` sit just
before the vtables. The code lies in 0x4246E0..about 0x428600, after the item
code (`SpawnSecondaryPlayerDrop`, 0x424230) and before loading.cpp.
Source: `src/Laser.hpp`, `src/Laser.cpp` and `src/LaserLineCommands.cpp`.

## Exact

All 20 `LaserDataInf` default slots (0x4246E0..0x424820) and the two derived
slot-4 overrides (0x426220, 0x427720) are canonical exact as plain
`__thiscall` normal-COFF units, `laser-*`. Each body is followed by int3
padding to the next aligned entry and is referenced only from the three
vtables (`.analysis/claude-laser/extent-review.txt`). Code order of the
defaults is slots 0-4, 7, 6, 8, 5, 9, 10-19. Cold replay:
`.analysis/claude-laser/replay.log`.

`MarkSecondaryHostEffects` (0x424FB0, ECL opcode 0x16D) is also exact
(`laser-mark-for-clear`), through the new `LaserInf` model and
`g_LaserManager`, which shares 0x4A8E94 with the older
`g_SecondaryClearManager` view. Its neighbour in item.cpp,
`AddSecondaryPlayerValue` (0x424640, `src/SecondaryPlayerValue.cpp`), adds to
game-state +0x10 with the maximum at +0x8C (`g_SecondaryPlayerValueMaximum`,
0x4A576C). Replay: `.analysis/claude-laser/replay-2.log`.

The manager lifetime is exact in one linked `/GL` context
(`build/match-linked/LaserManager`, probe `probes/laser-manager-context.cpp`
with the real chain, document, log and chain-removal sources):
`LaserDataInf::LaserDataInf` (0x424830, ESI this), `InitializeLaserManager`
(0x424970), `LaserInf::~LaserInf` (0x424A70, EBX this) and
`CreateLaserManager` (0x424B60). 0x424A70 is the manager destructor: the game
teardown at 0x420055 is an inlined `delete g_LaserManager`. `LaserDataInf` has
no destructor, which is why its vtable has no deleting-destructor slot and the
release loop calls `operator delete` directly. The chain helpers are the same
as `SecondaryAuxiliaryOwner.cpp`'s, whose initializer at 0x40E0A0 has the same
shape and is now exact as well. Replay: `.analysis/claude-laser/replay-3.log`.

The per-frame code is exact in the same context: `LaserInf::Update`
(0x424C10, EDI this), `LaserInf::Draw` (0x424D40, EAX this) and the two chain
callbacks `LaserManagerUpdateCallback` (0x424D70) and
`LaserManagerDrawCallback` (0x424DD0). The last three had no ledger row. Two
source shapes mattered:

- In the update loop the three removal paths (clear byte reaches 2, state 1,
  Update slot nonzero) share one `delete laser` after an if/else chain. Three
  separate `...; delete laser; continue;` blocks give the right size but a
  different tail merge for the state-1 path.
- The update callback tests `GameInf` flag bits 0 and 2 with a bitwise `|`
  of two one-bit members (`flag0 | flag2`), which VC9 emits as
  `(word | word >> 2) & 1`; `||` on the same members, or masks, give
  `test al, 5`. `src/GameInf.hpp` models the word as bit fields.

The timer advance in the update loop is `LaserTimer::Tick`, the inline form
of `AdvanceStageTimer`. Replay: `.analysis/claude-laser/replay-4.log`.

Both derived constructors are exact (0x424EA0, 0x424EE0; EAX this). Their
layout: a parameter block whose own constructor clears it (line 0x1E4 bytes;
infinite 0x204 bytes with 8.0f at +0x2C), for the infinite laser an
uninitialized word at +0x644, then two separate `StageEmbeddedVm` members (an
array would call the vector constructor iterator). The context links
`StageLifecycle.cpp` so that the VM constructor body is visible: as an
anchor it may throw, and `/EHsc` then adds unwind frames to both constructors
and to the spawn.

The ECL request for an infinite laser is the same parameter block:
`ResetSecondaryHostEffectSnapshot` (0x410880, exact, in the enemy.cpp range)
is `LaserInfiniteParams`'s constructor emitted out of line, and the
interpreter calls it before `CreateSecondaryHostObject(&packet, 1)`. So the
parameter types are header-defined with inline constructors, inlined in
laser.cpp and called out of line from enemy.cpp.

`CreateSecondaryHostObject` (0x424DF0) receives the request in EDI and
kind on the stack (`RET 4`). Publishing and initializing the new laser
inside each kind arm lets VC9 merge the tails while retaining that
interface. The shared-source tail and extra caller probes had kept both
arguments on the stack. `Append` captures the list tail before writing the
new laser's previous link. The real callers are the ECL interpreter and
slot 16 of `LaserLineInf` (0x425850).

The cold `create-laser` context matches the complete 171-byte primary PDB
contribution after replay of all five address fields. Evidence:
`.analysis/gpt-6.2-sol-dispatch/laser6-selected-factory-strict.json`.

## Slots

| Slot | Offset | Name | Base | LaserLine | LaserInfinite | Evidence |
| ---: | ---: | --- | --- | --- | --- | --- |
| 0 | 0x00 | Unknown00 | ret | 0x425370 | base | complete line-command source; frontier |
| 1 | 0x04 | Initialize(request) | return 0 | 0x4250B0 | 0x4270F0 | called with the request after allocation in 0x424DF0 |
| 2 | 0x08 | Update | return 0 | 0x425CC0 | 0x4272C0 | nonzero result deletes the laser (0x424C10) |
| 3 | 0x0C | Draw | return 0 | 0x426160 | 0x427660 | draws the VMs at +0x624/+0xA58 (line) |
| 4 | 0x10 | Unknown10 | unlink, return 0 | return 0 | return 0 | called before deletion |
| 5 | 0x14 | Clear(mode, flags) | return 0 | 0x426DF0 | 0x428270 | complete clearing source; codegen frontiers; `ClearSecondaryObjects` |
| 6 | 0x18 | Unknown18(4 args) | return 0 | 0x426230 | 0x427730 | |
| 7 | 0x1C | ClearInRadius(position, radius, mode, flags) | return 0 | 0x4267E0 | 0x427C00 | complete line and infinite sources; `ClearSecondaryObjectsInRadius` |
| 8 | 0x20 | Unknown20(4 args) | return 0 | base | base | |
| 9 | 0x24 | ProbeCircle(point, radius) | return 0 | 0x426FD0 | 0x4284F0 | both complete 278-byte owners exact in member views |
| 10-19 | 0x28-0x4C | Unknown28..Unknown4c | ret | 11: 0x425BD0, 13: 0x425AD0, 16: 0x425850; others base | base | |

## Manager

Four standalone manager entries match in the existing `LaserManager` build.
`Append` (`4248C0`, 25 bytes) uses EAX for the manager and ECX for the laser;
`Remove` (`4248E0`, 48 bytes) uses the opposite assignments. The constructor
at `424940` (45 bytes) uses EDI and binds head construction, `memset`, and
singleton publication. The compiler-emitted scalar deleting destructor at
`424BD0` (21 bytes) calls the real destructor and `operator delete`, returning
the released address. All four have separate native extents and no observed
incoming references. Cold replay:
`.analysis/laser-manager-standalone-strict-cold-20261204.log`.

The adjacent request copy at `4248B0` matches with an ordinary C++ assignment
of `LaserLineParams`. The standalone `/GL` build selects EAX/EDX and the native
`REP MOVSD`; all 16 bytes match without address fields. No caller is known.
Cold replay: `.analysis/laser-line-params-copy-strict-cold-20261204.log`.

`g_SecondaryClearManager` (0x4A8E94) is the laser manager, a 0x47C-byte
object. Its embedded `LaserDataInf` at +0x10 is the list head, so the first
laser is at +0x18 (`head.next`). Further fields: +0x450 tail, +0x454 count
(limit 0x100), +0x458 next ID (starts at 0x10000), +0x45C clear position,
+0x474 the `bullet.anm` animation document (slot 6; on failure it logs
"敵弾データが見つかりません。データが壊れています").

| Address | Role | ABI |
| --- | --- | --- |
| 0x424830 | `LaserDataInf::LaserDataInf`: vtable, timer flag clears, `memset(this, 0, 0x440)`, `timer.SetFrame(-1)`; exact | LTCG ESI this |
| 0x4248B0 | `CopyLaserLineParams`: exact 16-byte request copy (0x79 dwords) | EAX destination, EDX source |
| 0x4248C0 | Unreferenced: append ECX to the manager (EAX) list tail, count++ | EAX manager, ECX laser |
| 0x4248E0 | Unreferenced: count--, unlink EAX, move the tail back if it was the tail | ECX manager, EAX laser |
| 0x424910, 0x424920 | `BeginLaserIteration` / `NextLaserIteration`: reset or advance cursor +0x478 | no arguments |
| 0x424940 | Unreferenced out-of-line `LaserInf` constructor (inlined in 0x424B60) | LTCG EDI this |
| 0x424970 | `InitializeLaserManager`: animation document 6, update chain 19 (callback 0x424D70), draw chain 27 (0x424DD0), tail = head; exact | stdcall manager |
| 0x424A70 | `LaserInf::~LaserInf`: unregister both chain elements, delete every laser after slot 4, clear the global; exact | LTCG EBX this |
| 0x424B60 | `CreateLaserManager`: new 0x47C, inlined constructor, initialize, delete on failure; exact | cdecl |
| 0x424BD0 | Unreferenced: destructor then `operator delete`, returns the pointer | LTCG EAX this |
| 0x424BF0 | `DeleteLaserManager`: `delete g_LaserManager` (no caller); exact | no arguments |
| 0x424C10 | `LaserInf::Update`: a set clear byte +0x68 deletes the laser one frame later; otherwise Update, then advance timer +0x14; exact | LTCG EDI manager |
| 0x424D40 | `LaserInf::Draw`: Draw slot of every laser not in state 1; exact | LTCG EAX manager |
| 0x424D70 | `LaserManagerUpdateCallback`: returns early on `GameInf` flag bits 0, 2 or 10; under bit 1 runs with the time scale set to zero; exact | ECX manager |
| 0x424DD0 | `LaserManagerDrawCallback`: skips under bit 2, else tail-jumps to the draw loop; exact | ECX manager |
| 0x424DF0 | `CreateSecondaryHostObject` spawn: kind 0 new `LaserLineInf` (0xE8C), kind 1 new `LaserInfiniteInf` (0xEB0), link at tail, Initialize(request); exact | LTCG EDI request, stack kind |
| 0x424EA0 | `LaserLineInf` constructor: base, vtable, `memset` +0x440 (0x1E4), VMs +0x624/+0xA58; exact | LTCG EAX this |
| 0x424EE0 | `LaserInfiniteInf` constructor: base, vtable, `memset` +0x440 (0x204), float +0x46C, VMs +0x648/+0xA7C; exact | LTCG EAX this |
| 0x424FB0 | `MarkSecondaryHostEffects`: mark every live laser for clearing (+0x68 = 1); exact | no arguments |

Object layout so far: +0 vptr, +4 previous, +8 next, +0xC state (1 is
removed), 0x14-byte timers at +0x14 and +0x28, position +0x3C, velocity
+0x48, angle +0x54, speed +0x60, the clear byte +0x68 and the started byte
+0x69, ID +0x6C, eighteen 0x34-byte pattern records from +0x70 (a timer and
eight words; word 5 is the duration), pattern flags +0x41C (bit 2 pattern 1,
bit 4 pattern 3) and a timer at +0x424. Sizes: base 0x440, line 0xE8C,
infinite 0xEB0.

`LaserLineInf::Unknown2c` (slot 11, 0x425BD0) is pattern 1, an acceleration:
speed += word 0 x time scale, velocity += words 2-4 x time scale, the angle
follows `atan2(vy, vx)` unless both components are below `(double)0.0001f`,
and bit 2 clears on expiry; the timer then advances out of line. It is a
frontier (`laser-line-acceleration`, 237 vs 235 bytes): native has an 8-byte
aligned frame and reloads the stored velocity before `fabs`; a named
time-scale local adds a spill. Slot 13 (0x425AD0) is the matching pattern 3
(angular change with a repeat count) and calls the FSINCOS helper copy at
0x4288B0.

The remaining helpers marked unreferenced are absent from `config/functions.csv`
(0x424BD0 and the traversal pair are listed); see KNOWLEDGE_BASE, "Unreferenced functions survive".

## Complete line-command processor (2026-12-02)

`LaserLineInf::Unknown00` at425370 now has complete natural source in
`LaserLineCommands.cpp`. RTTI/vtable494A64 selects this slot0 override. Its
reviewed full extent is **1,236 bytes**, not the initial1,197-byte instruction
span: three alignment bytes, five DWORD jump cells and a16-byte selector also
belong to the owner. All287 instructions, branches, five table-origin interior
references, selector values and following12 CC bytes were independently checked.

The interpreter walks18 command records of24 bytes at object+46C. Each has four
raw integer/float argument words, a tag and a concurrent flag. Tag0 stops;
nonconcurrent commands wait while patternFlags is nonzero. Eighteen observed
tags cover timer/parameter activation, audio, VM reset/rebind, an ID store,
an explicit command-index jump and the80000000 advance sentinel. The signed
index bound and the mutable command argument used by100 are preserved.

Two x87 predicates change the actual source semantics:

- Tag100 accepts an argument speed **greater than or equal to zero**, including
  either signed zero; negative/unordered values select the current speed.
- Tags10/20/40 accept the requested speed only when it is **greater than -999.0**.
  Unordered values select the current speed. An inverse `<=` ternary instead
  selects the NaN, so it is not equivalent. Their first argument is copied as
  float through x87 into word124, rather than copied as an integer word.

Tag4 keeps the current angle at or below-990.0, aims at the player at or
above990.0, and otherwise retains the supplied angle. Its polar helper4288B0
writes only X/Y; no Z initialization is added. Tag800 captures the bullet file,
resets the first VM, writes both layer bytes16 and binds the selected script.
Only tags4/8 play the stored sound, and only after the first command and with
a nonnegative sound ID.

The owner is exact (2026-12-26): all 1,236 bytes and 27 fields. Three source
forms closed it. Tags 4 and 8 leave through `break` to the shared increment, so
the constant 1 no longer takes EBX. Tag 4000 increments and continues, which
keeps a fourth back edge and stops VC9 hoisting `fldz` out of the loop. Tag 100
selects its speed with `if`/`else`; a ternary adds a store and reload. Giving
the `continue` to tag 800, 1000 or 20000 instead produces the same bytes.

Adding the derived override changes a shared header. All43 existing exact
consumers pass cold replay in five contexts (normal-COFF slots, laser manager,
player storage and runtime owners):
`.analysis/laser-header-affected-exact-replay-20261202g.log`.

Evidence: direct Ghidra `.analysis/laser-line-command-review-20261202g.txt` and
`.analysis/laser-line-command-full-code-20261202g.txt`; independent complete
native fields `.analysis/laser-line-command-native-fields-20261202g.json`;
new-owner cold build `.analysis/laser-line-commands-checkpoint-cold-20261202g.log`;
full diagnostic `.analysis/laser-line-commands-checkpoint-20261202g-full-replay-20261201.json`;
strict rejection `.analysis/laser-line-commands-checkpoint-strict-20261202g.log`.

The interpreter uses `LaserLineParams::commands` and `commandSound` rather than
unnamed union bytes at fixed offsets.

## Line initialization and shared sprite callback (2026-12-02)

`LaserLineInf::Initialize` at `0x4250B0..0x42532B` now has complete source in
`LaserLineInitialization.cpp`. Direct Ghidra and independent PE review agree on
all 636 bytes, 151 instructions, seven local branches and the final RET4.
There are no foreign interior references or tables; four following CC bytes
separate it from the previously unlisted sprite callback.

The initializer copies the 484-byte request, sets state 2, and saves its signed
16-bit sprite type/color at laser offsets `0x43C/0x43E`. The first VM is reset,
given a sprite callback and owner pointer, and bound through
`BindAnimationFileScript` to the type's bullet script. The second is reset and
bound through `BindAnimationScript` to `color + 47`, with layer bytes 16.
Both receive event 2 and an explicit execution call. The two binding functions
are distinct: the latter performs another reset, while the former preserves
the callback and owner installed before binding.

It sets timer `0x424` to frame 30 and timer `0x28` to previous frame -1. A
nonnegative request sound at `+0x1DC` is queued at zero pan; command sounds use
the separate `+0x1E0` field. Position, angle, speed and the two values at request
`+0x14/+0x1C` are copied before deriving XY velocity. The field at laser `0x64`
receives `0.01f` only when the copied `+0x14` value is strictly positive;
zero, negative and unordered values select zero.

`TransformLaserSprite` at `0x425330..0x42536A` is the shared 59-byte callback
installed by the line initializer at `0x42511E` and infinite initializer at
`0x42715E`. It uses the VM owner pointer at `+0x430`. If the selected type's
first sprite is negative, it returns the incoming sprite unchanged; otherwise
it returns `sprites[sprite + 3 * color]`. All 16 instructions, the shared return,
two `g_BulletTypes + 4` fields and five following CC bytes were reviewed.
The complete public primary-TU contribution cold-replays exactly as canonical
unit `laser-sprite-transform`. The PE/MAP/PDB identity and owner agree, and
both fields and every byte pass `.analysis/laser-sprite-transform-strict-20261202i.json`.
All 43 existing exact consumers of `Laser.hpp` also pass, together with this
new owner, in six scoped cold contexts:
`.analysis/laser-initialization-header-affected-cold-20261202i.log`.

The complete initializer is now exact with real `AnimationExecution.cpp` support
and its visible `/GL` caller. Keep the interpreter's existing `/Oy- /Ob2 /GL`
profile and its three normal-COFF primitive supports. This restores the aligned
frame and saved pointers. Declare the second script and file before the second
VM pointer to recover the native register/spill order. Use explicit positive
and fallback assignments for `unknown064`: the float ternary adds a rounding
spill. Copy position before assigning `unknown058`; otherwise only the first
float temporary uses stack offset `+0x10` instead of native `+0x14`.

The complete 636-byte public primary-TU PDB contribution and all 16 address
fields pass strict cold replay in
`.analysis/laser-line-initialize-final-strict-20261202aw.json`.
The interpreter remains a separate frontier; its real body supplies the call
context needed for this owner. Earlier cached-context controls below explain
why source-only frame experiments were insufficient.

Reference VMs, a parameter reference and double comparison/timer inputs do not
recover that frame. Widening the ternary's zero arm adds a double constant.
`/Oy-` recovers saved pointers and both time-scale fields but gives a 621-byte
unaligned frame; `/fp:fast` removes native float rounding. These controls were
not adopted. Results are in
`.analysis/laser-initialization-controls-20261202j.log` and
`.analysis/laser-initialization-frame-controls-20261202k.log`.

Evidence: `.analysis/laser-line-initialize-review-20261202i.txt`,
`.analysis/laser-sprite-transform-full-span-20261202i.txt` and
`.analysis/laser-line-initialization-native-review-20261202i.json`.
Initial cold build: `.analysis/laser-line-initialize-first-cold-20261202i.log`;
complete diagnostic: `.analysis/laser-line-initialize-full-replay-20261201.json`.
Strict comparison rejects its complete contribution size in
`.analysis/laser-line-initialize-final-strict-20261202o.log`. The current cold
diagnostic is `.analysis/laser-line-initialize-final-20261202o-full-replay-20261201.json`.

## Angular stepping and boundary reflection (2026-12-02)

`LaserLineInf::Unknown34` at `0x425AD0` is the complete 248-byte slot 13
angular-step body. At timer expiry it queues the command sound, increments the
repeat counter, clears flag `0x10` when the limit is reached, adds the requested
angle step, restores the requested speed and resets the timer to previous -1.
Before expiry its polar magnitude is `speed - fraction * speed / duration`.
Both paths set XY velocity and then advance the timer. The final advance's
apparent integer return caused Ghidra to infer a value-returning free function;
the vtable identifies this as a void member slot.

Direct pattern fields and a local duration reproduce all 248 bytes and four
fields under VC9 RTM `/O2 /Ob1 /GL`. The real `StageTimer.cpp` and
`MeshEffects.cpp` definitions recover the ESI timer/sound interfaces without
changing their ordinary source declarations.
Canonical unit `laser-line-angular-step` passes the complete strict proof in
`.analysis/laser-line-angular-step-final-strict-20261202o.json`. The new owner,
sprite callback and 43 earlier exact header consumers all pass the final scoped
cold replay: `.analysis/laser-pattern-header-affected-cold-20261202o.log`
(45 units in seven contexts).

`LaserLineInf::Unknown40` at `0x425850` is the complete 639-byte slot 16
reflection body. It computes tip XY from the current angle and length and
explicitly initializes Z to zero. The outer field test includes the boundary,
while individual reflections require the tip to be strictly beyond it. Mask
bits 1/2/4/8 select top/bottom/left/right independently. Each branch copies the
original tip to the stored request and reflects one coordinate: `-y`, `896-y`,
`-x-384` or `384-x`. Vertical reflections negate the angle; horizontal ones use
`NormalizeAngle(-angle - double(float(pi)))`. Children use pattern 4's speed
and kind 0. Any reflection attempt clears flag `0x100` and queues the command
sound, without testing the spawn result.

The earlier 641-byte trial resolved all 19 fields but passed both spawn
arguments on the stack. Splitting the factory kind arms restored the EDI
request in the wide dispatcher link, where the reflection body is now 637
bytes instead of the native 639. Its reflection flag and remaining operand
and layout differences are still open.

Both complete extents, local branches, returns, vtable references and adjacent
padding were reviewed: 58 instructions/five branches at `0x425AD0` and
187 instructions/18 branches at `0x425850`. Neither owns tables or has a foreign
interior entry. Evidence: `.analysis/laser-line-pattern-review-20261202l.txt`,
`.analysis/laser-line-pattern-native-review-20261202l.json`,
`.analysis/laser-line-pattern-real-vm-constructor-cold-20261202n.log` and
`.analysis/laser-line-reflection-final-20261202o-full-replay-20261201.json`.
Strict complete-size rejection is recorded in
`.analysis/laser-line-reflection-final-strict-20261202o.log`.

## Complete line draw and the renderer input (2026-12-02)

`LaserLineInf::Draw` at `0x426160..0x426214` is a complete 181-byte slot 3
owner: 45 instructions, one conditional branch, one return and 12 address
fields. Direct Ghidra and independent PE review find no tables or foreign
interior entry; eleven following CC bytes precede the next slot body.

It stores VM position as `(x + 32.0 + 192.0, y + 16.0, z)`. The first VM
receives `AddAngles(angle, float(pi/2))` and flag 4 before drawing by mode.
The second VM receives the same position and draws only when laser field
`+0x64` compares equal to zero. Either signed zero draws; unordered skips.

The complete source and real renderer-owner support reproduce all bytes and
12 fields. A generic renderer caller is necessary: with only the laser caller,
LTCG specializes the renderer to `g_RenderBatch` and removes both native ECX
loads, producing 169 bytes. The independent caller restores the 181-byte owner
without changing the member declaration.

Evidence: `.analysis/laser-line-draw-review-20261202q.txt`,
`.analysis/laser-line-draw-native-review-20261202q.json`,
`.analysis/laser-line-draw-generic-renderer-cold-20261202s.log` and
`.analysis/laser-line-draw-first-strict-20261202s.json`.
The final cold replay passes the draw and all 45 earlier exact header consumers:
`.analysis/laser-draw-header-affected-cold-20261202s.log` (46 units, eight contexts).

Adding the complete existing ECL instruction processor to the private reflection
family does not recover spawn's EDI request parameter. The source spawn remains
175 bytes with RET8 and reflection remains 641 bytes. The diagnostic cannot
resolve two merged pi-constant labels in that larger context, so no full-field
claim is made for it. This rules out that caller addition as the immediate fix;
next inspect the callee's parameter optimization. Retained build and log:
`build/probe-ltcg/LaserRealEcl-20261202p` and
`.analysis/laser-spawn-real-ecl-20261202p.log`.
Compiling the real factory and reflection in one TU, with either definition
order, also retains the 641-byte reflection contribution, all 19 resolved fields
and 459 differences. Simple TU co-location is therefore insufficient.
Controls: `.analysis/laser-spawn-same-tu-20261202t.log`.

## Complete line update (2026-12-02)

`LaserLineInf::Update` at `0x425CC0..0x426156` now has complete natural source
in `LaserLineUpdate.cpp`. Full-span direct Ghidra and independent PE review
cover 1,175 bytes, 348 instructions, 33 local branches and three returns.
There are no owned tables or foreign interior entries. Nine following CC bytes
separate it from Draw. Vtable `0x494A6C` selects this slot 2 owner.

It runs slot 0, then conditionally dispatches pattern slots in the native order
`1,4,8,10,40,20,100,20000,40000,800000`. Each flag is re-read after the previous
virtual call. Flag `0x1000` counts down pattern 5's timer; the extra delay word
at `+0x438` decreases inside the same initial nonzero-pattern block.

Length grows while request `+0x10` is strictly greater than the current length.
Otherwise the travel offset and world position advance. This positive predicate
also puts unordered comparisons on the moving path; the decompiler's inverted
`<=` form would put them on the growth path. A positive request `+0x18` clips the
sum of length and travel, and a clipped nonpositive length returns 1.

After the 30-frame viewport delay, both endpoints must be outside the expanded
field before returning 1. Polar helpers write only XY; this path retains the
native uninitialized local Z before adding world Z. Collision requires length
`>16` and width `>3`. Its origin is one tenth along the line, its tested length
is `length * 4.0 / 5.0`, and its width is `width * 0.5` below 32, otherwise
`width - (16.0 + width) * 0.5`. These expressions preserve native rounding order.

Collision result 1 invokes virtual slot 6 with player position, a `{32,32,0}`
extent and flags 0/1. The slot's first two arguments are therefore pointer views;
the base declaration replaces its earlier integer placeholders without changing
the physical four-word ABI. Result 2 emits script 156/layer 22, sound 28 and
collision-value/count updates every third graze-timer frame, then advances that
timer. Finally, the first VM scales against sprite width/height and executes;
the second executes only on ordered equality of travel offset to zero.

The complete 1,175-byte public primary-TU contribution is now exact over all
34 address fields: `.analysis/laser-line-update-final-strict-20261202by.json`.
Its family includes the real VM interpreter/factory and independent generic
positioned-VM/sound callers, preserving the native frame and private interfaces.
The interpreter retains its established `/Oy- /Ob2 /GL` profile and primitive
normal-COFF supports. The large `+0x46D674` file member displacement remains an
ordinary struct offset, separate from the 34 address fields.

Use direct global scale factors and the ordered comparison forms shown in the
source. Keep the collision half-width in double precision until the float call
argument. The explicit-output vector sum restores collision X operand order;
a scalar reference add restores the moving Z order. Plain addition and a
value-returning scalar sum retain the last six differing bytes. For VM scaling,
compute the first double ratio and mark the embedded VM dirty before declaring
its cached pointer; declaring that pointer earlier moves its LEA before the
flag store. The second scale uses the reference helper and a direct embedded
sprite read. Useful controls are
`.analysis/laser-line-update-shape-controls-20261202bt.log`,
`laser-line-update-two-gaps-20261202bw.log` and
`laser-line-update-z-controls-20261202bx.log`.

Earlier isolated-context double-width and direct-scale controls did not recover
the target. Real callees and generic callers change that result, so apply the
call context before treating a scalar-source experiment as exhausted.

Evidence: `.analysis/laser-line-update-full-span-20261202u.txt`,
`.analysis/laser-line-update-native-review-20261202u.json`,
`.analysis/laser-line-update-first-cold-20261202u.log`,
`.analysis/laser-line-update-full-replay-20261201.json`,
`.analysis/laser-line-update-strict-20261202u.log` and
`.analysis/laser-line-update-controls-20261202v.log`.
All 46 existing exact consumers of the changed header/base source pass eight
scoped cold contexts in `.analysis/laser-update-header-affected-cold-20261202w.log`.
This includes the renamed pointer-argument slot 6 symbol's complete normal-COFF
comparison; its five bytes and RET16 are unchanged.

## Shared laser/player collision and the recovered point interface (2026-12-02)

`CheckLaserPlayerCollision` at `0x432070..0x4322EE` now has complete source in
`LaserPlayerCollision.cpp`. The 639-byte owner contains 208 instructions,
15 local branches and six RET12 paths, with seven address fields. Direct
Ghidra and independent PE review find no tables or foreign interior entry;
one following CC byte precedes `0x4322F0`. Its two callers are the line and
infinite laser Updates.

The helper rotates player-relative XY by negative angle and tests a rectangle
with X range `[0,length]` and Y range `[-width/2,width/2]`. The outer test uses
16 times the player's half-size; outer-only overlap returns 2 for graze.
Inner overlap passes the nullable HUD, mode 2/4/3, flag 2 and status timer gates
before calling the real collision transition and returning 1. All outside
tests are ordered rejection predicates. Ghidra's positive outer-X/final-Y gates
would reject unordered coordinates and are not used.

The ordinary `__stdcall` source definition recovers the native private interface:
point in EAX and three stacked floats, with RET12. Including it in the maintained
Update family restored that caller setup without changing the declaration or
embedding registers in source. At that earlier checkpoint, Update remained
1,174 bytes against 1,175 with 955 complete-owner differences; its later full
call-context closure is documented above.

That earlier helper candidate emitted 643 bytes, with all seven fields resolved
and 481 differences. Three-dimensional output-vector helpers recover the native 52-byte
local area. The initial two-dimensional value helpers emitted the same length
with 493 differences and a 28-byte local area; three-dimensional value returns
used 60 bytes. Player register, stack-slot permutation and FPU scheduling remain.

A read-only C2 trace authenticates the original candidate's seven colors:
three argument colors and four local colors, merging into a 28-byte local area. Debugger and ordinary
links have identical 6,246-byte `.text`. The current trace has three 12-byte local vector colors and three four-byte
scalar colors: 48 allocated bytes plus alignment produce the 52-byte frame.
The vector group currently coalesces difference/center/maximum at -12, minimum
at -24 and scaled half-size at -36. Native slot ordering differs. Reordering
just their declarations retains 643 bytes and 481 differences. Forcing inline, explicit vector
constructors, `/Zi` and late `/Ob2` inlining do not close the gap. Passing double
trig inputs removes native float-return rounding and gives 627 bytes.

Target evidence: `.analysis/laser-player-collision-review-20261202x.txt` and
`.analysis/laser-player-collision-native-review-20261202x.json`. Current cold
builds and complete diagnostics use the `laser-player-collision` and
`laser-line-update` prefixes with `checkpoint-20261202af`; their strict logs
reject the full contribution sizes. The first C2 trace is
`.analysis/compiler-vc9/laser-collision-stacktrace-stack-20261202ac.txt`;
its control equality is in `laser-collision-stacktrace-run-20261202ac.log`.
The current trace/control pair uses `20261202ag` with the same file prefixes.
The two changed frontier contexts were cold-built; existing exact units do not
consume these files, as confirmed by
`.analysis/laser-collision-exact-consumer-selection-20261202af.log`.
Relevant compiler controls are retained under
`.analysis/laser-collision-{shapes,constructors,profile-controls,output3d}-20261202*.log`.

The line source edit changed C2's collision frontier in its reduced family:
that checkpoint produced 640 bytes/7 fields/627 differences, with the aligned
callee prologue removed. The earlier 643-byte candidate retained that frame.
Historical full report:
`.analysis/laser-player-collision-line-update-affected-20261202bz-full-replay-20261201.json`.
The boundary and lifetime changes below supersede that candidate with
637 bytes/seven fields/147 differences. The complete line owner remains
independently exact in its full VM/factory family.

### Restored collision boundary and shared vector lifetimes (2026-12-03)

The maintained collision frontier now emits 637 of the native 639 bytes, with
all seven address fields resolved and 147 differing positions over the complete
owner. An independent exported forwarding caller restores the eight-byte
alignment guard and native 52-byte local area. The boundary alone gives the
older 643-byte/481-difference result; no target ABI declaration changes.

Applying the pure overlap sibling's vector lifetimes recovers the native slots
and repeated half-size reads: each scale has its own output, scaling receives
the actual half-size by reference, and the inner bounds have separate objects.
The ordered double Y accumulation also recovers the broad/inner-test instruction
positions. Keeping float rotation inputs instead emits 639 bytes with 391
differences. Separating only the scale outputs does not recover those lifetimes.

Two concrete gaps remain. The widened relative Y still loads too early in the
rotation, as in the pure overlap sibling. The actual transition body receives
its owner in EDI, whereas native `432A90` takes EAX and then retains it in EDI.
Consequently this caller retains the player in EDI instead of ESI and omits
native `MOV EAX,ESI` at `432279`; its call field is at offset 522 instead of 524.
The callee entries are in `.analysis/laser-collision-transition-entry-20261203it.txt`.
An additional exported tail caller for the transition does not change this ABI
and remains private. Resolve the actual transition's input convention and the
shared rotation scheduling next.

Cold primary build: `.analysis/laser-collision-sibling-shape-final-cold-20261203it.log`.
Complete byte/field diagnostic:
`.analysis/laser-collision-sibling-shape-final-20261203it-full-replay-20261201.json`;
strict comparison rejects its full extent in the corresponding `-strict.log`.
Both existing exact consumers, line and infinite Update, pass their two affected
cold contexts in 35 seconds:
`.analysis/laser-collision-sibling-shape-affected-cold-20261203is.log`.
Bounded controls use the `laser-collision` prefixes `tail-boundary-20261203io`,
`vector-lifetimes-20261203ip`, `sibling-shape-20261203iq` and
`transition-tail-20261203ir`. The original full target review remains above.

## Traversal cursor and complete iterator helpers (2026-12-02)

The two previously unlisted functions at `0x424910` and `0x424920` identify
manager `+0x478` as a traversal cursor. `BeginLaserIteration` resets it to
`head.next` and returns that pointer. `NextLaserIteration` follows node `+8`,
stores the next cursor and returns it; an already-null cursor returns zero.
The maintained layout now names this pointer without changing the 0x47C size.

Direct Ghidra review and independent PE decoding cover separate complete 16-
and 29-byte owners: four instructions/one return and nine instructions/two
returns respectively. The second owns its null-return branch and excludes the
three CC bytes before `0x424940`. Neither has incoming references, foreign
interior entry or tables. Each has one `g_LaserManager` address field at +2.

Natural VC9 `/O2 /Gy /MT` source in `LaserTraversal.cpp` reproduces both full
COFF extents and address fields. The next function needs the positive
`if (current)` main block: an early null return instead emits 27 bytes, placing
the null return before the main block and omitting the native zeroing instruction.
This difference follows ordinary source control flow; no padding is added.

Target evidence: `.analysis/laser-traversal-review-20261202al.txt` and
`.analysis/laser-traversal-native-review-20261202am.json`. Initial strict proofs:
`.analysis/laser-iteration-{begin,next}-strict-20261202am.json`.
Both are canonical exact as `laser-iteration-begin` / `laser-iteration-next`;
final full proofs are `.analysis/laser-iteration-{begin,next}-final-strict-20261202an.json`.
All 48 selected functions, including the 46 prior exact header consumers,
pass nine cold contexts in
`.analysis/laser-traversal-header-affected-cold-20261202an.log`.
The two related collision/Update frontiers were also cold-rebuilt; their
complete reports under `cursor-header-20261202an` retain 643/7/481 and
1,174/34/955 respectively.

## Further collision controls (2026-12-02)

Local player references and reversing the Y rotation sum retain the same
643-byte/481-difference owner. `/fp:strict` emits ordinary `_sin`/`_cos`
references instead of the target's CI intrinsics and is unsuitable here.
Using a float scale or a double reference produces 640 bytes but loses the
native aligned frame; copying half-size before scaling produces 673 bytes.
Three-component vector classes, including a base-vector form, retain 643 bytes
and 484 differences. None was adopted. Logs:
`.analysis/laser-collision-{targeted,scale-controls,vectorclass}-20261202*.log`.
Those controls describe the earlier 643-byte candidate. The later
[boundary and vector-lifetime correction](#restored-collision-boundary-and-shared-vector-lifetimes-2026-12-03)
is the maintained 637-byte frontier.

## Next

Resolve the collision helper's remaining stack/register/FPU choices or the
initializer's frame and member accesses. The infinite initializer remains open. Keep the two
binding functions and the two sound fields distinct.

The unreferenced helpers above need ledger rows before they can be claimed.
`LaserInf::Remove` is 0x4248E0's inline form; the spawn (0x424DF0) inlines
the 0x4248C0 append. 0x425070 (unlisted) sums slot 9 over all lasers.
The derived slot bodies (181-1,644 bytes) are the bulk of the TU. TH10's
`EnemyLaser*` sources are a structural reference only.

## Infinite initialization and the shared VM call context (2026-12-02)

`LaserInfiniteInf::Initialize` is the complete 455-byte owner at
`0x4270F0..0x4272B6`, followed by nine padding bytes. It copies the 516-byte
request, sets state 3 and base field `+0x10` to 1, and uses VMs at `+0x648`
and `+0xA7C`. Its request stores angle at `+0x18`, speed at `+0x2C`, spawn
sound at `+0x40`, optional ID at `+0x48`, signed type/color at `+0x4C/+0x4E`
and flags at `+0x50`. Flag 2 selects the first VM mode; flag 4 copies the ID.
The live width becomes 2.0, and the separate field at `+0x644` is cleared.

The owner is exact (2026-12-26): all 455 bytes and 12 fields. Position is copied
before the initial length, as in the line laser. The `+0x644` clear comes last,
after the conditional ID copy; there it shares ESI with the sound comparison,
where an earlier clear uses an immediate zero.

Complete target evidence is
`.analysis/laser-infinite-initialize-review-20261202ao.txt` and
`.analysis/laser-infinite-initialize-native-review-20261202ax.json`.
The initial real-callee report is
`.analysis/laser-infinite-real-vm-20261202ap-full-replay-20261201.json`;
the final canonical cold report is
`.analysis/laser-infinite-initialize-final-20261202br-full-replay-20261201.json`.
Local controls use `tail-controls-20261202ar` and
`followup-controls-20261202as`.

## Complete infinite-laser Update and Draw (2026-12-02)

The infinite Update owns `0x4272C0..0x427657`: 903 bytes of code, one NOP and
four absolute dispatch entries at `0x427648..0x427657`. The old 903-byte
inventory omitted those data. All four apparent external interior references
come from this owned table; the next eight bytes are padding before Draw.
The complete 920-byte public primary-TU contribution and all 36 fields are
exact in `.analysis/laser-infinite-update-final-strict-20261202bp.json`.
Target reviews are `.analysis/laser-infinite-update-review-20261202ba.txt`,
`laser-infinite-update-code-full-20261202bc.txt` and
`laser-infinite-update-native-review-20261202be.json`.

The request velocity is at `+0x0C`, angular velocity at `+0x1C`, length cap at
`+0x20`, initial length at `+0x24`, target width at `+0x28` and speed at
`+0x2C`. Four integer durations at `+0x30/+0x34/+0x38/+0x3C` control delay,
growth, active time and fade. State 3 starts growth on its next update; growth
completion falls through into state 2, and active completion falls through
into fade state 5 in the same call. Flag 1 follows actor slot 0's world position
before adding the scaled request velocity. Collision runs only in states 4/2
with length strictly above 16. Its origin is length/10 along the beam, its
length is length*4/5, and wide-beam half-width is `width-(16+width)/3`.
The graze-value array starts 20 bytes after the line-laser array. Preserve these
observed differences from line Update.

Real VM interpreter/factory support recovers the native frame and private
factory interface. Generic factory and sound callers preserve their variable
parameters; without those callers C2 removes constant arguments. With that
context, positive growth-completion layout, a double collision-width temporary
and inline position helpers recover the first 812 bytes. The position helpers
also prevent an early state load and restore the collision Z addition order.

The final VM scaling helper accepts component/flag/input references, keeps the
ratio in double precision, marks the scale dirty and writes the float component.
This avoids premature float-rounding spills and retains both flag updates in
native order. Read each sprite pointer directly through the embedded VM member;
a cached VM pointer changes both the first load schedule and the second base
register. These ordinary source forms close all remaining bytes. Useful control logs are
`.analysis/laser-infinite-update-real-factory-20261202bi.log`,
`laser-infinite-update-shape-controls-20261202bl.log`,
`laser-infinite-update-scale-ref-controls-20261202bn.log` and
`laser-infinite-update-scale-ratio-controls-20261202bo.log`.

Draw at `0x427660..0x427714` has the same complete 181-byte structure as line
Draw, with embedded VMs at `+0x648/+0xA7C`. It passes all 12 fields and full
bytes with the real renderer support:
`.analysis/laser-infinite-draw-final-strict-20261202bg.json`.
Its direct Ghidra and independent native reviews use
`laser-infinite-draw-review-20261202az.txt` and
`laser-infinite-draw-native-review-20261202be.json`.


## Waiting infinite-laser aim callback and geometric sibling (2026-12-02)

The callback at `0x428610..0x428795` is now complete exact over 390 bytes and
all 11 fields. `0x4A3D68` is slot 1 of the host instruction callback table
at `0x4A3D64`. The callback receives the actor state in ECX and reads its
angle step at `+0x134`. The normal-COFF caller in its exact family preserves
that interface. The original proof is
`.analysis/laser-waiting-aim-ordered-accumulation-final-strict-20261202ea.json`;
the actor-state signature was replayed in
`.analysis/gpt-6.2-sol-dispatch/laser-aim-affected.log`.

It traverses the manager cursor and selects infinite-kind lasers in state 3.
Each stored target angle is decremented by the supplied step and normalized.
Geometric overlap 1 or the final 60 delay frames stops steering, enables VM
flag `0x8000` and sets its secondary color to `0xFFFF4040`. Otherwise it clears
that flag and word `+0x644`, then advances the current angle toward the target.
The full small difference is used below float-rounded pi/64; larger and
unordered differences use the float-rounded 0.1 factor widened to double.
The result is normalized again. Word `+0x644` is therefore cleared during
continued steering as well as initialization; its broader meaning remains open.

Reference helpers for target normalization and current-angle addition preserve
field stores/reloads instead of extra cached floating temporaries. Bind the
double advance only after the float absolute-difference comparison. Binding it
earlier adds a redundant `FXCH`, pushing the warning block beyond a short-jump
limit and growing the body to 396 bytes. A single double difference instead
loses a required float round trip and produces 388 bytes. Both explicit branch
assignment and the equivalent double conditional expression close the body.
Useful controls are `.analysis/laser-waiting-aim-reference-controls-20261202co.log`
and `laser-waiting-aim-delta-controls-20261202cp.log`.

The actual test at `0x4322F0..0x43251A` is a separate complete 555-byte owner.
It shares the broad/actual rotated player bounds with `0x432070`, returning
0 outside, 2 for broad-only overlap and 1 for actual overlap, but has no HUD,
vulnerability or damage-transition gate. Its full natural source is
`LaserPlayerOverlap.cpp`. The current cold primary contribution is 555 bytes;
all five fields replay, with 27 byte differences confined to offsets 95..127
in the rotation. The final 152 instructions agree. Full report:
`.analysis/laser-player-overlap-ordered-accumulation-20261202eb-full-replay-20261201.json`;
strict byte mismatch: `laser-player-overlap-ordered-accumulation-final-strict-20261202eb.log`.
The affected exact callback passed its sole selected context:
`laser-overlap-ordered-accumulation-affected-cold-20261202ea.log`.

The native aligned 52-byte frame uses XY slots `ESP+0x14/+0x18` for the initial
relative point, rotated center and broad maximum; `+0x20/+0x24` for scaled half-size
and the actual maximum; `+0x2C/+0x30` for both minima. Separate outputs for the two
scale calls and distinct actual-stage boundary vectors reproduce these slots.
A size-reference scale helper also preserves the repeated half-size reads.
With float rotation inputs this emits 557 bytes, including an extra `FXCH`;
a double local for relative Y reduces it to 555 but loads Y too early.
Resolve that load and the intervening x87 operations before promotion.
Useful controls are `laser-overlap-temporary-ownership-20261202db.log`,
`laser-overlap-rotation-coordinate-precision-20261202de.log` and
`laser-overlap-rotation-double-order-20261202df.log`. Reversing products,
staging double results and changing vector constructors did not close it.

After storing X, initialize a double accumulator with `Y*cos`, then use
`+= X*sin` and store Y. This narrows the full mismatch from 30 to 27 bytes
and leaves the final 152 instructions equal; the relative-Y load is still
too early. The opposite product order does not improve the 30-byte candidate.
Float-coordinate arrays and coefficient aggregates do not recover the native
float-input scheduling. Controls: `laser-overlap-ordered-accumulation-20261202dx.log`,
`laser-overlap-array-coordinates-20261202dy.log` and
`laser-overlap-rotation-coefficients-20261202dz.log`.

Complete direct Ghidra reviews are
`.analysis/laser-word-reset-owner-review-20261202cl.txt` and
`laser-aim-probe-collision-review-20261202cm.txt`; independent full PE/branch/
field/neighbor reviews are `laser-waiting-aim-update-native-review-20261202cn.json`
and `laser-player-overlap-native-review-20261202cn.json`. The initial source
introduction had no existing exact input consumer:
`.analysis/laser-aim-existing-exact-consumers-20261202cq.log`.

At that checkpoint, the collision's full VM/factory context, exported caller
and `/Oy-` controls did not recover its aligned prologue; neither did value-return
or value-argument vectors. The pure sibling then supplied an aligned comparison
context. The later independent tail boundary restores collision alignment as
documented [above](#restored-collision-boundary-and-shared-vector-lifetimes-2026-12-03).
The earlier bounded controls are
under `.analysis/laser-collision-{real-call-context-20261202ca,boundary-controls-20261202cb,value-boundaries-20261202cc,value-arguments-20261202cd,real-position-20261202ce}.log`.
For infinite initialization, clear/sound helpers, shared-zero and literal-zero
forms keep the existing gap; `/Os` and `/O1` lose the native prefix. Those
unadopted controls use the `laser-infinite-initialize` prefixes dated
`20261202cf` through `20261202cj`.

## Complete slot-9 radius queries (2026-12-02)

The line and infinite slot-9 methods at `0x426FD0` and `0x4284F0` now match
all 278 bytes and three fields each. Their vtable references are `0x494A88`
and `0x494AE0`; each complete owner has 100 instructions, four conditional
branches and two `RET 8` paths, with no interior references or owned tables.
The ten following CC bytes are excluded. Direct Ghidra body/reference reviews:
`.analysis/laser-tail-virtuals-review-20261202dl.txt`; independent full native
field/flow reviews: `laser-{line,infinite}-bounds-query-native-review-20261202dr.json`.

Both rotate point-minus-laser position by the negative beam angle, expand the
point's local XY bounds by a supplied radius, and reject against the beam's
`X[0,length]` and `Y[-width/2,width/2]`. They return 2 for overlap and 0 outside,
without changing beam or player state. Keep ordered outside rejection; the
decompiler's positive overlap gates reject unordered values incorrectly.
`LaserBoundsQuery.hpp` supplies the observed common prefix and two member
views; the new source does not change the shared laser class header.

Double-radius output helpers that narrow the radius before vector arithmetic
recover the native aligned 36-byte frame and float bounds operations.
Float-radius helpers miss alignment; keeping the arithmetic double gives
274 bytes with 135 differences. With the narrowed helpers the complete body
has only four rotation differences. After storing rotated X, compute rotated Y
as a double product followed by `+=` of the other product, then store to float.
This preserves native `X*sin` followed by `Y*cos` scheduling. A single sum,
a reversed sum and reference/dot helpers retain the four wrong x87 operand
bytes. Controls: `laser-bounds-query-vector-helpers-20261202dq.log`,
`laser-bounds-query-radius-rounding-20261202dt.log` and
`laser-bounds-query-y-products-20261202du.log`.

Strict cold proofs are
`.analysis/laser-line-bounds-query-final-strict-20261202dv.json` and
`.analysis/laser-infinite-bounds-query-final-strict-20261202dv.json`.
Both public owners use the same cold primary-TU family and all three native
fields replay. The normal-COFF caller preserves their observed member ABI.
The new source/header/probe had no existing exact consumers:
`laser-bounds-query-existing-exact-consumers-20261202dv.log`.

## Complete slot-5 clearing source (2026-12-02)

The line clear at `0x426DF0..0x426FC4` and infinite clear at
`0x428270..0x4284E1` now have complete natural source in `LaserClearing.cpp`.
The line owner is 469 bytes, including its six-byte loop-alignment LEA at
`0x426EAA`; Ghidra's sparse body alone reports 463. The infinite owner is
626 bytes. Independent full PE review records 142/192 instructions, 16/20
address fields and two/three `RET 8` paths. Their only entry references are
slot-5 cells `0x494A78`/`0x494AD0`; no foreign interior references or owned
tables were found. Direct reviews are
`.analysis/laser-clear-virtuals-review-20261202ed.txt` and
`laser-line-clear-full-span-20261202ef.txt`; full field/flow reviews are
`laser-{line,infinite}-clear-native-review-20261202eh.json`.

Both sample the beam at distance 8, then advance by 16 while the next sample
plus 8 remains below its live length. They return the sample count and set
state 1, even when length is too short to emit anything. A requested protection
check returns immediately without changing state: line tests word `+0x438`,
infinite tests parameter flags bit 8. Both input arguments are integer words;
the decompiler's float second argument is contradicted by the native DWORD
zero test. Every line sample creates script `2 * signed spriteColor + 2` at
layer `0x16`. Infinite samples first pass a viewport test expanded by 16;
offscreen samples still count. Optional kind-8 drops use a separate expansion
of 32, angle -pi/2 and float speed 0.6. Ordered outside rejection preserves
unordered-coordinate handling.

The earlier cold line contribution was 469 bytes with all 16 fields replayed
and 13 differing bytes, confined to three drop-call setup instructions.
Native uses EAX position, ECX kind and EDX manager; this context uses ECX
position, EAX kind and EDX manager. The shared allocator source update
recovers the manager register; its ordered clamps and file/counter lifetimes
are described in [the allocator finding](SECONDARY_PLAYER_CONTROLLER.md#drop-allocator-ordered-clamps-and-file-lifetime-2026-12-02).
The infinite contribution now covers all 626 bytes, with 20 fields resolved and 17 differences at the drop-call setup and two
Y-add operand bytes. The angle constant field is one byte away from its native
offset, so strict replay rejects the field inventory; keep its target binding.
Full checkpoint reports are
`.analysis/laser-{line,infinite}-clear-checkpoint-20261202fi-full-replay-20261201.json`.
Strict line mismatch: `laser-line-clear-final-strict-20261202fi.log`;
infinite field-inventory rejection: `laser-infinite-clear-final-strict-20261202fi.log`.

A value-returning initial vector sum recovers the native load order; equivalent
output-reference helpers do not. Double the step by adding each coordinate
to itself. Multiplication by a double literal introduces an extra constant
field and an aligned frame absent from these targets. The family retains the
polar helper as its reviewed external member boundary: adding its still
nonexact source changes drop allocation to two registers plus a stack manager,
growing the line body to 470 bytes. Adding the real item caller does not repair
the remaining three-register permutation; a private fastcall trial in the
full-polar context does not help either. Existing item-conversion ABI trials
remain relevant: [ITEM](ITEM.md). Controls are `laser-clearing-step-controls-20261202ei.log`,
`laser-clearing-initial-position-20261202el.log` and
`laser-clearing-drop-contexts-20261202em.log`.

Before scalar reference accumulation, a `for/continue` loop and a do/while
with a shared advance label both retained 608 bytes and 165 differences
(`laser-infinite-clear-loop-controls-20261202ep.log`). Passing all three point
coordinates through a scalar reference add restores the native cleanup blocks
after the epilogues and the full 626-byte contribution. Passing only Y does
not recover that layout. Reversing operands, compound addition, a float Y
local and a double sum leave 18 differences. Double locals/increments add
alignment and lose the native frame. Controls: `laser-clearing-live-coordinate-controls-20261202eq.log`,
`laser-clearing-y-order-controls-20261202er.log` and
`laser-clearing-coordinate-precision-20261202es.log`.

Member views inherit the existing laser layouts without changing the shared
class header. New source/header/probes selected no existing exact consumers:
`laser-clearing-existing-exact-consumers-20261202en.log`. The scalar update
selected no exact consumer (`laser-clearing-scalar-affected-exact-20261202et.log`),
and the known line frontier retains all 469 bytes, 16 replayed fields and
14 differences in the same cold family.

The allocator update cold-replayed all 16 affected exact owners in seven
contexts without regression (`drop-allocator-affected-exact-cold-20261202fh.log`).
Final clear cold build: `laser-line-clear-final-cold-20261202fi.log`.

### Use the exact line family for the infinite beam

The line's current cold family still proves all 469 bytes and 16 fields.
Its independent drop caller also gives the infinite beam the native
EAX position, ECX kind and EDX manager. The infinite owner is 626 bytes;
all 20 fields replay in place, leaving two differences at `+0x1FE` and
`+0x202`. These swap the point and step memory operands in the Y add.
The narrower infinite recipe now emits only 622 bytes; using the same
recipe as line clear also stops the two units overwriting one another.

Keep the scalar reference adds until the Y order is recovered. Direct
component updates shorten the owner to 608 bytes. Reversing the inline
helper's reference arguments or writing the add as `+=` ties the two-byte
control. Evidence: `.analysis/laser-{line,infinite}-clear-goal2-shared-cold.json`
and `.analysis/rectangle-next/infinite-clear-y-{physical-addends,inline-boundaries}.log`.

Declaring the point before the step or passing a separate output lvalue
leaves the two Y operand bytes unchanged. Moving the distance increment
between the coordinate writes changes their schedule without fixing Y;
a pretested distance loop reproduces the 626-byte control. Evidence:
`.analysis/rectangle-next/infinite-clear-{ordinate-storage,distance-ordinate-lifetimes}-goal10.log`.

## Complete line rectangle clearing and splitting source (2026-12-02)

`LaserLineRectangleClearView::ClearRectangle` now covers the full slot-6 method
at `0x426230`. The reviewed owner contains 1,443 bytes, 447 instructions,
43 local branches, two RET16 paths and 27 address fields. It has no owned
table or foreign interior entry; 13 following INT3 bytes end before `0x4267E0`.
The sole entry reference is the line vtable's slot at `0x494A7C`.
Direct hash-attested evidence is
`.analysis/laser-segment-clear-full-review-20261202fr.txt`; independent full PE
and field review is `.analysis/laser-rectangle-clear-native-owner-20261202fs.json`.

The two pointer arguments are the rectangle center and full XY size. Half-size
and bounds are float-rounded. Samples start at distance 8 and advance by 16;
unlike whole-beam clearing, both the initial 16-unit gate and the final
`distance + 8` test include equality. The point's Z is explicitly zeroed.
Ordered outside rejection accepts unordered rectangle coordinates; the
positive containment tests in Ghidra would change that behavior. Each hit
sets the corresponding byte in the 256-byte mask, optionally spawns a kind-8
drop after the 32-unit viewport check, and creates its color-derived VM.
The return is the number of hits, including a zero protected exit.

All-hit removal sets `clearing`, rather than state 1. Otherwise leading hits
move the original position and shorten its live/request lengths. A resulting
length not greater than 24 marks clearing and returns; this condition includes
unordered values. The first surviving run stays in the original object and
is separately marked when shorter than 24. Later surviving runs longer than
24 copy the full 0x1E4-byte line request, set both length inputs and spawn
actual line objects at offsets from the saved original position. The native
256-object manager limit, ID floor and list append are retained. There is no
in-function sample-count clamp on the mask.

The canonical frontier is `laser-line-rectangle-clear`, using the real drop,
animation, laser and embedded-VM constructor sources. Adding `StageLifecycle.cpp`
is necessary: leaving that constructor as an anchor adds a nonnative EH frame.
The final source only assigns the bounds' used XY coordinates. Its full PDB
contribution is 1,438 bytes with 27 fields resolved and 1,359 differing byte
positions; strict comparison rejects the extent. Cold build and strict result:
`.analysis/laser-rectangle-clear-viewport-final-{cold,strict}-20261202gl.log`.
Complete diagnostic:
`.analysis/laser-line-rectangle-clear-viewport-final-20261202gl-full-replay-20261201.json`.
No existing exact consumer includes the three new files:
`.analysis/laser-rectangle-clear-existing-exact-consumers-20261202ft.log`.

The first codegen gap is the aligned frame: source `SUB ESP,354h`, native
`34Ch`, followed by different guard/zero-register allocation and temporary
slots. Initial aggregate bounds gave 1,429 bytes; moving the sample counter
before the guard gave 1,448, and combining that with XY-only bounds gave
1,404. None closes the complete owner. Controls:
`.analysis/laser-rectangle-local-shape-controls-20261202fu.{py,log}`.
Next recover the vector temporary lifetimes and the protected exit placement;
keep the complete target extent and all 27 native field bindings.

The rectangle context now includes the existing generic drop and positioned-VM
caller probe. Without it, LTCG specializes the drop manager to its one global
caller and removes that argument's DIR32 occurrence. The generic caller
restores 26 fields. Caching the laser manager before the fragment loop and
refreshing it after each successful child initialization recovers its native
three-load lifetime and the 27th field. Source evidence is the native load at
`0x42662E` and post-initialization reload at `0x426796`. The source change selects
no exact consumer (`laser-rectangle-clear-manager-affected-exact-20261202gb.log`).

A read-only C2 trace identifies two 12-byte temporary-vector regions whose
allocations each skip eight bytes: offsets -800 after -780 and -856 after
-836. Both contain unnamed aggregate-return temporaries. This accounts for the
16-byte frame excess. The debugger and normal links agree over all 11,590
text bytes. Evidence:
`.analysis/compiler-vc9/laser-rectangle-stacktrace-stack-20261202gc.txt` and
`laser-rectangle-stack-run-20261202gc.log`. Output-vector and scratch-reuse
controls are in `laser-rectangle-temporary-flow-controls-20261202fw.log` and
`laser-rectangle-scratch-reuse-controls-20261202fx.log`. Structured postprocessing
restores the protected epilogue's early placement but leaves 1,490 bytes in the
complete-field context. Moving it inside the sampling gate does not improve
it; two-component bounds retain gaps. Controls:
`laser-rectangle-manager-lifetime-controls-20261202fz.log` and
`laser-rectangle-loop-scope-controls-20261202ga.log`.

Replacing every by-value sum/scale result with an output-pointer helper removes
the two 8-byte temporary gaps. Named initial/result vectors retain the native
integer copies into the sampled point and child request. C2's packed-local
endpoint moves from -864 to -848; the emitted frame drops by eight bytes to
`354h`, still eight above native `34Ch`. The complete cold owner is 1,445 bytes,
not a two-byte mismatch claim: 1,316 positions still differ after field replay.
The remaining scalar groups, guard placement and FPU lifetimes need work.

Read-only before/after trace:
`.analysis/compiler-vc9/laser-rectangle-stacktrace-stack-20261202ge.txt`.
Debugger and normal links agree over all 11,574 text bytes. Vector controls:
`laser-rectangle-vector-output-controls-20261202gd.log` and
`laser-rectangle-output-reuse-controls-20261202gf.log`. Direct output to the child
request loses the native copy shape; reusing the sampled point or returning
its output pointer does not improve the copy-preserving form. Keep the 27
native bindings unchanged. The generic-call and manager-lifetime checkpoint
remains `.analysis/laser-rectangle-clear-manager-final-cold-20261202gb.log`.

The rectangle context now also includes `SecondaryViewport428850.cpp`. The
native viewport call preserves ECX, which the following drop setup reuses;
its former external boundary hid that fact from LTCG. The imported support
body still matches all 93 native bytes and four fields:
`.analysis/rectangle-viewport-support-final-20261202gl-full-replay-20261201.json`.
This verifies the callee observation, without adding a separate linked exact
owner. An independent normal caller with dynamic extents produces identical
caller/callee metrics, so only the real body is added. Controls:
`laser-rectangle-viewport-context-controls-20261202gj.log`. The complete
rectangle owner is now 1,438 bytes/27 fields with 1,359 differing positions;
its `354h` frame and drop ABI gap remain. Earlier output-helper evidence above
belongs to the preceding 1,445-byte context.

A plain inline global factory stays a separate call under this profile.
With `__forceinline`, the global factory recovers native frame `34Ch` but
produces 1,416 bytes and loses one manager occurrence. A passed-manager
publisher and a loop-local drop-flag snapshot retain the previous 1,445-byte
shape. No publisher-source change is adopted. Evidence:
`.analysis/laser-rectangle-publisher-{controls-20261202gh,force-controls-20261202gi}.log`.

## Complete line-radius clearing and splitting source (2026-12-02)

`LaserRadiusClearing.cpp` reconstructs slot 7 at `0x4267E0..0x426DE3`.
The complete native owner has 1,540 bytes, 479 instructions, 47 branches,
two RET16 exits and 40 address fields. It includes the two-byte loop alignment
at `0x42690E`. There is no foreign interior entry or owned table; twelve INT3
bytes precede the next owner. Direct hash-attested review and decompiler
hypothesis are `.analysis/laser-line-radius-{full-review-20261202gz.txt,decompile-20261202gz.c}`;
independent full PE/flow/field review is
`.analysis/laser-line-radius-native-owner-20261202ha.json`.

It samples at distance 8 and then every 16 units, including equality at both
length gates, and records hits in a 256-byte mask. The radius square is stored
to float before sampling; each squared XY distance is also stored to float.
Native rejects only ordered `distanceSquared > radiusSquared`, so unordered
values hit. Ghidra's `<=` hypothesis changes that path. Effect bit 1 generates
a kind-8 drop; bit 2 independently normalizes `angle + pi` into the shared
retaliation descriptor and spawns a secondary projectile. Both effects use
separate double-precision viewport tests expanded by 32. Every hit creates
a positioned animation, even outside that viewport. Protection, full removal,
leading trim and retained/spawned runs follow the rectangle owner's rules;
the original position is saved for later fragment origins.

The canonical `laser-line-radius-clear` family keeps the real drop allocator,
positioned VM factory, laser/embedded VM constructors and secondary-projectile
body, with independent dynamic callee callers. Its final cold primary-TU
contribution is 1,574 bytes with all 40 fields resolved and 1,393 differing
positions. The frame is `33Ch`, eight bytes above native `334h`; native's
separate protected exit and private projectile/drop argument registers also
remain open. Cold build and strict extent rejection:
`.analysis/laser-line-radius-final-{cold,strict}-20261202hg.log`.
Complete diagnostic: `.analysis/laser-line-radius-final-20261202hg-full-replay-20261201.json`.

Value-returning initial sums and an earlier sample-counter declaration narrow
the diagnostic from 1,407 to 1,393 differences without changing size. Importing
actual fixed/frame projectile callers leaves that result unchanged; those
extra bodies remain private. Controls are
`.analysis/laser-line-radius-{hit-control-20261202hb,vector-control-20261202hc,pattern-callers-control-20261202hd,local-order-controls-20261202hf}.log`.
The new source/header/probe select no existing exact consumers:
`.analysis/laser-line-radius-existing-exact-consumers-20261202he.log`.
Next inspect the callee's native stack owner/EAX descriptor convention and the
shared eight-byte frame excess before repeating these source forms.

### Radius frame trace and the real RNG boundary

A read-only pinned C2 trace packs the radius owner's locals through -828. Its
initial-sum/offset color has eight-byte alignment and a four-byte allocation
gap. The more consequential lifetime difference is the hit counter: the source
spills EBX before the projectile call because that callee receives its owner in
EBX. Native supplies the owner on the stack and keeps hits in EBX through the
loop, sharing the distance slot at ESP+10 only afterward. Resolving this callee
boundary comes before further scalar-slot rearrangements. The debugger and
ordinary links have identical complete 12,822-byte text:
`.analysis/compiler-vc9/laser-radius-stacktrace-{stack-20261202hh.txt,driver-20261202hh.log}`.
A coherent member-function implementation/caller control leaves the complete
parent unchanged: `laser-line-radius-projectile-member-control-20261202hi.log`.

The canonical radius family now includes `Random.cpp` and its independent
caller. The projectile's RNG calls change from stack arguments to native ESI;
the complete 153-byte RNG support owner replays all eight fields with zero
differences. Radius remains 1,574 bytes/40 fields/1,393 differences, with strict
extent rejection. Current cold and strict logs are
`.analysis/laser-radius-rng-{family-cold,final-strict}-20261202ho.log`;
full reports are `laser-radius-rng-{final,support-final}-20261202ho-full-replay-20261201.json`.
The projectile now has its own [complete primary frontier](SECONDARY_PATTERN.md#complete-spawn-primary-frontier-2026-12-02).

After the projectile's nested sentinel edit, the radius caller is cold-rechecked
and remains 1,574 bytes/40 fields/1,393 differences. RNG support remains
153 bytes/eight fields/zero differences. Current reports:
`.analysis/laser-radius-sentinel-final-20261202hu-full-replay-20261201.json` and
`laser-radius-sentinel-rng-support-final-20261202hu-full-replay-20261201.json`;
cold/strict logs: `laser-radius-sentinel-final-20261202hu-{cold,strict}.log`.

## Complete infinite rectangle clearing and splitting source (2026-12-03)

Infinite-laser slot 6 at `427730..427BF9` now has complete natural source in
`LaserInfiniteRectangleClearing.cpp`. The native owner contains 1,226 bytes,
351 instructions, 38 local branches, ten direct call sites to eight targets,
one virtual Initialize call and one RET16. Vtable cell `494AD4` selects it.
There is no owned table or foreign interior entry; six following CC bytes are
excluded. The actual return is the rectangle-hit count, despite Ghidra's void
hypothesis. The receiver arrives in ECX and all four arguments are stacked.

Protection checks infinite parameters flag 8. The function snapshots the original
position, samples from distance 8 in 16-unit steps while the next endpoint is
strictly below current length, and records ordered rectangle hits in a 256-byte
bitmap. Ordered outside rejection retains unordered coordinates. Both optional
drops and clear animations use the 32-unit viewport predicate; animation has
its own second check even when drops are disabled. Sampling projects the point
Z to zero, while fragment positions retain the original Z.

The split differs from the line-laser method. If any leading sample is removed,
current length becomes zero. Otherwise the initial retained run determines the
new current length. Every later retained run becomes a line laser, including
one-sample, 16-unit runs: there is no line variant's 24-unit fragment threshold.
The infinite owner keeps its position, state and clearing flag. Each fragment
starts with a freshly zeroed `0x1E4`-byte line request:

| Request field | Native value |
| --- | --- |
| position | original position + doubled polar step * first sample index |
| angle | original beam angle |
| `unknown010`, `value014` | float-rounded run count * 16 |
| `unknown018` | infinite length cap - float-rounded first index * 16 |
| `value01c` | current beam width at owner `5C` |
| speed | 8 |
| sprite type/color | infinite parameters' two short fields |

Manager capacity is 256 and its ID is raised to at least `10000h` after
incrementing. The real line constructor, append and virtual initialization
follow the existing allocation path. No extra fragment filter or allocation
fallback is added.

The maintained primary contribution is 1,212 bytes with all 26 fields resolved
and 1,000 differing positions over the complete owner. A common return recovers
the sole GS check and native `340h` local area; the early-return draft instead
emits 1,252 bytes, 27 fields and 1,135 differences. A value-return initial sum
and a correctly declared virtual slot-6 override leave those respective results
unchanged. The source keeps the simpler physical view. Remaining gaps include
register saves delayed past the protection test, EBP receiver/EDI hit count
versus native EDI/stack hit count, vector slots, FPU ordering and the shared
allocator's point/kind register swap. Resolve those specific lifetimes next.

Direct full Ghidra review:
`.analysis/laser-infinite-neighbor-review-20261203jf.txt` and
`.analysis/laser-infinite-rectangle-full-code-20261203jh.txt`.
Independent instruction/branch/field/return/vtable inventory:
`.analysis/laser-infinite-rectangle-native-review-20261203jk.json`.
Cold family: `.analysis/laser-infinite-rectangle-final-cold-20261203jm.log`.
Full comparison:
`.analysis/laser-infinite-rectangle-final-20261203jm-full-replay-20261201.json`;
strict extent rejection: `.analysis/laser-infinite-rectangle-final-strict-20261203jm.log`.
Only the new frontier consumes these new files, so no existing exact context
needs replay. Bounded controls use the `laser-infinite-rectangle` prefixes
`build-20261203ji`, `return-controls-20261203jl` and `virtual-controls-20261203jn`.

## Complete infinite radius clearing and splitting source

`src/LaserInfiniteRadiusClearing.cpp` covers slot 7 from `427C00` through
`42826B`. The vtable entry at `494AD8` is the sole incoming reference. The
1,644-byte owner includes 476 instructions and 12 calls, including the virtual
fragment initializer. Its split-run path lies after the main `RET 16` and
jumps back into the return block. No table or foreign entry belongs to it.

The infinite beam uses strict length gates, unlike the inclusive line-radius
variant. It records an unordered squared-distance comparison as a hit, but
requires an ordered `<=` comparison before generating a drop. Retaliation and
the positioned animation each test the viewport independently. A leading hit
zeros current length; otherwise the retained prefix becomes the new length.
Later runs make line fragments only if their start is inside the expanded
viewport. A single retained sample can still make a 16-unit fragment.

The `laser-infinite-radius-clear` cold context emits 1,629 bytes with 49 of 50
address fields and 1,543 diagnostic byte differences. A shared double margin
restores the two GS exits, but aligns the stack and grows the local area from
the native `32Ch` to `344h`. Passing the margin by reference has the same
result; using a float restores the native frame but merges the exits. The
selected candidate still omits one 32.0 reload and saves registers earlier.
The strict comparison rejects the size mismatch. Review and replay:
`.analysis/infinite-radius-owner-20261204.txt`,
`.analysis/infinite-radius-native-fields-20261204.json`,
`.analysis/infinite-radius-final-20261204-full-replay-20261201.json`, and
`.analysis/infinite-radius-final-{cold,strict}-20261204.log`.

## 2026-12-11: real initial polar vector and dispatcher initialization path

The complete 30-byte helper at 4288B0 has fourteen native call sites in
thirteen functions, uses ECX and two stack floats, and writes XY only.
LaserInitialPolar.cpp implements the line initializer's existing vector
member in natural C++ with double-argument sin/cos and one final float
store per component. The 38-byte normal-COFF body retains the thiscall
boundary but not native paired FSINCOS. Other source aliases of this
laser helper have not yet been consolidated.

The real polar helper replaces the unresolved dependency in the isolated
line initializer context. Both existing exact owners (line initialization
and sprite transform) pass scoped cold replay. The selected large host
dispatcher now links the real line and infinite initializers as well as
the initial polar member, retaining 16,544 bytes, 4,017 instructions,
467 calls, 135 entries, and all native per-case reader multiplicities.
Their contributions in that context are 631 and 452 bytes respectively;
the factory remains 175 bytes with a stack request. The independent
infinite initializer strict comparison still rejects its extent. No new
exact credit for these three non-exact owners. Evidence:
.analysis/gpt-web-20261211-laser-polar/.

## 2026-12-11: shared initial and pattern polar helper

The direct native callers at 42586A and 425BB4 use the same 4288B0
XY polar helper as the line initializer. LaserLinePatterns.cpp now
uses the existing LaserInitialPolarVector type and actual C++ producer
instead of a separate unresolved nominal type. Its angular-step exact
proof retains the native call binding. The reflection owner remains
non-exact. All three affected exact units passed cold replay. The
selected full dispatcher retains 16,544 bytes, 4,017 instructions, 467
calls and the native reader counts. Evidence:
.analysis/gpt-web-20261211-laser-unify/.

## 2026-12-13: line command processor shares the real polar producer

The 425370 virtual command interpreter now calls the existing
LaserInitialPolarVector::SetPolar implementation for command 4. Its
normal-COFF producer replaces the unresolved nominal alias at native
4288B0, retaining the actual thiscall boundary. The complete cold primary
contribution remains 1220/1236 bytes with 27 diagnostic fields and all
13 direct calls; the normalized instruction diagnostic retains 243 of
287 native instruction keys. The real polar helper is itself non-exact
(38/30 bytes, separate sin/cos rather than paired FSINCOS). A trial
reordering command-index increments and stores in cases 200 and 2000
produced 1212 bytes and was discarded. The strict interpreter comparison
still rejects the extent. No exact owner is newly credited here. Evidence:
.analysis/gpt-web-20261213f/laser-commands-*.

## 2026-12-13: line command index-update and dispatch layout

The 1236-byte line interpreter now advances ordinary commands at a common
loop tail, preserves explicit index assignment and continuation for the
sentinel and jump commands, and advances each sound command independently.
The final 0x800000 arm uses its known operation bit directly. With the
existing real polar producer, the cold complete contribution improves from
1220 bytes and 243/287 operand-sensitive normalized instruction keys to
1232 bytes and 283/287 keys. All 27 linked field roles (13 direct calls),
five switch destinations by case, and all 16 selector bytes are retained.
The native table starts at +1200, the candidate at +1196. The remaining
differences include constant-one sharing in the small switch and sound
arms, a float round-trip in command 0x100, and branch/field displacements.
Strict comparison still rejects the full extent. The pure common-tail
variant was 1260 bytes with 275 aligned keys; separate guarded sound exits
and other store/float forms did not beat the selected candidate. No existing
exact units consume this source. Evidence:
`.analysis/gpt-web-20261213g/laser-selected-{diag,fields,strict}.log`.

### Real polar producer in the line rectangle family (2026-12-13)

The line rectangle owner now calls the maintained LaserInitialPolarVector
implementation at 4288B0 rather than a separate unresolved
LaserClearPolarVector symbol. Compile the producer in ordinary COFF, as
in the line initializer and command interpreter contexts. The complete
cold caller remains 1438 of 1443 bytes, 218/447 operand-sensitive keys
and 27 fields; its polar transfer now resolves to a real function.
Protection-branch, bound-store order, doubled-vector and animation-file
lifetime trials did not improve the full caller. Strict extent mismatch
remains. No existing exact unit consumes this changed source.
Evidence: .analysis/gpt-web-20261213q/rect-real-polar-diag.log,
rect-final-strict.log and rect-*-diag.log.

### The leading Y product is the only rectangle-clear difference

The current cold line-rectangle owner spans all 1,443 bytes. Replay of all
27 fields leaves two bytes at `+0x338` and `+0x33A`. The target duplicates
the vertical step with `fld st(2)` and multiplies by the rounded sample count
with `fmul st(4)`; VC9 duplicates the count instead. The surrounding x87
stack and the X and Z products already match.

Reusing the scan's `distance` local as the leading sample count reproduces
both target instructions in place. It also changes the float-stack pops on
several exits and swaps the Z position addends, leaving 1,441 bytes, so it is
not a replacement for the current body. Reusing it for Y alone leaves the
original two-byte mismatch. Look for a count lifetime that preserves the
native pops at the no-samples and cleared-beam exits.

Reusing a finished half-size or initial-position component leaves the
original two differences. Reusing the scalar that zeros the planar step or
first point does change the Y product, but gives the same 1,441-byte extent
as reusing `distance`. Keeping the X addition in its own helper restores
that add without changing the missing cleanup pop. The exact line-radius
owner's common all-cleared exit does not carry over: it shortens the rectangle
body to 1,431 bytes. Compare the remaining float lifetimes at the existing
rectangle exits rather than changing the multiplication again.

Evidence: `.analysis/rectangle-next/{native-leading-product.txt,resume-cold.log,leading-scale-storage-order.log,leading-scan-distance-lifetime.log,leading-reuse-finished-vector.log,leading-length-before-offset.log,radius-sibling-exit-flow.log}`.

Reusing one scalar for the first point's Z zero, the leading trim count, and
later fragment offsets preserves all three position addends as well as the
native Y product. The 116 bytes at `+0x319..+0x38C` match directly. The full
control is still 1,441 bytes. The short-tail and no-retained-run exits each
lose a local `FSTP ST(0)` and instead jump to the same pop at `+0x582`;
they do not exit with an extra x87 value. The retained-run loop exit gains
its own pop before bypassing that shared cleanup, so the three changes
account for the net two-byte reduction. A field reread of the shortened
length leaves the result unchanged. Keep the product window and recover
where the cleanup runs, rather than trying to make another value live.
Evidence: `.analysis/rectangle-next/{reused-leading-and-fragment-window,leading-and-retained-exit-depth-goal89,leading-trim-and-retained-length}.log`.

Using a finished scan-point or Y-bound component for the leading count
returns the same 1,443-byte comparison with two differences. Reusing the
entire point as the offset vector also moves its stack home. Sharing the
rounded count with the length writes changes the leading products and
fails the full extent check. In contrast, using the planar-zero scratch
for either or both Z initializations, then for the leading and fragment
counts, reproduces the same 1,441-byte control including the 116-byte
native window. Naming the shared 24-unit threshold or reversing its
comparisons leaves the 1,441-byte extent unchanged. Keep the exit-pop
problem separate from the product order.
Evidence: `.analysis/rectangle-next/{leading-rounded-count-and-trim,leading-reuse-scan-coordinate,leading-planar-zero-window-check,leading-fragment-minimum-lifetime}.log`.

Doubling the stride through compound assignments, naming the double sample
width, and forcing the existing scale helper inline all retain the same two
bytes. Writing the fragment position directly removes 24 bytes; reusing the
offset as its result retains the extent but changes other stack homes. Naming
the fragment length grows the recovered-Y control from 1,441 to 1,445 bytes
without restoring the native exits. Explicit exits for no hits, no samples,
and no following run also change the full extent; using the rounded leading
count for both displacement and length does not preserve the exit schedule.
See `.analysis/rectangle-next/{leading-stride-preparation,fragment-result-and-run-length,leading-sample-span-lifetimes,leading-product-scan-exit-boundary}.log`.

The recovered-Y control still loses an exit pop when the retained-run scan
is written as a `for` or guarded `do` loop (1,441 bytes). Deriving the run
length from its endpoints gives 1,453 bytes. Sharing the all-cleared return
restores the 1,443-byte extent but moves linked fields. The maintained cold
comparison still has only the two Y-product byte differences after all 27
fields. Evidence: `.analysis/rectangle-next/native-product-retained-run-loop.log`
and `.analysis/laser-line-goal-baseline.json`.

Linking the exact infinite-rectangle sibling, or the exact whole-line clear,
leaves the same two differences after all 27 fields. The infinite-rectangle
sibling passed its own scoped cold replay. Its sample-vector operations do
not carry over: using its point-add helper adds differences in the trim
position stores, and using its stride-doubling helper changes the extent.
Separating the Y input into a reference or value argument also leaves the
product unchanged. In the planar-count control, naming the short-tail
return value or sending that exit to the common epilogue still leaves
1,441 bytes. The maintained source is unchanged. Evidence:
`.analysis/rectangle-next/{rectangle-sibling-link-graph-goal40,rectangle-twin-steps-goal40,leading-y-expression-and-operand-capture-goal40,recovered-product-exit-result-goal40}.log`.

An early return for a short leading tail or for a retained run with no later
fragment does not restore the exit pops in the native-Y control. The former
keeps the 1,441-byte extent; the latter grows it to 1,450. With the original
rounding scratch, the short-tail early return keeps all 27 fields and 1,443
bytes but raises the residual to 39. Keep the original exit shape and
separate the two-byte product order from the exit layout.
Evidence: `.analysis/rectangle-next/leading-offset-exit-goal.log`.

With a shared X/Y count and a separate rounded Z count, the leading Y
starts with native `fld st(2)`, but VC9 consumes the count with `fmulp` and
changes the Z product. Carrying that count into both length stores removes
one rounding reload instead of reproducing the native stack schedule. The
maintained control still matches the surrounding code, including all exits.
Evidence: `.analysis/rectangle-next/{leading-count-per-product-goal,leading-count-through-trim-goal,leading-trim-operand-flow-goal}.log`.

Naming the unrounded retained length leaves the native-Y control two bytes
short. Rounding it explicitly before the retained-span subtraction recovers
1,443 bytes but displaces linked fields. The attested native sequence keeps
the length extended for the subtraction and rounds it only before storing
`unknown058`. Copying the rounded Y product as a word still leaves the
same two differences; copying all three rounded components grows the
owner by 24 bytes. Keep the maintained two-difference control.
Evidence: `.analysis/rectangle-next/{goal8-native-trim-and-retained.txt,leading-trim-length-flow-goal8.log,leading-product-word-publication-goal25.log}`.

Naming the skipped distance before the offset products changes the extent.
Naming a double distance after the products keeps all 1,443 bytes and 27
field sites, but moves the distance multiply ahead of the position stores
and leaves 31 differences. Neither ordering changes which operands VC9
chooses for the Y product. Putting the real polar producer in the rectangle
TU preserves the same two differing bytes at `+0x338` and `+0x33A`.
In the recovered-Y control, making the outer fragment scan a `do` loop
keeps the matching product window and the short 1,441-byte extent.
Returning directly when the scan reaches its end gives 1,442 bytes but
moves the fragment loop and cleanup; it is not a one-byte fix to that
control. The maintained 1,443-byte cold comparison still differs only at
those two product bytes.
Evidence: `.analysis/rectangle-next/{leading-distance-snapshot-goal52.log,colocated-polar-goal52.log,leading-product-fragment-loop-goal154.windows.log}`.

An aggregate offset, a separately rounded Y product, and using the sample
count's last value as the Y product all emit the same 1,443-byte body with
27 matching field sites. The multiply still differs at the original two
bytes; the new six differences are the following Y sum. It loads the old
position first instead of the rounded product. Keep the existing scale and
add helpers. Evidence: `.analysis/rectangle-next/leading-product-rounding-sequence-goal207.audit.log`.

### Shared polar producer in the remaining laser clear families

The two whole-beam clear owners and the infinite rectangle and two
radius owners now use the same maintained 4288B0 polar implementation
as the line rectangle owner. Ordinary COFF support preserves its actual
member boundary. Fresh comparisons before and after the binding change:

| Owner | Candidate / native bytes | Operand-sensitive keys | Fields |
| --- | ---: | ---: | ---: |
| Line whole beam | 469 / 469 | 140 / 142 | 16 |
| Infinite whole beam | 626 / 626 | 188 / 192 | 20 |
| Infinite rectangle | 1212 / 1226 | 189 / 351 | 26 |
| Line radius | 1574 / 1540 | 214 / 479 | 40 |
| Infinite radius | 1629 / 1644 | 244 / 476 | 49 |

All five comparisons retain their previous code layout and the polar
transfer now resolves to a real contribution. The whole-beam drop
argument permutation and infinite Y-add ordering remain. The other
three owners still differ in extent. No existing canonical exact unit
consumes the changed clearing sources; three additional frontier
contexts still link these sources but are not exact proofs.
Evidence: .analysis/gpt-web-20261213r/*-polar-{diag,fields,strict}.log.

### Infinite rectangle retained-run scan

Declare the sample counter before the hit counter and pre-test the
retained-run loop, as the native 427A70 scan does before incrementing
the cursor and run length. The complete cold contribution remains
1212/1226 bytes and 26 fields, but operand-sensitive instruction
alignment improves from 189 to 205 of 351. The direct polar binding
remains intact. The tempting protected early-return variant reaches
1229 bytes but duplicates a GS-cookie call (27 fields), unlike the
native common exit; that version is not retained. Chained length
stores shrink to 1205 bytes with worse alignment. The selected
owner is nonexact. No existing exact context consumes the changed
source. Evidence: .analysis/gpt-web-20261213r/
infinite-rectangle-selected-{fields,strict}.log and trial diagnostics.

### Infinite radius common retained-run tail

At 427C00 the split/run scan is conditional on a nonzero hit count;
use a shared return, only store the initial retained length when a
removed sample follows it, and pre-test the subsequent retained run.
Represent the exactly representable 32.0 viewport margin as a float,
while preserving the double arithmetic of each ordered bound test.
This restores the native 32Ch stack frame and improves the
operand-sensitive instruction alignment from 244/476 to 305/476.
The cold owner remains nonexact: 1604/1644 bytes (previously 1629),
48/50 address fields (previously 49), and the protection return
still merges into the common GS exit. The alignment metric is a
shape diagnostic, not a byte match percentage. Explicit vector result
objects gave the same selected diagnostics and were not retained;
other arithmetic-order trials had worse alignment. Strict comparison
rejects the extent. No exact claim or native field declaration changes.
Evidence: .analysis/gpt-web-20261213t/radius-{selected,sharedtail*,vector*}*.log.

### Shared host command record layout (2026-12-14)

The line command interpreter now uses the existing 18-element
SecondaryHostPatterns aggregate and SecondaryHostPattern fields, rather
than a duplicate local six-word command structure. The two real values,
integer arguments, unsigned opcode interpretation and concurrent gate
remain distinct. Its complete candidate retains 1232 bytes, 283/287
operand-sensitive aligned keys, 27 address fields and 13 calls. Changes
to the count and speed selection expressions did not improve the
remaining four-byte extent gap. No canonical exact unit consumes this
source. Evidence: `.analysis/gpt-web-20261214j/laser-host-patterns-diag.log`.

### Exact line reflection (2026-12-14)

The complete 639-byte slot-16 reflection owner at 425850 now matches.
Set the reflection-attempt flag before each child creation instead of after
it. VC9 then preserves the flag in EBX over the factory call, restores the
native stack offsets, and emits all 187 original instructions. The real
NormalizeAngle implementation is linked as normal COFF in the reflection
context; this keeps the caller's double-pi constant publicly identifiable.
All 19 address fields and the entire owned span pass strict comparison.
The existing angular-step context is unchanged. All seven pre-existing
exact consumers of LaserLinePatterns.cpp pass scoped cold replay in six
contexts, as does the new reflection unit.
Evidence: `.analysis/gpt-web-20261214k/reflect-real-angle-coff-strict.json`,
`reflection-cold.log` and `reflection-*-cold.log`.

### Real drop polar producer in the beam-clear context (2026-12-14)

Both whole-beam clear frontiers now link SecondaryDropPolar.cpp as normal
COFF, so the real drop allocator's polar call no longer relies on an
unresolved anchor. The ordinary COFF boundary preserves the existing
caller layout; /GL alone adds a byte to each owner. The selected line
owner retains 469 bytes and 140/142 aligned instructions; the infinite
owner retains 626 bytes and 188/192. The line has 13 strict byte
differences; the infinite owner's angle field is still displaced by one
byte. Five changes to the Y-coordinate update did not improve the latter.
No canonical exact unit uses these changed frontier contexts.
Evidence: `.analysis/gpt-web-20261214l/laser-*-clear-selected-diag.log`
and the corresponding strict logs.

### Retained circle query aggregation (2026-12-14)

The independent 425070 owner walks the manager's linked list, captures
next before each virtual call, skips state one, and sums slot-nine
point/radius query results. The already exact line/infinite ProbeCircle
owners establish the virtual argument types. A separate partial virtual
view avoids changing the shared LaserDataInf declaration before all
slots are recovered. The full 56-byte contribution matches without
address fields. Original nominal ownership remains open.
Evidence: `.analysis/gpt-web-20261214n/laser-query-strict.json`.

### Real collision transition animation producers (2026-12-14)

Link the real animation VM allocation, publication, binding, and renderer
lookup producers in the focused CheckLaserPlayerCollision context. The
transition callee now receives EAX instead of EDI, restoring the caller's
ESI player lifetime, the original call offset, and all subsequent exits.
The complete owner improves from 637/639 bytes and 181/208 aligned keys
to 639 bytes and 203/208 keys. Strict comparison replays all seven fields
and reports 27 differences, confined to the x87 rotation at +95..127.
No canonical exact context is changed. Evidence:
`.analysis/gpt-web-20261214n/laser-collision-real-factory-strict.json`.

### Infinite rectangle result lifetime (2026-12-14)

Separate the protected return value from the sampling hit counter, and
capture the completed hit count before processing the retained runs.
This preserves the original result while the line-fragment requests
are allocated. Link the real drop polar body as normal COFF and the
animation registry/lookup producers in this frontier. The complete
candidate improves from 1212/1226 to 1224/1226 bytes and 205/351 to
208/351 operand-sensitive aligned instruction keys, retaining 26 address
fields and one common GS exit. Separate two-component half-size variants,
a direct initial point output and moving both counters inside the
unprotected scope do not improve it. No canonical exact unit consumes
the changed source. Strict extent comparison still rejects the candidate.
Evidence: `.analysis/gpt-web-20261214o/rect-selected-diag.log`.
