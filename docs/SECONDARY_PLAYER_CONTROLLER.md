# Secondary player controller

Later motion/death work closes orbit255, aim495, both12-byte callbacks, angle
difference101 and life HUD144. Death703 now has complete non-exact source;
see [SECONDARY_EMITTER_MOTION](SECONDARY_EMITTER_MOTION.md).

`UpdateSecondaryPlayerController` at `0x431070` has maintained source in
`src/SecondaryPlayerController.cpp`. Its 2,888-byte owner includes one alignment
NOP and five switch cells. The [current cold comparison](#construct-the-two-extent-based-maximum-bounds)
reaches the native extent and pairs all 102 native field roles, leaving
980 positioned differences.

## Standalone movement accessors

`42F6A0`, `42F6B0`, and `42F6C0` return pointers to the active player's
fixed-point position, movement vector and remembered movement vector at
`+888h`, `+8A0h`, and `+8ACh`. `42F6D0` takes the receiver in EAX and the
new value in ECX. A one-bit field assignment reproduces its XOR/AND update
of bit 1 at `+8BC4h`, preserving the other bits. All four bodies matched in
`.analysis/pause-secondary-accessors-strict-cold-20261204.log`.

## Standalone script override

`430DE0` enables the alternate movement scripts by binding script `1Ah` and
setting bit 1; `430E20` binds script 0 and clears that bit. Both zero previous
X/Y movement after binding. A dynamic file/script/VM caller plus the real
`BindAnimationScript` body preserves the target's EDI/EBX/EAX arguments.
Including the still-non-exact interpreter changes the script argument to
ECX and loses the match. Both standalone owners passed scoped cold replay:
`.analysis/secondary-player-script-override-strict-cold-20261204.log`.

## Full controller and real inputs

The controller takes one actual owner on the stack and returns1 with RET4.
Ghidra's additional ECX/EDX parameters arise from private callees, not two extra
logical controller inputs. Source preserves all five modes and their shared tail:

- State0 computes the wrapped fixed-point entrance position, refreshes all eight
  emitters, clears counters and performs the two-radius/full-clear paths. At60
  frames it resets state time and enters state1 in the same frame.
- State1 preserves HUD/enemy/power/input gates, activates the real special,
  consumes one power unit, resets emitters, clears during the first30 frames and
  calls actual movement. State4 has its own special gate without an added HUD
  guard. At age>=8 it performs death processing and enters state2 immediately.
- State2 snapshots old power before subtracting maximum power. At frame3 it
  constructs the actual aim vector `(0, position.y-224, 0)`, selects seven drop
  kinds from old power/lives, spawns all seven through the real manager and
  resets emitters. After30 frames it enters the appropriate menu or preserves
  the damage-region/position/timer respawn path. State3 retains its exact clear
  timing and argument choices.
- All32 region records retain motion composition, radius/angle growth, timer
  decrement and active-bit expiration. Region+C is consumed as float angular
  growth here; the shared physical header's unnamed word is not reinterpreted
  as integer addition. Status flash uses the actual three-frame test, then the
  embedded VM is updated and all eight bounding vectors are rebuilt.
- Both timers advance with the observed near-one scale tests and float stores.
  Host/HUD gates control value accumulation, pattern update and projectile update.
  The disabled path initializes/sets the pattern timer to previous/current -2/-1,
  clears target/lock and still updates projectiles. Late HUD dereferences remain
  unchecked where the target is unchecked.

The new physical controller view preserves offsets14/87C/8CC/908/944/7C9C/8BB0/
8BCC/8C14/8D20 through compile-time layout checks. It does not establish an
original C++ class or total allocation size. Old shared headers are unchanged.

Raw instructions establish position inputs missed by decompilation. Radius clear
40AF90 has EBX position plus three real stack words;424FE0 similarly has ESI
position plus radius/two flags. Spawn424230 uses position, manager, kind, color,
angle and speed. All these logical inputs are retained without dummy parameters
or register-specific declarations. Declaration/support coverage is separate from
complete source for those still-open callees.

The complete source/native call audit agrees on all22 direct targets and38 call
sites. Both actual return paths agree after the real caller context is restored.
This supports the reconstruction but does not prove byte equality or runtime
behavior.

## Callbacks and complete helper owners

Two omitted entries were independently separated from the32-byte431C50..431C6F
span by their returns and CC bookends:

| Address | Bytes | Contract |
| --- | ---: | --- |
| 431C50 | 7 | Fixed ECX owner, push owner, real controller call, RET |
| 431C60 | 10 | Fixed ECX owner, capture EAX draw receiver, save/restore ECX, RET |

Native initialization42F962/42F9B7 publishes them to actual chain callback+8,
context+20, flags and update/draw registration. The diagnostic probe uses those
actual callback/context fields and independent position input. It does not add
arguments to target functions or invent a registration API.

With all support compiled /GL, the controller has a private ESI input and two
plain returns at2784/2356; callback source contributes10/7 versus native7/10.
Ordinary COFF compilation of the real callback source makes the controller keep
its stack input and both RET4, giving2800/2287. Preserving native Y/Z operand order in the two unscaled upper
bounds gives current2800/2285. The primary controller stays /GL.
Draw callback remains7 versus10 and non-exact. No fixed register, noinline,
alignment directive or padding is introduced.

The newly recovered update callback has no established LTCG primary owner.
Its independent normal-COFF unit proves the full7-byte function and sole REL32
at+2 to431070. This does not establish original normal-COFF/LTCG TU identity or
close the controller. It does not borrow a support PDB contribution.

`src/SecondaryPlayerControllerHelpers.cpp` supplies three complete public primary
owners: refresh410610/54, aim431D20/101 and inverse aim431D90/106. The natural
refresh loop unrolls to all eight D4 stores. The angle functions preserve rounded
float deltas, ordered both-zero fallback pi/2, real x87 CIatan2 and rounded float
result. Actual controller input proves aim takes both owner and position.

Exhaustive independent field review:

| Owner | Offset | Binding |
| --- | ---: | --- |
| Refresh54 | none | Complete empty linkage set |
| Aim101 | 72 | Float pi/2 at497F90 |
| Aim101 | 85 | CIatan2 at486C9A |
| Inverse106 | 10 | Player global4A8EB4 |
| Inverse106 | 77 | Float pi/2 at497F90 |
| Inverse106 | 90 | CIatan2 at486C9A |

Both emitted constant payloads equal the target's complete four-byte float
pi/2 independently of address replay. Canonical linked acceptance also requires
current cold receipts, unique complete primary PDB ownership and every byte
matching; support ownership alone grants no linked exact credit.

## Expanded boundary and origin review

Thirteen new reviews cover5975 bytes/1585 instructions/23 returns. Eleven are
existing candidates and two are omitted callback entries. All origins remain
indeterminate. Code role, common scaffolding and reconstructed names do not
establish original game/library/class/header authorship.

| Address | Complete bytes | Independently reviewed role/extent |
| --- | ---: | --- |
| 406510 | 268 | Special activation:241 code+3 alignment+six dispatch entries |
| 40AF90 | 334 | Radius clear with four logical inputs and actual phase/filter gates |
| 40B5C0 | 99 | Filtered2000-record projectile clear |
| 410610 | 54 | Eight emitter refresh writes |
| 424230 | 851 | Drop allocation:829 code+3 alignment+two entries+11 selector bytes |
| 424FE0 | 95 | Radius dispatch across real object list/virtual slot1C |
| 425040 | 47 | Object-list clear/virtual slot14, including internal alignment |
| 42C760 | 275 | Continue/menu transition with timers/VMs/state preservation |
| 42D560 | 336 | Game-over transition including runtime-state shortcut |
| 430290 | 2896 | Movement:2829 code+3 alignment+two eight-entry tables |
| 4327D0 | 703 | Death transition including seven internal alignment bytes |
| 431C50 /431C60 | 7 /10 | Actual update/draw callbacks and publications |

Movement's sparse2811 bytes omitted18 internal alignment bytes. Its old2829-byte
inventory also omitted67 owned tail bytes. The allocator's intermediate840-byte
hypothesis still missed its11-byte selector array. All24 apparent foreign table
DATA refs in these three enlarged owners are their own entries, with targets at
independently decoded instruction starts. No other inventory starts are swallowed.
Six new source mappings cover3166 bytes; the other reviewed callees remain
source-open.

Only the four new canonical units are cold-replayed:261 linked bytes/five fields
and7 normal-COFF bytes/one relocation. No previous canonical receipt depends on
these new files, so no old family or full cohort is replayed. All four pass with frozen source and complete
receipt/owner/field/byte checks. After the final bound-operand correction, only
the three affected linked units are cold-replayed; the unchanged callback COFF
receipt is revalidated directly.

Reset experiments also remain open: scoped result temporaries yield2556/1977 and
six main factory sites versus native four; a signed counter view with explicit
wrapped increments leaves publishers111/33 and116/47. Neither is adopted. Further
work should use genuine movement/death/clear source and full vector/store/frame
differences. Never replace full owners with passing prefixes or force their ABI.

## Continue and game-over menu entry bosses (2026-11-12)

`SecondaryPauseEntry.cpp` now implements the full 275-byte `EnterSecondaryContinueMenu`
(42C760) and 336-byte `EnterSecondaryGameOverMenu` (42D560). Their boundaries
had already been independently reviewed. The first has one return and five
calls; the second preserves **both** the mode-1 runtime-only return and the
normal game-over menu return, with five calls. Neither owner is cropped.

Both transitions set the native pause state, initialize the two embedded
stage timers to frame -1 (including their conditional scale-pointer setup),
set scene flag 0x10, create the backdrop VM with script 0x4B and queue its
rectangle capture. The main animation file is read from the HUD at +0x444C.
The continue path also creates the script 0x5B root, clears its native
projectile flag, and queues the `Pause` command only when the stage is not 6
or the dialogue-session frame at +0x14 is at least 300. It saves and replaces
the animation time scale and music state, without inventing null checks.

The game-over path differs: dialogue mode 1 immediately switches the game
runtime to mode 2 or 4 depending on the runtime 0x2000 flag; otherwise it
sets pause state 13 or 21 from the stage resource flag, loads
`bgm/th10_17.wav`, queues sound command 4 conditionally and command 2
unconditionally, marks the native +0x2DE0B game-over state flag, zeros save
mode and changes the saved audio state to 1. The pause-session pointer at
0x4A8EB0 and game-over state root at 0x4A8EBC have narrow external source
names, not invented nominal classes or assumed allocations.

Scoped VC9 RTM `/GL` PE/MAP/PDB diagnostics with the genuine 105-byte exact
secondary draw factory, VM initializer and append producer compile complete
natural source contributions. Continue: **272 candidate / 275 native bytes,
80/82 instructions, 5/5 calls**. Game over: **336/336 bytes,
93/97 instructions, 5/5 calls**. Both are source-present only: register
scheduling, frame stores and the remaining call/field agreement have not
reached strict zero-difference acceptance. Reproduce with the bounded private
`.analysis/probe-secondary-pause-entry-20261112.py`; its public producer is
`probes/secondary-pause-entry-context.cpp`. No full cold replay was performed.

Two neighboring native entry owners are now also source-present in
`SecondaryPauseEntry.cpp`, rather than being left as unclassified Ghidra
candidates:

- `EnterSecondaryPauseMenu` at42C620 is the complete308-byte state-1 entry.
  It initializes both timers, sets scene flag10, creates backdrop script4B and
  the dialogue-mode-selected root script59/5A, captures the overlay, queues
  the conditional `Pause` sound and saves audio/time state. Its native owner
  has one return and six calls.
- `EnterSecondaryGameOverPracticeMenu` at42D6B0 is the complete320-byte owner
  adjacent to, but distinct from, `EnterSecondaryGameOverMenu` at42D560. It
  preserves the mode-1 runtime-only return; otherwise it enters state21,
  creates the backdrop, queues `bgm/th10_17.wav`, conditionally queues sound4,
  unconditionally queues sound2, sets the +0x2DE0B game-over flag and saves
  audio state1. Its native owner has two returns and five calls.

Both newly added functions were included in the scoped all-six-real-caller
VC9 RTM `/GL` PE/MAP/PDB link. The new state-1 owner contributes301/308 bytes
and the state21 owner320/320 bytes; both retain their native call/return counts,
but neither is byte-exact. Their extents and native references/returns have
now been reviewed and recorded; original source/TU authorship remains
indeterminate. The complete candidate remains non-exact, and these additions
do not change the exact ledger.

The game-over entry's observed music helper at 42A0D0 has since been
reconstructed as the complete **123-byte strict exact**
`QueueMusicWaveRequest`. `SecondaryPauseEntry.cpp` now calls that actual
helper. The entry function's own last scoped 336/336-byte diagnostic still
has nonfield register/stack differences and receives no exact credit; see
[SOUND_QUEUE](SOUND_QUEUE.md).

## Full 268-byte secondary special activation boss (2026-11-12)

`src/SecondaryPlayerSpecialActivation.cpp` now implements the complete
`ActivateSecondaryPlayerSpecial` at `0x406510..0x40661B` in natural C++.
The original 268-byte span includes **241 bytes of executable switch code,
three alignment bytes, and the entire six-entry dispatch table at
0x406604..0x40661B**. The attested Ghidra and independent PE/Capstone
reviews cover the whole boundary including all **seven native calls and
seven return paths**, not merely an apparent function-prefix owner.

The source first gates on the controller's singleton-active field at +0x3C,
returning -1 if already active. Otherwise it sets that field to 1 and resets
the embedded `StageTimerView` at +0x14 with the original `SetFrame(-1)`
path. It publishes readiness at +0x498 based on the independently observed
spell flags at +0x8E0 and age at +0x88C (threshold 60), queues positional
sound 0x26 at the player's X position, and selects one of **six distinct
special handlers** with `selection0 * 3 + selection1`. The original targets
include `InitializeSecondaryEffect` 0x45DD70,
`InitializeSquareMeshEffect` 0x407BB0 and
`InitializeColumnMeshEffect` 0x406920; the three other independent handlers
at 0x407A40/0x407130/0x407680 remain separate source-open boundaries.
No null check or synthetic resource clamping was introduced.

Four bounded pinned VC9 RTM `/GL` primary-TU PE/MAP/PDB comparisons were
run with the independent caller and optionally real audio/mesh producers:
**276/268 bytes** standalone, **264/268** with real mesh,
**240/268** with real sound, and **240/268** with both. Every candidate
retains all **seven native calls and seven returns**, but register allocation,
variant-call conventions and switch-table scheduling are non-exact. Full
source coverage does **not** imply strict 268-byte matching, and the exact
ledger is unchanged. Local recipe:
`.analysis/probe-secondary-player-special-activation-20261112.py` and its
comparison log; public caller
`probes/secondary-player-special-activation-context.cpp`.
No full cold replay or unrelated build was run.

## Full 851-byte drop allocator boss and 30-byte polar helper (2026-11-12)

`src/SecondaryPlayerDrop.cpp` and `SecondaryPlayerDrop.hpp` now contain
complete natural C++ for `SpawnSecondaryPlayerDrop` at
`0x424230..0x424582`, rather than a short allocator prefix. The original
owner is **851 bytes**: 829 executable bytes plus three alignment bytes,
a two-entry branch table and its 11-byte selector vector. The original
bounds and interior branch destinations are independently reviewed. The
code has **eight direct callsites and three RET12 exits**; ordinary and
special paths differ substantially and must not be conflated.

The physical data model records a verified **0x478-byte item stride**:
`AnimationVmView` at record+0, position at +0x434, velocity at +0x440,
a standalone float at +0x44C, a full `StageTimerView` at +0x450,
state at +0x464, kind and visible-kind at +0x468/+0x46C, and the
special group field at +0x474. The manager's record array begins at
+0x14. The **150 ordinary entries** use `records[0..149]` and stop on
the first state-zero record (or return zero after all 150 are occupied).
The distinct **2048 special-history records** begin at +0x29E64;
cursor and event count are at +0x265E68/+0x265E6C. Header compile-time
layout assertions verify the actual offsets, rather than inventing an
original nominal item class.

Ordinary allocation copies XYZ, clamps X to the native [-192,192] interval
with the original unordered comparison behavior, computes polar velocity,
zeros velocity Z and the preceding timer float, and runs the real timer
initialization. At the original power threshold, kinds 1,4,10,11 map to
9. Kind 5 additionally creates the script-0x73 layer-0x16 positioned VM
and queues sound 0x34. Kind 10 uses visible-kind 1 and script 0x61;
kind 11 uses visible-kind 4 and script 0x64. The source preserves the
**three separate** native `ResetAnimationVm` call arms, sets animation
bytes +0x41C/+0x41D to 0x10, binds the selected animation script and
stores the caller's color at VM+0x374.

The special kind-8 path separately advances its event count, examines the
selected historic record, conditionally initializes it with state 5 and
kind 8, then computes the original tiered signed index groups using
moduli **4, 8, 16, 32** and offsets 0,4,8,16 according to count thresholds
256,512,1024. The cursor advances modulo **2048** even if the selected
record was occupied. The source retains the original unchecked old cursor
and signed-remainder assumptions; it does not shrink or repurpose the ring.

Four scoped pinned VC9 `/GL` source PE/MAP/PDB links were run with the
independent dynamic caller and selected real polar, VM and mesh producers.
After separating the three native VM-reset callsites, candidate sizes were
**835, 835, 839 and 851** bytes respectively; every version preserves
**all eight native calls**. The real-polar/VM/mesh context reaches the
native **851-byte extent** and exposes 20 candidate address fields but
still has ~713 nonfield differences, a different control-flow/table layout
and only two emitted RET exits. It is **not byte-exact** and is recorded
only as complete source coverage. No full cold replay was performed.
Evidence: `.analysis/probe-secondary-player-drop-20261112.py`,
`.analysis/probe-secondary-player-drop-20261112.log`; public producer
`probes/secondary-player-drop-context.cpp`.

The adjacent `0x424670..0x42468D` 30-byte two-float polar helper now has
full, independently reviewed natural C++ in `SecondaryDropPolar.cpp`.
The original uses one x87 `FSINCOS` and `RET8`; VC9 normal COFF generates
a 56-byte function with two separate cosine/sine calls and thus remains
non-exact. Its two original callers and complete boundary were checked;
no inline assembly or patched bytes were introduced.

## Drop allocator ordered clamps and file lifetime (2026-12-02)

The native ordinary-drop clamp preserves NaN. Its lower comparison uses
`TEST AH,1; JNE` to skip the lower store on unordered input; the upper
comparison uses `TEST AH,0x41; JP` to skip that store too. Inclusive ordered
`<= -192` and `>= 192` source checks reproduce those conditions. The former
negated greater-than guard emitted `TEST AH,5` and wrote the lower bound on
NaN. Native and historical/current compiler excerpts are retained in
`.analysis/drop-clamp-codegen-review-20261202fh.txt`. Ghidra's positive
lower-bound pseudocode loses this distinction.

All three ordinary animation branches capture the file before VM reset,
matching the native load lifetime. The special branch increments the stored
history counter before loading its signed value for tier selection; an
unsigned lvalue increment preserves 32-bit wrapping and the native memory
increment. These source changes, with the ordinary path first, recover a full
851-byte primary contribution and all 22 source address fields in the bounded
allocator context, with 429 differing byte positions after field replay.
Strict comparison rejects the shifted field inventory. They also restore the
manager argument to EDX in the clear callers; position/kind allocation remains
open. The complete line/infinite clear owners now have 13/17 differences,
and item conversion has 48. No new exact owner is claimed.

The full native review includes 829 code bytes, three alignment bytes, two
jump-table entries and eleven selector bytes. The independent 22-field owner
review is `.analysis/drop-allocator-native-owner-20261202fa.json`; direct
Ghidra evidence is `drop-allocator-full-review-20261202ey.txt` and
`drop-allocator-decompile-20261202ez.c`. The canonical frontier is
`spawn-secondary-player-drop`. Useful controls are
`drop-allocator-file-lifetime-controls-20261202fc.log` and
`drop-allocator-loop-lifetimes-20261202fd.log`. A bounded `for` search instead
unrolls and grows to 963 bytes, so it is not adopted.

Final cold builds and strict results are
`.analysis/{drop-allocator,laser-line-clear,laser-infinite-clear,item-conversion}-final-{cold,strict}-20261202fi.log`
(the two clear owners share the line build). Full diagnostics are
`.analysis/{spawn-secondary-player-drop,laser-line-clear,laser-infinite-clear,convert-items-to-drops}-checkpoint-20261202fi-full-replay-20261201.json`.
All 16 affected existing exact owners pass cold replay in seven contexts:
`.analysis/drop-allocator-affected-exact-cold-20261202fh.log`.

Double-angle polar code under `/fp:fast` emits 32-byte separate `FCOS`/`FSIN`
code, rather than the native 30-byte `FSINCOS` body. With either a private or
normal-caller-preserved receiver interface it does not close the clear-call
register gap; it is left private. Controls are
`drop-allocator-polar-preservation-20261202fe.log` and
`drop-allocator-polar-interface-20261202ff.log`.

## Drop search and argument-order controls (2026-12-02)

With the corrected clamp/file/counter source, moving the special branch first
produces 855 bytes, combining search conditions produces 855, and a post-test
search produces 859. Testing the bounded index with equality instead of
`>=` retains 851 bytes and 429 differences. All four controls leave clearing
at 13/17 differences. The maintained loop stays unchanged. Results and recipes:
`.analysis/drop-allocator-search-shape-20261202fj.{log,py}`.

All five permutations of the first three arguments were then compiled with
the same bodies and consistently reordered declarations and callers. The
`manager, kind, position` order preserves the full 851/469/626-byte owners and
reduces the clear callers to 2/4 differences. It fixes scheduling, but still
passes kind in EAX and position in ECX, opposite to native. The line differences
are precisely the LEA register byte at offset343 and MOV register byte at350;
infinite also retains the two Y-add operand bytes. Its allocator remains at
429 differences. Other orders give 13/17 differences or shrink the callers to
468/625 bytes. No public interface change is adopted. Evidence:
`.analysis/drop-allocator-argument-order-20261202fk.{log,py}` and
`.analysis/laser-{line,infinite}-clear-argument-order-acb-20261202fk-full-replay-20261201.json`.
The native polar helper preserves EDX across the special-drop timer setup;
the current external boundary cannot express that compiler knowledge. Its
natural source and private parameter allocation remain useful next targets.

A coherent kind-first `__fastcall` definition and callers do not recover the
native private registers either. This VC9 `/GL` context assigns kind to EDX,
manager to EAX and position to ECX, despite the source convention. The full
allocator is 851 bytes/22 fields/428 differences; clearing becomes 468/625
bytes with 145/191 differences. The API remains unchanged. Evidence:
`.analysis/drop-kind-first-fastcall-control-20261202gk.{py,log}`. Fixing the
nominal convention alone does not establish the required private interface.

## Complete special-effect initialization/update/draw lifecycle (2026-11-12)

Three additional, previously source-open neighbors now have maintained
natural C++ in `src/SecondarySpecialEffectLifecycle.cpp`: the **188-byte**
`InitializeSecondaryEffect` (`0x45DD70`), **177-byte**
`UpdateSecondaryEffect` (`0x45DE30`), and **84-byte**
`DrawSecondaryEffect` (`0x45DF10`). This closes the direct source
producer for the 268-byte `ActivateSecondaryPlayerSpecial` boss, rather
than only reconstructing a small callback.

Initialization sets controller position/radius and step fields (+0x484 to
+0x494), queues the observed sound 0x31, creates two genuine animation
VMs with scripts 0x23/0x24 at layer 0x16, updates spell state, binds
script 0x1A to the player's embedded VM, publishes special flag bit 1,
clears the two original player position fields and increments the master
counter at +0x14. Its complete original 188-byte owner has **five calls**.

Update checks the exact VM lookup by ID at `0x4561E0`. A missing VM
clears its ID, binds fallback script zero to the embedded player VM,
clears special flag bit 1 and positional state, invokes the independent
special cleanup with code 0x28 and returns -1. At frame >=180 it draws
the radius effect and adds the original incremental radius; at precisely
frame 180 it also queues sound 0x26, emits the separate pulse and creates
a damage region with original 32/10 floats, frame 30 and damage 50.
The complete native owner has **seven calls and two returns**.

Draw computes the inverse of the native spell low flag and sends the
same radius at controller+0x490 to both `ClearSceneProjectilesInRadius`
and `ClearSecondaryObjectsInRadius`, with original mode/filter values;
its 84-byte target has **two calls and one return**.

The following numbers are the **earlier** source/compiler context, not
the latest special-effect probe results recorded in the next section.

Four scoped pinned VC9 `/GL` contexts were run with ordinary C++ and
selectively linked real animation factory, VM binder, mesh sound and
damage producers. The closest comparison is **184/188** for init
(5/5 calls), **178/177** for update (7/7 calls) and **73/84** for draw
(2/2 calls); normalized register and frame scheduling still differ.
The real initializer was also linked into the 268-byte special-activation
caller, yielding **256/268 bytes** with all seven calls and returns.
These are complete source mappings, not byte-exact entries; no extra
strict credit is claimed. The scoped experiments are reproducible with
`.analysis/probe-special-effect-lifecycle-20261112.py` and
`.analysis/probe-special-activation-with-lifecycle-20261112.py`, with
public producer `probes/secondary-special-effect-lifecycle-context.cpp`.
No unrelated full cold replay was executed.

## Special-effect initialization, update and draw chain (2026-11-12)

`SecondarySpecialEffectLifecycle.cpp` now implements the complete native
188-byte `InitializeSecondaryEffect` at `0x45DD70`, 177-byte
`UpdateSecondaryEffect` at `0x45DE30`, and 84-byte `DrawSecondaryEffect`
at `0x45DF10`. Together these cover 449 original bytes in the six-way
special-activation path, with the authentic 5, 7 and 2 direct calls.

Initialization establishes origin and radius/step values 0, 224, 32 and 10;
queues sound 0x31; allocates animation scripts 0x23/0x24 in layer 0x16;
updates the spell state; binds script 0x1A to the player animation; sets
player flag bit 2; clears two position state slots; and increments the
master counter. The update checks the first animation VM ID, clears the
special spell/animation and queues termination code 0x28 when missing.
At frame 180 it queues sound 0x26 and the distinct pulse call, allocates a
30-frame, damage-50 region at the current origin, and thereafter calls the
independent 84-byte draw owner before increasing its radius by 10 each
frame. Drawing dispatches to both scene-projectile and secondary-object
radius clearing. The original reloads the spell flags **after** the first
clearing call; source now keeps two reads, since that call can mutate the
state and sharing a cached mask would change behavior.

Four scoped pinned VC9 `/GL` links with real animation, sound and clearing
producers compile every owner without loss of original call sites:
initialization reaches **184/188 bytes (5 calls)**, update **180/177
(7 calls)** with animation producer, and draw **82/84 (2 calls)** in the
independent-callee family (80/84 with real clearing). The current owners
are **source-present but not byte-exact**; the remaining differences
concern private register contracts, x87 stores and producer scheduling.
Six focused natural variants of the draw expression were compiled and
compared; separate spell-state reads preserve native semantics, but do not
yet reproduce all native instruction bytes. Reproduce using
`.analysis/probe-special-effect-lifecycle-20261112.py` and
`.analysis/try-special-effect-draw-20261112.py` with their logs, and the
public caller `probes/secondary-special-effect-lifecycle-context.cpp`.
No full cold replay was performed.

## Special-effect timer and sound-queue callees (2026-11-12)

`SecondarySpecialEffectSupport.cpp` closes two direct dependencies of the
177-byte special-effect update. `EndSecondarySpecialState` (0x406860,
**93 bytes**) initializes the player's stage timer at +0x8BB0 only if
flag bit 0 is clear; it then stores the integer frame, preceding frame and
rounded float frame. `QueueSecondarySpecialPulse` (0x44A300, **58 bytes**)
searches the real twelve-slot sound queue for event 0x31, fills the first
empty slot if necessary and sets that slot's pending count to -1.

Direct Ghidra and independent mapped-PE reviews accept both whole function
boundaries, their callers, exits and CC neighbors. Natural VC9 RTM normal
COFF gives **93/93** and **58/58** candidate lengths, with two and four
linked fields; the latter has 26 remaining nonfield mismatches, and neither
is byte-exact. Focused real-caller `/GL` comparisons with
`SecondarySpecialEffectLifecycle.cpp` retain complete function bodies but
also remain non-exact (96/93 and 58/58 with 16/17 instructions). The
producer script and retained diagnostic are
`.analysis/probe-special-support-real-parent-20261112.py` and its log.
No unrelated cold replay was performed.

## Special activation receiver correction (2026-11-17)

The complete 268-byte native `ActivateSecondaryPlayerSpecial` at
406510 uses 4A8D64 for its 0x4A0-byte auxiliary receiver. A
previous source reconstruction mistakenly used the distinct player
singleton at 4A8EB4 to initialize the timer, active state and
dispatch arguments. All six switch cases now forward the actual
auxiliary instance. The player's positional sound +87C and the
spell status at 4A8D6C remain independently sourced. Mode-five's
159-byte initializer at 407680 now has natural source; see
[STAGE_AUXILIARY](STAGE_AUXILIARY.md). No byte-exact credit is
claimed for the 268-byte dispatcher.

## Draw callback exact claim withdrawn (2026-11-26)

The current cold `draw-secondary-player-callback` family emits a complete
seven-byte public primary-TU owner: move ECX to EAX and tail-jump to
`DrawSecondaryPlayerEmitters`. Native owns ten bytes and performs the move,
saves ECX, calls the helper, restores ECX and returns. The former exact row
is withdrawn; the complete ten-byte target boundary remains reviewed.

A copied-primary control reproduces seven bytes. Calling the real helper
and explicitly returning its independently established constant success value
produces thirteen bytes, not ten. Changing the actual callee and its using
caller to a source-level `__cdecl` hypothesis still produces the same seven
bytes; native's private EAX input and RET alone do not establish its original
C++ calling convention. A primary `/Oy-` control also retains seven bytes.
All changes remain private, and the maintained callback stays unchanged.

Direct hash-attested Ghidra xrefs find the call at `431C63` to `431BC0` and
callback publication at `42F9B7`. Evidence:
`.analysis/gpt-6.1-sol-player-draw-consumer-failure.txt`,
`gpt-6.1-sol-player-draw-callee-xrefs{.txt,.log}`,
`gpt-6.1-sol-player-draw-return-control{.py,.log}`,
`gpt-6.1-sol-player-draw-cdecl-callee{.py,.log}` and
`gpt-6.1-sol-player-draw-frame-pointer-control{.py,.log}`.
The update callback's separate seven-byte normal-COFF proof remains its own
accepted lane; it does not establish this draw callback.

### 2026-12-11: ordinary drop scan and power read order

The 424230 allocator now expresses the bounded 150-slot scan with
an independent full-pool return and a found-slot branch. The power
read is retained after the position, velocity and timer stores, as
in the native owner. The real-callee cold build retains the complete
851-byte extent, with 830 code bytes and 217 instructions (native
829/218) and all three RET12 paths. The earlier scan merged the
full-pool return into the history exit. Register allocation and the
shifted field inventory remain open. Parameter-permutation controls
did not recover all three private argument registers; a count
reference delayed the native history count read and was not selected.
Ten item-manager/constructor exact consumers passed; six wider
consumers remain pending. Evidence:
.analysis/gpt-web-20261211-resume15/drop-{trials,refine,abi}.log,
drop-cold-disasm.txt, drop-strict.txt and drop-affected.log.

### Bind the region motion subobject before advancing its timer

Naming the region's `motion` subobject makes VC9 base the region loop on
`motion.velocity` (`region + 0x24`), as in the original. Without the reference,
it bases the loop on `time.fraction` (`region + 0x54`) and computes the velocity
receiver separately. The cold backlog comparison drops from 2,279 to 2,238
normalized differences at the same 2,800-byte extent. All 104 candidate
address fields retain their destination multiplicities. The original uses a
second loop pointer for `radius` and a stack trip counter. The candidate still
uses one pointer and a register counter, and passes `ComposeSecondaryMotion`
its receiver in ESI rather than EBX. The original also retains the rounded
scale product in the timer decrement; passing the same constant step through
an inline helper did not recover that x87 path.

Direct Ghidra review and compiler evidence: `.analysis/player-controller-next/`
(`native.txt`, `cold.log`, `fields.log`, `loop.log`, `timer.log`).

### Separate the collision value from the controller gauge

States 0, 4 and 2 clear the collision value at `0x4A56F4`, not the controller
gauge. The timed increment and its two clamp stores use the controller gauge
at `0x4A5744`, not the player value at `0x4A56F0`. The collision resets are
visible at `0x431097`, `0x431227` and `0x4312C0`; the timed path starts its
gauge load at `0x431AC8`.

The cold controller still emits 2,800 bytes with 2,238 field-masked
differences. Across the complete 104-field inventory, only the three reset
bindings and four increment/clamp bindings change. See
`.analysis/player-controller-next/gauge-fields.log` and `native.txt`.

### Death-drop tier joins and timer rounding

In state 2, the top power tier writes drop kinds in order `6, 5, 3, 0, 1, 4, 2`.
The next three tiers reuse suffixes beginning at `0`, `1`, and `1`; with
more than two lives and power below three units only `4, 2` is written.
Expressing those joins with the first tier as the fallthrough brings the warm
owner to 2,808 bytes and 2,178 masked differences. It still moves the top tier
behind the lower tiers, starts the array at `esp+0x3C` instead of `+0x34`, and
uses a fourth stack argument at the spawn call instead of passing kind in
ECX. Naming the spawn position did not recover that calling convention.

Both timer decrements round the scaled step through a float stack slot before
subtracting it. The current link subtracts the scale directly. Forcing a
single-precision step recovers a store and reload but not the multiply or the
`FLD1` across the region loop. The 2,832-byte warm result has 2,139 masked
differences, but the frame is still `0x4C` rather than `0x44`. Neither control
replaces the baseline.

The allocator is exact in its own family. Keeping that family's independent
caller live alongside the controller restores EAX for position, EDX for the
manager, ECX for kind, and just three stack arguments. The allocator keeps its
851-byte normalized match, and the controller gains the native call sequence
without changing its source. Keeping the real `ConvertItemsToDrops` caller live
instead still puts kind on the stack. Use the allocator's family when testing
this call; restoring it does not fix the controller's `0x4C` frame.

Evidence: `.analysis/player-controller-next/{drop-shared-store-windows,region-and-status-decrement-windows,drop-real-callers,drop-exact-caller-compositions}.log`.

### Restore the controller's aligned stack frame

Constructing the three-component results of `Difference` and `Half` restores
`sub esp, 0x44`. The C2 trace shows six stack colors in both links. The color
shared by the aim target and bounds results drops from eight-byte to four-byte
alignment, while the other twelve-byte color remains eight-aligned. This moves
the aim target to `esp+0x28` and the drop kinds to `esp+0x34`, both native.
Constructing all three helpers instead shrinks the frame to `0x3C`.

Keeping the HUD and host snapshots after the two advances also recovers part
of the final gauge gate. The configured cold link remains 2,800 of 2,888
bytes, with 2,228 masked differences (previously 2,238) and the same 104
address-field roles. It still holds the HUD's blocked value in EDI instead of
its pointer. In the drop donor link, the allocator's normalized match and its
native call convention both survive. All 28 affected exact units passed cold;
the actor dispatcher, death, movement, and wrap frontiers were unchanged.

Keeping either `AdvanceRetainedAuxiliaryMotion` or `UpdateSecondaryActorPosition`
live, with the real motion support, restores the composer's EBX receiver at the
controller call. A region-pointer countdown in the actor link then makes VC9
spill the separate radius cursor and count. They land at `esp+0xC` and `+0x10`,
one word below native. In that link, construct the `Sum` result too: the
radius cursor, countdown, and rounded angle then use their native stack
slots (`+0x10`, `+0x14`, and `+0x1C`) without losing the `0x44` frame. A
region-only float spill puts the rounded step at the native `+0x18`, but
still lacks the multiply and the `FLD1` carried across inactive records.
The full owner is 2,832/2,888 bytes in that control. The controller-only
link had shrunk the frame when constructing all three bounds helpers; the
extra live cursors account for the different outcome.

Turning on LTCG for the real quantizer makes its 99-byte body match in the
world link, but grows the composer from 213 to 226 bytes and disturbs the
already-matching drop allocator. Constructing or copying the composer's
position result does not recover the missing schedule. Keep the world
link with the opaque quantizer as the controller loop control.

Evidence: `.analysis/player-controller-next/{drop-donor-c2-colors,drop-constructed-c2-colors,constructed-snapshots-cold-fields.log,constructed-snapshots-affected.log,compose-controllers-real-callers.log,world-motion-low-vector-color.log,world-compose-position-value.log}`.

### Isolate the bounds publication schedule

The complete bounds sequence occupies 690 bytes in both the native owner
and the packed world-motion control. Returning the two full-size maxima
through an inline vector helper with the extent parameter first restores
their publication order and five of the previously reversed load/add pairs.
After pairing the single `0.5` constant, the window goes from 79 to 13 differing
bytes. The remaining differences are X additions in `maximum`, `scaledMaximum`,
and `fullMaximum`; explicit casts and separate scalar X expressions do not
fix all three. The full control still emits 2,832 bytes, so the local gain is
not a replacement for the configured frontier.

Evidence: `.analysis/player-controller-next/{world-motion-packed-bounds-window,world-motion-bound-publication,world-motion-bounds-operand-order,world-motion-bounds-x-start}.log`.

### Bind both special-request guards to gameplay input

States 1 and 4 test bit `2` at `0x4C93C0` (`g_InputState+0x118`). Use the
replay/gameplay `current` mask in `SpecialRequested`, not the UI mask at
`g_InputState`. The cold owner still emits 2,800 bytes with 2,228 masked
differences and the native `0x44` frame. The two input addends are the only
changes among the 104 emitted address fields. The only non-field change is
an x87 load/add reversal for `scaledMaximum.x`. The movement link keeps its
complete field-masked body and all 69 field positions.

Keeping the real animation factory and VM TUs live fixes the controller's
movement call to `push esi; call`, with no receiver reload afterward. The
narrow link is 2,788 bytes, and is not the configured frontier. Adding the
renderer lookup alone leaves the private ESI call; adding the actor animation
TU alone moves the receiver to EDI. The factory closure is the useful control
for the call, not a source-level calling-convention change.

Evidence: `.analysis/player-controller-next/{special-gameplay-same-graph-fields,gameplay-input-movement-consumer,movement-abi-closure-narrow}.log`.

### Keep the real auxiliary clear caller live

Adding `UpdateStageAuxiliaryMode2Effect` to the world-motion link keeps
all three stack inputs for both radius-clear helpers. Without that caller,
LTCG specializes some zero arguments away. With it, the four state-0 calls
land at `+0xCF`, `+0xEE`, `+0xFF` and `+0x110`, as native does. The same
layout results from keeping the existing dynamic clearing probe live. State
0 is now 279 bytes, and the first four physical arm entries match. Its
collision reset still moves past the coordinate calculation.

With the tracked primary and the shared drop-tier suffixes in that link,
the frame remains `0x44` and the 2,864-byte controller has 1,907 masked
differences. State 2 keeps the native aim target and seven drop-kind slots,
but places the lower power tiers before the spawn loop. The state-3 entry is
13 bytes late. Explicit joins and an inline drop-plan helper do not recover
the native layout. Neither result replaces the configured 2,800-byte frontier.

The region timer continues to lose the multiply by one. Consolidating the
subtraction can restore a local `FLD1`, but does not carry it across inactive
records. Scoped floating-point exception settings and `/fp:fast` did not
restore the region schedule.

Evidence: `.analysis/player-controller-next/{world-radius-call-closure,world-radius-tracked-drop,world-radius-tracked-drop-shared-side,world-timer-amount-and-precision}.log`.

### Bind the collision counter and respawn timer at state entry

In the warm world-motion and radius-clear link, binding the collision counter
and the timer as references in state 0 moves all three collision clears back
to the native instruction positions. The 681-byte window `+0x25..+0x2CD`
matches after replaying 46 address fields and normalizing eight exits into the
still-shifted code. The full 2,864-byte control drops from 1,907 to 1,833
masked differences; state 3 is still 13 bytes late.

Putting the spawn loop inside the highest-power arm did not move the lower
tiers behind it. Placing the lower-tier labels after the game-over call
instead makes state 3 **24 bytes early**, even though it looks closer in the
masked comparison. Keep the reset-and-timer control and look for a way to
preserve the native tier/store joins without moving the common spawn entry.
Evidence: `.analysis/player-controller-next/{controller-entry-through-drop-tier-field-replay,controller-entry-reset-and-time,drop-tiers-after-menu-edge,drop-spawn-in-high-tier}.log`.

### Start the region cursors at the same record

Initialize the motion scan's record pointer from the radius cursor, then
advance both by one record. VC9 now seeds EDI with `owner + 0x7C9C`, saves
that pointer, and adds `0x24` to EDI. After motion composition it reloads the
saved pointer for the radius update. Independent initializers instead give
two `lea`s. The shared origin still places the radius, trip count, and angle
scratch four bytes below their native stack homes and moves 12 bytes in the
previously recovered entry window.

Combining these cursors with an explicit single-precision scaled step gives
a full 2,888-byte warm image (1,724 masked differences), but VC9 still folds
away the multiply by one. The status animation call then lands one byte
late (`+0x699` vs `+0x698`), while state 3 stays 13 bytes late. Choosing a
volatile step before checking the scale does emit a multiply, but loads the
one from memory each iteration rather than carrying it across inactive
records. Scoped exceptions and `/fp:strict` regress the earlier switch entries.
Evidence: `.analysis/player-controller-next/{region-cursor-origin,region-controls-entry-field-replay,region-x87-policy-and-cursor,rounded-cursor-tail-side}.log`.

`fenv_access(on)` on the inlined decrement preserves the multiply by one
and carries `FLD1` across inactive regions. It also changes code outside the
loop, including the later timer increments; the controller grows to 3,012
bytes. Moving the helper to another `/GL` object and inlining at link time
produces the same result. Enabling exceptions changes all four float-to-int
calls to `__ftol2_sse_excpt` and loses the carried one again. Keep the default
FP policy. Evidence: `.analysis/player-controller-next/{controller-timer-frame-precision,controller-timer-late-environment}.log`.

### Use the replay state at the exhausted-lives branch

At `+0x391`, state 2 reads `0x4A8EB8` and tests its `+0x10` mode field to
choose continue instead of game over. The source now uses
`g_SecondaryReplayCurrent` instead of the controller root at `0x4A8EB4`.
The status animation also calls `ExecuteAnimationVm` directly: native
`0x431708` pushes the VM and calls `0x44B4B0`. The tracked cold link still
emits 2,800 of 2,888 bytes with 2,228 masked differences, and its complete
field inventory confirms both new bindings. All 27 existing exact consumers
passed scoped cold replay. Strict comparison still rejects the controller's
extent. This narrow link specializes the drop call: it omits the manager
load and puts the position in EDX. The wider independent drop caller
preserves the original EDX manager and EAX position.
Evidence: `.analysis/player-controller-next/{replay-and-animation-code-review.txt,tracked-replay-and-animation-cold.log,tracked-replay-and-animation-cold-bindings.log}`.

In the rounded-region control, changing the replay root replaces one of
105 linked field roles without disturbing the 2,888-byte extent. Adding the
corrected death transition lowers the count to 1,037 masked differences, but
passes the player on the stack instead of in EAX. Keep the native death ABI
when integrating that overlay.

The `execute-animation-and-death-callees` control links the existing
`ExecuteAnimationVm` at `0x44B4B0` instead of the placeholder. A probe with
independent lives-display and file/script/VM arguments restores the death
call's EAX receiver with the corrected death body still linked. The complete
extent stays at 2,888 bytes with 1,724 masked differences; the smaller count
in the stack-argument variant is not a better boundary match. Matching the
anonymous drop-angle constant by its value and `fmul`/`fdiv` sequence pairs
all 102 native address roles in the wide link. Its three extra fields are two
references to the timer's double `1.0` and a HUD reload. The narrow link still
lacks the drop-manager field. Evidence:
`.analysis/player-controller-next/controller-drop-angle-replay.log`.

The first tail gate and the pattern gate both read `hud->blocked` through
the same pointer. Making the first read volatile keeps the HUD in EDI and
eliminates the extra global reload, but emits `mov`/`test` for that read.
Binding the gauge through an ordinary `int &` for the increment and clamp
restores both native memory compares through EDI, without a barrier. The
complete 151-byte HUD/gauge window matches after replaying eight fields at
candidate `+0xA28`, one byte later than native. A diagnostic barrier at the
join or inside the gauge arm gives the same local result. The reference
control still has 1,775 masked differences over 2,888 bytes, versus 1,724 in
the previous link. Carry the ordinary reference forward while fixing the
earlier timer schedule; do not promote the shifted window.
Evidence: `.analysis/player-controller-next/{controller-gauge-guard-store-scope.log,hud-gauge-reference-window.log}`.

### Combine the native drop joins and region cursors without a forced timer spill

Snapshot lives and the power unit before the drop tiers, and share the suffix
of kind assignments. Combining that with the state-0 timer reference and the
same-origin region cursors grows the cold controller from 2,800 to 2,852 bytes
(native 2,888). The ordinary gauge reference also removes the spare HUD-root
load, leaving 2,144 masked differences instead of 2,228. The complete role
comparison pairs 101 of 103 candidate fields and leaves 2,499 positioned
differences, down from 2,596. The only missing native role remains the narrow
link's drop-manager load. The two excess double `1.0` references in the region
and status countdowns remain. The death call still receives the player in EAX,
and the status animation still calls `ExecuteAnimationVm`. The first 125
bytes of state 0 match after replaying five address fields and the branch
to the state-time compare. The radius-clearing calls immediately after that
window still use the specialized ABI in the configured link.

That narrow link enters the region loop three bytes late but its region
and status spans are 33 and 8 bytes short. The 690-byte bounds sequence
between the animation call and the first timer keeps its width but differs
in 92 positions after normalizing the `0.5` field. The wide link enters the
region loop 13 bytes late and emits it 12 bytes short; its matching overall
size does not align those blocks.

All 27 affected exact units passed their cold comparisons. The rebuilt actor
dispatcher retained its six existing byte differences after replaying all
770 fields. Evidence: `.analysis/player-controller-next/{controller-natural-block-affected-cold,controller-natural-block-configured-cold-fields,controller-natural-state0-prefix-fields,controller-natural-bounds-window}.log`
and `.analysis/actor-last/controller-natural-block-consumer-strict.json`.

Spelling the two three-unit tier paths separately leaves the same 2,499
positioned differences in the configured link. With the independent radius
and drop callers live, the manager reaches the spawn call in EDX, the
position in EAX, and all 102 native field roles are present. Constructing the
two full-size maxima through `BoundsVector` keeps the `0x44` frame and leaves
four differences in the 690-byte bounds window: only the X load/add order in
those maxima. The earlier 681-byte entry window also matches after replaying
46 fields and adjusting eight exit targets. Naming or swapping X does not
move the remaining bounds instructions. Combining the bounds helper with the
rounded region cursor returns to 2,888 bytes but regresses the whole replay
from 1,911 to 1,964 differences, so keep these as separate controls.
Evidence: `.analysis/player-controller-next/{controller-residual-drop-joins,controller-natural-wide-timers,controller-bounds-constructed-fields,controller-bounds-constructed-last-four,controller-bounds-full-x-results,controller-bounds-composed-with-rounded-cursor}.log`.

### Keep independent radius and drop inputs live

The configured 2,868-byte controller now uses a compile-only entry with
caller-supplied drop and radius-clear inputs. Without those calls, LTCG
specializes away the drop-manager load and omits constant arguments to the
four state-0 radius calls. With the new entry all four calls are back at
`+0xCF`, `+0xEE`, `+0xFF`, and `+0x110`. The complete radius window
`+0xA2..+0x114` matches after field replay. Adding only the drop call
restores the manager load but does not recover the radius calls or improve
the overall comparison.

The cold contribution pairs all 102 native field roles and still has two
extra double `1.0` fields in the countdowns. It is 20 bytes short, with
2,041 masked differences and 2,343 after replaying the paired fields
(previously 2,144 and 2,499). The death-drop tier layout and the two
countdowns are the next gaps. Only the frontier recipe changed; existing
exact controller helpers keep their original context.

Evidence: `.analysis/player-controller-next/{isolated-radius-controller-cold-fields,current-independent-controller-roles,current-independent-controller-call-windows}.log`.

The real item and laser drop callers, alone or together, leave the controller
unchanged in this graph. The two drop probes also retain manager in EAX,
position in EDX, and a stacked kind at the spawn call; native uses
EDX/EAX/ECX. Extracting the kind selection inline ties the baseline.
Placing the lower tiers after the game-over path reduces the positioned
residual to 2,305 but shrinks the extent to 2,824 bytes. Keep the original
source while resolving the actual call ABI and tier layout.
Evidence: `.analysis/player-controller-next/{radius-live-drop-callers,radius-drop-call-boundary,current-drop-plan-boundary,late-drop-plan-fields}.log`.

### Round the scaled countdown step before subtracting

The region and status countdowns round the scaled step through a single-
precision stack slot before subtracting it. An ordinary `float` local lets
VC9 fold the calculation into the subtraction. A `const volatile float`
restores a real store and memory operand at both sites. The cold controller
is **2,884/2,888 bytes**, with **1,865 masked differences** instead of 2,041.
All 102 native roles still pair, and the complete state-0 radius window still
matches. The old-fraction snapshot instead grows to 2,900 bytes and disturbs
that window.

Pairing the double `1.0` by both value and instruction use leaves 2,154
positioned differences, down from 2,341 on the previous image. The two native
memory adds belong to `Advance` and have candidate counterparts; the surplus
fields are the fast-path countdown subtracts at `+0x5A5` and `+0x627`. The
native countdown keeps `1.0` on the x87 stack for the status timer. Keeping
the slow-step rounding while substituting `-= 1.0f` or `+= -1.0f` still
emits both double-memory subtracts. Moving the volatile qualifier to the
step read changes one additional byte without removing either field.
An integer or double frame argument still folds the fast subtract to a
memory operand. Turning on floating-point environment access in the helper
grows the body and loses two scale-comparison roles without removing those
subtracts. Evidence: `.analysis/player-controller-next/{countdown-fast-literal-folding-fields,current-countdown-c2-folding}.log`.

All 27 affected exact units passed in 18 cold contexts. The rebuilt actor
frontier still has six differences after all 770 fields replay. Evidence:
`.analysis/player-controller-next/{current-countdown-phase-aware-fields,scaled-countdown-rounding-roles,rounded-step-configured-cold-fields,rounded-step-affected-cold}.log`
and `.analysis/actor-last/rounded-controller-cold-strict.json`.

### Restore the movement and emitter call operands

Link the real `AnimationVm.cpp` and `AnimationVmFactory.cpp` only in the
controller frontier. Together they restore `push esi` before the movement
call at `+0x1AB` and `mov ebx, esi` at all three emitter resets. The first
two resets also start at their native offsets (`+0x189` and `+0x235`). The
2,884-byte cold image drops from 1,865 to **1,657 masked differences**, and
from 2,154 to **1,863 positioned differences**. All 102 roles still pair, the
radius window still matches, and the same two countdown operands are surplus.

The VM object alone ties the previous controller. The factory alone restores
the reset register but not the movement stack argument; adding the drop polar
callee to both animation objects slightly worsens the full comparison. In
the cold link, the spawn call is still at `+0x400` instead of `+0x360`, with
manager/position in EAX/EDX and kind on the stack. Keep the restored movement
and reset calls while recovering the drop layout. No exact recipe shares
this frontier's output or changed inputs. Evidence:
`.analysis/player-controller-next/{rounded-step-animation-callee-slices,animation-callers-configured-cold-fields,animation-callers-configured-call-window}.log`.

### Keep the native drop arguments in the controller link

Link `MeshEffects.cpp` and `SecondaryDropPolar.cpp` alongside the animation
objects. Together they recover EDX/EAX/ECX for the manager, position, and
kind. All 72 bytes in the spawn argument/call window match after aligning
it and replaying its six fields. The cold call is still at `+0x400` instead
of `+0x360`; the tier branches before it still duplicate the shared stores.
The extent stays 2,884 bytes and the comparison goes from 1,863 to 1,867
positioned differences, a small cost for recovering the actual call ABI.
The movement, emitter and state-0 radius call setups remain in place. The
full body still falls four bytes short of strict comparison.

Either added object alone misses the ABI. Bringing in the whole rectangle
link context gives the same controller but is unnecessary. Placing the low
tiers after the game-over edge keeps the native spawn argument sequence
but shrinks the owner to 2,840 bytes. Moving all lower tiers past the mode
switch brings the call to `+0x3DD`, still later than native `+0x360`, and
shrinks the owner to 2,852 bytes. Moving only the two lowest tiers keeps
`+0x400` and 2,884 bytes. Keep the current tier source.
Evidence: `.analysis/player-controller-next/drop-tiers-outside-mode-dispatch-windows.log`.
The new support applies only to this frontier. Evidence:
`.analysis/player-controller-next/{rounded-drop-current-callers-absolute,rounded-drop-mesh-order,rounded-drop-tier-composition,drop-abi-configured-cold-fields,drop-abi-configured-call-window}.log`.

The respawn region call also lost two constant arguments to LTCG. A
compile-only call with independent duration and damage restores `push 150`
and `push 30` in the controller, before the radius/growth setup. All 57
bytes of that window match after aligning it and replaying four fields.
The call is at `+0x481`, native `+0x46D`. The drop and radius windows still
match under their previous comparisons, and the contribution remains
2,884 bytes with 102 paired native roles. The extra pushes change later
positions, leaving 1,669 masked / 1,876 positioned differences. Only the
controller frontier uses this probe. Evidence:
`.analysis/player-controller-next/{respawn-region-arguments,respawn-region-configured-cold-fields,respawn-region-configured-windows}.log`.

### Keep the player in EAX after correcting the death transition

Linking the corrected `BeginSecondaryPlayerDeath` makes LTCG pass the
player on the stack in the original controller probe. Add independent
lives-display and script-binder calls to that probe to retain the death
callee's native EAX interface. The cold eight-byte window around the call
at `+0x1C8` matches after replaying its call field. The radius, drop and respawn
windows stay unchanged; the complete controller remains 2,884/2,888
bytes with 1,669 masked and 1,876 positioned differences.
Evidence: `.analysis/player-controller-next/death-controller-configured-windows.log`.

Placing the lower-tier labels immediately after the seven-drop loop does
not put them there in the linked image. VC9 still emits the power tests
before the loop and branches out to the shared stores. Splitting or joining
the two three-unit cases ties at 2,820 bytes and 1,860 masked differences.
A warm relink with the verified current emitter-reset object reproduces all
102 native field roles and 1,876 positioned differences. Giving the high
tier a shared store-entry suffix brings the body down to 2,852 bytes, but
still does not put the lower tiers after the loop. The drop-angle multiply
uses the same promoted `float` π at `0x497E80` as the actor dispatcher.
Using its existing named constant preserves the full diagnostic and gives
the field a MAP symbol; the current literal pools into anonymous storage
outside the primary object's data contribution. Keep the named control for
when the tier layout is recovered. Evidence:
`.analysis/player-controller-next/{native-tier-successors,current-drop-tier-control-edges,current-death-drop-pi-binding}.log`.

The linked unit now declares all 102 native field sites: 38 direct calls,
58 external absolute fields, and the local table root and its five cells.
The attested Ghidra listing and a separate PE decode agree on the byte sites;
three linked contexts corroborate the roles. Both input tests address
`g_InputState + 0x118`. The manifest names the promoted π using the existing
`SecondaryHostMotionOperands::Pi` binding from the retained control. The two
native double-one slots belong to timer advances, not to the candidate's two
extra countdown subtracts. Evidence:
`.analysis/player-controller-next/{review-controller-bindings,goal4-current-controller-roles}.log`.

The two timer advances use the same source, but only the first slow path
loads the sum operands in reverse. An isolated volatile read of that
fraction gives the native `fld [scale]; fadd [fraction]` without changing
the 2,884-byte extent. It leaves 1,877 positioned differences, one more
than the control. Retain it for the timer stack-home work; the auxiliary
advance already loads its operands in order. Evidence:
`.analysis/player-controller-next/advance-primary-fraction-goal.log`.

The death callee still saves EBX just before the binder and restores it at
`+0x226`, around the 246-byte emitter loop. The target saves it at entry
and restores it on both gauge exits. Putting the emitter loop or the timer
and binder into an inline helper leaves the 699-byte candidate unchanged;
rewriting the gauge exits also leaves that save range in place. Iterating
with a typed emitter cursor instead of the ID cursor grows the candidate
to 715 bytes and breaks the matching loop. All 24 field roles still pair.
Keep the ID cursor; the unresolved difference is the lifetime of EBX
outside the loop. Evidence:
`.analysis/player-controller-next/death-{final-gauge-and-status,emitter-boundary}-goal54.log`.

### Keep full-extents and half-extents bounds separate

A constructor for the two full-extents sums reduces the aligned bounds
window from 93 to 30 differences over 690 bytes. The radius setup still
matches at its native offsets. The bounds window starts at candidate
`+0x697`, six bytes before the native start, and its temporaries still
use stack homes four bytes too low. The whole owner remains 2,884 bytes
and moves from 1,876 to 1,912 positioned differences, so keep this as a
control rather than changing the maintained source. Using a constructor
for the half-extents sums too moves the stack homes farther away and
changes the radius setup. Evidence:
`.analysis/player-controller-next/{respawn-bounds-publication-fields,respawn-bounds-window-comparison}.log`.

### Select the countdown step before subtracting

Select the frame step once per countdown, rounding the scaled branch to
single precision before subtracting. This removes the two extra double-one
memory fields. Keep the radius cursor in a separate local slot from the
motion and timer cursor. Together these changes bring the cold owner from
2,884 to 2,888 bytes and reduce the positioned comparison from 1,876 to
1,059 differences. All 102 field roles pair, 71 at native positions. Four
of the five table destinations match; mode 3 starts at `+0x4DE` instead of
`+0x4CA`. The state-0 radius window still matches in place.

The main gain is after the countdowns: the masked residual drops from
1,669 to 936, with 852 recovered positions and 119 new differences. The
native region pass keeps an x87 `1.0` live through the loop join and into
the status countdown. VC9 still rematerializes it in each countdown and
folds the scaled multiply. The separate radius cursor now has the native
frame slot, but the candidate reads it twice. Binding the radius once
moves the remainder of the function and gives a worse comparison. The
death-drop tiers are still emitted before the spawn loop, unlike native.
After `+0x946` only 31 positioned differences remain. The advance timers
round through `+0x14` instead of `+0x18`; the auxiliary timer also loads
the addends in reverse. The final tracking clear uses an immediate zero
instead of DL and moves the last call and return one byte later.
Evidence: `.analysis/player-controller-next/{countdown-live-unit-goal60-native.txt,countdown-radius-delta-goal60.log,countdown-radius-tail-goal60.log,countdown-radius-canonical-goal60-fields.log,countdown-precision-and-radius-goal60-followup.log}`.

All 27 affected exact units passed cold replay in 18 contexts. The actor
instruction dispatcher still has the same six differences after strict
replay of all 770 fields. Making the major drop stores volatile leaves
1,061 positioned differences, and splitting the three-unit threshold from
the lives test ties the 1,059-difference baseline. Neither changes the tier
layout enough to adopt. Evidence:
`.analysis/player-controller-next/{countdown-radius-consumers-goal60,relink-tiers-after-controller-replay-goal62}.log`
and `.analysis/actor-last/controller-countdown-consumer-goal64.json`.

Separating the auxiliary advance and qualifying either slow-path operand
restores `FLD [ECX]; FADD [ESI+0x960]` and recovers seven bytes at
`+0xA07..+0xA0D`. The rounding slot remains `esp+0x14`, not `esp+0x18`.
The retained variant also reverses the X addends in both full-size maximum
calculations. Their memory `FADD` operands at `+0x86D` and `+0x909` are the
only two new mismatches; the field sites and switch cells do not move.
Both warm variants leave 1,054 positioned differences with all 102 roles.
A shared rounding slot instead grows the owner to 2,904 bytes. A named
inactive flag leaves the last tracking store unchanged.
Evidence: `.analysis/player-controller-next/{advance-and-disabled-tracking-goal61-current-fields,controller-aux-variant-byte-audit-goal84}.log`.

Selecting the decrement into a float instead of a double grows the owner
to 2,904 bytes, regardless of the frame argument type. Constructing the
float step also changes eight bytes in the previously matching radius
window. All three forms lose both double-one fields used by the advance
timers, leaving only 100 of 102 native roles. Keep the double selection.
Evidence: `.analysis/player-controller-next/countdown-step-storage-goal67-fields.log`.

### Construct the two extent-based maximum bounds

Returning a directly constructed `BoundsVector` for `otherMaximum` and
`fullMaximum` reduces the cold controller to 980 positioned and 857 masked
differences, from 1,059 and 936. Keep the extent before the position in the
helper's formal parameters. The 2,888-byte body still pairs all 102 fields,
71 at native sites, and preserves the state-0 radius window and the same
four native switch destinations.

The comparison recovers 74 bytes in the bounds and seven in the auxiliary
advance. The latter no longer needs a separate timer helper or a volatile
fraction read. The two new differences are the X `FADD` operands at `+0x86D`
and `+0x909`; swapping the source addends does not change the emitted
operands. The scaled maximum's X result still uses `esp+0x18` rather than
`esp+0x1C`, and the advance rounds through `esp+0x14` rather than `esp+0x18`.
All 29 affected exact units passed across 20 cold contexts. The actor
dispatcher still has six differences after replaying all 770 fields.
Evidence: `.analysis/player-controller-next/{ordered-extent-affected-goal108,ordered-extent-affected-goal108.cold-roles,ordered-extent-countdown-join-goal108}.log`.

In mode 2, the full 101-byte drop loop and emitter-reset tail match at
shift `+0xA0` after replaying seven fields and checking the loop edge. The
145-byte respawn tail at shift `+0x14` differs only in six register bytes
for the saved-position copy. The continue and game-over calls appear in
opposite order. Moving the lower tiers ahead of the loop leaves 24 extra
bytes after counting their duplicated stores and shorter edges. The upper
tier edges add four more bytes, and the two shorter menu/respawn branches
recover eight, leaving the 20-byte shift. Keep the drop loop itself and
work on the tier and menu edges. Evidence:
`.analysis/player-controller-next/{mode-two-call-offsets,mode-two-spawn-shift,mode-two-respawn-tail}-goal116.log`,
`controller-menu-tier-size-budget-goal118.log`. Making game-over the
fallthrough restores the native call order and branch sense, but keeps the
short branch and the same 980 positioned differences. An early continue
exit leaves the whole body unchanged. Keep these as controls until the tier
placement also changes. Evidence:
`.analysis/player-controller-next/mode-two-menu-byte-audit-goal120.log`.

Mode 3's 33-byte arm fits unchanged at shift `+0x14`: both clear calls and
both exit branches match after rebasing to the native window. The 20-byte
delay is already present at the arm's entry. Work on the preceding mode-2
layout and the following region loop, not the mode-3 source. The ten-byte
gain before the polar call is fully explained by the missing `FLD1`/pop
pair, an EBX loop count in place of the stack count, and two immediate
flag tests in place of a shared EAX mask. Native keeps the live region
count at `esp+0x14` while using `esp+0x18` for countdown rounding; the
candidate has the count in EBX and rounds through `esp+0x14`. In native
code EBX is the region's `ComposeSecondaryMotion` receiver; the current
composer and caller use ESI instead. Recheck the receiver and both slots
together before changing the advance helper. The region and status
conversions are twelve and two bytes late, respectively. Native retains
`1.0` across inactive records, but pops it on the active edge and recreates
it in both countdown paths. The region slow path multiplies and rounds the
scale before subtracting, leaving `1.0` live at the loop join; the status
slow path consumes it with `FMULP`. The current link folds both multiplies
and stages the rounded fraction separately before storing the timer field.
Adding the real rotate and normal-COFF quantizer from the
[verified motion objects](SECONDARY_ACTOR_STATE.md#motion-compositions-nested-quantization-receiver)
restores EBX at both ends of the composer call, but grows the controller to
2,904 bytes. Using the LTCG quantizer instead makes the composer take a
stack argument and emits 2,860 controller bytes. Both pair all 102 roles
and disturb the radius window. Retaining the actor caller alone leaves
unresolved script and manager dependencies. Keep the 2,888-byte baseline.
Evidence: `.analysis/player-controller-next/{mode-three-window-replay-goal110,region-entry-width-budget-goal110,controller-rounding-stack-flow-goal111,motion-callee-provider-fields-goal120,real-position-caller-goal110}.log`.

The current emitter-reset object leaves all 2,888 controller bytes
unchanged after field replay. Putting the lower power tiers between the
menu exits in source still emits them before the drop loop; the separate
labels produce a shorter 2,856-byte control, not the native trace.

Binding the radius once removes the duplicate pointer load and scratch
spill. At shift `+0xA`, its 20-byte post-composer block differs only in the
order of the initial independent `FLD` and `MOV`, then rejoins 12 bytes
sooner than the maintained link. The full owner is 2,876 bytes and the
positioned comparison is worse. Reusing a mutable step for region and
status countdowns recovers another `FLD1`, but together with the radius
change produces 2,892 bytes and still displaces the tail. Keep the
maintained countdown and use the single-read radius as a local control.
Evidence: `.analysis/player-controller-next/{lower-tier-emitted-edges-goal169,region-cursor-receiver-width-audit-goal171,current-emitter-and-single-radius-audit-goal172,region-radius-and-status-mix-goal172}.log`.

The movement transition patch leaves the controller byte-identical to its
previous build in `SecondaryPlayerMovementFromController` after all 102
fields are replayed. That context already emitted a 2,876-byte controller
with a different radius block. Keep the 2,888-byte `SecondaryPlayerControllerBacklog`
context for controller experiments. Evidence:
`.analysis/player-controller-next/current-movement-controller-equivalence-goal197.log`.

Replacing both current support objects in `SecondaryPlayerControllerBacklog`
retains the 2,888-byte body, all 102 fields and 980 positioned differences.
An observed remaining count puts the count on the stack, but gives EBX to
the `0x74` stride. Testing the result of the decrement directly removes the
separate `TEST`; VC9 still reloads the count and neither variant keeps the
whole region layout. Keep the native count, stride and motion receiver in
view together. Evidence:
`.analysis/player-controller-next/{region-count-and-radius-homes-goal216,region-count-and-radius-home-audit-goal216}.log`.

Copying the respawn position directly before clearing X still misses the
six register bytes in the shifted respawn block. It does recover the
`otherMaximum.x` operands at `+0x867` and `+0x86D`, but changes seven
matching bytes in the state-timer advance at `+0x99F..+0x9A5`. Qualifying
an auxiliary advance operand or reversing the extent's X addends gives
identical code with that copy. Keep the existing snapshot and bounds
helper. Evidence:
`.analysis/player-controller-next/{respawn-copy-and-extent-homes-goal217,respawn-extent-byte-audit-goal217}.log`.

### Retained player-value decrement (2026-12-14)

The independent 433D10 entry subtracts 10,000,000 from the shared player
value at 4A56F0 and clamps against the separate lower limit at 4A5768.
The already matched 424640 add routine uses the neighboring upper limit
at 4A576C. The whole 32-byte COFF contribution and four DIR32 relocations
replay exactly. The lower-limit symbol describes this observed operation;
the original global declaration and nominal function name remain unknown.
Evidence: `.analysis/gpt-web-20261214e/value-strict.json`.
