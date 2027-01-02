# Secondary dialogue interpreter

`RunSecondaryDialogue` at `0x41D380` spans all 6,980 bytes in
`RunSecondaryDialogueCore`. Keep `TextTextureDispatch` and the real gameplay
state probe: removing either moves dialogue fields even when the named MAP
owners stay the same.

The last committed source left 719 positioned and 611 masked differences.
The [pending typed-ID change](#use-the-stored-animation-ids-for-text-offsets-and-positioning)
leaves 667 positioned and 559 masked differences. It replays all 457 fields
at their emitted sites: 252 calls, 155 external absolute operands, four table
roots, and the complete 27/7/7/5-cell tables. All 46 table destinations align.
The HUD diagnostic remains at 23 differences, and the separate clear-event
helper remains exact. See [handoff](RE_HANDOFF.md#in-flight-dialogue-checkpoint)
for the affected replay status.

## Exact elapsed-step wrapper at `0x41D360`

`StepSecondaryDialogue` has a separate 32-byte owner immediately before the
interpreter. It takes the dialogue in EAX, passes it on the stack to
`RunSecondaryDialogue`, and returns 1 for any nonzero result. On zero it
advances `elapsed` at dialogue offset `+4` through the timer's private ESI
interface and returns zero. This identifies the timer/return boundary
independently of the HUD's inline gate; it does not establish a call from
the HUD to the wrapper. No incoming entry reference was observed.

`src/SecondaryDialogueStep.cpp` matches all 32 bytes after replaying both
REL32 fields, using pinned VC9 RTM /GL and the real timer body. Reproduce with
`scripts/repo-python scripts/replay-exact-units.py --unit step-secondary-dialogue`.
The direct Ghidra span and cold result are in
`.analysis/dialogue-next/{goal-dialogue-adjacent-caller.txt,goal-adjacent-tick-cold-strict.json}`.

Retaining this caller in the current wide dialogue graph lengthens the
interpreter from 6,980 to 7,228 bytes, introduces an aligned frame, and adds
an `AdvanceStageTimer` call in opcode 26. HUD still has 23 differences after
all 106 field roles replay. The wrapper's 32-byte shape survives with the
wide graph's timer from `StageTween.cpp`, but the added caller is not a
better interpreter recipe. See `.analysis/dialogue-next/goal-attach-exact-step.log`.

## Capture the file before computing the follow-up sprite index

In opcode 14, the later sprite changes in each stage 1–6 portrait sequence
reload the animation master into EAX, not ECX. Give those calls an inline
binder that receives the file before evaluating the sprite-index expression.
Keep the first call in each sequence unchanged. This recovers 12 bytes of the
cold contribution; opcode 14 itself is 15 bytes long relative to native,
down from 28. The whole owner was 6,996 bytes with 4,279 differences on a
fresh control; the previous ledger count came from an older link context.

The full cold contribution preserves all 252 ordered calls to 28 native
destinations, the same non-local data bindings, and all four switch tables.
Capturing the file for the first call as well does not recover its native
schedule. The remaining gaps include sprite setup in opcode 14, the x87 zero
in speech opcodes 7/8, and the stage-clear register lifetimes.

Evidence: `.analysis/dialogue-next/portrait-cold.log`,
`portrait-field-review.log` and `portrait-helper.log` in the same directory.

## Restore the four switch table bases

The last follow-up sprite in each stage 1–6 sequence takes the master pointer,
not the preloaded file. This brings the stage 2, 3, 5 and 6 blocks to their
native widths. Keep the panel's returned `AnimationVmId` in its own scope and
clear the text counters in native order (`line`, then `initialized`).

Compile the real score callee as ordinary COFF in this dialogue frontier only.
It keeps the observed stack integer and `RET 4`. Without that visibility into
the score body, the caller retains the HUD pointer across the score calls and
reloads the replay pointer, as native does. The score owner's own exact `/GL`
recipe is unchanged. The cold dialogue contribution goes from 6,984/4,187 to
6,980/3,242. All 457 fields have native roles: 252 calls, 159 absolute code
operands and 46 table cells. Replaying those roles at the candidate's actual
positions gives 4,307 byte differences. The remaining gaps include the speech
zero reload and the portrait entry registers.

That cold image matched 75 of 79 hidden `AnimationVmId` result homes.
The moved homes are the panel factory (opcode 3), the first player factory
(opcode 1), and two child lookups in stage 4 of opcode 14. The earlier
`master-and-reset-order-opaque-score` control matched all 79, so these stack
slots depend on the full function's layout. In opcode 17, the first 28 of 31
call sites align locally; the unannotated second-line path is still four
bytes short. See `.analysis/dialogue-next/post-gauge-result-home-control.log`
and `post-gauge-local-arms.log`.

Evidence: `.analysis/dialogue-next/panel-score-cold.log`,
`panel-score-cold-fields.log`, `panel-score-abi.log`, and
`best-panel-score.log` in the same directory.

### Recover the unannotated second line's width

Bind the second line's stored `AnimationVmId` by reference and zero the two
adjacent progress words together. In a warm link the second plain-text path
then matches after field replay, including the EDX ID push before the renderer
load, the EBX slot address across the text call, and the shared zero for both
progress stores. An aggregate initializer with separate zeroes emitted two
`xor` instructions and made the arm two bytes long.

The `memset` alone restores opcode 17's width but shifts later arms. Naming
the character-1 player factory result separately keeps the improvement in the
complete owner. The cold opcode 17 is now 731 bytes with ten local differences
after replaying its 42 fields. All ten are in the first plain line's
ID/renderer setup. Opcodes 18, 23, and 24 start at their native offsets.
All 457 fields pair, and full-owner differences after field replay fall from
4,307 to 3,684. Six of 79 hidden `AnimationVmId` result homes still differ,
up from four, and the speech zero reload remains open.

Evidence: `.analysis/dialogue-next/second-line-and-portrait-cold-{fields,homes,local}.log`.

### Recover the speech x87 zero at the clear-event call

The visibility of `ClearSecondaryProjectileHit` controls the missing x87
pop and reload in opcodes 7 and 8. Compiling that helper as ordinary COFF
makes VC9 drop the incoming zero before the call, but changes the native EAX
argument into a stack argument. `__declspec(noinline)` alone leaves both the
EAX argument and the unwanted x87 lifetime unchanged.

In a private link, put the real clear body in the dialogue TU as
`inline __declspec(noinline)`. This keeps the EAX input and restores `fstp`
and `fldz` at their native offsets in both arms. The helper's full 70 bytes
match after replaying its two fields. Opcode 7 reaches its 240-byte extent
and drops from 229 to 27 local differences. Clearing the two progress words
together in opcode 8 stops it from branching into opcode 7's tail; it then
has 246 bytes against 244 native and 51 local differences. That control is
6,984 bytes overall and still shifts the later arms. With the renderer
lvalue, clearing both words in opcode 7 instead restores opcode 8's width
but makes opcode 7 two bytes longer than native. Neither variant restores
both arms in the full layout, so keep the existing out-of-line owner.

Evidence: `.analysis/dialogue-next/{speech-clear-call-visibility,speech-inline-clear-fields,speech-native-clear-local,renderer-followup-local}.log`.

### Pass the renderer slot by reference

Taking the renderer pointer by `const &` in `RequiredVm` lets the global
renderer stay an lvalue through the lookup. The dialogue's cold extent and
all 457 field roles are unchanged, but replay differences drop from 3,684 to
2,877. Opcode 11 now has its native 145-byte window with all eight fields
replayed and no local differences, and 33 of the 46 table cells point to
native offsets, up from 19. Opcode 17's remaining ten bytes and the six
hidden-result home mismatches are unchanged. The smaller full-owner residual
comes from other arms, not from fixing the first line's ID load.

The two pause-menu owners link against this dialogue TU. The renderer change
moved their opening `g_RenderBatch` field from `+0x57` to `+0x5E`: VC9 stored
the new menu state before loading the renderer and pushing the root ID.
Capturing the root ID and renderer before the state change in both menus
restores the native order. Limiting the dialogue change to one text site
still moves the field in both menus.

Evidence: `.analysis/dialogue-next/renderer-lvalue-cold-{fields,homes,local}.log`
and `renderer-lvalue-pause-{field-deltas,controls}.log` in the same directory.

### The first plain-text lookup needs more than a call-boundary change

In opcode 17, native pushes the text ID before loading `g_RenderBatch`;
the candidate loads the renderer before the push. Both call the lookup at
`+0x337`. Putting the lookup and text publication in one inline helper,
with the signal either inside or outside it, reproduces the candidate order.
Returning early on a missing VM adds 16 bytes instead. The portrait openings
also keep their existing schedule when the file/master and script reads
are passed in either order to an inline helper. The grouped text helper and
explicit master forms each retain 2,877 positioned differences across all
457 fields. Look for a different ID lifetime or lookup interface rather
than another parameter permutation.

Evidence: `.analysis/dialogue-next/{resume-cold,op17-first-line-live-window,text-and-opening-arguments,text-and-opening-fields}.log`.

### Publish the factory results directly

Assigning the panel and character-1 player factory results directly to their
slots gives VC9 all 79 native hidden `AnimationVmId` result homes. The
484 bytes of opcodes 1, 2 and 3 match in place after field replay. A
read-only C2 capture reproduced the current body byte for byte and located
the two named results in weight-2 stack colors immediately after the shared
spacing/frame slot. Adding a named stage-4 child result to the direct form
instead moves all 79 result homes.

The direct assignments alone leave the complete owner four bytes short.
Combining them with the visible projectile-clear helper preserves the
factory windows and moves opcode 8 back to its native entry, but the
compiler branches from its last successful lookup into opcode 7 rather
than emitting a separate tail. Giving that last lookup a typed ID slot
preserves all 79 homes and gives opcode 14 its native 2,516-byte width;
its local residual falls from 2,212 to 528. Opcode 8 still emits 248 bytes
instead of 244, and the complete trial is 6,984 bytes. Keep the tracked
source until both speech tails have their native register roles and widths.
The width of opcode 21 and the stage 7 counters also remain open.

Evidence: `.analysis/dialogue-next/{c2-stack-colors,portrait-result-color-homes.log,portrait-result-and-speech-local.log,speech-eight-layout.log}`.

## 2026-11-27: native selection switches

Frontier `run-secondary-dialogue-frontier` compiles `SecondaryDialogue.cpp` as
the primary TU of the wide gameplay context. Three natural-source changes
raised raw alignment from 946 to 1,256 and register-normalized alignment from
1,724 to 1,775 of 1,848:

- All twelve character tests are `switch (g_MeshEffectSelection0)` (native
  `sub eax, 0; je; sub eax, 1; je`), and the opponent choice is
  `switch (g_StageVariant)` with a default arm, instead of `if`/`else if`
  chains.
- The opponent sprite indices are `arg < 12 ? arg + low : arg + high`; native
  compares with 12 and forms both values with `lea`.
- Opcode 10 assigns a one-bit field (`DialogueFlagBits::advanceLocked`); the
  native `xor`/`and`/`xor` on memory is the bit-field store, not a
  hand-written mask expression.

The stage-clear block now indexes `SecondaryCharacterStatistics` records
(0x68D4 bytes per character: difficulty clear counts at +0x598, stage records
`difficulty * 6 + stage` at +0x5A8) and writes each capped counter as one
full array expression, which reproduces the native memory `cmp`/`inc`. The
0x41F510 clear-value helper (`(value / 100) - (value / 100) % 10` of the
game-state field at +0x10) now has source, so the interpreter passes the
state in EAX as native does; the frontier also links the game-state address
probe. The historical result was 1,313 aligned and 1,805 of 1,848
register-normalized. The helper later became exact: the divisor reference
recovers the native `idiv` remainder path in all 37 bytes. Its current unit
is `secondary-dialogue-clear-value`.

## Exact child and sprite helpers

`456870`, `456740`, and `4566D0` now share one linked context with the real
interpreter, VM lookup and sprite binder. Independent script, sprite and file
inputs preserve the native child lookup's EBX script argument and the sprite
binder's private register convention. All three full extents (70, 34, and 36
bytes) and their eight address fields match. The previous HUD-wide context
changed those conventions when the unrelated distance-root helper acquired
an aligned result; the smaller context does not link projected rendering.

## Complete boundary and physical entry

The initial6794-byte bounding extent omitted its tables. Direct mapped-text-
attested Ghidra review and independent complete PE decoding establish:

| Component | Bytes |
| --- | ---: |
| Reachable code:1834 instructions | 6780 |
| Internal alignment | 14 |
| Alignment before tables | 2 |
| Primary27-cell dispatch | 108 |
| Stage7, stage7 and difficulty5-cell tables | 76 |
| Complete owned extent41D380..41EEC3 | 6980 |

All46 apparent foreign DATA references are owned switch cells. No foreign
interior entry remains. The next function begins41EED0 after12 CC bytes. All252
direct call sites/28 callees and both RET4 paths are reviewed. The physical
argument is the stack dialogue pointer; frame140 and EAX0/-1 returns are observed.
The single actual caller is the complete4716-byte HUD owner41B380,
calling at41BF18. Its seven-cell table and real callback are now reviewed and
maintained; see [SECONDARY_HUD](SECONDARY_HUD.md).

The partial view retains mode0, HUD-driven elapsed timer4, interpreter timer18,
wait timer2C, animation IDs40..5C,
instruction64, three position vectors68..8B, delay8C, flags90, line94,
initialization98, speaker9C and colorsA0. These are observed spans, not proof of
an original allocation size or original C++ array types. Instruction headers are
unsigned16 frame, byte opcode and byte payload length; advancement is4+length.

## All27 instructions

| Opcodes | Maintained operations |
| --- | --- |
| 0 | Conditional counter58 clear, selection50 clear, return-1 |
| 1/2/3 | Player/opponent/panel animation creation; character0/1, stage5/6 and mode2 branches retained |
| 4/5/6 | Ordered animation signals and the observed player/opponent ID clears |
| 7/8/9 | Flag helpers/events8, speaker0/1/2, four positions and four float3F8 zero stores, text-state resets |
| 10 | Replace flags bit0 from the signed payload byte |
| 11 | Lazy wait timer set, decrement, backup input tests, paused return0, sound0 and text-state reset |
| 12 | Set delay1 without inventing a stop/return |
| 13 | Player children selected by script IDs; three sprite changes per character |
| 14 | All seven stage branches, both characters, stage6/7 mode2 branches and stage7 argument>11 choices |
| 15/16 | Decode and draw the first/second text VM, then signal its existing flag helper |
| 17 | Four blank initializations, normal two-line progression or unchecked `|x,spacing,text` parsing with font2 |
| 18 | Clear the four text/annotation flags |
| 19 | Audio selection38 and HUD file43EC/script2/layer0x16 animation |
| 20 | Seven distinct boss creation paths from master file48 |
| 21 | Ordered clear setup, records, replay/menu gates and stage6/7 rewards |
| 22 | Fade duration8 for stage6 and2 otherwise |
| 23/24 | Event7 to a found portrait and, when draw.previous is null, its following draw nodes |
| 25 | Four int-to-float3F8 stores, rereading the instruction after each VM lookup |
| 26 | Set flags bit1 |

The script skip input uses backup118/124 inside the existing InputState root,
rather than the ordinary current/pressed fields. Waiting returns before advancing
the instruction and dialogue timer. Normal completion advances the real stage
timer; unknown opcodes still advance by the encoded payload size.

Sprite changes use the actual389-byte BindAnimationSprite44AB40 implementation.
The child is found by its signed script number; the following operation
binds its sprite. Existing animation script-binding APIs have different target
addresses and are not interchangeable. Natural AnimationVmId value results and
const-reference consumers retain the actual temporary lifetimes without fake
constructors, registers or frame storage.

The clear instruction writes record5A9 then5A8 with fresh index reads. It retains
wrapped32-bit bonuses, the captured statistics pointer for stage6, the later
reload for stage7, HUD4450/4454 stores, signed99999 saturation and one common
continue-menu operation. Stage7 keeps its three separate score calls. No
allocation/null guard, annotation repair or menu policy is added.

## Earlier compiler comparisons

SecondaryDialogueAnimation.cpp supplies the decoded-text41, child-ID70 and
sprite helpers34/36. Complete Ghidra/PE reviews cover every byte, return,
reference and neighbor. Decoder key77/step7 wraps while writing shared4C9A30
until decoded zero; its capacity remains unknown. Missing-parent continuation
and required-VM accesses retain the target's unchecked dereferences. An early
support link differed by two bytes in the decoder. All four helpers now have
independent exact units: `decode-secondary-dialogue-text`,
`find-secondary-dialogue-child`, `bind-secondary-dialogue-sprite`, and
`change-secondary-dialogue-sprite`.

The cold diagnostic family includes the full existing gameplay/debug/host/actor
cycle, real timer/motion, animation ID/finding/sprite/event, score and formatted
text implementations. Real formatted-text dependencies preserve its generic156-
byte contribution; no synthetic caller is added to constrain its arguments.
Only the existing real gameplay callback and the diagnostic entry use normal
COFF. The entry supplies dynamic owner pointers for compilation and is never a
runtime harness or evidence of the original TU partition.

The earlier 6,948-byte contribution included all four 27/7/7/5-cell tables,
6,734 reachable code bytes and 30 alignment bytes. Its frame was `0x13C`
instead of native `0x140`.
All252 physical call sites, per-callee counts and46 acyclic per-opcode
call/advance/return skeletons agree, including return0 versus return-1. The check
omits loop reentry and does not prove predicates, operand identities or aliases.
All454 independently reviewed address/table fields replay over the complete PDB
owner;5694 bytes still differ. This is non-exact, despite the nearby size.

The fresh complete HUD family retains6948/5694, all454 fields and the same252
calls/46 traces after typing elapsed timer4. Its diagnostic entry calls the real
HUD callback, and the HUD calls Run; there is no direct interpreter call in that
entry. The HUD callback is also normal COFF. This new support comparison grants
no primary-TU acceptance or original TU-partition claim.

The still fuller animation-execution family retains6948 bytes but changes the
frame to native140, reducing full replay differences to5357. All454 fields,
252 calls and46 static per-op traces remain. This is a real-dependency compiler
observation, not a proven original TU partition or exact acceptance. Earlier
frame13C/5694 remains a baseline; do not add padding to mimic the frame change.

The first complete normal-C++ candidate left separate marker lookups and
continue-menu calls. Sharing their actual common operations recovers the native
physical call counts. A positive guard/do-while variant gives6940/6483 and changes
the native early-return layout; it is not adopted. Reordering the complete
handlers by reviewed native entry order gives6948/5698; spelling the comparison
with current time on the left recovered both native comparison forms and gave
the 6,948-byte / 5,694-difference historical result. No inert padding, extra null
tests, volatile fields, fabricated returns or private ABI declarations are used.

In that earlier context, the affected adapter stayed exact over 11 bytes and
one field. The HUD caller now has maintained source in `src/SecondaryHud.cpp`;
its separate 4,716-byte owner remains inexact.

## Recover the portrait switch widths before tuning text registers

A fresh cold link using the 13-difference actor dispatcher gives
`RunSecondaryDialogue` 7,008 bytes and 455 linked fields. Seven of the 27
primary entries are at their native offsets. The two short text arms already
have their native lengths (88 and 91 bytes). After replaying five fields in
each, the remaining differences are the flag/color/argument schedule after
text decode. Naming the flags, speaker, color or VM at the call sites and
inside the helper leaves those bytes unchanged.

The stage switch inside opcode 14 is 28 bytes long relative to native. In
stages 1–5, four later sprite calls per stage load the master in ECX instead
of EAX; this makes each absolute load one byte longer. Stage 6 has eight of
those loads. Stage 7 already has the native width. Snapshotting the actual
file argument before computing the sprite index recovers twelve of the 28
bytes without changing the call counts. Keeping a local view of each child
and its next node in the event loop then yields a **6,980-byte** exploratory
link, but it still has shifted case entries and 455 fields. The portrait
switch and the event loops must align independently; matching total size
is not sufficient to adopt either change.

Private evidence: `.analysis/dialogue-resume/` contains the direct span
review `native-text15-16.txt`, cold comparison `native-cold-case-widths.log`,
`op14-width-causes.log`, `portrait-master-registers.log`, and the composed
results in `signal-loop-shapes.log`.

## Opcode 21 reads the replay state, not the player controller

The original loads `0x4A8EB8` at `0x41EBB1` for the replay header flag and
keeps that pointer for the stage 7 mode test. Stage 6 reloads the pointer
at `0x41EC9A` after publishing the score, before updating HUD `+0x4450`.
These are `ReplayStateView::header` at `+0x18` and `mode` at `+0x10`;
the player controller is the separate global at `0x4A8EB4`.
The corrected cold primary owner remains 7,008 bytes. At `+0x1855` and
`+0x1937`, the operands now bind to `g_SecondaryReplayCurrent`; all 455
field positions, switch entries and bytes outside those operands are unchanged.
All 30 affected exact units in 24 contexts passed. The actor dispatcher
retains its 13 strict differences, and the 7,085-byte script interpreter
retains its normalized body and all 191 field roles. See
`.analysis/dialogue-resume/replay-root-{primary,affected,script-equivalence}.log`.

The cold direct-position and
host-real-value contexts also preserve their full dialogue bodies outside the
replay operands. The joystick context instead lengthens opcode 21 from 629
to 641 bytes: it reloads replay state for stage 7 and adds a HUD reload.
Its exact joystick owner still passes. The host-real-value and joystick
contexts both emit a 6,976-byte dialogue body after the correction, but that
layout has more masked differences than the 7,008-byte primary control.
See `.analysis/dialogue-resume/replay-root-cold-support-equivalence.log` and
`replay-root-menu-clear-delta.log`.

The clear arm also calls `BeginRuntimeGameStageBonus` (`0x41F2B0`),
`EnterSecondaryGameOverPracticeMenu` (`0x42D6B0`, twice), and
`AdvanceRuntimeHudStageSelection` (`0x41F450`). Both opcode 22 calls go to
`EnqueueMenuMusicFade` (`0x42A270`). Replacing all four provisional callee
names with the real linked implementations in a warm probe leaves the
instruction layout unchanged. In the composed 6,980-byte probe, advancing
the draw node before setting its event gives opcode 23 its native 84-byte
width and brings the main table to 11 native entry positions. Opcode 24 is
still one byte short, opcode 21 is nine bytes short, and the full comparison
still has 3,812 masked differences. The real callee bindings alone do not
fix those gaps. In opcode 24 the missing byte is compiler alignment: the
arm begins one byte late (`+0x74D` instead of `+0x74C`), but both backedges
target `+0x790`. After field and exit-branch replay, the 58-byte prefix
matches; the child loop still differs in register and store order.

Reading difficulty through the game-state view at `+0x40` for the second
record write restores all five stage 6 bonus calculations: **128 bytes**
match across the five local windows, after replaying ten fields. It does
not restore their table entries to native offsets. The native HUD pointer
stays in EDI across both score calls; the candidate reloads it after the
second call even with a typed HUD view. Loading all three missing difficulty
operands reaches the native field count of 457 (159 absolute operands,
252 calls and 46 switch cells), but then the candidate reuses the original
replay pointer where native reloads it. The extra HUD reload occupies the
missing replay load's place in the count.

Private evidence in `.analysis/dialogue-resume/`: the native span
`native-record-clear-operand-roles.txt`, `replay-root-field-delta.log`,
`clear-bonus-window-roles.log`, `replay-root-difficulty-field-audit.log`,
and `portrait-event-window-roles.log`.

### Separate the stage 7 counter test from its increment

Bind the selected counter as an `int &`, then require a fresh access on the
increment only. The volatile increment control restores the native
selection registers, the memory compare and `INC [EAX]`, and the whole
75-byte stage 7 exit window at `+0x19CE..+0x1A18`. The ordinary reference
instead forwards the tested value through a register. Repeating the index
expression or making the comparison volatile does not recover the window.

Initialize the stage 6 bonus before the first score call and set the HUD
flag through `Hud()` before binding the HUD pointer for the score updates.
VC9 coalesces the two HUD reads into one but changes their allocation: in the
byte-identical debugger relink, HUD priority goes from 192 to 140 and bonus
priority from 174 to 178. The bonus now takes ESI first, leaving EDI for the
HUD. All 669 bytes of opcode 21 match at `+0x1795` after replaying its 54
fields and exit branches. The complete 6,980-byte owner still has 2,672
positioned differences after all 457 fields.

The clear arm also matches locally with the direct portrait assignments
and the typed speech lookup. Evidence: `.analysis/dialogue-next/c2-stage-six-after-flag`
and `.analysis/dialogue-next/{stage-six-hud-entry-field-roles,stage-six-hud-entry-local,compose-closed-clear-local}.log`.

### Keep the speech tails separate without reloading the renderer

In opcode 8, store the VM offset and clear the speech flag, then reset
`initialized` before `line`. Reversing just these last two stores stops VC9
from merging the successful lookup into opcode 7. Both arms now have their
native widths and neither needs a renderer reload. The resulting warm
image spans all 6,980 bytes with all 46 switch destinations at their native
offsets. Replaying its 457 field roles leaves 705 differences; opcode 14
accounts for 528, and opcode 21 still matches all 669 bytes in place.

Reversing the stores in opcode 7 instead gives the same 705 differences
and restores opcode 8's store order. To recover both orders, the two tails
need different register assignments, not another permutation of the resets.
Re-expressing the portrait operand as a typed member or a byte copy gives the
same code, and moving the clear helper to a companion LTCG object loses eight
bytes. Evidence: `.analysis/dialogue-next/{speech-tail-near-native-fields,speech-seven-reset-swapped-local,portrait-payload-member-views,clear-event-placement-in-matching-graph}.log`.

### Keep the stage 7 mode test ahead of its first operand load

The table-aligned 6,980-byte control still hoists the first sprite operand
before the mode branch in stage 7. Its two later mode-2 binds each use a
six-byte master load instead of the native five-byte EAX load. Reusing the
stage 1–6 bind helpers recovers both EAX loads in one mode-2 arm without
undoing the operand hoist. The complete owner shrinks to 6,976 bytes. Keeping
only the file-valued helper can retain 6,980 bytes while shifting the later
switch tables. Use the separate per-stage comparisons, not total length, to
judge the next branch/lifetime change. Evidence:
`.analysis/dialogue-next/{resume-stage-seven-pair,portrait-stage-seven-followup}.log`.

Reading the first operand with a four-byte copy in either branch does not
stop VC9 from hoisting it. Putting the mode-2 offset first in the addition
also leaves the paired comparison unchanged: 719 positioned differences
in dialogue and 23 in HUD. Evidence:
`.analysis/dialogue-next/portrait-stage-seven-after-factory-goal66.log`.

Moving the binder's EAX-passed ID reference between or after the stack
parameters preserves both exact callees, but grows the dialogue owner to
7,336 or 7,576 bytes. An inline adapter with the original evaluation order
still grows it and removes two distinct stage-7 child/binder call pairs.
Keep the current signature and focus on operand placement around
the mode test and child lookups. Selecting the bias before adding it grows
this paired control by four bytes (eight with an explicit branch). Keeping
the addition inside each conditional arm and passing the mode by reference
both tie at 719 for dialogue and 23 for HUD. See
`.analysis/dialogue-next/stage-seven-bias-join.log`.
Evidence: `.analysis/dialogue-next/{portrait-binder-formal-order,portrait-binder-adapter}.log`.

On the current source, binding only the final master slot by reference takes
nine differences out of the full dialogue comparison but moves the HUD from
23 to 105. The middle slot takes the dialogue to 6,992 bytes. Separating the
last speech lookup without moving the clear helper loses four bytes and
shifts the tables. Using the reviewed HUD and player fields instead of byte
offsets leaves both owners unchanged. Keep the existing call-site grouping.
Evidence: `.analysis/dialogue-next/{portrait-current-master-slot-fields,portrait-current-master-slot-hud,speech-current-result-and-reset,dialogue-hud-and-player-members}.log`.

With the current verified movement object, the tracked dialogue/HUD pair
reproduces 2,852/23 positioned differences. The separate portrait control
still reaches 705, but its HUD grows to 4,860 bytes and loses two renderer
loads. Expressing stage 7 as a mode switch grows the dialogue owner by four
bytes; the ordinary-mode early exit keeps the extent but moves nine switch
entries. A typed first operand and a direct first sprite expression tie the
705-difference comparison. In the 719/23 pair, binding the first operand or
instruction before the stage switch or inside each arm leaves both owners
unchanged. Keep the direct call boundary and the paired HUD comparison.
Evidence: `.analysis/dialogue-next/{portrait-stage-seven-control-edges,portrait-stage-seven-current-control-local,portrait-first-binds-paired-current}.log`.

### Restore the wait width with the renderer passed by value

In the by-value renderer control, `wait.current <= 0` makes VC9 initialize
the completion zero before the timer call and also use it for the entry
compare. That shortens opcode 11 by one byte and shifts the following stage
arms even though the full owner still spans 6,980 bytes. Testing the same signed condition as `< 1` separates
the initial comparison from the completion zero. The 145-byte wait arm and
all 46 switch destinations then align. The wait arm's 14 remaining differences
are its comparison encoding and the exchanged EBX/EDI roles for the timer
pointer and zero. The portrait and stage-clear arms keep their previous
local comparisons, and the HUD in the same warm image is 23 bytes off.
Evidence: `.analysis/hud-next/{dialogue-value-literal-one-wait-side,paired-literal-one-roles,paired-literal-one-arms}.log`.

### Preserve the entry and the matching switch arms

The cold control already matches the 154-byte entry through `ret 4`, after
replaying the backup input word, timer scale and `AdvanceStageTimer` call.
The adjacent dispatch and common instruction-advance path also match locally
through `+0xD7` after rebasing the main switch pointer. Its actual table is
still at `+0x1AA8`, not native `+0x1A8C`. The full local bodies of opcodes
4, 5, 6, 12, 18, 19, 20 and 26 match after replaying their fields and exit
branches; only some already start at native offsets.

The 731-byte opcode 17 has 27 local differences after replaying its 42
fields and exit branches. In its two ordinary text paths, the native lookup
pushes the ID from EDX before loading the renderer into EDX; the candidate
loads the renderer first and pushes from EAX. The last two differing bytes
are the reset order: native stores `line` (`+0x94`) before `initialized`
(`+0x98`), while the source's chained assignment emits the reverse. The
same order mismatch appears in opcodes 7, 8, 9 and both wait-reset paths in
11. Opcodes 7 and 8 also pop the incoming x87 zero before their first flag
call and reload it just before the first offset store. The candidate keeps
the incoming zero live across those calls. In opcode 8, a six-byte branch
into opcode 7's store on the final successful lookup, rather than the
native two-byte local branch, makes up for the four missing x87 bytes.

Evidence in `.analysis/dialogue-resume/`: `dialogue-entry-role-replay.log`,
`dialogue-arm-local-replay.log`, `op17-text-schedule-aligned.log`,
`dialogue-line-reset-order.log`, and `speech-reset-native-cold-schedule.log`.

### Scope the panel result to recover the next factory arms

Capturing the panel's `AnimationVmId` before publishing its word changes
factory return-home allocation elsewhere in the switch. With the scoped wait
timer, line-before-initialized resets, and a typed event store before advancing
opcode 24's node, the warm `dialogue-compose-panel-wait-event24` keeps the
6,980-byte extent and reaches 15 native primary entries. Opcodes 2 and 24
match at their native entry offsets over 354 and 94 bytes respectively,
including 19 and two replayed fields. Opcode 1 is now two bytes off, both in
character 1's result home (`+0xBC` instead of `+0x10C`). The panel's own
40-byte opcode 3 still uses a non-native result home; naming the character 1
result directly loses the opcode 2 match. The composition is still inexact,
with 455 fields and 3,364 masked differences. See
`.analysis/dialogue-resume/dialogue-best-window-composition-roles.log` and
`dialogue-home-window-probes-roles.log`.

Byte-identical debugger relinks show that the unscoped panel control already
has all 79 native hidden-result addresses. The named panel ID increases the
weight of its four-byte stack color from one to two without changing the
80-color, `0x140` frame. Stack sorting moves the panel to `+0x20`, player
script `0x47` to `+0xBC`, and two opcode 14 child results. Named words and
inline publication preserve all 79 addresses but do not preserve the opcode 2
match. See `dialogue-result-home-mapping.log`,
`dialogue-hidden-result-addresses.log`, and `dialogue-panel-word-addresses.log`.
The stage 2 portrait file reads share one early address virtual; both traces
clear that base before stack packing, although final master-load registers
differ. Compare the late lowering and scheduling rather than infer those
registers from the early file-value colors.

A separate diagnostic links the real clear/fade callees and makes the score
callee opaque to LTCG. That keeps the HUD pointer across the score calls and
restores the replay reload, pairing all 457 native fields. It still has 5,501
positioned byte differences after field replay, and the HUD stays in ESI
rather than EDI. This isolates the cross-call optimization without changing
the maintained LTCG context. See `replay-root-followup.log` and
`clear-score-opaque-hud-lifetime.log` in the same directory.

## Session-state phase flag (0042F540)

The controller caller at 42BF30 queries the dialogue session's state
pointer at +8 and checks bit 1 of its nested +4 flags. The native
27-byte owner has two plain RETs and one absolute address field.
Maintained source is `src/SecondaryDialogueStateQuery.cpp`. A scoped,
cold-pinned VC9 normal-COFF reconstruction reproduces the full
**27/27 bytes** with the single DIR32 global pointer bound to
`g_SecondaryDialogueSession` at `0x4A8E88`. Canonical unit:
`secondary-dialogue-state-flag2`; original source/TU provenance is open.

## Complete dialogue constructor (2026-12-02)

The previously unmapped `0x41CFE0..0x41D298` owner now has complete natural C++
in [SecondaryDialogueInitialization.cpp](../src/SecondaryDialogueInitialization.cpp).
Its 697 bytes contain 218 instructions, 16 calls and 24 independently reviewed
fields, with one RET4 and seven following CC bytes. There is no table or foreign
interior entry. The allocating caller at 41D2A0 confirms the 0xAC object size,
script-pointer argument, private EDI receiver and returned object pointer.

The constructor preserves the three embedded timer constructors before the
whole-object memset, then resets them and stores the script. It creates file
scripts0..3 at layer22 and performs two independent ID lookups per VM to set
bytes41C/41D to16. Three positions start at `(8,0,0)`; colors are F8F08F,
8088FF and D8D8D8. It clears scene projectiles with filter0, captures each
object's next pointer before its virtual `Clear(0,0)`, and calls the reviewed
125-byte actor-cleanup boundary. State1 objects are skipped in the virtual loop.

Keep the spell-overlay file slot as a reference across the four VM factories,
not as a single pointer snapshot. The cold 697-byte contribution retains all
24 field roles and improves from 334 to 292 positioned differences (295 to 257
masked). With the fields replayed diagnostically, the 350-byte window at
`+0xEC..+0x249` matches, including the annotation factory results and the
vector scratch. Strict replay still rejects nine displaced field sites.
The candidate saves EBX at `+0xEB` instead of at entry and restores it before
walking the cleared objects; fix that lifetime before changing the vector
construction again.

Using a shared result object grows the constructor to 699 bytes. A constant
vector reused for all three positions folds the x87 scratch and shrinks the
body to 647. The file-slot edit preserves the four file loads and eight ID
lookups. All seven exact consumers pass in their six cold contexts; the
actor dispatch and dialogue-start frontiers are unchanged. Evidence:
`.analysis/dialogue-next/{constructor-file-slot-cold-roles-goal43,constructor-file-slot-cold-consumers-goal43,constructor-file-slot-consumers-remaining-goal43}.log`.

A read-only C2 trace explains the extra four-byte frame slot. The script argument
shares its stack home with the first/third returned IDs; the second/fourth need
a local slot at -16. The three vector temporaries share a 12-byte home at -12.
Native reuses the script home for all four ID results and has a 0x0C frame;
source has 0x10 and moves EBX save/restore inward. The debugger/ordinary control
reproduces all 6,278 text bytes. Named/scoped IDs and an inline word-returning
factory worsen the full owner to698/711 bytes; vector constructors and const
return forms do not improve it. The real allocating caller is now reconstructed below; the ID-result gap
persists in that call graph.

Evidence: `.analysis/secondary-dialogue-initialization-review-20261202d.txt`,
`.analysis/secondary-dialogue-init-caller-and-actors-review-20261202d.txt` and
`.analysis/secondary-dialogue-init-native-fields-20261202d.json`. Cold build:
`.analysis/secondary-dialogue-init-checkpoint-cold-20261202d.log`; full diagnostic:
`.analysis/secondary-dialogue-init-checkpoint-cold-20261202d-full-replay-20261201.json`.
Stack trace: `.analysis/compiler-vc9/dialogue-initialization-stack-20261202d.txt`.
Controls: `.analysis/secondary-dialogue-init-{objects,vectors,id-lifetimes}-20261202d.log`.
The original nominal class and TU ownership remain open.

Two receipt-verified actor links emit the constructor as a 697-byte support
contribution with all 24 fields at native sites and 57 positioned differences.
All four factory results reuse the incoming script slot in those links. The
remaining differences come from a `0x14` frame instead of `0x0C`, the resulting
stack operands, and the third position's Z store moving from `+0x279` to
`+0x249`, ahead of text-state initialization. Start with those differences
rather than moving the factory results again. Evidence:
`.analysis/dialogue-next/{constructor-in-rebuilt-actor-consumers-goal64,constructor-actor-frame-uses-goal64}.log`.

Capturing the third vector, initializing the text state, then copying that
vector restores the native Z-store position. The real-caller warm link has
25 differences, all in the frame allocation and stack operands; all 24
fields still replay at native sites. Putting the constructor object first
in the same link gives the same result. Scalar float assignments instead
remove the third vector scratch and shrink the body to 680 bytes. The
maintained source is unchanged while the frame is investigated. Evidence:
`.analysis/dialogue-next/{relink-constructor-copy-goal64,relink-constructor-scratch-goal64}.log`.

### Construct the portrait position values

The C2 trace found only two stack colors: the incoming script slot shared
by all four VM results, and one 12-byte color shared by the three position
temporaries. C2 gave that color eight-byte alignment for the aggregate
return values. Constructing the three-float values directly gives the
native `0x0C` frame and all native stack displacements. Copy the third
position after the text defaults to keep its native final Z store.

The pinned cold link `SecondaryDialogueInitializationActorCaller` uses the
reduced actor-dispatch graph with the constructor as its primary source.
Strict replay matches the complete 697 bytes and all 24 fields with zero
differences. The smaller standalone initialization and start-dialogue
links still differ because they select other code generation for this
owner. All seven affected exact consumers passed cold replay in six link
contexts. Evidence:
`.analysis/dialogue-next/{constructor-real-caller-goal65-colors,constructor-color-control-proof-goal65.log,constructor-value-smaller-links-goal65.log,constructor-value-canonical-goal65-strict.json,constructor-value-affected-goal65.log}`.

## Complete replacement and actor cleanup paths (2026-12-02)

The two actor cleanup routines now replay exactly in separate cold links:
`ClearSecondaryDialogueActors` has 125 bytes in `SecondaryDialogueActorCleanup`,
and `ClearSecondaryHostActorsByGroup` has 135 bytes in `SecondaryHostActorsByGroup`.
Each replays four fields. Keep the outputs separate because the entry probes
carry different callers. Evidence: `.analysis/dialogue-next/separate-cleanup-entry-cold-goal27.log`.
The table below records the earlier comparison.

[SecondaryDialogueLifetime.cpp](../src/SecondaryDialogueLifetime.cpp) now covers
all 181 bytes at 41D2A0. It captures the HUD and old dialogue, calls the existing
101-byte destroy body, frees the allocation and clears the field. A new 0xAC
instance receives a script address from the eight-byte table at HUD+443C:
`base + words[index*2+1]`. The lookup stays inside the new expression so its
loads follow allocation. The function publishes the instance, writes its mode,
publishes `index+1` at 4A5730 and clears 4A5738 when that value changes. Source
retains the observed unchecked null-result path.

[SecondaryDialogueActorCleanup.cpp](../src/SecondaryDialogueActorCleanup.cpp)
covers the separate 125-byte owner at 412880. It captures the master and each
next node before calling the VM factory. Actors matching A0/C0400 are skipped
unless 100 overrides the exclusion. Script/file settings at manager+2584/+2588
control a positioned VM at world position+1070, layer 3. The actor's live flags
then receive 200000, and the captured master's timer at+50 advances after the
loop. The file lookup deliberately re-reads the global master.

| Contribution in the focused cold producers | Native bytes | Current bytes | Diagnostic fields | Differences |
| --- | ---: | ---: | ---: | ---: |
| StartSecondaryDialogue | 181 | 188 | 10 | 149 |
| ClearSecondaryDialogueActors | 125 | 121 | 4 | 120 |
| Constructor, as a support contribution | 697 | 697 | 24 | 334 |
| Existing destroy body, as a support contribution | 101 | 101 | 8 | 0 |

In those focused links, strict replay rejected both contribution sizes.
The startup owner's ten fields include its owner-named EH
pointer; this is an address-field binding, not a separate handler-code claim.
Native review finds 56/41 instructions, one return each, no tables or foreign
interior entries and 11/3 following CC bytes outside the spans.

An address-returning producer retains startup's stack index and RET4. A
call-only producer specializes the index into EBX. Member, unsigned-index and
register-hint controls retain the 188-byte frontier; boolean/int progress
snapshots add unwanted instructions. `/Os` introduces external EH prolog/epilog
calls absent from native and is rejected. For cleanup, while/do loops yield 119
bytes; a script snapshot and no-argument stdcall control retain 121. Keep the
original traversal. In those controls, the startup gaps were the early EBP
index, argument-slot reuse and shared EDI zero. Adding the real caller and
cleanup did not change the constructor's returned-ID homes.

Build: `.analysis/secondary-dialogue-lifetime-two-contexts-cold-20261202e.log`.
Full diagnostics: `.analysis/UNIT-cold-20261202e-full-replay-20261201.json` for
`start-secondary-dialogue` and `clear-secondary-dialogue-actors`.
Support reports: `.analysis/secondary-dialogue-{init,destruction}-lifetime-cold-20261202e-full-replay-20261201.json`
and `.analysis/secondary-dialogue-actor-cleanup-real-caller-cold-20261202e-full-replay-20261201.json`.
Native fields: `.analysis/secondary-dialogue-lifetime-native-fields-20261202e.json`;
Ghidra: `.analysis/secondary-dialogue-init-caller-and-actors-review-20261202d.txt`.
Controls: `.analysis/secondary-dialogue-lifetime-{first-build,second,shapes,index-trials,size}-20261202e.log`
and `.analysis/secondary-dialogue-actor-cleanup-{first,loops,stdcall}-20261202e.log`.

### Read the script-table offset before forming the address

The constructor's actor caller link also restores the 181-byte extent of
`StartSecondaryDialogue`. Its only remaining differences were five register
bytes in the script lookup at `+0x67`. Reading the table entry into an offset
before forming `offset + data` puts the base in ECX and the result in EDX,
as in the original. A typed table index alone did not change the registers.

The cold `SecondaryDialogueLifetimeActorCaller` link matches the complete
181-byte primary-TU contribution and all ten fields, including the
owner-named exception-handler address. Startup and all eight affected exact
consumers passed cold replay in eight link contexts. The emitted cleanup and
handler also match in the [separate EH comparison](ORIGIN_BOUNDARY_REVIEW.md#c-unwind-actions-and-static-lifetime-callbacks). Evidence:
`.analysis/dialogue-next/{start-in-cold-constructor-caller-goal65.log,start-dialogue-script-table-goal65.log,start-dialogue-script-table-primary-goal65.log,start-dialogue-canonical-goal66-strict.json,start-dialogue-value-affected-goal65.log}`.

## Complete game-state progress setter (2026-12-02)

`SecondaryStageProgressView::SetProgress` at `0x419790..0x41979F` is now exact
over all sixteen bytes: five instructions, one local conditional branch and
one RET, with no address fields or owned data. The sole observed call at
`0x41672E` passes the game-state object `0x4A56E0` in EAX and next progress in
ECX. Object offsets `0x50` and `0x58` agree with the existing progress and
dialogue-counter globals at `0x4A5730`/`0x4A5738`. This setter always publishes
progress and clears the counter only when progress changes.

The natural source writes progress in both branches, allowing VC9 to hoist the
common store between CMP and JZ. A bool snapshot retains SETNE/TEST and grows
to 21 bytes; an integer previous-value snapshot takes 18. The generic dynamic
caller recovers the actual private registers without an ABI annotation.
The new partial view does not change the shared game-state declarations.

Direct hash-attested review:
`.analysis/secondary-motion-mode-full-review-20261202ie.txt`;
independent full PE/branch/return/caller/neighbor review:
`secondary-stage-progress-native-review-20261202if.json`.
The following four bytes decode as a getter and lie outside the reviewed setter. Cold pinned
VC9 RTM `/O2 /Ob1 /EHsc /GL` proof authenticates the unique complete public
primary-TU PDB contribution, current receipt and PE/MAP/PDB identity:
`.analysis/secondary-stage-progress-final-{cold-20261202ih.log,strict-20261202ih.json}`.
The new source/header/probe select no existing exact consumers:
`secondary-stage-progress-existing-exact-consumers-20261202ih.log`.
Controls: `secondary-stage-progress-store-controls-20261202ig.{py,log}`.

### Real actor cleanup in the constructor context (2026-12-14)

The 697-byte constructor frontier now links SecondaryDialogueActorCleanup
and StageTimer, so its final actor-clearing call resolves to the maintained
implementation. The complete owner retains 181/218 aligned instruction
keys and 24 fields. Direct ID-word assignment, named result reuse,
script snapshots and position-copy trials do not improve the hidden-result
and stack-slot differences. The constructor source and its exact consumers
are unchanged.
Evidence: `.analysis/gpt-web-20261214m/dialogue-real-cleanup-diag.log`.

## Stage clear control flow (2026-12-24)

The stage 6 and 7 arms test `replay->mode != 1` first and call
`EnterSecondaryContinueMenu` in their `else` branches. VC9 then places the
shared call where native has it, without a `goto`. Opcode `22` tests
`g_StageVariant != 6` first.

In opcode 21's stage-seven tail, binding the selection index before the
statistics pointer restores the opening sequence through the difficulty
add at arm offset `+0x25F`. Binding the resulting count by reference makes
VC9 load, increment and store the count through ECX, rather than compare
and increment it in memory as native does. The array-pointer variant keeps
the memory increment but uses a separate byte stride (`0x68D4`) instead of
the native word stride (`0x1A35`). Neither improves the whole owner.

Evidence: `.analysis/dialogue-next/{stage-seven-index-before-stats-window,stage-seven-counter-address-fields,stage-seven-clear-count-word-index-window}.log`.

With the paired dialogue/HUD control, testing the counter through a reference
and incrementing the indexed cell recovers both the memory compare and
`INC [EAX]` without a volatile read. The three statistics inputs move out of
EAX/ECX/EDX order, adding two bytes to this exit and moving two dispatch
entries. A difficulty snapshot gives 895 positioned differences over the
full 6,980 bytes, with 457 fields and HUD still at 23. A direct reference
increment grows to 6,984 bytes. Neither is better than the private 719/23
pair, but the memory operations now have an ordinary-source control.
Evidence: `.analysis/dialogue-next/{paired-array-stage7-side,paired-ordinary-counter-forms,paired-counter-array-shapes,paired-counter-selection-composition}.log`.

Keeping the clear helper outside the dialogue TU loses early dispatch
alignment in the paired control. Marking the separate declaration or
definition `noinline`, or giving the helper a dedicated LTCG object, all
produce the same 6,972-byte dialogue: 15 of 46 destinations align and 4,699
bytes differ after pairing all 457 fields. The clear helper's own 70 bytes
still compare equal after its two fields, and the HUD stays at 23. An ordinary
same-TU definition also gives 6,972 bytes, with or without `noinline` or
`nothrow`. Only the private `inline` plus `noinline` combination retains the
6,980-byte layout in this comparison. Only speech opcodes 7 and 8 lose width:
without `fstp` before the clear and `fldz` at the lookup, each is four bytes
short and all following opcode starts are eight bytes early. Enabling FP
environment access or FP exceptions on the separate clear leaves the same
result. Evidence:
`.analysis/dialogue-next/{separate-clear-case-widths,separate-clear-speech-side,separate-clear-fp-call-state,ordinary-same-tu-clear-goal57,ordinary-same-tu-clear-goal57-nothrow}.log`.

Naming the text-offset zero before dispatch or binding the first destination
by reference does not restore opcode 7's missing four bytes in the maintained
link. Moving only the clear definition into the dialogue TU also worsens that
body, though strict comparison independently matches the relocated helper's
70 bytes and both fields. The paired portrait control with a non-volatile
stage-7 increment retains 6,980 bytes, 895 positioned differences, and the
23-difference HUD. Use it to evaluate further TU grouping changes without
changing the current 2,852/23 baseline. Evidence:
`.analysis/dialogue-next/{speech-offset-scope-and-factory-width,co-located-current-speech-goal,co-located-paired-stage7-goal}.log`.

The same 895/23 control reproduces in the 37-support link. The stage-clear
arm is two bytes long, shifting only entries 0 and 22. Row-pointer and
word-stride counter variants grow the full body to 6,984 bytes. Naming the
plain lines' font and color separately reproduces the original first-line
register order mismatch in both graphs. The next larger target in the
paired control is opcode 14: its entry and all 2,516 bytes are in place,
but its window has 494 masked differences. Evidence:
`.analysis/dialogue-next/{dialogue-core-paired-counter-goal42.log,dialogue-core-plain-style-goal42.log,dialogue-core-paired-entry-deltas-goal42.txt,native-line-style-window-goal42.txt}`.

Portrait stage 7 accounts for 212 differences in its 610-byte window after
local field replay. Naming the first mode-2 child grows the complete owner
by 44 bytes and moves earlier stages. Naming the first normal-mode sprite
operand ties the baseline whether it is a value or a reference. Capturing
the master slot by reference does not improve the paired interpreter and
moves the HUD to 105 differences. Keep the two existing call forms.
Evidence: `.analysis/dialogue-next/{portrait-core-stage7-goal43,dialogue-core-portrait-binders-goal43}.log`.

### Recover the stage-clear arm in the configured link

Bind the selected character's clear counter once. Compare its value, then
increment that same cell through a volatile lvalue. This preserves the native
memory compare and read-modify-write. Making the comparison volatile as well
changes the statistics load and does not recover the arm.

That cold 6,980-byte dialogue had 2,686 positioned differences after all
457 field roles, down from 2,852. Opcode 21 matches its complete 669-byte
window at `+0x1795` after rebasing its 54 fields and exit branches. Opcode 22
and the final exit are back at their native offsets. The companion HUD
still pairs all 106 fields with 23 differences. All 41 affected exact units
passed cold replay in 35 link contexts. At that checkpoint the
719/23 comparison still required a private same-TU clear control.
Evidence: `.analysis/dialogue-next/{stage-clear-counter-canonical-roles,stage-clear-counter-canonical-local,stage-clear-counter-canonical-hud,stage-clear-counter-consumers,stage-clear-counter-compose-current}.log`.

### Put the clear event definition in a shared header

The 719/23 control does not need a definition buried in the dialogue source.
A shared `inline` plus `noinline` definition keeps both speech arm widths, all
46 table destinations and the separate 70-byte clear contribution. It works
at the top of the file as well as at the old definition site. The two pause
menus and ending interpreter also match in the warm links with the new
`ClearSecondaryProjectileHitEvent` spelling. Using the shared definition
without the paired portrait and speech changes instead gives a 6,988-byte
dialogue, so the source changes need to travel together.

The minimal damage probe still emits the right 70 bytes, but its caller
object now owns them. The dialogue graph emits them as a complete primary-TU
contribution. Retaining the old unused declaration during the migration
leaves `SecondaryDamage.hpp` unchanged; only the callers and old definition
TU need new inputs. Evidence:
`.analysis/dialogue-next/{clear-shared-header-goal68,clear-shared-header-consumers-goal68,clear-shared-renamed-goal68,clear-event-renamed-consumers-goal68}.log`.

The cold `RunSecondaryDialogueCore` link reproduces 719 positioned differences
in 6,980 bytes, down from 2,686, and the HUD remains at 23. The dialogue's
masked comparison drops from 2,057 to 611: 1,515 positions recover and 69
new ones differ. The clear event passes strict comparison, with all 70 bytes
and both linked fields. All 85 affected exact units passed across 60 cold
contexts. Dialogue's largest remaining window is opcode 14: 528 differences
in 2,516 bytes after local field replay. Evidence:
`.analysis/dialogue-next/{clear-event-canonical-goal68-fields.log,clear-event-canonical-goal68-masked.json,clear-event-canonical-goal68-strict.json,clear-event-canonical-goal68-hud.log,clear-event-affected-goal68.log}`.

In portrait stage 7, each mode-2 path's last two master loads use ECX
rather than EAX. Losing the accumulator encoding adds one byte per load
and moves the following calls by one and two bytes. The ordinary arm
then makes up those two bytes: the initial operand has already been
loaded above the branch, and its first master load is one byte longer.
The first ordinary bind still reaches its native call site. Recover the
operand placement and master registers together to preserve both arm
widths. In the saved two-binder control, the mode-2 child `0x40` bind at
`+0x1399` has its native 41-byte width and just three register differences:
ECX holds the operand instead of EDX. The corresponding child `0x2C` bind
still has the six-byte master load. The four ordinary follow-up binds in
the cold image already differ by only four bytes in 200. Leave their
source alone while correcting the mode-2 setup. Evidence:
`.analysis/dialogue-next/{stage-seven-shifted-mode-bind-goal72,portrait-field-site-audit-goal69,stage-seven-bind-windows-goal73}.log`.

After the scoped replay, the typed first plain-line lookup, stage-one
opening value and stage-seven late-operand snapshots all tied 719. Passing
the final portrait file by value kept the extent but moved switch cells,
raising the residual to 3,707. The two stage-seven binders recover EAX for
both late loads on one selection path but shorten the complete owner by
four bytes. Adding the interpreter's real polar and angle objects instead
changes both owners substantially: dialogue emits 6,584 bytes and HUD
4,840. Keep the existing dialogue link. Evidence:
`.analysis/dialogue-next/{post-clear-overlay-full-roles-goal77,stage-seven-after-plain-goal73,dialogue-with-real-interpreter-math-retry-goal77}.log`.

The interpreter's time-word change rebuilt several callers without changing
any of the 2,491 bytes in the seven portrait arms after rebasing their calls,
global loads and common exit. Nine current cold links agree on those arms,
including the 6,952-byte dialogue bodies. Three alternative links have the
native 6,980 bytes and 457 fields but replace a replay-state reload in
opcode 21 with an extra HUD load; only 32 of their 46 table destinations
align. Use `RunSecondaryDialogueCore` for portrait experiments rather than
changing caller graphs. Evidence:
`.analysis/dialogue-next/{passed-dialogue-contexts,passed-dialogue-portrait-bytes}-goal83.log`.

### Separate the final portrait load order from its register choice

In the 14 final binds of stages 1–6, the maintained source already gets the
five-byte EAX master load. It is four bytes late because VC9 adds and pushes
the sprite operand before loading the master. Passing the instruction or
its raw operand into the final binder restores the master load's local
position but assigns it to EDX or ECX respectively, costing a byte per bind.
The whole owner grows to 7,008 or 6,992 bytes, with all 457 roles still
paired. A two-member selection aggregate ties the raw-operand form. The
next useful probe needs to put the sprite operand in EDX *and* preserve the
master in EAX, rather than just moving the load earlier.

Naming the document as a typed slot does not change that tradeoff. Slot
and operand references together tie the 6,980-byte, 719-difference cold
shape. Capturing the raw operand by copy or value, or specializing the slot
binder by child and bias, still emits 6,992 or 7,008 bytes. All 457 roles
pair in the longer links, but only 21 of 46 table destinations align.
Evidence: `.analysis/dialogue-next/{final-portrait-slot-live-range-goal143.fields,final-portrait-captured-operand-goal144.fields}.log`.

Reading either the master slot or its document field through a volatile
lvalue produces the same 6,992-byte body after replaying 457 fields. At the
first final bind, both restore the master load at `+0xC62` but put the
master in ECX and the operand in EAX. Delaying the bias until after the
child lookup spills the operand and grows the owner to 7,268 bytes.
Neither approach recovers the native EAX/EDX pairing. The cold link with
the movement patch retains 6,980 bytes, 719 positioned differences, and
all 46 native table entries. Evidence:
`.analysis/dialogue-next/{final-portrait-master-order-audit-goal204,final-portrait-master-equivalence-goal204,final-portrait-master-observation-goal204.fields}.log`.

In stage 7, routing the first ordinary bind through a separate inline
helper did not undo the early operand load in the two-binder control.
Keep the maintained stage widths while investigating mode-2 register choice.
Evidence: `.analysis/dialogue-next/{final-portrait-first-binder-width-goal106,portrait-final-instruction-stage-budget-goal105,stage-seven-normal-operand-goal106.fields,portrait-final-binding-value-goal107.fields}.log`.

### Use the stored animation IDs for text offsets and positioning

In opcode 25, passing the four stored animation IDs by typed reference
retains the native lookup and float-store order. The complete 135-byte arm
matches, as do the neighboring 84- and 94-byte signal arms (opcodes 23 and
24). Using the same ID view for the speech positioning calls improves
opcodes 8 and 9; opcode 7 gains six differences. Keep the four offset reads
separate: they reread the instruction after each VM lookup.

The cold owner remains 6,980 bytes with all 457 fields replayed and all 46
table destinations aligned. The strict comparison drops from 719 to 667
differences (63 recovered, 11 new); the masked residual drops to 559. The
70-byte clear helper remains exact and the HUD is unchanged at 23 differences.
The portrait arm is unchanged at 528; reading its operand through a volatile
lvalue did not recover the mode-branch placement in the full-width control.
Evidence: `.analysis/dialogue-next/typed-position-core-cold.{strict.json,fields.log,hud.log}`
and `.analysis/dialogue-next/{typed-position-cold-byte-budget,ordered-portrait-operands-and-wait}.log`.
