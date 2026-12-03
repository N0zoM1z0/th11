# TH11 reconstruction handoff — 2026-12-04

Reconstruction is incomplete. Canonical totals come from [PROGRESS](PROGRESS.md).
Native product closure, broad runtime comparisons and portability remain later work.

## Current checkpoint

Two startup input owners are exact: the legacy joystick probe `4571A0`
(105 bytes, six fields) and keyboard pressed-bit reset `458170` (75 bytes,
four fields). [Review](INPUT_POLLING.md#legacy-joystick-initialization).
The shutdown chain drain `456F30` (106 bytes) and its caller, the chain
owner destructor `4451B0` (127 bytes), are also exact. Both unwind paths
use the separately exact 12-byte sentinel destructor `456B20`.
[Review](CALLBACK_CHAIN.md#runtime-chain-owner-destructor).

Three [dialogue animation helpers](SECONDARY_DIALOGUE.md#exact-child-and-sprite-helpers)
remain exact in one smaller cold context. The aligned `AnimationDistanceRoot`
trial matches 31 bytes on its own but changes codegen in other exact owners;
[the trial was not adopted](ANIMATION_PROJECTED_QUAD.md#compiler-investigations-and-remaining-work).
The player state reset `42FEC0` matches the 304-byte extent and all ten field
identities; its HUD setup still differs by 17 bytes after rebinding. The
[ending text processor](ENDING_SEQUENCE.md#complete-message-processor-replacement-and-async-loading)
`40F4A0` is exact: all 1,648 bytes and 91 fields, including its eighteen-cell
switch table. All eight units in the shared cold context passed.

The replay record destructor `435C50` is exact: all 429 bytes and 38 address
fields match, including its owner-named EH address.
[Review](REPLAY_RECORD_LIFECYCLE.md#record-destructor-435c50).

Both secondary player deletion entries `430250`/`430270` and both player
script override entries `430DE0`/`430E20` are exact. The in-place VM script
switch `44AE60` has complete source (280/289 bytes, all four fields). Its
caller `456770` matches all 36 bytes with the corrected target. All seven
affected exact units passed in six cold contexts:
`.analysis/secondary-animation-script-switch-affected-cold-20261204.log`.
[Deletion](SECONDARY_PLAYER_INITIALIZATION.md#exact-controller-deletion-entries) ·
[Script switch](ANIMATION_VM_FACTORY.md#in-place-script-switch).

The pause slow-rate reader `42BA50`, game-over close `42E650`, and pause
session scalar deleting entry `42BEF0` are exact. Eight nearby time, ASCII
and player movement helpers also match. The pause update dispatcher `42BF30`
is now bounded through both owned tables (175 bytes); the 171-byte candidate
still uses EDI instead of the native EAX-to-EBX receiver.
[Review](PAUSE_SESSION.md#update-dispatcher-and-callback-frontier).

The runtime defaults reset at `42B9F0` is exact (41 bytes and five fields).
Separate flag assignments recover the native combined load/OR/store.
[Review](RUNTIME_APPLICATION.md#standalone-runtime-defaults-reset).

The runtime helper block now includes exact texture lookup `42B650`,
stage-selection restore `42B660`, cross product `42B680`, critical-section
exit/acquire `42B700`/`42B730`, six input-option reads, the windowed flag
getter `42B7A0`, and scene-selection reset `42B7D0`. Calculating the depth
byte offset separately fixes the final SIB byte in both lock helpers.
[Lock review](RESOURCE_FILES.md#independent-bindings-and-cold-proof) ·
[Option reads](INPUT_POLLING.md#standalone-input-option-readers).

The standalone full-screen camera default setter at `42AE10` is exact:
705 bytes and 62 fields. Unlike runtime camera startup, it never consults
viewport configuration flags. [Review](RENDER_CAMERA.md#standalone-full-screen-camera-defaults).

The standalone front helpers at `428FC0`, `428FE0`, and `428FF0` are exact:
ASCII chain suspension, runtime mode store, and option-bit read. All three
passed one cold context. [Review](FRONT.md#exact-standalone-runtime-helpers).

Replay playback construction `435EF0` (198 bytes) and deletion `435FC0`
(18 bytes) are exact with the replay-save page in the linked contexts.
[Review and replay](REPLAY_RECORD_LIFECYCLE.md#factories).

Eight standalone menu helpers are exact, including event 2, child lookup,
preview document release, and the clear-count reader. All eight passed one
cold build. The title scalar deleting entry `439990` is also exact.
[Menu helpers](MENU_CONTROLLER.md#exact-standalone-menu-helpers) ·
[Title deletion](TITLE_MENU_LIFECYCLE.md#exact-scalar-deleting-destructor).

Replay-save update `43FFA0` now has complete source and all five switch cells.
The cold candidate is 1,392/1,408 bytes with all 77 fields and 41 calls, but
remains non-exact. The draw partner `440520` is now complete too: 951/964
bytes, 50 fields and eight calls, still non-exact.
[Update](MENU_CONTROLLER.md#complete-replay-save-page-update) ·
[Draw](MENU_CONTROLLER.md#complete-replay-save-page-draw).

The laser manager's standalone append `4248C0`, remove `4248E0`, constructor
`424940`, and scalar deleting destructor `424BD0` are exact. All four passed
one scoped cold build. The adjacent 16-byte line-request copy `4248B0` also
matches in its own small context. [Review](LASER.md#manager).

Infinite-laser radius clearing `427C00` now has complete source. The native
owner is 1,644 bytes including the split-run path after the main return.
The cold candidate is 1,629 bytes with 49/50 fields. It retains a separate
protected exit, but its aligned frame is `344h` instead of `32Ch`. [Review](LASER.md#complete-infinite-radius-clearing-and-splitting-source).

The pause draw `42C150` and name editor `42BFE0` now have complete source.
The draw is 1,177/1,193 bytes with all 70 fields and the native selector map;
the editor is 344/360 bytes. Both remain non-exact.
[Review](PAUSE_SESSION.md#complete-draw-owners).

Default font constructor `4433D0` (111 bytes), destructor `443440` (56 bytes),
and temporary-font draw `443D20` (222 bytes) are exact in one cold build.
The standalone destructor uses ESI even though the wrapper inlines it.
The VC9 string family now includes exact counted assignments `444AA0`/`444C30`
and `erase` `444D10`. Normal COFF closes both assignments; the linked VC9
build closes `erase`, the public-ABI string destructor, and the traits helpers.
The font face setter `443480`, handle creation `4434B0`, and release `443500`
are exact as well; all eleven affected font units passed cold replay.
[Font](OUTLINED_TEXT.md#exact-temporary-font-constructor-and-drawing-wrapper) ·
[String helpers](OUTLINED_TEXT.md#exact-vc9-string-helpers-emitted-by-the-font-tu).
The GDI workspace initializer `443520` (48 bytes) and release entry `443550`
(five bytes) also passed one scoped cold build.
[Review and replay](TEXT_RESOURCES.md#exact-workspace-initializer-and-release-entry).

High-score name entry `43F6B0` now has complete source over its 1,440-byte
extent, including four switch cells. The candidate is 1,372 bytes with the
native stack receiver and four-byte frame, but remains non-exact.
The matching draw `43FC50` now has complete source too: 806/844 bytes, all
six calls, 39/40 fields. VC9 still keeps the fade shade in EBP instead of
the native four-byte slot. Neither menu owner is exact.
[Update](MENU_CONTROLLER.md#complete-high-score-name-entry-update-2026-12-04) ·
[Draw](MENU_CONTROLLER.md#complete-high-score-name-entry-draw-2026-12-04).

Replay selection's loader `43DC50` (301 bytes) and worker entry `43DD80`
(eight bytes) are exact. Counting numbered files from 1 restores the native
loop; both owners passed one cold replay with the actual replay factory.
The parent page `43DD90` now has complete source, including six owned switch
cells: 1,352/1,372 bytes, 80 fields, still non-exact. Its draw partner `43E2F0`
now has complete source too: 1,202/1,183 bytes, 51 fields and the native EDI
receiver. The promoted slow-rate vararg still makes VC9 align the stack.
[Loader](MENU_CONTROLLER.md#exact-replay-selection-loader-and-worker-entry-2026-12-04) ·
[Page update](MENU_CONTROLLER.md#complete-replay-selection-page-update-2026-12-04) ·
[Page draw](MENU_CONTROLLER.md#complete-replay-selection-draw-2026-12-04).

Debug-session factory `40D570` (68 bytes), deleting entries `40D5C0`/`40D5E0`
(18 bytes each), registration `40D250` (195 bytes) and update callback
`40DDD0` (five bytes) are exact.
The factory's 155-byte constructor uses the real thread and VM members;
46 bytes still differ in the selection-store schedule. The affected factory,
registration, callback, destructor and filename cleanup passed scoped replay.
[Review and replay](SECONDARY_DEBUG_LIFECYCLE.md#exact-debug-session-factory-0x40d570-68-bytes).

Startup dialog `447910` is exact: 416 bytes and 22 fields, including the
four radio-mode switch cells. WinMain passes this callback to dialog 203;
its isolated proof retains the native double EndDialog path.
[Proof and replay](RUNTIME_APPLICATION.md#exact-startup-dialog-callback).

Raw input polling `457DC0` (825 bytes/eight fields) and indexed polling
`457A50` (867 bytes/ten fields) are exact. Neither maps F10; the original
888-byte poller still does. Computing the byte offset before initializing the
mask and forming the state address restores the indexed prologue. All three
passed one cold object replay. The adjacent publisher `457A30` is now exact
as well (27 bytes, two fields); `/GL` recovers ECX slot and ESI mask from an
ordinary dynamic caller. [Proof and controls](INPUT_POLLING.md#additional-input-polling-owners).

The missed menu intro page `439F30` is exact: 356 bytes and twenty fields,
including its five-entry switch table. An unsigned range guard restores the
native ESI save and exit layout. [Proof and replay](MENU_PRIMARY.md#exact-preceding-intro-page).

The angular converter `418D20` is exact: 1,220 bytes, 60 fields and four
switch tables. Reusing one float for both the angular comparison and the
collision-size snapshots restores all three native stack slots. The radial
converter and VM event 3 also passed the same cold build.
[Proof and replay](SECONDARY_HOST_BULLET_EFFECTS.md#exact-angular-conversion-through-one-float-workspace-2026-12-04).

The leaderboard factory `437800` is exact: 96 bytes, five fields, no source
change. The linked Oracle now resolves its owner-named EH address. The factory
calls the constructor through the native EBX receiver; the constructor itself
still differs (151/138 bytes). The newly recovered global release at `437860`
is also exact: 76 bytes, five fields. Adjacent `4378B0` is a separate 56-byte
release path with no known entry reference.
[Proof and replay](REPLAY_LEADERBOARD.md#exact-leaderboard-release).

The interpreter's random-angle helper `419BD0` is newly exact over all 63 bytes
and six fields. Its unsigned RNG sample must pass through a float conversion:
an initial double conversion uses a qword correction literal and leaves three
byte differences. Centering uses double `2^-31`/1, followed by a float-rounded
unit and pi-scaled result. Cold strict proof:
`.analysis/secondary-host-random-angle-final-strict-20261203jr.json`.
The new source selects no existing exact consumers.
[Review and compiler control](SECONDARY_PAIR_MATH.md#complete-interpreter-random-angle-helper-2026-12-03).

Infinite-laser rectangle clearing/splitting `427730` now has complete source in
`LaserInfiniteRectangleClearing.cpp`: 1,212/1,226 bytes, all 26 fields resolved,
1,000 differences. A common return restores the single GS exit and native
`340h` frame. Native uses EDI owner/EBP samples/stack hits; source uses EBP
owner/EBX samples/EDI hits and delays register saves past protection. Vector
slots and the shared drop point/kind convention remain. Leading removal sets
current length to zero; later retained runs become line fragments, including
single samples. Position, state and clearing stay unchanged. Cold comparison
and strict rejection use `laser-infinite-rectangle-final-20261203jm`.
New source/header/probe select no existing exact consumers.
[Full review and packet fields](LASER.md#complete-infinite-rectangle-clearing-and-splitting-source-2026-12-03).

The pair tween still emits 673 bytes/four fields/360 differences. Result-vector
snapshots and timer helpers do not improve it. Screen-effect mode 8 still emits
362/361 bytes, 14 fields and 244 differing positions from one extra ADD and the
shifted tail. Signed/unsigned helpers, widened wrapping sums and reversed prefix
operands retain or worsen it; keep those controls closed.
[Pair controls](SECONDARY_PAIR_MATH.md#complete-interpolation-source),
[screen-effect controls](SCREEN_EFFECT_CALLBACKS.md).

## Concrete next codegen work

Joystick merge `457270` is 816/812 bytes with all 32 fields and 247 of 269
native instructions aligned. A shared axis workspace restores ESI mask and
EDI retry registers. WinMM scheduling, skip load width and preserving the
Acquire result across the trace call remain open.
[Compiler controls](INPUT_POLLING.md#remaining-exact-work).

Prioritize large complete owners. Scene cleanup `41FE10` reproduces the full
1,203-byte layout and all 120 fields, with nine differences at one positioned-VM
call. An explicit output buffer fixes argument order but not the register or
later block differences; keep that control private. Ending text processor
`40F4A0` has 1,648 bytes, 91 fields and 21 differences. Capturing the line ID
and color restores the wait-case registers; the remaining differences are in
text lookup and formatting. [Scene cleanup](RUNTIME_GAME_CLEANUP.md) · [Ending processor](ENDING_SEQUENCE.md).
Session initialization `4298C0` is now 738 bytes, 40 fields and 14 differences:
all eight draw registrations match, leaving only the update context-store
position. [Session diagnostic](RUNTIME_APPLICATION.md#complete-session-callback-registration).

Laser/player collision `432070` is now 637/639 bytes, seven fields and 147
differences. Independent tail forwarding restores its aligned 52-byte frame;
distinct scale outputs and inner bounds recover native vector lifetimes.
The remaining early relative-Y load is shared with pure overlap `4322F0`
(555 bytes/five fields/27 differences, rotation offsets 95..127). The actual
transition takes EDI instead of native EAX, leaving the collision's player in
EDI instead of ESI and omitting `MOV EAX,ESI`. A transition tail root does not
change it. Both exact Update consumers passed two related cold contexts in
35 seconds. Resolve the actual transition's input convention and shared x87
rotation scheduling next.
[Collision evidence](LASER.md#restored-collision-boundary-and-shared-vector-lifetimes-2026-12-03).

| Other complete frontier | Current gap / next action | Evidence |
| --- | --- | --- |
| Projectile spawn `433F90` | 843/853 bytes, 26 fields, 818 differences; descriptor word reused as RNG scratch instead of native separate spill. Real frame/fixed/scene contexts do not fix it. | [SECONDARY_PATTERN](SECONDARY_PATTERN.md#complete-spawn-primary-frontier-2026-12-02) |
| Line radius `4267E0` | 1,574/1,540 bytes, 40 fields, 1,393 differences; frame eight bytes too large, protected exit and callee registers. | [LASER](LASER.md#complete-line-radius-clearing-and-splitting-source-2026-12-02) |
| Line rectangle `426230` | 1,438/1,443 bytes, 27 fields, 1,359 differences; scalar groups and protected exit remain. | [LASER](LASER.md#complete-line-rectangle-clearing-and-splitting-source-2026-12-02) |
| Drop allocator `424230` and clearing | Allocator 851 bytes/22 fields/429 differences; line/infinite clearing retain 13/17 differences. Argument permutations and search-shape controls are closed. | [SECONDARY_PLAYER_CONTROLLER](SECONDARY_PLAYER_CONTROLLER.md#drop-search-and-argument-order-controls-2026-12-02) |
| Integer global reader `416EE0` | 1,188/1,204 bytes, 134 fields, 645 differences; world-X arm merges through ECX. Float reader remains exact. | [SECONDARY_GLOBALS](SECONDARY_GLOBALS.md) |
| Arc collision `418050` | Complete 284 bytes/12 fields/six Y-add operand differences; scalar/reference/returned-vector controls are closed. | [Circular sampling](SECONDARY_HOST_BULLET_EFFECTS.md#complete-circular-sampling-and-oriented-collision-source) |
| Leaderboard constructor `437740` | 151/138 bytes; compare the loop quotient and the location of the loop test in the now-exact factory context. | [REPLAY_LEADERBOARD](REPLAY_LEADERBOARD.md#scoped-leaderboard-producer-follow-up-2026-11-12) |
| Scene-owner release `429830` | 139/141 bytes, 16 fields, 118 differences; EBX save/restore delayed to ending block. Ordinary delete/profile/real-context controls are closed. | [RUNTIME_APPLICATION](RUNTIME_APPLICATION.md#complete-scene-owner-release-source-2026-12-02) |

Dialogue, replay recording, ending and game cleanup frontiers remain in their
subsystem notes. Preserve ordered rejection and positive growth predicates;
Ghidra's inverted/positive geometric comparisons can mishandle unordered values.
Keep the two VM binders and spawn/command sound fields distinct.

## Recent exact evidence

Frame-rate display `419EA0`/168 bytes/ten fields and timing registration/factory/
adapter `419C30`/86, `419CF0`/90, `419F50`/7 are exact in their isolated families.
[Proofs](RUNTIME_PRESENT.md#complete-frame-rate-display-2026-12-03).
Geometry distance/point angle/velocity angle/absolute `419700`/52,
`419750`/31, `419770`/32, `4199E0`/26 are exact; independent tail callers retain
native alignment. The actual global-reader distance/velocity helpers also match
52/32 after aligning their consumed float locals; its sole exact consumer passed.
[Geometry](SECONDARY_PAIR_MATH.md#four-complete-aligned-geometry-leaves-2026-12-03),
[reader context](SECONDARY_GLOBALS.md).
Progress setter `419790`/16 and arc damage `417EF0`/348 remain exact; all prior
proofs and affected-replay receipts stay in their linked subsystem notes.

## Resume

Read [AGENTS](../AGENTS.md), [RE_WORKFLOW](RE_WORKFLOW.md), [ORACLES](ORACLES.md)
and [SHARED_TOOLS](SHARED_TOOLS.md). Inspect status/diff and verify target and
compiler once. Only ignored original Japanese TH11 v1.00a `resources/th11.exe`
is allowed, SHA-256
`2978b17f6184d100d249d4311348dd30c5c32ec75c014b667a525b797d3d8813`.
Use `scripts/repo-python`, direct `scripts/ghidra.py` and VC9 RTM21022. Serialize
compiler/Wine and Ghidra jobs; retain one CPU, nice 10, one analysis worker and
768 MiB Java heap. Preserve private targets, game-specific prefixes, analyzer
DBs, useful evidence and dirty work. Consult [ARTIFACTS](ARTIFACTS.md) before
using an old cache path. Cold-replay only changed exact units and actual shared
input consumers, update tracking/generated progress, check the diff and commit
with `gpt-6.1-sol: `; public pushes are authorized.
