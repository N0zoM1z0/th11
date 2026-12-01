# TH11 reconstruction handoff — 2026-12-01

## Start here

Work only against the original Japanese TH11 1.00a (`resources/th11.exe`,
SHA-256 `2978b17f6184d100d249d4311348dd30c5c32ec75c014b667a525b797d3d8813`).
The code-generation target is VC9 RTM build 21022. Keep `/GL` for established
LTCG owners and write natural C/C++ only: no inline assembly, padding, byte
stubs or cropped extents. Use the repository shell, `scripts/repo-python` and
direct Ghidra through `scripts/ghidra.py`. Use the commit prefix your operator
gives you (`gpt-6.1-sol:`).

Generated totals are in [PROGRESS](PROGRESS.md). Every committed source change
passed cold replay of its affected exact units. Three older claims stay
withdrawn: `secondary-actor-instruction-adapter` (last checked at 13 bytes
instead of 11), `draw-fan-animation-vm` and `animation-distance-root`.
`reset-animation-vm` is restored to 303 bytes after explicitly resetting all
nine tween durations in `AnimationVm.cpp`. Only its known source consumers
need replay; shared headers and the established `/GL` profile are unchanged.

## Roadmap: breadth first, large owners later

The operator wants the small independent functions done first, so that
sources, types, contexts and callees exist broadly before the large owners.

1. **Functions with no source** in game code (0x401000..0x45FFFF). Work in
   groups of neighbouring functions; neighbours share a TU, so one group gets
   one source file and one small linked context. The `.rdata` tags
   `.\src\game\<file>.cpp:<line> <Type>` name the TUs and classes in link
   order (KNOWLEDGE_BASE, "The target names its source files and classes").
   The inventory misses unreferenced functions: 336 gaps with code are in
   `.analysis/claude-ledger-gaps.txt`.
2. **Near-exact sweep of existing sources**: give source-present functions
   without a unit a frontier unit in the smallest context that compiles them,
   compare once, and keep the ones that differ by a few bytes.
3. **Framework gaps found on the way**: missing callees that force data
   anchors, types still modeled as casts. Batch shared-header changes; each
   needs a wide replay.
4. **Later, large owners** (table below).

## Fast loop

A compile takes about 1 s; a small linked context about 5-15 s. Every Wine
launch is serialized by the shared Factory lock, so parallel jobs do not help.

1. Disassemble the target: `scripts/repo-python .analysis/claude-dis.py ADDR [ADDR...]`
   (ledger names inline); `.analysis/claude-xrefs.py` for references.
2. Write the source and a small probe in `probes/` whose exported entry calls
   the new functions and calls every shared callee with generic arguments
   (otherwise LTCG specializes their arguments). Link the real bodies of
   callees whose private convention matters (`ChainRegistration.cpp`,
   `ChainRemove.cpp`, `StageTimer.cpp`, `AnimationDocument.cpp` +
   `LogBuffer.cpp` + `probes/animation-document-load-context.cpp`, ...).
3. Append the units to `config/match-units.toml` with `frontier = true`,
   build one of them (`scripts/build-match-unit.py --unit NAME`) and compare:
   `scripts/repo-python .analysis/claude-symbol-diff.py BUILD_DIR SYMBOL ADDR SIZE --diff`.
4. For a match: review the extent (`.analysis/claude-extent-review.py
   ADDR:SIZE`), add missing ledger rows (`.analysis/claude-add-ledger-rows.py`),
   draft the field list (`.analysis/claude-draft-linkages.py UNIT`; a `?`
   inside `g_MainRuntime` at 0x4C3280 becomes that symbol with an addend),
   remove `frontier`, and register it with `.analysis/claude-add-coff-exact.py
   SPEC.json` (strict compare plus ledger rows).
5. `scripts/validate-tracking.py`, `scripts/replay-exact-units.py --source FILE`
   (or `--file PATH` after touching a shared file), `scripts/progress.py`,
   `git diff --check`, commit.

The `.analysis/claude-*.py` helpers are private and untracked; keep them.
`src/Item.cpp`, `src/Bullet.cpp`, `src/Hint.cpp` and `src/PauseSession.cpp`
are templates for manager lifetimes (KNOWLEDGE_BASE, "Manager lifetimes share
one template").

## Recent work (2026-11-28)

2026-11-30: front.cpp now has five exact runtime functions (444 bytes):
initialization, update, draw and both chain adapters. The separate
`src/FrontRuntime.cpp` family uses the real chain, thread-stop and VM factory
producers; only its five units need replay for edits to that source.
See [FRONT](FRONT.md) for the reviewed layout and fields.
The separate `FrontLifetime.cpp` family adds the complete 465-byte destructor
and 28-byte singleton deletion, using `/EHsc` and real member lifetimes.
Creation is now 117-byte exact: compile the ThreadInfLifecycle callee with
`/Ob2` while retaining `/Ob1` on FrontLifetime. All three lifetime units pass
in this context. Raising the caller itself to `/Ob2` had given only 70 bytes.
The neighbouring runtime render-target callbacks at 0x429220/0x4292B0 are
also exact (141 bytes each) in their own `RuntimeRenderTargets.cpp` family,
now joined by the 315-byte initial draw callback, 90-byte backbuffer restore
and 33-byte camera-offset reset. An address-taken callback producer preserves
the initial draw's ECX entry. See [RUNTIME_RENDER_TARGETS](RUNTIME_RENDER_TARGETS.md).
The 169-byte update callback at 0x429030 is now exact in `RuntimeUpdate.cpp`.
Its real scene-transition callee at 0x42B0E0 is also exact across the corrected
739-byte extent, including both jump tables and the byte selector. The bounded
selector decoder keeps literal-byte comparison intact; Oracle/EH controls and
the two-function cold family pass. The selection-table root at 0x4A3828 uses
g_RuntimeStageSelections; existing g_MenuStageSelections denotes record index 7.
See [RUNTIME_UPDATE](RUNTIME_UPDATE.md).
DirectInput initialization 0x447AB0, interface release 0x42B7F0, the two
enumeration callbacks and both availability-refresh entries are exact in
`RuntimeInputInitialization.cpp`. Moving the process-instance local before
the option guard restores the initializer's only scheduling difference. All
nine units cold-replay together, including raw pointer read/clear/address
helpers at 0x447DB0/0x447DC0/0x447DD0; shared input headers are unchanged. See
[RUNTIME_INPUT_INITIALIZATION](RUNTIME_INPUT_INITIALIZATION.md).
The presentation helper 0x4465D0 (119 bytes) and frame-timing update 0x419D90
(257) are exact in `RuntimePresent.cpp`. Keep their ordinary probe in `/GL`:
a normal-COFF caller changes stack alignment and tail-call decisions. The
real frame clock is linked; only these two new units need cold replay. See
[RUNTIME_PRESENT](RUNTIME_PRESENT.md).
The neighbouring adaptive presentation owner 0x4461F0 is exact across all
554 bytes in `RuntimeFramePacing.cpp`, together with system power-setting
save/restore and timing-only settlement (100/62/31 bytes). Explicit if/else
clamping fixes its last two register differences; ternary and max forms do
not. The four units share one small cold context with real clock/timing bodies.
See [RUNTIME_FRAME_PACING](RUNTIME_FRAME_PACING.md).
Six former inventory gaps are exact in `RuntimeDeviceControl.cpp` (252 bytes):
depth-write enable/disable, generic render-state forwarding, the embedded
worker-stop wrapper and twelve-section initialization/deletion. Conditional
change blocks followed by return zero recover both depth helpers' native
layout. See [RUNTIME_DEVICE_CONTROL](RUNTIME_DEVICE_CONTROL.md).
The adjacent three-VM prompt entries are also exact in `RuntimePrompts.cpp`
(148/93/148/92 bytes). Real factory/event/position/lookup bodies recover their
private interfaces. Both creation entries need complete bodies rather than
a shared inline helper. See [RUNTIME_PROMPTS](RUNTIME_PROMPTS.md).
`RuntimeConfiguration.cpp` adds the complete 542-byte `th11.cfg` loader at
0x429EB0, exact on its first build with real settings/file/log callees. It
reuses the existing 60-byte settings view without changing shared inputs.
See [RUNTIME_CONFIGURATION](RUNTIME_CONFIGURATION.md).
`RuntimeGameLifetime.cpp` adds exact game creation/deletion, loader startup
and its jump entry (99/38/134/5 bytes). Construction initializes +0x24 settings
before zeroing the 0x78-byte game; scene cleanup clears g_Game. See
[RUNTIME_GAME_LIFETIME](RUNTIME_GAME_LIFETIME.md).
`RuntimeGameSceneInitialization.cpp` now supplies the complete1292-byte
initializer at41F8F0. Inlining its real double setters recovers the aligned
frame; a same-probe direct-store control loses it. Both15-byte setters are
exact. Separating initial/rounded calculations from their stores reduces the
initializer to 75 strict byte differences across 122 fields. Only the EAX/ECX
difficulty/statistics allocation remains; getter/global/expanded-address forms
do not resolve it. Retain the inline setters and value locals. See
[RUNTIME_GAME_SCENE_INITIALIZATION](RUNTIME_GAME_SCENE_INITIALIZATION.md).
`RuntimeReplaySceneRestore.cpp` adds the complete exact 297-byte callee at
0x436F30. Game-state container accesses, a pointer-based RNG-counter reset and
the mode field at MainRuntime+0x564 recover all native reload/store positions.
The new callee has its own small cold context; initializer remains at 75
differences in its existing context. See
[RUNTIME_REPLAY_SCENE_RESTORE](RUNTIME_REPLAY_SCENE_RESTORE.md).
`RuntimeGameHelpers.cpp` adds five exact neighbouring helpers (187 bytes):
three renderer-counter reset entries, two-word clock advancement and shared
filename replacement. The chain callback needs an address-taking producer
to retain ECX. The69-byte local-static position conversion is source-present
but its object/guard MAP identities remain unresolved. See
[RUNTIME_GAME_HELPERS](RUNTIME_GAME_HELPERS.md).
`RuntimeGameRewards.cpp` now has exact life/fragment/power awards (259 bytes,
28 fields). An inline Ascii-document getter restores notification's EBX
receiver, fixing both award callers and the 271-byte HUD score updater.
The four exact units cold-replay in two contexts (26 seconds). Notification
itself remains 672/664: range guard, first-case score-copy/register choices and
an EDX Ascii-root load remain. Retain the inline getter and generic probe.
See [RUNTIME_GAME_REWARDS](RUNTIME_GAME_REWARDS.md) and
[RUNTIME_HUD_SCORE](RUNTIME_HUD_SCORE.md).
`SecondarySpellStageFinish.cpp` is now exact across all 335 bytes/18 fields.
Statistics receiver methods put the table-pointer read after character/shot
and preserve pointer reuse across both completion records, closing the last
13 differences. Retain those methods and the inline Ascii getter in the reward
callee. See [SECONDARY_SPELL_STAGE](SECONDARY_SPELL_STAGE.md).
`RuntimeSpellAccessors.cpp` adds eleven exact inventory gaps (99 bytes),
covering spell/Ascii/replay/GameInf fields in one six-second cold context.
See [RUNTIME_SPELL_ACCESSORS](RUNTIME_SPELL_ACCESSORS.md).
`RuntimeGameStageBonus.cpp` now has all six stage-clear/chain-control helpers
exact (414 bytes). The200-byte start uses the game-state root for stage,
lives and score; this recovers both delayed stores. Its eight fields and the
five existing owners pass one six-unit cold context.
See [RUNTIME_GAME_STAGE_BONUS](RUNTIME_GAME_STAGE_BONUS.md).
`RuntimeHudAccessors.cpp` adds thirteen exact state accessors (242 bytes),
including ten inventory gaps. Stage advancement uses a signed comparison;
collision division caps at899; gauge multiplication wraps before signed
division. The two gauge fields use the existing selection-state root+14.
See [RUNTIME_HUD_ACCESSORS](RUNTIME_HUD_ACCESSORS.md).
`RuntimeGameObjectReset.cpp` adds exact laser release/unlink and master reset
(156 bytes). Release reuses LaserDataInf's virtual slot10 and Unlink; it does
not call manager Remove. Master reset initializes timer50 and clears list
endpoints68/6C. Shared Laser/master headers are unchanged. See
[RUNTIME_GAME_OBJECT_RESET](RUNTIME_GAME_OBJECT_RESET.md).
`RuntimeVmHelpers.cpp` adds ten exact field/event helpers (96 bytes). The
pointer return at41F5E0 uses translation3E8; position3DC fails strict comparison.
Corner-first ordinary parameters retain native EAX VM/ECX index at41F620.
See [RUNTIME_VM_HELPERS](RUNTIME_VM_HELPERS.md).
The 1,203-byte scene cleanup at0x41FE10 now has complete source in
`RuntimeGameCleanup.cpp` (1,201 bytes). Transition block merging, extra delete
pointer copies, player-storage ABI and small register choices remain; real
destructors and VM producers are linked. See [RUNTIME_GAME_CLEANUP](RUNTIME_GAME_CLEANUP.md).
`HintLifetime.cpp` adds exact singleton deletion (28 bytes) and two frontiers:
destruction362 has the first90 instructions aligned after swapping the loop
update order; only tail scheduling differs. Creation is69/73 with save/stack
differences. An owning C++ destructor experiment gives the same differences
and was reverted. The called hint save at0x422650 is now exact. See
[HINT_LIFETIME](HINT_LIFETIME.md).
`RuntimeSurfaceCompositing.cpp` adds the three complete neighbouring draw
callbacks as frontiers (73/73/59 bytes). Each differs in nine bytes because
the VM/renderer pointer loads are reversed. Their real draw and layer callees
are linked; explicit VM locals and a renderer-first helper do not fix it.
See [RUNTIME_SURFACE_COMPOSITING](RUNTIME_SURFACE_COMPOSITING.md).
`AdvanceRuntimeMusicFade` at 0x42B8E0 is now source-present (228/255 bytes).
The formulas and volume-call convention agree; controller/mode addressing and
cached zero differ. Existing fade-method calls do not all inline, including
with `/Ob2` on MusicStream. See [RUNTIME_MUSIC_FADE](RUNTIME_MUSIC_FADE.md).
Front's sound callees are now exact in `RuntimeSoundInitialization.cpp`:
worker shutdown 0x449050 (173 bytes), archive preparation 0x449B30 (226) and
effect initialization 0x44A0A0 (308). The new tail view keeps existing sound
headers unchanged. See [RUNTIME_SOUND_INITIALIZATION](RUNTIME_SOUND_INITIALIZATION.md).
`RuntimeSoundLoading.cpp` adds the device/WAV lifecycle: chunk lookup
0x449660 (71 bytes), loading-thread entry 0x449100 (59), manager startup
0x448FF0 (66) and read-thread startup 0x4494F0 (34) are exact. The file-reading
worker 0x449480 is source-present at 112/107: strength reduction leaves an
extra counter. Cancellation 0x449040 (13) and format-table preloading
0x449B00 (34) are also exact; single-WAV preloading 0x449AD0 is 34/34 with
self/index registers reversed. All six exact functions cold-replay in one context.
Initialization is 793/793 with format-register differences, release is
306/306 with signedness/store scheduling differences, and WAV consumption
is 678/822 with merged failure tails. See [RUNTIME_SOUND_LOADING](RUNTIME_SOUND_LOADING.md).

Screen-effect chain release 0x448F20 (166 bytes) and cleanup callback
0x4489A0 (27) are exact in the small `ScreenEffectRelease` family. Publishing
the callback in auxiliaryCallback preserves the target ECX interface; a direct
call alone changed it to ESI. The four opacity-update callbacks (modes 0/2/4/6)
are also exact in the separate `ScreenEffectUpdates` family. Signed opacity
storage, bitwise OR of GameInf bits and the mode-4 float alpha conversion
recover the native conversions and flow. Shake mode 1 is also exact (265 bytes);
its float multiply/divide/add
rounding stages matter. Mode 8 is source-present at 362/361, with one extra
addition at the third phase boundary. All five update units cold-replay in one
context. All five draw callbacks are now exact (425 bytes) in the separate
`ScreenEffectDrawing` family, using real solid-rectangle/flush bodies. Only
Draw0 resets the viewport; Draw4 masks the old color alpha. The neighbouring
four-color rectangle helper 0x448180 is exact (517 bytes/14 fields) in its own
`ScreenEffectGradient` family. The separate deletion helper remains open. See
[SCREEN_EFFECT_CALLBACKS](SCREEN_EFFECT_CALLBACKS.md) and
[SCREEN_EFFECT_INITIALIZATION](SCREEN_EFFECT_INITIALIZATION.md).

New TUs with exact functions: laser.cpp ([LASER](LASER.md)), item.cpp
([ITEM](ITEM.md)), bullet.cpp ([BULLET](BULLET.md)), hint.cpp
([HINT](HINT.md)), the pause session ([PAUSE_SESSION](PAUSE_SESSION.md)) and
front.cpp's two document helpers (`src/Front.cpp`). Speed work:
`scripts/winpath.py` replaces `winepath`, and redundant per-compile checks were
removed.

`AnimationVmId` now has an empty default constructor (needed by the pause
session constructor). It is an input of about 300 exact units, so any further
edit of `src/AnimationVmId.hpp` needs `--file src/AnimationVmId.hpp`.

`HintPersistence.cpp` now reproduces the complete 2,470-byte save at 0x422650,
including both lookup-success tails and all 200 fields. Captured-next traversal
restores the branch layout; a scoped timestamp block lets the final write reuse
its stack slot and closes the last 46 byte differences. The save and existing
singleton deletion pass two affected cold contexts. The 362-byte destructor's
early restores and 69/73-byte factory gap remain open. See
[HINT_PERSISTENCE](HINT_PERSISTENCE.md).

`HintRuntime.cpp` adds two exact neighbouring inventory gaps (39/20 bytes):
positive remaining-count decrement and selection of the primary/secondary
frame. Their four fields pass one small cold context; existing shared Hint
headers are unchanged. See [HINT_RUNTIME](HINT_RUNTIME.md).

`HintCallbacks.cpp` adds the complete record processor/update body at
0x421300/0x421860 (1,342/1,371 and 654/681 bytes) and exact initialized
callbacks at 0x421B20/0x421B30 (10/6). Two-float tween storage removes the
record alignment and recovers the update body's EDI boundary. Lookup/tween
registers, case scheduling and floating staging remain open. Only the two new
callbacks require cold replay for edits to this file. See
[HINT_CALLBACKS](HINT_CALLBACKS.md).

`HintParsing.cpp` adds five exact parsing/lookup helpers (519 bytes).
Returning the trimmed pointer restores EAX and the splitter; the line reader's
unterminated-path break restores its conditional EDI save. The reverse lookup at0x421BA0 has no observed incoming reference; its
complete35-byte owner is also exact. All five pass one small cold context,
with twelve fields. See
[HINT_PARSING](HINT_PARSING.md).

`HintLoading.cpp` now reproduces the complete 2,002-byte loader at0x421BD0,
including all698 instructions/72 fields. Trim-result assignments and the
second `strchr`'s advancing-cursor argument close Color's last register gap.
The loader and existing60/50-byte record constructor/append pass one affected
three-unit cold context. Only these three units need replay for edits to this
source. See [HINT_LOADING](HINT_LOADING.md). Next Hint gaps are record/update
scheduling in `HintCallbacks.cpp` and constructor/lifetime store/restore order.

Private allocation controls at0x422560 now reach229/229 bytes and67/67
instructions through the real timeline getter (`/Ob2` support TU). Nine fields
replay;32 differences remain in EDI/EBX position and+64/+68 store order.
Shared public `SecondaryDeathEffect.cpp` is unchanged; local-frame/common-root
and reference-parameter controls failed. A manager-member allocator gives
the same229/67 forms and remaining register/store differences. Evidence and
next work are in
[SECONDARY_EMITTER_MOTION](SECONDARY_EMITTER_MOTION.md#complete-death-effect-caller-chain).

`HintTweenHelpers.cpp` adds eight exact inventory gaps (99 bytes/two fields):
string tail wrapper, tween frame/alpha duration reads, duration/mode writes,
pair copies and lazy timer reset. Only their one small eight-unit context
needs replay; shared animation headers are unchanged. Original owner types
remain unknown. See [HINT_TWEEN_HELPERS](HINT_TWEEN_HELPERS.md).

The standalone57-byte `ItemInf::ItemInf` at0x4231E0 is now exact with all five
fields. Its existing inline source emits unchanged in a separate `/Ob0 /GL`
unit with original support profiles; only this new context needs initial
cold replay. The eight older exact item units retain their existing profiles.
See [ITEM](ITEM.md). The item update still lacks source; its corrected complete extent is 2,544
bytes, including both jump tables through 0x423F3F.

`SetAnimationScaleTween` at0x423120 is now exact across138 bytes/one field.
Initial-first/target-second ordinary parameters recover EDX initial/ECX target;
the interpreter, Hint producer and generic probe all use that order. All131
related exact units pass62 affected cold contexts (2,003 seconds), selected
through the shared execution header. Record/update frontiers retain their
complete27/14-field comparisons and existing gaps. See
[ANIMATION_SCALE_TWEEN](ANIMATION_SCALE_TWEEN.md).

The menu music-fade helper at0x42A270 is now exact (80 bytes/five fields) in
`enqueue-menu-music-fade`. A separate float branch result preserves block
order and parameter-slot rounding before FTOL. Its shared-source consumers
are the six menu/clearing units; replay with
`--file src/MenuPracticeStageSupport.cpp`. See
[MENU_PRACTICE_STAGE](MENU_PRACTICE_STAGE.md#exact-music-fade-helper).

## Near frontiers (small, concrete gaps)

| Unit | Gap |
| --- | --- |
| `hint-manager-constructor` (0x420E90) | Same size; only the order of the sixteen list-head stores differs |
| `update-pause-session` (0x42BF30) + its callback | Native passes the session in EAX and keeps it in EBX; ours uses EDI |
| `InitializeAsciiManager` (0x401080) | 115/124; native receives `self` in EAX and copies it to EDI, ours receives it in EDI ([ASCII_LIFECYCLE](ASCII_LIFECYCLE.md)) |
| `create-laser` (`CreateSecondaryHostObject`, 0x424DF0) | Native passes the request in EDI |
| `laser-line-acceleration` (0x425BD0) | 237 vs 235 bytes |
| `draw-item-manager` (0x423F40) | 334/336 bytes; `g_SecondaryActorFiles` in EAX instead of EDX |
| `convert-items-to-drops` (0x4240F0) | Callee conventions of `SpawnSecondaryPlayerDrop`/`CreatePositionedVmId` |
| `present-frame` (0x446790) | 233/226; all middle instructions agree, dynamic ESP alignment replaces PUSH/POP ECX; real clock/timing and one/two generic callers tried |
| `run-frame` (0x446650) | 315/307; update-chain manager arrives on the stack instead of EBX |

The register-choice gaps share one open question: how VC9 LTCG decides
whether a private parameter arrives in EAX or in a callee-saved register.
Adding visible callee bodies, member versus free function and probe variants
did not change it for the pause update.

## Next manager groups

- **front.cpp `FrontInf`** (global 0x4A8E98, 0x478 bytes, the object
  `TitleMenuThread` waits on): resource thread 0x4289E0 is now source-present,
  at 338/340 bytes. The ASCII initializer receives its pointer in EDI instead
  of EAX, forcing the worker's HUD pointer into EBP. Real reset/sprite callees
  and generic callers do not resolve it. The no-argument cdecl declaration
  reflects its two plain RETs; the initializer keeps the CRT cast. Creation,
  initialization, update/draw, destruction and singleton deletion are exact.
- The bullet update/draw callbacks and game.cpp's scene initializer at
  0x41F8F0 (1,292 bytes). Game creation/deletion and worker startup are exact;
  the full scene-cleanup source is at1,201/1,203 bytes. Its transition-ID
  reference keeps the slot address in ESI; delete copies, player destructor
  ABI and the positioned factory hidden-result order remain open.
- `ChangeSecondaryAnimationScript` (0x456770) has the body of the exact
  `ChangeSecondaryDialogueSprite` once its id parameter is a
  `const AnimationVmId &`.

## Large owners (deferred)

| Owner | State | Notes |
| --- | --- | --- |
| `ExecuteAnimationVm` (`44B4B0`, 12,056 B) | Frontier | Flag-setter opcodes are bit fields (finding not applied, needs a 160-context replay); register, frame and shared tails remain. Full state in [ANIMATION_EXECUTION](ANIMATION_EXECUTION.md) |
| `ExecuteSecondaryActorInstruction` (`412E30`, 16,556 B) | 3,353 of 4,003 register-normalized | Case bodies in native order (switch bodies are laid out in lexical order); about 45 callees are still data anchors (`.analysis/claude-anchor-callees.py`) |
| `RunSecondaryScript` (`45B860`, 7,093 B) | 1,768 of 1,834 register-normalized | VM register, a tail merge, callee ABIs ([SECONDARY_SCRIPT](SECONDARY_SCRIPT.md)) |
| `RunSecondaryDialogue` (`41D380`, 6,980 B) | 1,805 of 1,848 register-normalized | Register choices, one goto block layout ([SECONDARY_DIALOGUE](SECONDARY_DIALOGUE.md)) |
| `UpdateMenuController` (`4399B0`, 1,224 B) | 214 aligned | Page owners' LTCG conventions differ ([MENU_CONTROLLER](MENU_CONTROLLER.md)) |
| `ExecuteStageScript` (`404470`, 2,736 B) | 603 aligned | Frame 0x90 vs 0x98, vector temporaries ([STAGE_SCRIPT](STAGE_SCRIPT.md)) |
| `UpdateStage` (`402AA0`, 1,677 B) | 395 aligned | Mode-2 mesh reload and color scheduling ([STAGE_UPDATE](STAGE_UPDATE.md)) |
| `CullStageObject` (`403950`, 1,643 B) | 492 aligned | Vector copies, two add orders ([STAGE_CULLING](STAGE_CULLING.md)) |
| `InitializeSecondaryReplay` (`4356E0`, 1,380 B) | 394 of 406 | Store scheduling |
| `InitializeSecondaryDebugHudAnimations` (`41A6D0`, 1,619 B) | 1,635 B | Frame 8 vs 0xC, register choices |
| `~SecondaryDebugHudOwned` (`41AFC0`, 729 B) | Frontier | Native caches both critical-section imports, `this` on the stack |
| `ResetStageMesh` (`40E6C0`, 325 B) | Frontier | Two x87 add operand orders (scheduler; operand swaps do not help) |
| `DrawStageLayer` (`404190`, 727 B) | 155 aligned | Stage-pointer register |

Before reusing an old frontier number, rebuild its context: stale images give
false leads.

## Storage

`build/` (about 540 MB) holds the exact families that receipts verify; do not
prune them. Cleanup on 2026-11-28 removed eight unused Wine prefix copies from
a parallel-build experiment (`.tools/wineprefix-msvc900-slot0..7`, 4.6 GB),
two unconfigured build directories, the old private
`build/probe-ltcg/Execution*` interpreter models (their findings and logs stay
in `.analysis/` and ANIMATION_EXECUTION.md) and my scratch objects and
backups in `.analysis/`. Retention rules: [ARTIFACTS](ARTIFACTS.md).


## Current numeric popup work

The 0x4A8EC0 object is the numeric popup manager; `ReplayFileBrowser*` remains
a legacy label. `SmollScoreRuntime.cpp` has the exact 162-byte update at
0x438020 and both seven-byte callbacks at 0x438420/0x438430.
`SmollScoreStorage.cpp` adds the exact 58-byte constructor at 0x437D00 and
seven-byte implicit slot constructor at 0x437D40. The constructor is now
inline in the owning header and the factory creates the real class.

The 273-byte `NumericPopupStorage` destructor at 0x437E40 is exact with all
23 fields. The 28-byte singleton delete now uses its real linked family.
An explicit standard `free` contract with `/EHs` preserves native VM cleanup.
Native callers invoke the member directly. The debug-session primary also
needs `/EHs` and that contract: it retains the popup's EH frame and restores
the exact 462-byte caller with all 47 fields. Twelve units passed the initial
thirteen-unit affected replay; the caller and related filename helper pass
the final two-context repair. See [SMOLL_SCORE](SMOLL_SCORE.md) for both logs.

The 117-byte factory at 0x437F60 and 230-byte initializer at 0x437D50 are
now exact, with seven and nine fields. Capturing the file before VM reset
recovers the initializer's EAX receiver; making sprite binding file-owned
recovers its final argument moves. The complete 389-byte binder stays exact.
Only `AnimationSpriteBinding.cpp` changes for that interface correction;
VM-member and stdcall calls forward to the existing file view. Strict proof
and the related cold replay are linked in [SMOLL_SCORE](SMOLL_SCORE.md).

The complete 336-byte item draw at 0x423F40 is also exact with all 15 fields.
Its existing file-binding interface recovers the two EDX document loads;
primary and support profiles stay fixed. Full Ghidra extent review and the
Item.cpp-only cold proof are linked in [ITEM](ITEM.md).

Publication remains 221/225 bytes with a misplaced negative block; complete
draw remains 837/845 with register/UV/renderer gaps.
The item updater's complete private source candidate is
`.analysis/ItemUpdate-inlined-motion-20261201.cpp`: 2,508/2,544 bytes with all
111 candidate fields replayed and 2,273 differing positions. Both tables,
including five identical entries in the second, remain owned by the body.
Script binding is 197/204 bytes and receives the script in ECX rather than
native EBX; item registers, floating spills and the final conversion call also
differ. A file-member binding trial does not close them. The next step is to
retain the full updater as a maintained frontier, then address those ABI and
vector-operation gaps. `SecondaryDialogueClearValue` at 0x41F510 is now mapped
to its existing source, still 43/37 bytes. See [ITEM](ITEM.md).
