# TH11 reconstruction handoff

Read [AGENTS](../AGENTS.md), [workflow](RE_WORKFLOW.md) and [Oracles](ORACLES.md).
Use the original Japanese 1.00a `resources/th11.exe`, VC9 RTM 21022, and direct
`scripts/ghidra.py`. Keep compiler and analyzer jobs serialized. The generated
[PROGRESS](PROGRESS.md) reports reviewed boundaries and exact owners. See
[ARTIFACTS](ARTIFACTS.md) for private evidence and archive restore commands.

## Work in flight at handoff

`038d36a` is the verified actor-mesh checkpoint. It restores the pre-reset
position copy, post-reset coordinate reads and separate writable displacement
in `src/SecondaryActorUpdate.cpp`. The cold updater is 4,125 of 4,230 bytes,
with all 67 calls paired and five returns. The entire dispatcher is unchanged
from its previous cold build. All 25 affected exact units passed in 21 contexts
(`state62-cold-*.log`). Neither large owner is exact.

A subsequent source checkpoint in `src/SecondaryActorUpdate.cpp` binds
three displacement reads to `g_MainRuntime+0x2F4/2F8/2FC` and the actor graze
lookup to its own table at `0x4A79D4`. The laser table at `0x4A7A68` is not
interchangeable. The separate bullet caller at `0x408C49` reads `0x4A7950`;
the bullet updater now has its own binding. See `state69-scene-offset-owner.txt`,
`state71-native-collision-tables.txt` and `state72-graze-callers.txt`.
The bullet record graze and retirement-block changes have a complete
comparison in `BULLET.md`. The subsequent shared vector-add and variable-layer
factory context retains all 35 ordered field identities and 25 direct calls,
with 1,020/1,019 bytes (previously 1,028). All twelve affected exact consumers
pass in four cold contexts. Remaining gaps include the private EBX receiver,
stack homes and x87 scheduling. See `.analysis/gpt-web-20261213b/`.

The new cold link preserves the updater's 4,125-byte extent and all 120
field offsets. Four field bindings change; after replay only four other bytes
change, in a commuted mesh addition. The complete dispatcher delta is clean.
The affected exact replay was incomplete at checkpoint. Inspect
`state72-cold-affected.log` and `.exit` before changing the updater or its
build inputs: the affected exit must be `0` with the full summary. Do not
count new exact credit from this checkpoint.
All `state*`, `dispatch*`, `spell*` and `global*` evidence names below are
relative to `.analysis/gpt-6.2-sol-dispatch/`.

All three projectile angle copies (`0x433C80`, `0x433CA0`, `0x4354F0`)
have exact proofs (31, 35 and 52 bytes); the strict Oracle passes the
pointer-output copy again on 2026-12-14. See
[SECONDARY_PROJECTILES](SECONDARY_PROJECTILES.md).

The independent leaderboard storage release at `0x4378B0` is now exact
(56 bytes, three REL32 fields); see [leaderboard](REPLAY_LEADERBOARD.md). The
record loader at `0x4378F0` now has its native 381-byte extent and eight
call fields, with 29 residual byte differences. The factory and joystick
consumer pass; the wide `clear-scene-projectiles` cold build timed out
and still needs scoped validation. See `.analysis/gpt-web-20261213c/`.

The 738-byte runtime session initializer at `0x4298C0` now passes strict
comparison across all 40 fields and every byte; see [runtime application](RUNTIME_APPLICATION.md).
The D3D tick worker startup and callback at `0x4430F0`/`0x443200` are also
exact (70 and 18 bytes); see [thread lifetime](THREADINF_LIFECYCLE.md).

The 2,601-byte animation renderer constructor at `0x4526F0` is now exact
across all 123 fields, including the real EH-static address and both UV
arrays. Its two existing same-context owners, the VM allocator and all 29 priority
callbacks pass cold replay. Priority 10 needed its stale FlushRenderBatch
linkage spelling refreshed. Wider frame/session and 215-support-source
consumers remain to be revalidated. See [renderer lifecycle](ANIMATION_RENDERER_LIFECYCLE.md)
and `.analysis/gpt-web-20261214s/`.

`UpdateStage` at `0x402AA0` now passes the strict cold Oracle across all
1,677 bytes and 53 fields in the real script/mesh/RNG context. A single
float-rounded radial factor lifetime restores the final four wave-row stack
home bytes. The larger interpreter contexts and two 215-support-source
consumers remain pending; the object walker is separately nonexact. See
[stage update](STAGE_UPDATE.md).

All three runtime surface compositors at `0x4293D0`, `0x429420` and
`0x429470` now pass exact cold comparison (205 total bytes, 25 fields).
See [surface compositing](RUNTIME_SURFACE_COMPOSITING.md).

The WAV preloader at `0x449AD0` is now exact (34 bytes, one call field);
all ten exact owners in its sound-loading context passed cold replay.
See [sound loading](RUNTIME_SOUND_LOADING.md).

The six retained integer scalar tween setters at `0x44F360..0x44F3B5`
are independently exact (31 bytes). See [tween dispatch](ANIMATION_TWEEN_DISPATCH.md).

The stage mesh constructor at `0x40E530` now has its complete 389-byte
extent and all 13 replayed fields; 12 register-operand bytes remain. The
five mesh exact owners and exact UpdateStage pass scoped cold replay. Wider
consumers remain pending. See [mesh notes](STAGE_MESH.md).

Column mesh initialization at `0x406920` retains 998 bytes with 86 masked
residual bytes (previously 253). The rounded RNG samples and final row
cursor lifetime are recovered. Two local exact consumers pass; wide
positioned-ID validation and the shifted final scale field remain pending.
See [mesh effects](MESH_EFFECTS.md).

The complete `DrawStage` at `0x403130` is now exact across 1,128 bytes
and 80 fields in the real camera/renderer/screen-effect context. Overlay
remains nonexact (854 bytes, 25 strict residuals, all 69 fields replay). Five shared exact
consumers pass scoped cold replay after refreshing the stale DrawWorld
flush symbol; the two 215-support-source consumers remain pending. See [stage drawing](STAGE_DRAWING.md).

`UpdateSecondaryGameplay` at 420390 is now exact across all 1,149 bytes
and 115 fields (62 calls). The shared spawn packet, owner recheck and
in-memory statistics increment close the final six-byte extent gap. Its
gauge consumer also passes scoped cold replay; wider consumers remain pending. See
[gameplay](SECONDARY_GAMEPLAY.md).

`UpdateSecondaryGameplayGauges` at 420A70 is now exact (212 bytes, six
fields) in the real gameplay caller context. The ordered float comparisons
restore the native x87 load direction. The runtime mode setter passes too;
27 wider shared consumers remain pending. See [gameplay](SECONDARY_GAMEPLAY.md).

The ECL debug update at 40D600 now invokes the maintained real callees
and reloads stored selection counts. Its cold candidate is 1206/1212 bytes
with 181 masked differences (previously 524), all 41 calls paired. Shared
exact consumers remain pending. See [gameplay](SECONDARY_GAMEPLAY.md).

`ReadAnimationFloat` at 44B080 is now exact (540 bytes, 45 fields,
including the complete switch table). Separate signed-range call branches
restore common PI argument preparation. Both same-context integer readers
pass cold replay; wider consumers remain pending. See
[animation execution](ANIMATION_EXECUTION.md).

Mode 3 auxiliary mesh update at 406D10 now has the complete 356-byte
extent and 28 masked residuals, down from 296. Both random draws, live
mesh reads and rounded displacement boundaries are restored. Its sole
exact dispatch consumer passes cold replay. See [stage auxiliary](STAGE_AUXILIARY.md).

Mode 4 clearing at 4073B0 has its full 390-byte extent, ten reviewed
fields and four strict residual bytes in Z-add/Y-copy scheduling. The
existing exact dispatch consumer passes. See [stage auxiliary](STAGE_AUXILIARY.md).

Mode 1 update at 407AC0 is exact (109 bytes, seven fields). Mode 4
update at 4071A0 is 105/107 bytes with 40 masked residuals; the native
signed division is recovered. The exact dispatch consumer also passes.
See [stage auxiliary](STAGE_AUXILIARY.md).

Mode 2 radial update at 407D10 has a full 665-byte real-callee
candidate with 368 masked residuals (previously 621/665 and 562).
Live mesh dimensions and rounded displacement copies are recovered;
the exact dispatch consumer passes. See [stage auxiliary](STAGE_AUXILIARY.md).

## Backlog triage (2026-12-14)

Every authored backlog function except `SecondaryProgramBaseConstructor`
(an implicit header constructor, 38 bytes) now has a unit and a measured
frontier in `config/frontiers.toml`: 215 functions, 193,634 bytes, of which
79,590 match once link fields are masked. 125 of them came from new
`-backlog` units. These reuse an existing unit context of the same source
when one exists, otherwise the `probe-ltcg-backlog.py` context (the source
alone with a real entry). Their `linkages` are empty and unreviewed. To promote
one, list the fields, review every symbol and native target, declare them,
drop `frontier`, cold-build and pass `compare-linked-function.py`.

`check-frontier.py --show NAME` lists residual instructions. Closest:

| Frontier | Residual | Gap |
| --- | --- | --- |
| `initialize-ending-sequence` | 1/559 | commuted SIB in the first ending-flag test; many spellings already tried |
| `prepare-renderer-for-reset-backlog` | 2/135 | `[edx+esi]` vs `[esi+edx]` in the texture Release call; `textures[i]`, `i + textures` and a local texture pointer did not help (the local regresses to 75) |
| `initialize-replay-score-archive-backlog` | 2/264 | commuted SIB in two strength-reduced class-table loads |
| `draw-menu-page0f` | 3/964 | ECX vs EAX for one subtraction temporary |
| `read-secondary-int-argument-backlog` | 4/146 | `add esi,-4` vs `lea ecx,[esi-4]` stack pop |
| `pause-secondary-gameplay-player-frontier` | 5/31 | EBX vs EDI callee-saved register |
| `release-runtime-session` | 8/431 | prologue/call order |
| `update-configuration-audio-menu-backlog` | 9/992 | `push ebp` is scheduled after the state `cmp`/`ja` in the original |
| `read-animation-float-backlog` | 10/540 | case 10010 pushes pi before selecting the random state; a block or separate locals did not help |

The Oracle now accepts `private_data = true` fields for anonymous primary-TU
storage, such as function-local statics and their guards (see
[LINKED_ORACLE](LINKED_ORACLE.md)). `runtime-game-screen-position`
(`0x4208B0`) is its first exact unit. Exact on 2026-12-14:
`destroy-stage-auxiliary`, `resume-pause-menu` and `read-animation-integer`.
`ResumePauseMenu` had passed `""` instead of the native `"UnPause"` literal;
a masked match can hide a wrong binding, so always review the fields.
`0x4C3E00` is bound as both `g_SecondaryGameplayAudioState` and
`g_TitleMenuThreadState`, and `0x4A8E88` has three names. Unifying such
aliases is open work. `replay-append-write-segment` has no linked extent in
its build and stays unmeasured.
`src/AnimationExecutionArguments.cpp` contains an unreferenced copy of
`ReadAnimationFloat` named `ReadAnimationFloatContext`. It is linked into
large contexts, so removing it needs those exact units replayed.

## Main frontier: actor instruction dispatcher (`0x412E30`)

The tracked `src/SecondaryActorInstructions.cpp` covers all 154 handled
opcodes and the complete 16,556-byte extent. Placing the script last in the
slot setter's source signature restores the `154` destination without
changing the physical ABI. All 195 selectors now agree. The cold frontier
has 417 masked differences; the strict Oracle replays all 770 fields and
leaves 462 differing bytes. The 25 affected dispatcher consumers and three
narrow slot units pass cold replay (`slot-name-last-cold-affected.log` and
`slot-name-last-cold-slot-contexts.log`). See `slot-name-last-cold-oracle.json`
and the [slot allocation finding](KNOWLEDGE_BASE.md#the-154-table-drift-starts-before-the-blocking-tests-2026-12-15).
Keep the committed VM reader in comparisons: the dirty `SecondaryScript.cpp`
experiment changes its index ABI to a stacked input and `RET 4`.

The private 210-residual checkpoint passes the cold ratchet and the cold
Oracle replays all 770 fields, leaving 243 differences. The `11D` angle and
speed restore the shared stack homes; the `191` position lifetime restores
five lost bytes. Typed packet assignment restores the indexed `199` stores.
Scoped consumer replay is in `spell-210-cold-affected.log`. Adding just
the named `133` masks and the `156` counter reference to that cold source
produces an incremental 202-masked/235-strict candidate, with no new offsets
and the same manifest. See `front210-mask-counter-normalized-delta.txt`.
The newer `front170-133-shared-named-masks` diagnostic leaves 162 masked and 192
strict differences, with four new offsets against the tracked frontier.
It retains all 195 selectors and replays all 770 fields. Its `114` window
has six register bytes left; the named `133` masks recover eight `19C` bytes
without changing the `133` code. The [C2 trace](KNOWLEDGE_BASE.md#case-133-keeps-its-reset-argument-in-eax-instead-of-preserving-it-in-esi)
isolates the `133` pointer at register choice 89: the private reset call
favors EAX by one cost unit. Nonvirtual reset members produce identical
code; the stack-call control gives ESI but changes the ABI. Moving `112`'s
file lookup before the script addition leaves two operand bytes in that
case. The subsequent `front160-191-world-components` link retains the
lookup and recovers `191` and `118`. Advancing the decoded-output pointer
in `156` restores one SIB byte, and an inline flag-word pair in `133`
restores eight bytes in `19C`. The best diagnostic leaves 143 masked and
170 strict differences, with only two new `114` offsets against the
tracked ratchet. Work on those registers and the `133` live range. See
`front143-normalized-delta.txt` and `front162-c2-choice-delta.txt`.
The motion updater `UpdateSecondaryActorPosition` (`0x411610`) matches all
309 bytes and two fields in the cold primary-TU link with the 210 source
(`position-cold-exact.json`). Its four primary sibling owners also pass.
The source and tracking are staged only in `position-cold-root`; its
shared-consumer replay is queued after the earlier 210 replay. Check
`position-cold-shared-consumers.log` and its exit before promotion. The
417 checkpoint leaves the cached `RunSecondaryScript` frontier unchanged
(`run-secondary-script-417-relink.log`).
These artifacts are in `.analysis/gpt-6.2-sol-boss190/`.

Build and compare the full dispatcher with:

```bash
scripts/repo-python scripts/build-match-unit.py --unit execute-secondary-actor-instruction-frontier
scripts/repo-python scripts/compare-linked-function.py --unit execute-secondary-actor-instruction-frontier
```

## Related hard owners

| Owner | Verified state and next gap |
| --- | --- |
| `UpdateSecondaryActorState` (`0x411750`) | Resolve the eight-byte-aligned frame and pre-push `ESP+0x30` home shared by four pair calls and three VM factories. The pinned C2 trace shows the alignment decision changes with scheduler visibility; making it opaque gets the frame but regresses the dispatcher. Keep the real caller context. [State update](SECONDARY_ACTOR_STATE.md), `state63-align-graph-*.txt`. |
| `InitializeSecondarySpellStage` (`0x40C650`) | 1,800 of 1,808 bytes with 101 fields in the recorded cold contexts. The shared ASCII manager, difficulty, master slot and file reads are bound. Restore the late factory result homes and the separate case-1/shared overlay tails without losing physical calls. [Spell stage](SECONDARY_SPELL_STAGE.md), `spell35-argument-result-homes.log`, `spell41-cold-*.log`. |
| `ReadGlobalInt` (`0x416EE0`) | 1,204 bytes with 135 paired field roles, but 24 field offsets and 24 destinations differ. The first remote-X master load takes EAX rather than EDX, shortening the arm by one byte. The float reader is exact. [Global reads](SECONDARY_GLOBALS.md), `global43-local-registers-observations.txt`. |

Replay only affected exact contexts. A matching extent or a paired call list
is not exactness: the full contribution, owned data, all bindings and every
byte must pass the strict Oracle. Earlier work is indexed in the
[knowledge base](KNOWLEDGE_BASE.md); old handoffs are in Git history.

The retained string cursor at `0x441C30` is now exact (49 bytes, no linked
fields). It advances a null-terminated string by its four-byte-aligned
record length. The independent strided byte sum at `0x459390` now has
natural source and a complete 38-byte frontier with 14 remaining byte
differences; the normal fastcall caller preserves its ECX/EDX interface.
Original nominal ownership is indeterminate. Evidence:
`.analysis/gpt-web-20261214w/aligned-string-cold.log`.

The retained resource registration entry at `0x4421B0` now has independent
natural C++ source and a cold exact 39-byte owner with four linked fields.
The success-first branch opens the next 16-byte session and increments the
published resource count only after success; the failure branch returns AL=0.
The focused context includes the real Pbg session open and directory owners.
Original nominal ownership is indeterminate. Evidence:
`.analysis/gpt-web-20261214x/pbg-cold.log`.

The non-deleting retained program destructor at `0x411040` now matches its
complete 36-byte extent with two fields (base vtable and free). It uses the
actual C++ SecondaryProgramView destructor, unlike the two already-proved
deleting entries which also call operator delete. The separate screen-effect
deleting entries at `0x4489C0` and `0x448A30` are likewise cold exact (19 bytes
each, two call fields each). See `.analysis/gpt-web-20261214z/`.

The independent stage deleting entries at `0x402A60` and `0x402A80` and the
non-deleting embedded-VM destructor at `0x402150` are cold exact (18, 18,
30 bytes, five total reviewed fields). These reuse the maintained C++
destructors with the native null handling. Original nominal ownership is
open. Evidence: `.analysis/gpt-web-20261214ab/stage-release-cold.log`.

Four retained state helpers now cold-replay exactly: spawn packet clear
40D080 (16 bytes), input pressed-or-repeated 40DEE0 (19 bytes), renderer
texture/sprite cache clears 42B8B0/42B8C0 (16 bytes each). The const input
member naturally retains the ECX receiver/EAX mask. Original nominal
ownership remains open. Evidence: `.analysis/gpt-web-20261214af/resets-cold.log`.
