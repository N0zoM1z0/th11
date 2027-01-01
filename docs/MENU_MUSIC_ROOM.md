# Complete music-room menu owner

`UpdateMenuPage0D` at `0x004408F0` now has complete natural C++ source in
`src/MenuMusicRoom.cpp`, with three required parsing/position operations in
`src/MenuMusicRoomSupport.cpp`. Source presence does not establish exact codegen,
original class/TU identity, native product closure or runtime behavior.

## Target ownership

Direct mapped-text-attested local Ghidra review, full instruction export,
incoming references, neighboring bytes and independent original-PE CFG establish
`0x004408F0..0x0044135B`: **2668 bytes**. This contains708 reachable instructions /
2641 code bytes,11 layout bytes and the four-cell16-byte switch table at44134C.
The old2650-byte inventory stopped at the last RET and omitted the owned terminal
alignment/table. The four apparent exterior interior entries are table DATA
references. Six plain RET/EAX0 paths belong to the function; four CC separate the
following441360 owner. Actual menu input is EAX, not Ghidra's ECX hypothesis.

There are42 physical calls to20 destinations. The94 address fields include the
switch operand and all four table cells. RGB values00FFFFFF and008080FF are
numeric constants, not DIR32 addresses; six such operands were excluded from
the initial100-field heuristic. Internal branch displacements remain bytes in
the complete comparison. No target instruction dump is public.

| Required support | Reviewed full span | Bytes | Observed private inputs/return |
| --- | --- | ---: | --- |
| SkipMenuMusicLine |441360..44139A|59|EAX cursor/EDX count; EAX cursor/plain RET|
| CopyMenuMusicLine |4413A0..4413F8|89|ECX cursor/EDI count/stack destination; EAX cursor/RET4|
| TweenMenuMusicPosition |441400..4414DE|223|EAX VM/ECX target/EDX initial; plain RET|

These full bodies have no foreign interior reference or table. Their following
CC gaps are 5/7/1 bytes. All three support functions have strict exact units.
Source uses ordinary stdcall signatures and keeps /GL.

## Operations retained from the target

On opening frame1, the page selects the first item, starts the menu/music
animations, conditionally creates the ASCII footer, and loads `musiccmt.txt`.
A record begins with an at-sign, then supplies a filename, title and eight
comment lines. Other lines, including hash comments, are skipped. Both readers
share the loader's remaining-byte cell, consume CR/LF runs and return the cursor.
Copying replaces the delimiter with NUL and uses the original unbounded strcpy.
The marker's advance does not separately decrement the count. EOF access order,
missing-file cleanup and unchecked array indexing are preserved.

The additional menu view records20 physical track-ID cells at60C, eight comment
IDs at65C, count/comment state at680..68C,32 filename slots of40 bytes at690,
32 title slots of42 bytes atE90 and32 groups of eight42-byte comment slots at16D0.
These physical spans do not establish safe parser bounds. Scroll index58D0 and
owned file-buffer pointer5B6C remain independent. Existing menu/header layouts
and accepted source files are unchanged.

Frames below10 create two track entries at a time, without a new lower-frame
clamp. The visible window contains ten rows. Coordinates use float 64.0 for x and
double96/20/4 arithmetic, with explicit float destination rounding. The selected
row shifts x by4. Movement snaps when absolute rounded y difference is at least
float40, otherwise it starts the real four-frame/mode0 tween at VM90. Its two
control vectors read the mutable global at4C326C; they are not hard-coded zeros.
The displayed position is VM3DC, distinct from the existing secondary-actor
position view at3E8. Visibility bit2 and short events2/3 follow the selected row.

Both opening and active states refresh one of eight comment lines on even
frames. Unheard tracks first display the eight warning strings from4A7D80 in
color008080FF; the next confirmation permits playback. Cursor movement clears
the pending warning only after all eight lines have been refreshed. Playback
retains optional sound command4, command2 and the native write to statistics
byte2DDFA itself, rather than inventing a selected-track index there. Confirm
returns before testing cancel. Cancel frees the text buffer, pops selection,
signals all track IDs and comment trees, and starts the closing timer. After10
frames, closing stops both animations, signals the footer, returns to page1,
loads title music, calls `StartSecondaryGameplayAudio` at `0x42A150` with
both arguments zero, and pops history again. That helper marks the indexed
heard byte after enqueueing playback. The two filename requests call
`QueueMusicWaveRequest` at `0x42A0D0`.

## Compilation and open gaps

The context is the frontier unit `menu-music-room` in `config/match-units.toml`.
It uses the pinned VC9 RTM21022 profile and real controller callback route,
with43 support sources and the existing two normal supports; established linked owners retain /GL.
Cold source/tool/producer/PE/MAP/PDB receipts bind the diagnostic image. Existing
accepted source inputs remain byte-for-byte unchanged, so no canonical family
requires rebuilding solely for this added diagnostic context.

The first source contribution was2440 bytes/661 instructions, with93 replayed
fields and2519 full differences. It generated44 calls because two native inline
state/timer transitions were emitted as extra calls. The retained source now
spells those observed inline transitions and shares the real file-size cell.
That restores42 calls/six returns and the complete four-cell table, producing
2584 bytes/677 instructions/93 fields and2506 full differences. The missing
native field is a second renderer-global read in the inlined two-list lookup;
source caches that pointer. Filename still used a stack argument because the
loader body was absent. The initial43-support context includes its existing real source and canonical
supporting callers. This restores filename-in-EAX at the loader call, while
full size/difference/field counts remain2584/2506/93. Thus the specific loader
argument choice is resolved, but it does not explain the whole-owner gap.

| Complete contribution | Native bytes | Source bytes | Full differing bytes | Replayed fields |
| --- | ---: | ---: | ---: | ---: |
| Music-room primary, earlier typed-selection candidate |2668|2680|2416|94|
| Required skip reader, **strict exact** |59|59|0|0|
| Required copy reader, support only |89|90|79|0|
| Required position tween, support only |223|213|193|4|

A used `double distance = fabs(delta)` now retains the library result type,
while the input delta remains float. Pinned VC9 emits the same native sequence
of DWORD delta store/reload, FABS, DWORD absolute-value store/reload, float40
comparison and parity branch. Nevertheless the nominal double local changes
stack alignment: that earlier primary had698 instructions/2624 reachable bytes,
8 layout bytes and all16 table bytes, with `AND ESP,-8` and frame2C. Native has
708/2641,11 layout and frame34. The length gap narrows84 to20 bytes, but the full
byte difference count increases2506 to2511: this is structural evidence, not an
overall byte improvement or exact acceptance.

That allocation restores the second renderer-global load. All94 field
destinations have the native external destination multiplicities, including
all42 calls. Six RET4 paths and a stack menu argument remain instead of the
native plain RET/EAX argument. The initial count clamp was still folded in
that version.

The player-data page supplied a useful independent comparison: its typed,
owner-based selection stores naturally preserve the native count reload.
MenuMusicRoomView now types the already observed selection at24, leaving every
subsequent offset and total view size unchanged. The pointer comes from this
view and both count writes go through its owner. Pinned VC9 now preserves the
complete count reload/zero/negative/positive clamp without volatile fields or
artificial accesses. That whole owner was2680 bytes/711 instructions/2650
reachable bytes,14 layout bytes and all16 table bytes, with94 replayed fields
and2416 full differences. The size gap is12 bytes, down from20; full differences
drop95 from2511. This remains non-exact. Frame2C/native34, stack/native EAX menu,
RET4/plain RET, early pointer placement and private callee arguments remain open.
The original nominal class/TU still cannot be inferred from this physical view.

A scoped-pointer variant with the same typed selection gives2648/2508/94 and is
discarded. Generalizing the old SelectFirst helper alone leaves2648/2511/94;
that operation alone did not explain the count folding. The isolated43-support family and the earlier46-support player-data family
cold-reproduced the retained field projection. The current48-support player-data
and practice-stage contexts retain the same2680/2416/94 result; see
[MENU_PRACTICE_STAGE](MENU_PRACTICE_STAGE.md).

A named double y expression also produces2648/2511/94 and alignment8, differing
from the retained candidate in one SIB byte. This does not prove which original
local had double type. Direct `fabs(delta)` comparison restores the old unaligned
2584/2506/93 result. Ordinary inline, definition-after-use and a genuine member
owner produce the same2648 replay as that earlier double-local candidate; scoped
selection instead gives2632/2539. A real controller/page unity context and a five-source menu unity context
(controller, primary page/support, music page/support) also replay identically
to that earlier candidate. These variants are discarded. An attempted
cross-TU inline-only split failed to emit its helper and did not link; it is not
a valid codegen comparison. Scalar/control-pointer and memcpy support variants
do not change the large owner and are not retained. Scalar copies introduce
x87 loads/stores instead of native raw word copies; memcpy restores six global
reads but gives229/native223 and214 differences in that support body.

MenuMusicRoom.cpp/.hpp changed for this context; no accepted unit depends on
them. Rebuild the public music-room recipe before measuring again.

The earlier copy reader chose EAX cursor/ECX count instead of ECX/EDI. The
old tween kept its VM on the stack and coalesced six native global component reads
into three. All source fields were checked against the independent PE
relocation/control-flow field enumerator. That old graph did not prove any
support owner exact.

This family is a compilation diagnostic with unresolved data anchors, not a
runnable game. The music-room owner has a frontier entry, not a canonical
exact unit. The support functions retain their own comparison contexts.

## Current link controls

The recorded `menu-music-room` frontier emits 2,660 of 2,668 bytes. Eight
retained sibling images, including `MenuDifficultySelectionOwner`, also
emit 2,660 bytes with all 94 fields and 2,083 masked differences. In those
images the menu pointer already arrives in EAX, and the frame is aligned to
eight bytes. The allocation is `0x2C` instead of native `0x34`. The older
stack-argument result above describes a different context.

The baseline copy helper takes cursor/count in EAX/ECX rather than ECX/EDI.
Capturing the remaining-byte count before the inlined `strcpy` and carrying
it through the newline run gives the helper its full 89-byte width and native
ECX cursor. The count pointer moves to EBX, not EDI, and the loop stays rotated
around a byte load at `[eax+1]`. Moving the initial advance out of the loop
shortens the helper to 84 bytes. The 89-byte trial also expands the caller
from 2,660 to 2,680 bytes, versus 2,668 native, so keep it as a private control
and work on the caller's count and output-pointer lifetimes next.

The original sibling link gave the tween an EAX receiver but exchanged its
ECX and EDX endpoint arguments. See
`.analysis/menu-room-next/{sibling-graphs,parse-abi,copy-remaining,copy-predecrement}.log`.

## Exact position tween

Both control vectors copy from the same mutable `g_AnimationExecutionZero`
used by the animation executor. Using the shared symbol in the wider menu
link restores the six component loads and the full 223-byte body. The narrow
line-reader context also needs the two explicit `memcpy` calls to preserve
those loads. A separate global at the same intended target address is not
an equivalent link input.

Taking `initial` before `target` in C++ puts the VM, initial and target
in EAX, EDX and ECX respectively under LTCG. Copying the target's object
words in order keeps its Y store before the Z load; a whole-vector or
per-component `memcpy` left those two instructions exchanged.

The `tween-menu-music-position` cold unit shares the line reader's primary TU
and real page caller. All 223 bytes match after replaying the six vector
fields and the timer-scale field. The exact 59-byte skip reader still matches
in the same cold image. Both page calls use the recovered register order.
The earlier difficulty sibling left 2,406 positioned differences in the page;
use the [2,668-byte countdown comparison](#give-the-comment-countdown-and-y-step-separate-lifetimes)
for the current page gap. The `tween-primary-cold` and `tween-caller-warm-fields`
logs in `.analysis/menu-room-next/` record the tween and caller comparisons.

## Put the record guard before the row pointers

Guarding the parser explicitly before initializing its three row pointers
restores the native entry at `+0xF0`. With a scoped selection pointer and
initializing the title pointer before the filename pointer, a private link
has 2,217 positioned differences after replay of all 94 fields, down from
2,406. It emits 2,676 bytes (native 2,668), and the frame is still `0x2C`
(native `0x34`). Keep this as a diagnostic; the current extent and location
of the parser's count, filename and title slots still need work.

Grouping the parser counts and cursors in a struct can recreate the `0x34`
frame, but shifts the whole group above its native offsets and adds another
selection-pointer store. The exact copier also recovers `0x34` in the wider
link without that struct. Its three calls land at `+0x108`, `+0x114` and
`+0x12B` (the native last call is `+0x128`). The comment cursor spills rather
than staying in ESI, and the count cell is four bytes above its native slot.
The guarded page with the exact copier has 2,317 positioned differences,
so keep the guard private while fixing those lifetimes.

## Share the opening clock-reset exit

Returning directly after the cancel path resets the clock makes VC9 place
its shared timer-write suffix with state 0 instead of state 2. The page
returns to its native 2,668-byte extent; 2,195 bytes differ after replaying
94 linked fields. An explicit `break` instead of `return` in the opening
state has the same effect. Spelling out the common reset label does not move
the suffix.

The loop also needs its comment cursor in ESI and its eight-line countdown
in memory. Grouping the three parser counts restores all three copy calls
at `+0x108`, `+0x114` and `+0x128`, but leaves a `0x24` frame. Forcing only the
countdown's initial store to memory reproduces the single memory decrement
and branch, puts the byte count back at `[esp+0x10]`, and restores the parser's
exit at `+0x157`. This control leaves 1,928 positioned differences at the
native extent, but uses `0x3C` instead of `0x34`. The other parser slots and
three later switch entries still differ. Recover the memory countdown without
an explicit volatile initialization, then align the remaining slots.
Evidence: `.analysis/menu-room-next/{page-reset-and-count-fields.log,page-extent-and-parser-count-fields.log,page-extent-count-init-reference-side.log}`.

## Reuse the opening frame for the first row guard

Using one position vector for both row-drawing paths shrinks the `0x3C`
frame back to the native `0x34` without moving the parser calls. The first
row guard uses the frame already read at entry; only subsequent iterations
reread the timer. With that split and the integer Y step kept in its stack
slot, VC9 emits `FIADD` instead of `FILD` plus `FADDP`. After field replay,
all 157 bytes from the opening row entry through its first factory call
(`+0x1CF..+0x26B`) match at their native offsets.

The full warm contribution now has 1,639 positioned differences across
2,668 bytes and 94 linked fields, with switch entries 0 and 1 in place.
The first comment arm uses ECX for signed parity where native uses EAX;
the accumulator encoding is one byte shorter and shifts the rest of the
arm. Hoisting the selection pointer restores EAX but adds a pre-switch
load. The row factory's result schedule and the parser's stack homes also
remain open. Both countdown and Y-step stores still use volatile
initializations in the control, not in tracked source.
Evidence: `.analysis/menu-room-next/{page-opening-row-guard-fields.log,page-opening-row-guard-side.log,page-selection-outer-comment-side.log}`.

## Recover the active and closing state entries

Expressing the row event as a choice between integers 2 and 3 makes VC9
add 2 in a full register before storing the low word. That saves one byte
and brings state 2 to `+0x4B2`: it compensates for the longer ECX parity
encoding in state 1 rather than fixing that encoding. The event and loop
counter still use the wrong registers.

Keeping separate statistics-pointer snapshots before the confirm reset and
after sound enqueueing brings state 3 to `+0xA00`. The first statistics load
is now too early, and the reset still needs the native EAX statistics / ECX
zero roles. The combined warm control retains the 2,668-byte extent and
`0x34` frame and leaves 894 differences after replaying all 94 fields.
The state-1 entry remains one byte early. Evidence:
`.analysis/menu-room-next/{page-opening-row-event-fields.log,page-confirmation-statistics-fields.log,page-confirm-stats-before-timer-side.log}`.

## Bind the row's factory result by reference

An inline slot-install helper taking `const AnimationVmId &` puts the newly
created ID in ECX for the slot write and EDX for the lookup argument. It
keeps all four switch entries and the `0x34` frame in place. After replay of
all 94 fields, the 735 bytes from the first lookup's return through both
comment arms (`+0x282..+0x560`) match in place. The full owner has 502
differences. The helper still stores the ID before pushing the argument
and reloads the ID from the temporary; native copies ECX to EDX and stores
after loading the renderer. Passing the ID by value does not recover this
layout. The misplaced statistics read remains the largest confirmation gap.
Evidence: `.analysis/menu-room-next/{page-row-id-copy-fields.log,page-inline-id-slot-ref-side.log,page-inline-ref-confirm-side.log}`.

## Keep the parser count in the opening row's home

An explicit ID cursor and renderer snapshot in the confirmation loop restore
EAX for the later statistics load. With the full-register event addition in
the scrolling loop too, the confirmation reset and cancel entry no longer
drift. Sharing one integer between the parser byte count and the first row
index puts them at `[esp+0x10]` and frees `[esp+0x14]` for the selection pointer.
The compiler trace reproduced the prior link and showed those two stack
colors before the source change. An explicit union that also carries the
scrolling ID cursor is unnecessary and regresses the scrolling setup.

Initializing the comment cursor before the filename and title stores leaves
29 positioned differences after replaying all 94 fields. Only the footer
factory's register choice, the first parser setup and the opening row's ID
publication remain. A named footer file input fixes its local register
sequence but shifts the row and switch layout later, so it cannot yet be
combined. Both memory-initialization controls are still private.
Evidence: `.analysis/menu-room-next/{page-stack-color-trace.log,page-reuse-row-count-fields.log,page-comment-first-fields.log}`.

The earlier tracked page used a two-word scratch record for byte count/row
index and comment countdown/Y step. It restores the memory decrement, `FIADD`,
all three copy call offsets, and all four switch entries without volatile
initializers. The configured cold link emits all 2,668 bytes and pairs all
94 fields, leaving 80 masked and 84 positioned differences. Of those 84,
55 are stack displacements; the other 29 are at precisely the same offsets
as in the volatile control. Taking the loader count's address puts the pair
at `[esp+0x2C]`/`[esp+0x30]`; the native homes
are `[esp+0x10]` and `[esp+0x24]`. The first row ID is also stored before
the lookup argument is pushed, rather than after the renderer load. That
moves the only displaced field from native `+0x277` to `+0x279`.
`.analysis/menu-room-next/page-native-offset-bindings.json` records all 94
positions; moving just that one field in the private replay leaves 84
differences. Grouping the other parser pointers with the pair grows the
frame. Making the page the primary object in four existing menu link graphs
does not change the 29-byte control's residual, so link order alone is not the
answer. All 19 affected exact units passed their cold comparisons.
Evidence: `.analysis/menu-room-next/{page-work-record-configured-cold-fields,page-work-record-affected-cold,page-work-row-value-parser-side,page-real-link-contexts}.log`.

Reordering the copier's parameters preserves its 89-byte body in the menu
link. Putting the destination first or between the register inputs still
leaves the same 29-byte page residual, and putting the count first adds six
differences. Separate scratch records also lose the native switch layout.
Keep the copier signature and work on the parser's caller. Evidence:
`.analysis/menu-room-next/page-parser-abi-and-scratch.log`.

Binding the real `QueueMusicWaveRequest` and `StartSecondaryGameplayAudio`
bodies also needs a compatible link context. With the menu-difficulty
support objects, the start helper still matches but VC9 propagates the
page's constant selection into the wave helper. It shrinks from 123 to 117
bytes and returns with `RET 4` instead of `RET 8`. The 29-byte page control
then has 484 differences, including a shifted closing entry. Retaining the
existing variable-selection probe caller restores the native `RET 8` and
returns the nonvolatile page to 84 positioned differences with the real
bindings. Relinking each helper as the primary object gives zero differences
across all 123 and 75 bytes, including their five and eight address fields.
Evidence: `.analysis/menu-room-next/{page-native-audio-wave-caller,page-native-audio-primary-order}.log`.

The page uses the two reviewed audio declarations instead of its local
aliases. Their canonical primary owners passed the strict 123-byte and
75-byte comparisons. The configured page fixture still anchors the calls.
When the bindings changed, the configured and combined warm links both
retained the 84-byte residual and all four destinations, and the warm wave
helper retained its full 123-byte, five-field match. All 19 affected exact units passed in 16 cold contexts.
The controller's separate title-load alias is unchanged.
Evidence: `.analysis/menu-room-next/{page-reviewed-audio-configured-fields.log,page-reviewed-audio-symbol-agreement.log,page-reviewed-audio-combined-current.log,page-reviewed-audio-affected-cold.log,page-reviewed-audio-queue-music-wave-request-strict.json,page-reviewed-audio-start-secondary-gameplay-audio-strict.json}`.

Naming the footer file changes the row layout again; also naming the returned
ID preserves the switch entries but leaves 186 differences. Sharing the rounded
scroll delta with the count/Y word ties the 84-byte baseline, while sharing the
comment ID cursor introduces new differences. Keep the two-word record.
Evidence: `.analysis/menu-room-next/{page-opening-natural-lifetimes,page-shared-scratch-phases}.log`.

In the current link, publishing the row ID from a value snapshot eliminates
the second ID read but advances the lookup by two bytes. That shifts a table
destination and leaves at least 470 positioned differences. Moving the scratch
record into the opening case, naming its two phases with union members, or
binding the row index by reference leaves the 84-byte comparison unchanged.
Storing the factory result in the scratch record is worse. Keep the existing
publication and the two-word record while working on their stack homes.
Evidence: `.analysis/menu-room-next/{page-row-value-publication-current,page-row-snapshot-publication-current,page-opening-scoped-record,page-opening-result-word}.log`.

Read-only C2 traces reproduced the configured and split-scratch images
byte for byte. In the configured link the two-word record has one 8-byte
stack color. Splitting it puts the byte count at the native `[esp+0x10]`,
but puts the comment countdown in ESI and the comment pointer on the stack,
the reverse of the native loop. The third copy then begins three bytes
late. The register trace shows the separate word claims ESI with priority
64; with the original aggregate, the comment pointer claims ESI with
priority 50. Evidence: `.analysis/menu-room-next/{page-parser-register-contrast.log,reviewed-audio-configured-c2-registers,work-row-publication-separate-opening-value-c2-registers,page-separated-opening-value-parser-side.log}`.

## Give the comment countdown and Y step separate lifetimes

Advance a record-local comment pointer through the eight lines, then pass
its final value back to the outer traversal. This keeps the comment pointer
in ESI and the countdown in memory. A direct integer Y step then emits
`FILD` plus `FADDP`; binding the step through a local `const int &` restores
`FIADD`. Giving the countdown and Y step separate declarations lets C2
reuse one word at `[esp+0x24]` for both. The byte count and row index share
`[esp+0x10]`, as in the target, without a scratch aggregate or `volatile`.

The configured cold and warm bodies agree across all 2,668 bytes after
replaying 94 fields, with all four switch destinations in place. The
residual falls from 84 to 29 positioned bytes (80 to 25 masked). The
remaining differences are the footer result and file registers, the loader
argument register, the first two destination bases and first copy argument
order, and publication of the opening row's VM ID. Naming the first copy's
cursor does not change the code. Naming the footer file still shifts later
entries. All 19 affected exact units passed across 16 cold contexts, and the
warm link with real audio callees retains the same 29-byte residual.
Evidence: `.analysis/menu-room-next/{page-independent-countdown-cold-fields,page-independent-countdown-cold-parser,page-independent-countdown-cold-row,page-independent-countdown-affected-cold,page-independent-countdown-combined,page-split-phases-composed}.log` and `work-row-publication-row-split-ref-phases-c2-colors`.

The frontier manifest now binds all 94 native fields: 42 direct calls and
52 absolute fields, including the switch base and its four cells. In the
saved countdown image, strict replay rejects the row renderer load because
it is at `+0x279` instead of `+0x277`. Replaying just that field at its emitted
site leaves 29 differing bytes and all four destinations in place. Reusing the
current controller and music-stream objects in that saved graph ties the
29-byte result; adding their replay factories and title-record helpers moves
one table destination and raises it to 484. Changing the loader's count cell to
an unsigned owner adds one difference without recovering EAX. Evidence:
`.analysis/menu-room-next/{reviewed-music-room-strict-tail,relink-current-menu-and-stream,loader-and-label-value-homes}.log`.

Passing the advanced record cursor as the last argument of an inline parser
wrapper leaves the first filename copy's setup unchanged. An inline loader
with the count reference first also ties 29 positioned differences. Passing
only the scalar ID word to the opening-row publication helper still emits
2,668 bytes, but moves one switch destination and raises the residual to 422.
Keep the typed result reference. Evidence:
`.analysis/menu-room-next/opening-cursor-and-lookup-values.log`.
Making the opening renderer read volatile shrinks the owner to 2,636 bytes
and leaves only one switch destination at its native offset. The 29-position
control still uses the ordinary read.
Evidence: `.analysis/menu-room-next/opening-renderer-publication-order.log`.

The relink with current controller and stream support still differs at 29
positions after replaying 94 roles. Inlining both label copies through a
single helper does not change that result. Moving the missing-VM cleanup
into the opening slot helper leaves 30 differences; making the slot write
volatile moves three switch destinations. Keep the ordinary publication.
Evidence: `.analysis/menu-room-next/{goal-native-opening.txt,goal-opening-call-boundaries.log,goal-opening-lookup-and-cleanup.log}`.

The current menu, music-stream and sound-queue objects from the verified
`menu-difficulty-selection` family also reproduce 2,668 bytes and 29
positioned differences. The opening row still reads the returned ID twice,
with the slot store between the two reads. `__restrict` on either reference
leaves that sequence unchanged. Copying the result once into a local removes
the reload but displaces later code (422 differences); copying the same word
with `memcpy` does not improve it. Evidence:
`.analysis/menu-room-next/{menu-current-verified-sound-donors,row-id-aliasing-and-loader-count,row-publication-copy-and-parser-order}.log`.

### Keep the direct page link and omit unrelated support objects

The cold `MenuMusicRoom` link retains the real `MenuControllerProbe@4` path
through `UpdateMenuController`, the parser and the formatted-text entry.
Removing 11 support objects for other menu pages and lower-level text drawing
leaves 31 supports, the complete 2,668-byte owner and all four table destinations.
Replaying all 94 field roles still gives 29 positioned differences. Strict
comparison still rejects the renderer load at `+0x279` versus `+0x277`.
Dropping `TextTextureDispatch` along with the other text supports or dropping
the stage/movement support changes the layout; keep those inputs.

Advancing the first line cursor through an inline reference ties the original
parser schedule. Returning the published ID as a typed value still raises the
positioned residual to 422, so keep the original result reference. Evidence:
`.analysis/menu-room-next/{scoped-real-page-cold-goal28,scope-room-split-goal28,label-cursors-and-row-result-goal28}.log`.

Binding the loader result through `textBuffer` or binding the first copied
character through a reference leaves the same 29 positioned differences.
Copying the footer ID as a word shifts the next animation and loader fields
and raises the residual to 190. Neither changes the source baseline.
Evidence: `.analysis/menu-room-next/loader-footer-and-parser-roles-goal37.log`.

## Exact line copy

`CopyMenuMusicLine` reads the remaining count before it writes the NUL and
copies the string. After the copy, advance the cursor, derive the count for
that byte, and publish it before testing whether to consume another CR or LF.
Starting the `while` with that first byte and count makes VC9 keep the count
in ECX and the byte in DL, with the caller's count pointer in EDI. Deriving
the count before the first cursor advance instead left the two instructions
exchanged at `+0x3A`.

The narrow line-reader probe still has seven differing bytes in the first
scan loop. Keeping the real controller dispatch and `LoadResourceFile` live
recovers their order without changing the declaration or the existing
skip/tween proof family. `copy-menu-music-line` matches the complete 89-byte
primary-TU contribution with no linked fields. Local evidence:
`.analysis/menu-room-next/{copier-preheader-order.log,copier-menu-producers.log,copy-with-loader-strict.json}`.

## Exact music-room newline skipper (2026-11-12)

The native shared `0x441360..0x44139A` reader walks characters until `\n`
or `\r`, decrements the live remaining-byte counter, and then skips a
consecutive CR/LF run. Unlike the 89-byte copy helper, it does not create a
new buffer; its complete original body has 59 bytes, 29 instructions, a
plain return, no data/table interior and five following alignment CC bytes.

With the genuine 2668-byte `MenuMusicRoom.cpp` update owner participating
in the scoped pinned VC9 `/GL` producer, the ordinary stdcall declaration
compiles to the native private cursor/remaining calling convention and a
unique complete **59-byte** public PDB/MAP source contribution. Canonical
`skip-menu-music-line` checks every byte and all zero relocation fields
against the hash-pinned original; strict affected-only cold replay reports
**zero differences**. The line copier has its own exact context; the full
music-room page remains open.
