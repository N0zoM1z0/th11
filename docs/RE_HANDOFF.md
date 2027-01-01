# TH11 reconstruction handoff

Reconstruct the original Japanese TH11 v1.00a, using the ignored
`resources/th11.exe`. [PROGRESS.md](PROGRESS.md) lists canonical function
proofs, not whole-executable equality. The production graph in
[`config/build.toml`](../config/build.toml) is still a skeleton.

## Resume

1. Read [AGENTS.md](../AGENTS.md), [RE_WORKFLOW.md](RE_WORKFLOW.md) and
   [ORACLES.md](ORACLES.md). Check the worktree and running jobs before
   editing or rebuilding.
2. Verify `scripts/verify-target.py` and `scripts/verify-toolchain.py --check`
   via `scripts/repo-python`. Use VC9 RTM 21022 and direct `scripts/ghidra.py`
   with the isolated [shared runtime](SHARED_TOOLS.md). Serialize Ghidra and
   Wine/compiler jobs.
3. Start with `scripts/repo-python scripts/compare-linked-function.py --unit NAME`
   to check the saved receipt and full extent. `check-frontier.py --no-build`
   is a masked diagnostic, not an exact proof. Rebuild only the selected
   context when needed. After a source change, select affected exact consumers
   with `replay-exact-units.py --file PATH`. Do not replay the whole cohort
   for routine work or documentation.

## Where to resume on large owners

| Owner | Verified baseline and next useful check |
| --- | --- |
| `ExecuteSecondaryActorInstruction` `0x412E30` | The 99-support cold link gives 16,556 bytes and six differences after 770 fields. Opcode `0x156` needs the length load before `lea edx,[edi+0x20]`. Reordering that source alone displaces opcode `0x100` and changes the `0x310` frame. Probe register lifetimes without moving the Y read ahead of the X reader. [Actor notes](SECONDARY_HOST_DISPATCH.md#2026-12-27-later-one-instruction-left) |
| `CreateSecondaryHostActor` `0x4108F0` | Warm: 621 bytes with all 14 fields and the selector table aligned. Combining the scene merge with a local render-default cursor leaves six differences: EAX instead of ECX for the update receiver, and ECX instead of EDX for the phase. The maintained source is unchanged. [Actor creation](SECONDARY_ACTOR.md#complete-factory-source-in-the-large-host-context) |
| `RunSecondaryScript` `0x45B860` | Cold real-polar graph: 7,093 bytes, 142 positioned differences, 193 field roles. The best warm control gives 132. The trace/free sites are five bytes early in the cold graph; buffer typing does not fix their scheduling. Inspect completion scheduling or the arithmetic stack homes. The integer argument reader has a separate two-byte decrement gap. [Interpreter](SECONDARY_INTERPRETER_CODEGEN.md) |
| `RunSecondaryDialogue` / `UpdateSecondaryHud` | Dialogue cold-builds in `RunSecondaryDialogueCore` with 37 supports and has 2,852 positioned differences after pairing all 457 field roles. Opcode 7 is four bytes short and opcode 14 four bytes long. A private same-TU clear variant gives 719 differences with all 46 dialogue table entries aligned. HUD now cold-builds in `SecondaryHudCore` with 42 supports: 4,716 bytes, 106 paired field roles, 23 positioned differences. Strict replay rejects the occupied-list renderer load at `+0x9EF` instead of `+0x9F5`. [Dialogue](SECONDARY_DIALOGUE.md) · [HUD](SECONDARY_HUD.md) |
| `UpdateItemManager` `0x423550` | Current cold: 2,544 bytes, 14 strict differences after 117 fields, all 16 table destinations aligned. The state-1 Y sum matches. Isolate the state-3 X multiply/add, the falling edge into pickup and two popup pushes. [Items](ITEM.md#preserve-the-falling-y-reads-and-the-attraction-scale-reference) |
| `ResetSecondaryPlayerEmitters` `0x432CC0` | Cold: 2,508 bytes, 79 field roles and 1,252 positioned differences. Cases 2, 3 and 5 already reach one factory. C2 shares the aim/final result home, leaving 15 frame words instead of 16. Recover the two result addresses without duplicating the shared placement. [Emitter reset](SECONDARY_EMITTER_RESET.md#walk-inactive-emitters-by-their-id) |
| `UpdateSecondaryPlayerController` / movement / projectiles | Current warm controller: 2,884/2,888 bytes, 1,876 positioned differences, all 102 native fields declared and two extra countdown operands. Preserve the drop/respawn arguments while moving the lower tiers after the spawn loop. Movement's saved cold image predates the projectile countdown change; rebuild only that context if needed. Projectile update is 895/896 bytes with 688 positioned differences and exactly 25 field roles. The real-callee link retains the x87 position offsets across auxiliary lookup; the frame and Y/Z cursor still differ. [Controller](SECONDARY_PLAYER_CONTROLLER.md#keep-the-native-drop-arguments-in-the-controller-link) · [Movement](SECONDARY_PLAYER_MOVEMENT.md) · [Projectiles](SECONDARY_PROJECTILES.md#projectile-update) |
| `UpdateMenuPage0D` / `UpdateMenuController` | Page `0D` cold in the narrowed real-caller graph: 2,668 bytes, 29 positioned differences and four table destinations aligned. The first row renderer field lands at `+0x279` instead of `+0x277`. Moving the null cleanup into the slot helper does not fix it. Controller cold: 1,220/1,224 bytes with 632 masked differences; the open page-01 issue is preserving all four native calls. [Page 0D](MENU_MUSIC_ROOM.md#give-the-comment-countdown-and-y-step-separate-lifetimes) · [Controller](MENU_CONTROLLER.md#put-the-idle-demo-branch-after-the-dispatch-jump) |
| `RefreshMenuPlayerDataRecords` `0x43F120` | Cold: 750 bytes, 52 strict differences after 17 fields. The name scan and padding call now match their native sites. Recover the EBX spell stride and EBP statistics/VM base without shortening the visible-row lookup. [Player data](MENU_PLAYER_DATA.md#current-record-refresher-comparison) |
| `DrawMenuPage0E` `0x43FC50` | Cold: 826/844 bytes, 660 positioned differences and all 40 field roles. The native frame and shade slot are back. Recover the two date-address `LEA`s and the first-key carry without losing the keyboard reload. [Score name draw](MENU_CONTROLLER.md#complete-high-score-name-entry-draw-2026-12-04) |
| `DrawAsciiManager` / `DrawPauseSession` | ASCII cold: 1,640/1,636 bytes, 718 positioned differences. The space add and sprite receiver match; recover the nonspace X add and ESI row cursor. Pause cold: 1,193 bytes, 102 positioned differences. The timestamp test and date call site match. The character-base `LEA` is before the branch instead of after it, and the undated name lookup still shifts the tail. [ASCII](ASCII_DRAWING.md#current-comparison) · [Pause](PAUSE_SESSION.md#keep-the-ranking-group-base-separate-from-the-row-offset) |
| Laser rectangle / infinite beam clear | Cold line rectangle: 1,443 bytes and two x87 Y-product differences after 27 fields. Infinite beam: 626 bytes with all 20 fields and just two Y-add operand differences in the exact line family. Keep the working drop ABI and float-stack exits while isolating the Y operations. [Laser](LASER.md#use-the-exact-line-family-for-the-infinite-beam) |
| `RenderSecondaryDebugOverlay` `0x40DAC0` | Cold: 740/780 bytes, 480 masked differences; the registered 10-byte callback is exact. A warm depth-reload control reaches 776 bytes, 142 masked differences and all 60 roles. Recover the mode-1 Z word copy without a fourth stack word or a duplicated draw call. [Debug overlay](SECONDARY_DEBUG_OVERLAY.md) |
| `DrawSmallScorePopups` `0x4380D0` | Cold: standalone renderer and quad sources restore the native compact frame. 838/845 bytes, all 22 roles, 13 at native sites, 572 positioned differences. A word-flag control restores the stack argument and reproduces the renderer's 1,112 bytes after 71 fields in the compact graph. The popup still needs the player and digit-loop registers. [Score popups](SMOLL_SCORE.md#the-maintained-renderer-recovers-the-compact-popup-frame) |
| `ProcessSoundQueue` `0x44A340` | Cold: 1,460 bytes and all 99 field roles. The warm exact-loader control reaches 338 masked differences and matches the 116-byte nonzero-volume lane. Recover the pan divisor guard and count-clear order without losing that lane; the streamed refill still uses ESI instead of EBX. [Sound queue](SOUND_QUEUE.md#restore-the-complete-queue-extent-and-close-the-first-buffer-accessor) |
| Column / square mesh initializers | Column: 998 bytes exact in its separate cold graph. Square: all 19 native fields are bound; holding the positioned ID through lookup restores the 342-byte extent in a warm control. Recover the second stack word and the actor/origin registers before adopting it. [Mesh](MESH_EFFECTS.md#current-initializer-comparisons) |
| `UpdateRuntimeHintManager` `0x421860` | Cold: 681 bytes, 58 strict differences after all 14 fields. The first fringe now uses native `FIMUL`; recover the control-word schedule and conversion scratch locations. The 1,371-byte record processor remains exact. [Hints](HINT_CALLBACKS.md#current-cold-comparison) |
| Prepared music startup | Both stream factories are exact in one cold link: 665 bytes for memory and 713 for file. Splitting `StartPreparedMusic`'s readiness guards gives a 291-byte warm control with the native EDX input and early failure exit. The GUID/cache scheduling leaves 47 masked differences. [Factory notes](MUSIC_FACTORIES.md#match-the-complete-file-factory) · [Startup](SOUND_QUEUE.md#prepared-music-streaming-startup) |

`ExecuteAnimationVm` is already exact in `animation-execution-tween-context`
(12,056 bytes, 415 fields); the older isolated graph is diagnostic only.

`DrawOutlinedSurfaceText` is cold exact (525 bytes, six import fields) with all
13 existing consumers rechecked. `DrawOutlinedTextToTexture` still receives
text on the stack; changing the shared calling convention or reusing the
spacing slot does not fix LTCG transport. [Outlined text](OUTLINED_TEXT.md)

The two native float-pair steps are twins outside four linked fields.
`StepSecondaryPairTween` is now 673 bytes with two strict mode-17 X operand
differences; `StepAnimationFloatPairTween` has the complementary two Y operand
differences. `StepAnimationIntVectorTween` still has 21 strict differences.
[Actor pair](SECONDARY_PAIR_MATH.md#the-animation-pair-tween-is-the-native-twin)
· [Animation pair](ANIMATION_TWEEN_DISPATCH.md#current-pair-tween-comparison)

The dialogue constructor at `0x41CFE0` now has a 350-byte matching body window
in its 697-byte cold contribution. Nine field positions still shift with the
late EBX save; moving it back to the entry is the next useful check.

The exact dialogue-step wrapper at `0x41D360` establishes the EAX dialogue,
stack interpreter argument and ESI timer boundaries. The exact input-slot
CRT callback at `0x48ABF0` is not yet wired into the product's initializer
table. [Dialogue step](SECONDARY_DIALOGUE.md#exact-elapsed-step-wrapper-at-0x41d360)
· [Input startup](INPUT_POLLING.md#default-bindings-at-crt-startup)

## Saved evidence

The configured player controller and movement receipts are stale. Their
verified-input warm comparisons are not new cold receipts.
Paths are relative to the repository; they do not ship in a clone.

| Use | Private image or recipe |
| --- | --- |
| Script trace | `build/match-linked/RunSecondaryScriptWithPolar` is the 45-support cold graph. The warm `goal-interpreter-best-control` uses verified `update-secondary-scripts` support. |
| Dialogue/HUD | `build/probe-ltcg/lk/run-secondary-dialogue-frontier/dialogue-speech-scope-current-control` uses the verified movement object. In the same directory, `portrait-stage-seven-current-paired-control` gives 719/23 and `dialogue-speech-scope-co-located-paired-readable-increment-input` gives 895/23 without a volatile increment. |
| Player controller | `build/probe-ltcg/lk/update-secondary-player-controller-backlog/controller-death-tier-current-support` substitutes the current verified emitter-reset object. The `controller-death-tier-named-death-drop-pi` sibling names the native π literal without changing the layout. |
| Menu page `0D` | `build/match-linked/MenuMusicRoom` is the 31-support cold graph. See `.analysis/menu-room-next/scoped-real-page-cold-goal28.log` for the complete comparison. |
| Menu page `0F` | `build/match-linked/MenuReplaySaveDrawAscii` is the six-support cold graph: 964 bytes and three register differences after 50 fields. |
| Replay initializer | `build/match-linked/SecondaryReplayInitializationCore` is the 19-support cold graph: 1,381/1,380 bytes. All 73 fields pair; the only instruction differences after rebasing are in the playback cursor window. |
| D3D initializer | `build/match-linked/DeviceInitializationRuntime`: current cold comparison, 1,338 bytes and 13 differences after 116 fields. The real runtime caller remains, without the sound and session-release support. |

Use `config/functions.csv` and `config/matches.csv` for status and proofs,
`config/match-units.toml` for recipes, and `config/frontiers.toml` for masked
baselines. `scripts/repo-python scripts/report-exact-backlog.py --state authored`
lists more candidates. See [ARTIFACTS.md](ARTIFACTS.md) for storage and
[KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md) for findings.
