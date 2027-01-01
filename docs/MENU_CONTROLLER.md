# Complete menu controller

`UpdateMenuController` at `0x4399B0` has maintained source in
`src/MenuController.cpp`. The reviewed 1,224-byte owner includes all sixteen
switch cells and 36 call sites. The [current diagnostic](#put-the-idle-demo-branch-after-the-dispatch-jump)
is 1,220 bytes with 895 positioned differences; whole-owner exactness remains
open.

## Ownership and real entry

Direct mapped-text-attested Ghidra review and an independent original-PE CFG
establish4399B0..439E77:300 reachable instructions/1,157 code bytes,3 internal
alignment bytes and64 bytes in the table439E38..439E77. All16 apparent foreign
interior entries come from those owned DATA cells. Eight CC separate439E80.
The menu arrives on the stack and stays in EBP; both returns use RET4/EAX1.
EBX is saved after the idle prefix, with EBP/ESI/EDI saved earlier. Ghidra's
thiscall/undefined8 hypothesis is contradicted by the complete native flow.

The real registered update callback439F10..439F16 was absent from the initial
function inventory. It is PUSH ECX/CALL4399B0/RET, with DATA registration at
4395E6 and four preceding/nine following CC. Its ordinary fastcall wrapper is
normal-COFF support so the controller retains its real stack argument/RET4.
No existing /GL owner was downgraded. The adjacent draw dispatcher439E80 owns
140 bytes:105 code/43 instructions,3 alignment and32 bytes in eight cells at
439EEC..439F0B. Its auto-analysis105-byte extent omitted the owned table/layout.
That historical inventory observation is superseded: `src/MenuControllerDraw.cpp`
now has the full 140-byte draw dispatcher source, and its 427-byte practice
page (`0x43DAA0`) and 670-byte replay-records page (`0x43F410`) also have
maintained source. All three draw owners remain **non-exact**; see the later
page-draw sections in this document.

The four marking calls use4564C0..45650D/78 bytes, with renderer ESI/file EDX.
The complete supporting source traverses both real renderer VM chains, caches
the next node before mutation, and ORs04000000 for matching file pointers.
There is no foreign interior reference or table, and two following CC.

## Complete operations

Page 1 increments the idle counter, tests the low 16 input bits, and enters
the replay path after 1,800 idle frames. It sets stage flags, copies the selected
filename, reads the replay, advances the reloaded signed demo index modulo 4,
and scans eight 0x24-byte stage records. The native unchecked pointer accesses
and possible index 8 result are retained. The replay header at +0x18 supplies
selections at +0x5C/+0x60 and difficulty at +0x64. Stage selection storage has
0x40-byte stride. The call at `0x435C50` is the record destructor, followed by
`operator delete` at `0x45FD49`; it does not apply the replay. Demo strings and replay storage remain extern data with unresolved
allocation capacities. The menu entry global is4C3250, distinct from audio state
4C3E00.

Music flag1 starts a five-frame delay before enqueueing the title track, an
optional opcode4 and opcode2. Entry mode is reloaded after the commands, before
the statistics write. Page0 marks four cached renderer files, signals/clears the
cached ASCII overlay ID, restores selection/difficulty and routes entry modes
into the shared primary, extra or replay page blocks. All sixteen page selectors
and the shared audio-reset routes are implemented. All of the page handlers
now have maintained source. The configured controller graph does not link every
page body, and several private argument registers still differ. Their observed
native inputs are not forced into the source ABI.

The timer copies current to previous, uses a fast increment only between the
promoted float0.99 double and float1.01 bounds, otherwise rounds the elapsed sum
to float before conversion. Both complete return paths and all64 table bytes
remain in every comparison. Original class identity, full object/replay allocation
sizes, TU partition, native-product closure and runtime behavior remain open.

## Compiler findings and comparison

The first complete controller generated1,172 bytes/288 reachable instructions,
with one page-set/page-update pair merged. Replacing the explicit selection
branches with a generic inline selection operation merged another pair and
generated1,144 bytes. That spelling is discarded. Explicit count<=1 instead of
count<2 preserves the separate paths under VC9, restoring all6 page-set and4
primary-page-update sites. The retained strcpy also produces the native
single-increment, destination-minus-source copy loop naturally.

Last isolated complete primary contribution:1,192 bytes/290 instructions/1,125 code,
3 alignment and64 table bytes. Its100 address fields are exhaustively replayed;
full comparison reports1,138 differing bytes, including the32-byte size gap.
Before binding the real callees, the configured result was 1,200 bytes with
100 fields. Carrying the assigned entry mode out of the demo branch restores
the second idle-zero store. VC9 still puts the demo before the ordinary entry
path, even when the source moves it after the dispatch.

The `menu-controller` manifest now binds all 101 native fields, including the
16 table cells. The native demo calls the replay factory, its destructor and
`operator delete`; the title-load call is `QueueMusicWaveRequest`. The
maintained code calls those owners directly and returns the newly assigned
mode from the idle-demo helper. With the independent replay-save caller, cold
and warm builds agree on all 1,216 bytes after replay of all 101 field roles.
The controller has 1,063 differing positions and no matching switch destinations.
All 34 affected exact units passed cold replay in 23 contexts
(`.analysis/menu-controller-next/real-menu-affected-cold.log`).

The factory and wave request keep their 198- and 123-byte bodies with zero
masked differences in this graph. The destructor is 421 of 429 bytes. Adding
its cleanup and stage-link objects shrinks it to 370 and the factory to 178,
so keep that experiment separate. Evidence:
`.analysis/menu-controller-next/{native-idle-demo.txt,real-menu-configured-fields.log,real-menu-warm-fields.log,native-demo-direct-save-caller.log}`.

### Put the idle-demo branch after the dispatch jump

Reset the idle counter when input is present, then select the entry mode with
one conditional expression. Keeping the zero-extended input as an `int`
produces `TEST EAX,EAX` instead of `TEST AX,AX`, so the zero-input jump at
`+0x20` now lands at `+0xC5`, after the dispatch jump, just as in the native
owner. The normal entry and title-audio paths match through the dispatch range
check; the first positioned difference is the branch displacement at `+0xBA`.
The warm and configured links agree at 1,220 bytes with all 101 field roles,
632 masked and 895 positioned differences. The table starts four bytes early.
All 34 affected exact units passed in 23 cold contexts
(`.analysis/menu-controller-next/native-idle-edge-affected-cold.log`).

The ordinary page-1 route is still emitted 67 bytes late. The configured link
passes `UpdateMenuPage01` its argument on the stack, unlike the native EAX
argument in all four calls. Adding the real `StartMenuAnimation` alone
restores EAX but merges two page-1 call sites and shrinks the parent to
1,176 bytes. Reusing the exact page-1 object alone does not do this, nor do
`StopMenuAnimation`, the locked-entry signal, the unlock query or the timer
helper alone. Keep the configured graph until the four sites can coexist
with the native ABI. Testing zero count first preserves all four sites and
reduces the narrow comparison from 895 to 886 positioned differences, but
does not recover a table destination or fix the call ABI. Evidence:
`.analysis/menu-controller-next/{primary-abi-isolated-call-sites,primary-abi-support-slices,primary-page-real-start-edges,stock-page-and-demo-stage-fields}.log`.

The 78-byte marker `MarkMenuFileAnimations` is strict cold
linked-PE **78/78 exact** (`menu-mark-file-animations`). The registered
seven-byte `MenuControllerUpdateCallback` at 439F10 is now also
**7/7 exact** under the independent normal-COFF unit
`menu-controller-update-callback`, replaying its sole REL32 field at
offset2 to the reviewed menu owner4399B0. Neither leaf proves
that the full 1224-byte menu owner is exact. Under this real controller context,
the audio apply owner remains3,836/110 fields/zero diagnostically; its992-byte
caller still has the same9 prologue differences after61 fields. The real upper
caller therefore does not by itself explain that EBP save placement. Canonical
audio acceptance remains its existing public primary-TU unit and receipts.

## Reproduction and limits

The context is the frontier unit `menu-controller` in `config/match-units.toml`. It
selects 32 supporting sources, with only the real callback compiled normally;
the controller and established owners retain /GL. All dependencies are public
source. Build it with:

```sh
scripts/repo-python scripts/build-match-unit.py --unit menu-controller
```

The receipt binds source, tools, producer and PE/MAP/PDB artifacts. Unresolved
interfaces are diagnostic data anchors, never runnable replacement functions.
This image is a compilation context, not a game product. The controller's
manifest describes its complete native fields but remains a frontier while
full equality is open. This checkpoint originally changed no accepted source. Later typed-field
updates for the primary page supersede its old receipt/source freeze; see
[MENU_PRIMARY.md](MENU_PRIMARY.md) for the current real-page context and gaps.

The joystick context now supplies page04 as well as the primary page and restores
all36 physical parent calls, but its1188-byte contribution remains non-exact.
The previous isolated/primary-only receipts are historical after the typed fields
and shared coefficient correction. See [MENU_JOYSTICK.md](MENU_JOYSTICK.md).

The music-room context also supplies the complete2668-byte page0D owner at
4408F0, including its previously omitted16-byte table. Its three required
parser/tween bodies add no leaf acceptance units. See
[MENU_MUSIC_ROOM.md](MENU_MUSIC_ROOM.md) for current cold codegen gaps.

The player-data context supplies the full2448-byte page0A owner and750-byte
record refresher, alongside the current typed-selection music-room candidate.
See [MENU_PLAYER_DATA.md](MENU_PLAYER_DATA.md); canonical exactness is separate
from these broader linked diagnostics.

## Complete 140-byte menu draw owner (2026-11-12)

`src/MenuControllerDraw.cpp` now maintains the complete source of the
five-path `DrawMenuController` (`0x439E80..0x439F0B`), adjacent to the 1224-byte
update dispatcher and the independently exact callback. Original Japanese PE
review covers **105 code bytes/43 instructions**, the **three-byte internal
alignment**, and the **eight-cell, 32-byte jump table** at `0x439EEC`.
The page-index switch checks the original page value at menu +0x1C and
routes 8 to `0x43DAA0`, 10 to `0x43F410`, 11 to `0x43E2F0`, 14 to
`0x43FC50`, and 15 to `0x440520`; other selectors return 1 without a
page call. Cases 14/15 receive the controller as one stack argument.

The isolated and real-update/menu-producer pinned VC9 `/GL` primary-TU
comparisons both compile the complete five-route source: **108/140 bytes**,
**five calls and eight real jump cells**, with 14 current address fields.
The native aligned stack frame, saved EDI and original EAX receiver are
not yet recovered. The full original owner is retained without cropping its
table. This is source presence, not byte-exact acceptance. Local comparison:
`.analysis/probe-menu-controller-draw-20261112.py` and log.

## Full 427-byte practice-stage page draw (2026-11-12)

`src/MenuPracticeStageDraw.cpp` now contains the complete source of
`DrawMenuPage08` at `0x43DAA0..0x43DC4A`, a substantial original owner
which the 140-byte menu draw dispatcher calls directly. Full attested PE and
direct Ghidra review confirms **427 bytes / 108 instructions**, only
**two calls** to the genuine `AsciiManagerPrint` at `0x4015A0`, **two
return paths**, a sole real caller, no foreign interior entry or owned table.

Menu states 2/3 enable the practice screen. It sets the ASCII manager's
+0x18494 rendering flag, prepares a three-float text position (two native
x columns, 168/296, at y=216), and iterates the six stages. For each
stage it indexes the real statistics buffer using
`(selection0*3 + selection1)*0x68D4 + (stage + difficulty*6)*8`, reads
its +0x5A9 unlock byte and +0x5A4 high-score integer, and sets the
original white/grey/yellow/black colors for locked, unselected, selected,
or timer-modulo-four blinking entries. It formats the real stage name with
`"%s  ---------"` for locked stages or `"%s  %.8d0"` for an unlocked
score. Every line moves y by the original double constant 18.0; the function
finally restores white and clears the ASCII draw flag. Only state 2 with
elapsed time under 10 skips the list; states other than 2/3 return
immediately.

The naturally typed `AsciiManagerPrint` takes a manager and position explicitly;
the original private `/GL` call had ECX manager and EBX position with its
format arguments on the stack. The parent dispatcher now supplies the menu
object to page08, instead of declaring it as a no-argument stub.
Scoped pinned VC9 `/GL` linked comparisons give **399/427** with the
independent caller and real menu producer (104/108 instructions, both
native calls and both returns, 17 candidate fields), and **406/427**
with the actual ASCII formatter (107/108 instructions, both calls/returns,
18 candidate fields). The updated parent emits 112/140 bytes isolated,
120/140 with the page08 implementation, preserving all five calls and the
eight owned table entries. Original private ABI/stack/x87 scheduling remains
open; these are full-source, *non-exact* diagnostics, not partial owners.

Local reproduction:
`.analysis/probe-menu-practice-stage-draw-20261112.py` and
`.analysis/probe-menu-controller-draw-linked-practice-20261112.py` with their
logs, using only the changed page/dispatcher and direct producers.

## Exact replay-selection loader and worker entry (2026-12-04)

`src/MenuReplayLoader.cpp` reproduces the full loader at `43DC50..43DD7C`
(301 bytes, 21 fields) and the separate worker entry at `43DD80..43DD87`
(eight bytes, one field). The worker reads 25 numbered filenames before
enumerating `th11_ud????.rpy` in `replay/`, filling slots 25 through 74 at
most. It checks the cancel bit after each read, closes the search handle,
returns to the parent directory and marks loading complete. The callback
calls the loader and returns zero.

Counting numbered files from 1 rather than adding one to a zero-based index
restores the native loop entry and its inclusive bound. Both owners pass one
cold `/GL` build with the actual replay factory, including the loader's GS
cookie, Win32 import cells and all four string addresses.
Review: `.analysis/menu-page0b-replay-loader-20261204.txt`. Strict replay:
`.analysis/menu-replay-loader-strict-cold-20261204.log`.

## Complete replay-selection page update (2026-12-04)

`src/MenuReplaySelection.cpp` implements `UpdateMenuPage0B` at
`43DD90..43E2EB`. The original inventory stopped at the final RET; the full
1,372-byte owner also includes three alignment bytes and six jump fields at
`43E2D4`. The caller at `439D48` supplies the menu in EAX. Each table entry
lands on an instruction inside this owner, and the draw page starts after
four CC bytes at `43E2F0`.

The page restores the previous slot, starts the exact replay-loader callback
and lets the user choose a replay and then a stage. The second selector
excludes stages whose header is missing, then normalizes its position with
backward and forward moves. Playback waits for both the transition delay and
worker completion before copying the path and publishing the chosen options.
Cancel waits for the same worker completion bit before deleting the record
array's contents, stopping the animations and restoring the selection stack.
The stage table starts at `4A3828`, not the later subset used by practice mode.

The cold `/GL` comparison covers the full 1,352-byte candidate, including
all six switch cells and its 42 external calls. It resolves all 80 candidate
fields and has 1,176 byte differences; two native reads of pressed input are
coalesced. Writing the seven-stage count through the page and then reading
it through the saved selection reference restores the native reload and
branch structure. The candidate still uses a stack receiver and four-byte
frame instead of the private EAX receiver and eight-byte frame. An independent
root calling the updater did not change the ABI.

Original extent and fields: `.analysis/menu-page0b-update-review-20261204.txt`,
`.analysis/menu-replay-selection-table-refs-20261204.txt` and
`.analysis/menu-replay-page0b-native-fields-20261204.json`. Complete diagnostic:
`.analysis/menu-page0b-final-20261204-full-replay-20261201.json`.

## Complete replay-selection draw (2026-12-04)

`DrawMenuPage0B` (`43E2F0..43E78E`) draws the 25-slot replay list in state 2
and the selected replay's stage list in state 4. Numbered replays use their
slot number; user replays display four characters after `th11_ud`. The
stage view scrolls the header to Y=80 during the first ten frames and then
shows seven stage rows. For stages 1–5, a present next-stage header supplies
the completed score; otherwise the row uses the replay's final score. Both
paths restore the ASCII manager's white color and clear its draw flag.

The complete 1,183-byte owner has 341 instructions, two returns, seven
calls and 52 address fields. The cold candidate is 1,202 bytes, seven calls
and 51 resolved fields, with 1,115 byte differences. The real menu/ASCII
context recovers the EDI receiver, but VC9 aligns the stack to 64 bytes
instead of using the native 0x14-byte frame. Keeping the display's slow-rate
argument as a real promoted `double` is important: removing that promotion
in a private control removes the alignment but also breaks the call's format
contract. Sharing one position array or using `CameraVector` does not help.

Review: `.analysis/menu-page0b-draw-complete-20261204.txt` and
`.analysis/menu-page0b-draw-native-fields-20261204.json`. Full diagnostic:
`.analysis/menu-page0b-draw-final-20261204-full-replay-20261201.json`.

## Complete high-score name-entry update (2026-12-04)

`src/MenuScoreNameEntry.cpp` implements `UpdateMenuPage0E` at
`43F6B0..43FC4F`. The full 1,440-byte owner includes four table cells that the
initial inventory omitted. The sole call at `439C02` passes the menu on the
stack. `43FC50` begins the separate draw owner.

The page opens the score animations, calls the existing score insertion
routine with temporary stage variant 8 and restores variant 0 afterward.
A qualifying score opens the 13-column keyboard; a non-qualifying score
skips name editing. Space, backspace and accept are separate keys. Accept
copies the eight-character name to both the selected score and the saved name,
then exits to page 0F after the closing delay.

Accessing name fields through the menu base restores the stack receiver,
four-byte local frame and conditional register saves. The full cold candidate
is 1,372 bytes, with all 31 calls and four switch cells. It resolves 71 fields
against 76 native fields and differs at 1,105 byte positions. The compiler
coalesces repeat-input and character-table reads; exact code generation is
still open.

Reviews: `.analysis/menu-page0e-update-review-20261204.txt` and
`.analysis/menu-page0e-native-fields-20261204.json`. Complete comparison:
`.analysis/menu-page0e-update-final-20261204-full-replay-20261201.json`.

## Complete high-score name-entry draw (2026-12-04)

`src/MenuScoreNameDraw.cpp` covers `DrawMenuPage0E` from `43FC50` through
`43FF9B`. The dispatcher calls it at `439EBB` with the menu on the stack.
Direct Ghidra review and PE decoding cover 234 instructions, two `RET 4`
exits, six calls, and 40 address fields. No jump table belongs to this owner.

State 2 draws ten rows from the current difficulty and character block.
Dated records reload the record base after `_localtime64` and print the
stage and completion rate. Undated records still pass the promoted rate to
`AsciiManagerPrint`, even though the placeholder format does not use it.
A qualifying score also draws the editable name, cursor and 13-by-7 key grid.
The cursor backs up one cell after the eighth character.

Reading the low timestamp word from the relative row and the high word from
the completed row restores the native test. The typed character-stride view
also restores the `0x10` frame and the shade's stack slot. An independent ASCII
manager load in the signed keyboard loop supplies the missing field, but still
reloads on entry instead of carrying the receiver from the white reset. The
unsigned modulo preserves the native multiply sequence.

The cold body grows from 806 to 826 of 844 bytes and pairs all 40 native
field roles. The positioned diagnostic improves from 737 to 660. The date
pointer still uses `ADD` and one `LEA` instead of two `LEA`s; the remaining
name and keyboard instructions shift the tail. The affected 1,183-byte page `0B`
owner still passes strict replay. Evidence:
`.analysis/score-name-draw-next/{native-field-bindings-goal15.toml,goal15-layout-cold-fields.log,goal15-layout-affected-cold.log}`.

## Exact standalone menu helpers

`src/MenuAuxiliary.cpp` closes eight previously unlisted owners. The indexed
animation helpers at `439210`, `439250`, `4392C0`, and `4392E0` execute event 2,
forward an event, find a scripted child, and test whether an ID is live.
Taking the script index before the receiver in the C++ calls lets VC9 choose
the native ECX index/EAX receiver. The probe also passes a dynamic event to
the real executor, retaining the event-2 register setup at `439210`.

`439300` destroys document slot 1, rereads that slot for `operator delete`,
then clears it. The small readers at `439330`, `439340`, and `439390` return
the front frame, character unlock bit, and per-difficulty clear count.
All eight bodies end in a plain or stack-adjusting `RET` and have no known
incoming references. One cold build passed all eight:
`.analysis/menu-auxiliary-strict-cold-20261204.log`.

## Complete replay-save page update

`src/MenuReplaySave.cpp` covers `UpdateMenuPage0F` at `43FFA0..44051F`.
The 1,408-byte owner includes 380 instructions and five switch cells after the
return at `44050B`. The dispatcher calls it at `439DB2` with the menu in ECX;
its draw partner begins at `440520`.

The page loads 25 numbered replay slots, waits for the opening animation,
then opens the name editor for a selected slot. Confirming a name releases
that slot's old record, writes the replay, reloads the slot, and remembers
the name. Closing destroys the live record and the 25 listed records before
zeroing the entire 100-pointer array. The opening and closing timer gates
are distinct (`> 6` and `>= 6`, respectively).

The cold `update-menu-page0f` candidate keeps the ECX receiver and `48h`
local frame. It now owns 1,416 bytes against native 1,408, with all 41 calls,
five dispatch cells and 77 replayed fields. For horizontal wrapping, derive
the column from the signed row quotient and branch to the two constant step
arguments. This reproduces both native `IMUL`-based division sequences and
their step selection; `% 13` gave `IDIV`, and ternary step arguments changed
the branches. Full field replay leaves 1,112 differences, down from 1,149.
The input memory tests and shared opening/editor exits remain different.
Both exact replay lifetime consumers passed cold replay.

Review: `.analysis/menu-page0f-update-owner-20261204.txt` and
`.analysis/menu-page0f-horizontal-target-20261204.txt`. Cold comparison and
consumer replay: `.analysis/menu-page0f-horizontal-{full,affected-cold}-20261204.log`.

## Complete replay-save page draw

`src/MenuReplaySaveDraw.cpp` covers `DrawMenuPage0F` at `440520..4408E3`.
The dispatcher passes the menu on the stack. Direct Ghidra and PE review
cover all 964 bytes, 265 instructions, eight calls and 50 address fields, with
no owned table or foreign interior entry.

State 2 draws the 25 numbered slots and highlights the current one. State 3
interpolates the selected row toward y=240 for ten frames, then draws the name,
cursor, and keyboard. The replay row retains the promoted `double` slow rate.
Both draw modes restore white text and clear the ASCII draw flag.

The cold `draw-menu-page0f` candidate now has the complete 964-byte extent.
All eight calls and 50 fields match their native identities; strict replay
leaves three operand bytes at `440753`, `440755`, and `44075A`. The original
uses ECX for the keyboard column after unsigned division by 13; VC9 picks
EAX. Equivalent division expressions, signed/unsigned 32-bit column locals,
and compiling the adjacent menu owners in the same TU retained this gap.

Read-only C2 tracing locates the choice in local allocation, not in division
lowering or `ChoosePhysReg`. The remainder has no physical register after
`Color`. In `RegAssign`, its affinity points to the key counter in ESI,
which must survive the loop. The preceding rotating integer choice assigns
EDX to the selected-key load at `self+0x58EC`; the multiply and quotient
operations then use fixed registers or affinity without advancing the cursor.
The remainder takes EAX via the next-position path (`RegAssign` RVA
`0xF7EA8`). Rewriting the glyph cases as separate print calls changes the
call-preparation blocks but does not recover ECX. Debugger and ordinary
links agree over all 9,758 `.text` bytes. Trace:
`.analysis/compiler-vc9/menu-page0f-column-base-20261204.txt`.

The native score-name and pause-name keyboard loops use the same ECX
remainder after calling `AsciiManagerPrint`. In the replay-save candidate,
computing the selected color as yellow minus a conditional darkening
amount restores all three remainder operands. This keeps the complete
964-byte owner and all 50 fields, but the color block itself differs in
25 bytes, so the source is not promoted. The debugger reproduces both
complete bodies. The darkening form adds an EAX pick for the yellow
base between the original EDX choice and the final remainder. Holding
the column or selection in a named local, and sharing the cursor with
the enclosing loop, does not create that pick. See
`.analysis/menu0f-dec20/{native-keyboard-siblings,keyboard-color-mask,keyboard-register-cursor-r2}.*`.

An inline glyph helper with an `int` return or output parameter reproduces
all three remainder differences after field replay; a `short` return grows
the function. Copying the pause keyboard's volatile renderer load shortens
this owner to 948 bytes. An affine color calculation restores ECX in a
964-byte link, but still changes 25 bytes in the palette setup. Signed
modulo and an explicit signed quotient both emit the same unsigned multiply
for this bounded loop and leave the same three differences. Changing the
loop counter itself to unsigned changes the glyph and loop branches but
not the column register. A typed print receiver also ties the baseline.
Naming the wrap predicate, passing it to an inline position helper, and
wrapping the position array in a typed view all retain the same three bytes.
Binding the column by reference shrinks the owner by two bytes. Publishing
the palette after glyph selection either shrinks the loop or shifts its
fields without recovering ECX. With the current ASCII support, calculating
an explicit unselected-color mask or initializing the fallback glyph before
choosing key 88 also shifts fields. Keep the three-byte remainder mismatch
as the comparison. See `.analysis/replay-save-draw-next/{keyboard-palette-renderer,keyboard-receiver-and-signed-grid,keyboard-wrap-position-boundary,keyboard-glyph-selection-join,keyboard-palette-mask-and-default}.log`.

Returning the column or wrap predicate from the inline glyph printer does
not move the remainder out of EAX. The fallback form `0x7f + (key != 89)`
emits the same glyph code and the same remainder. Both controls keep all
50 fields in place. Evidence: `.analysis/replay-save-draw-next/{keyboard-print-result-and-cursor-goal,keyboard-glyph-register-affinity-goal}.log`.

With the verified ASCII drawing object, a narrower dividend alters the
modulo lowering. Computing the unsigned quotient and then a signed column
still leaves the original three register bytes. A warm link using both
current donors (`AsciiDrawing` and `MenuScoreNameDraw`) reproduces the
964-byte, 50-field comparison. A glyph-table cursor, a separate row and
column, and a loop-body counter increment all tie it. Unsigned induction
with signed glyph comparisons fixes none of the three bytes and changes
the loop exit; a short glyph local grows the owner. Evidence:
`.analysis/replay-save-draw-next/{keyboard-column-input-width-goal10-unique-modules,keyboard-counter-and-glyph-width-goal24}.log`.

The cold `MenuReplaySaveDrawAscii` link cuts 13 support objects to six.
It retains the real menu dispatcher, the score-name and replay-selection
drawers, the key table, and both the ASCII format and append bodies. It
replays all 50 fields with the same three differing bytes. Keeping either
sibling alone reintroduces 64-byte stack alignment and gives 953 bytes;
restoring the geometry objects does not change the complete keyboard loop.
A 32-bit column named before the print call ties the baseline. A 16-bit
column changes the comparison width, and testing against a computed last
key shortens the body. Evidence:
`.analysis/replay-save-draw-next/{keyboard-real-caller-scope-goal34.log,keyboard-real-caller-scope-strict-goal34.json,keyboard-postcall-column-goal34.log}`.
Reading the selection before the renderer or using a one-based column does
not recover ECX. The first ties the three-byte control; the second adds an
increment and moves linked fields. Evidence:
`.analysis/replay-save-draw-next/keyboard-color-and-column-lifetimes-goal44.log`.

Keep separate positions for the preview row, name/cursor, and keyboard. The
name editor's `current >= 10` guard and one shared color reset after that
guard recover both state-3 exits, including the active keyboard's two writes
of white at `440795` and `44079B`. Starting the slot counter before Y setup and
selecting the slot pointer before Z setup restores the slot loop entry. These
changes reduce the complete difference count from 671 to 114 to 3.

Review: `.analysis/menu-page0f-active-editor-span-20261204.txt`. Cold strict
report: `.analysis/menu-page0f-three-strict-20261204.json`. This source is not
linked by an existing exact unit.

## Complete 670-byte replay records menu draw (2026-11-12)

`src/MenuReplayRecordsDraw.cpp` now maintains the entire Japanese v1.00a
`DrawMenuPage0A` at `0x43F410..0x43F6AD`, the 140-byte menu draw dispatcher's
page-10 callee. Independent target/Ghidra review covers **670 bytes,
186 instructions**, one native return and **six actual calls**: one
`__localtime64` and five `AsciiManagerPrint` calls. There is no foreign
interior entry or embedded table; the next function starts after CC.

In page state 2, the owner enables ASCII text rendering and draws up to ten
record slots from the selected replay-table index at menu+0xFC. Each record
uses the native 0x1C stride in a 0x118-byte table, under the currently
selected 0x68D4-byte character-group record. It starts at position (48,160),
uses the native RGB/alpha gradient (initial alpha 0xFF, step -0x10), and
advances y by 18.0 double per line. Empty 64-bit timestamps print the
original dash date/stage and masked percent string; nonempty timestamps
pass to the real `_localtime64` and produce year/month/day/hour/minute
alongside the signed byte stage-name selector and the original float
percentage. Both routes print the actual nine-digit score plus its
single extra digit, and use the native formatted strings at 0x4962C4
and 0x4962FC.

Regardless of record-list suppression at menu+0x1D4, three trailing summary
labels display the group value at +0x590, convert frame count +0x594 to
`hours:minutes:seconds` at 60 frames per second, and print the selected
counter at +0x598 plus index*4. Their x position is 328 and y values
378, 396 and 414. Finally the source restores the original white ASCII
color and clears render flag +0x18494.

Four focused pinned VC9 `/GL` primary-TU PE/MAP/PDB contexts compile the
full owner: isolated and actual menu source give **627/670 bytes, 185/186
instructions**, whereas the actual ASCII formatter/append producer yields
**623/670, 179/186**. All contexts preserve **six native calls and one RET**,
with 22 current address fields. The remaining register lifetime, pointer
ABI and x87/vararg stack placement is non-exact; no acceptance credit.
Local probes: `.analysis/probe-menu-replay-records-draw-20261112.py` and its
log; public dynamic producer `probes/menu-replay-records-draw-context.cpp`.
No full-cohort replay was run.

## Native case order and page sources in the link (2026-11-28)

The jump table puts the page bodies in the order 0, 14, 1, 11, 3, 4, 2/9/12,
5, 6, 7, 8, 13, 10, 15. The source now lists cases 3 and 4 before 2/9/12, and
13 before 10, so all 15 bodies are in native order. The frontier
`menu-controller` also links the real page owners that already have source
(pages 01, 04, 05, 06, 07, 08, 0A and 0D). Together these moved the controller
from 205 to 214 aligned instructions (209 to 218 register-normalized, of 300).

The page owners still get different LTCG private conventions from native.
Native passes the menu in EAX to 01/08/0A/0D, in EBX to 04 and in ECX to 0F.
Our build passes 01, 04 and 0A on the stack and 08/0D in EDI/EBX, because the
callee bodies are themselves non-exact. The EBX save, and the `-2` constant
native keeps in EBX, follow from the page-04 EBX convention. Two attempts
that did not help: the wide joystick context (176/300, worse), and exposing
the menu fields of the 0x4A56E0 game-state object (no change).

Remaining gap at the top: native loads the input word with `movzx` before
the idle increment and places the demo-load block after the switch dispatch.
On that path the compiler knows `g_MenuEntryMode` is 1, so the block jumps
past the reload and its `idle = 0` store is not tail-merged with the
input-reset store. Writing the demo test as an independent `if` produced
identical code.

### Replay selection draw: state switch and distinct score sources (2026-12-14)

The real menu dispatcher and ASCII formatting context now preserves the
private EDI menu receiver and the native unaligned frame. Use a switch for
states 2 and 4, and keep separate draw expressions for the next-stage score
and the final replay score. This lets VC9 share the formatted-call suffix
while keeping the correct score/digit load order. Initialize the displayed
record number before the slot cursor. The complete cold candidate is
1179/1183 bytes with 144 masked residuals (previously 1229/1183 and 834).
All 52 native field identities pair, with 45 at their native offsets;
five of seven calls are already in their native positions. The remaining
four-byte frame/layout difference, stage-header stride and list-latch
scheduling still prevent strict extent and field replay. The 31 new
residual positions and 721 cleared positions are recorded explicitly.
The sibling page-0F frontier remains at 964 bytes and three differences
after a fresh cold compile. No existing exact unit consumes this source.
Evidence: `.analysis/gpt-web-20261214-next7/menu-selected-cold.log`,
`menu-fields.txt`, `menu-new-residuals.txt`, and `menu0f-affected-cold.log`.

### Exact replay selection draw: pointer slots and direct variadic calls

`DrawMenuPage0B` now matches all 1,183 bytes and 52 linked fields. The native
stage loop starts at the current header at record offset `0xD8`, tests the
following header at `+0x24`, then advances by `0x24` to the signed limit
`0x1D4`. A signed byte cursor recovered the stage print and all 52 field
positions, but left 36 differences. Measuring the cursor in pointer slots
instead lets VC9 strength-reduce it to the same byte stride and use the native
SIB operand order for both header reads.

The remaining four bytes of stack allocation came from the inline formatter.
C2's collector found no eight-byte accesses in the draw owner before inlining,
but alignment propagated from both `PrintReplayHeader` instantiations. Making
the four real variadic calls directly, with the slow-rate argument still a
`double`, restores the `0x14` frame. Flattening only one instantiation or
passing the promoted rate into the inline formatter does not remove the pad.
The five draw consumers retain their previous complete masked comparisons.

Evidence: `.analysis/replay-draw-next/{native-frame-and-stage.txt,c2-alignment-edges.log,pointer-slot-exact-cold.log,exact-strict.json,pointer-slot-draw-siblings.log}`.

### Replay selection update: full owner and real menu context (2026-12-14)

The replay selector at 43DD90 uses its ordinary six-case switch directly,
including the compiler's out-of-range path, rather than repeating that
range test before the switch. Preserve a separate live read of the replay
header's partner selection while publishing the playback options. The real
menu, animation and sound bodies now participate in the focused compilation.
The cold owner has the complete 1372-byte extent, including all six table
cells; the previous standalone candidate was 1304 bytes. Masked differences
fall from 962 to 789. The 212 new and 385 cleared offsets are inventoried
explicitly. All 75 external field identities (42 calls) and seven local
fields have been reviewed; field offsets and order still differ, and strict
comparison rejects this candidate. The private EAX menu receiver is still
missing. Adding the thread implementation and loader callback did not
improve the selected context. No existing exact unit includes this source.
Evidence: `.analysis/gpt-web-20261214-next8/update-full-extent-cold.log`,
`update-reviewed-fields.txt`, `update-full-candidate-fields.txt`, and
`update-new-residuals.txt`.

### Practice-stage draw: per-row input and ASCII state (2026-12-14)

`DrawMenuPage08` now captures the statistics root once for each row,
checks the unlock record only for the selected color branch, recomputes
its selection indices for text drawing, captures the stage label once,
and refreshes the ASCII manager after printing. The state guard preserves
unsigned range semantics. The real menu/ASCII context yields 424/427
bytes, 250 masked differences (previously 402 bytes and 345 differences).
Both text calls and the row-latch ASCII and floating constant fields now
have their native offsets. The 21 native fields are reviewed; the compiler
merges one repeated Y-position constant, leaving 20 candidate fields.
The private EDI receiver, three-byte extent gap and other scheduling
remain open. All six affected exact owners pass in four cold contexts;
the page-0B and page-0F frontiers retain their previous baselines. Evidence:
`.analysis/gpt-web-20261214-next9/practice-selected-cold.log`,
`practice-native-fields.txt`, `practice-menu-affected-cold.log`,
`practice-wide-joystick-cold.log`, and `practice-wide-clearing-cold.log`.

### Replay records: live row and summary dataflow (2026-12-14)

The ten-row draw owner at 43F410 now advances a record offset and a separate
countdown. It refreshes the statistics root after the dated row's localtime
call, retains the captured root for the undated row, and reads the actual
score, name and percent at the print boundary. The undated format also
receives the native unused double percentage argument. Refresh the ASCII
manager between rows and before final color/flag cleanup; each summary
label reloads its group and statistics root. Use the observed state switch.
The real menu/ASCII context now emits 639/670 bytes with 445 masked residuals
(previously 627/670 and 568). All 30 linked field identities, including six
calls, are reviewed. The receiver is ESI rather than native EDI, and the
frame, row-offset arithmetic and color scheduling remain nonexact. All six
existing exact consumers pass in four cold contexts, including both wide
215-support contexts. Evidence: `.analysis/gpt-web-20261214-next13/menu0a-final-cold.log`,
`menu0a-reviewed-fields.txt`, `menu0a-new-residuals.txt` and the three
`menu0a-affected-*-cold.log` files.

### Replay selection update is exact (2026-12-25)

Unit `update-menu-page0-b-backlog` matches all 1,372 bytes. This supersedes the
two earlier entries. The closing facts:

- The state guard is an early `return 1` before the switch. It also lets VC9
  save EBP/ESI/EDI only inside the switch, as native code does.
- The seven-stage reset is `Select(&row, 0)`, and excluded stages are written
  into the selection object's own array at `+0x90`.
- The stage page resets `page.selection.count` and `excludedCount`, not the
  row reference.
- `group.previous` is stored through the group reference from
  `owner.selections[2].current`.
- The footer animation file is held in a local before the factory call.
- The link context has `SecondaryDebugThread.cpp`, its dynamic-caller probe,
  `FrameRuntime.cpp` and the game-state probe; together they give the callback
  in EDI and the worker in EAX.
