# Pause session lifetime (0x4A8EB0)

The in-game pause session is a 0x2E0-byte `PauseContinueMenuView` published
at 0x4A8EB0 (the same object `PauseSecondaryGameplayBoss` pauses). Its
`PauseMenuView` state selects the active menu. Source: `src/PauseSession.cpp`,
context `build/match-linked/PauseSessionCore` (`/EHs`; links `ChainRegistration`,
`ChainRemove`, `StageTimer` and `TitleMenuRecord` for their native private
conventions). The separate scene-release graph for `PauseSessionUpdateCallback`
keeps `build/match-linked/PauseSession`, so building either graph no longer
overwrites the other. All seven exact core owners pass one scoped cold link;
the callback still passes with its existing receipt. Evidence:
`.analysis/pause-draw-next/pause-core-output-split-goal8-cold.log`.

Exact (2026-11-28), all from the shared manager template:

| Address | Function | Notes |
| --- | --- | --- |
| 0x42BBF0 | `PauseContinueMenuView()` | ESI this. Timer member constructors, both selection initializers (+0x8C 0, current 0, excluded 0, wrap 1, count 999, as the program browser storage), then memset, flag 2 and publication |
| 0x42BC60 | `InitializePauseSession` | EDI session. Update priority 9 (0x42C600), draw priority 58 (0x42C610), both timers `SetFrame(-1)` |
| 0x42BDC0 | `~PauseContinueMenuView()` | EAX this. Chains unregistered, the 25 replay records deleted, global cleared |
| 0x42BEA0 | `CreatePauseSession` | Calls by 0x41FC7F |
| 0x42BF10 | `DeletePauseSession` | No direct caller |
| 0x42C610 | `PauseSessionDrawCallback` | Forwards to `DrawPauseSession` at 0x42C150 |

The compiler-generated scalar deleting destructor at `42BEF0` is also
exact. It takes the session in ESI, calls the destructor and `operator
delete`, and returns the released address. No incoming reference is known.
The existing pause-session `/GL` context emits the complete 19-byte entry:
`.analysis/pause-session-deleting-dtor-strict-cold-20261204.log`.

The constructor needs `AnimationVmId` to be default-constructible without
writing anything: the native constructor stores nothing at `root`/`backdrop`
before the memset, so `AnimationVmId() {}` is empty.

## Update dispatcher and callback frontier

`PauseContinueMenuView::Update` (`42BF30`) handles state 0 by checking the
stage flag, pause input, dialogue state and minimum game time. States 1–11,
12–19 and 20–26 dispatch to pause, continue and game-over respectively.
All paths advance both timers.

The complete owner is 175 bytes, not the 130-byte executable span. It also
owns two alignment bytes, four jump pointers at `42BFB4`, and 27 selector
bytes at `42BFC4`. The current build has 171 bytes and all 17 fields. Its
selector map agrees, but after field replay the full bodies still differ at
149 positions. Native receives the session in EAX and keeps it in EBX; the
candidate takes it in EDI. That difference also turns the seven-byte tail
callback at `42C600` into a ten-byte save/call/restore wrapper.

Indirect callback use, dropping direct probe calls, and free-function forms
all retain EDI. `/Ob2` changes the receiver to ESI but inlines the timers;
`/Os` removes the table. Neither alternative improves the complete match.
Evidence: `.analysis/pause-continue-outer-owner-20261204.txt`,
`.analysis/pause-update-switch-fields-20261204.txt`, and
`.analysis/pause-update-full-extent-20261204.log`.

## Standalone time and ASCII helpers

The neighbors of the pause overlay also include exact adapters to VC9
`_localtime64` (`42F4F0`) and `_time64` (`42F570`), the game frame getter
`42F530`, and the ASCII setter `42F510`. The setter writes `+18494h` in the
active manager; the setting's role is not yet identified. None of these
entries has a known caller. See
`.analysis/pause-secondary-accessors-strict-cold-20261204.log`.

## Complete draw owners

`src/PauseSessionDraw.cpp` reconstructs the 360-byte name editor at `42BFE0`
and the 1,193-byte session draw at `42C150`. The editor receives the session
in EDI and the position by value. The draw routine's 1,157 instruction bytes
are followed by three alignment bytes, four jump pointers at `42C5D8`, and
17 selector bytes at `42C5E8..42C5F8`.

The session draw copies the color of backdrop script 79 into the runtime's
overlay VM with opaque alpha. States 9/16/23 draw the 25 replay entries;
10/17/24 draw the selected replay's name editor and date labels; 18/25 draw
the ten score-ranking rows. The two lists restore white text, and every path
clears the temporary ASCII draw flag. The editor draws the supplied name and
cursor plus the fixed 13-column keyboard.

The first cold VC9 `/GL` context with the real callback, formatter and VM
lookup yielded 1,177/1,193 bytes with all 13 calls and 70 address fields.
Its complete 17-byte selector map matches. The name editor has the native EDI
receiver and three print calls, but is 344/360 bytes with 18/19 fields. The two
owners still differ at 1,096 and 179 byte positions respectively. Native uses
EBX as a shared zero in the backdrop lookup; VC9 uses `TEST` and the lookup
result. The editor's manager reload and key-grid setup also still differ.
The existing exact callback also matched diagnostically with the real draw
callee. No canonical context was changed.

Review: `.analysis/pause-session-draw-code-20261204.txt` and
`.analysis/pause-session-draw-entry-review-20261204.txt`. Complete comparisons:
`.analysis/pause-session-draw-final-{parent,leaf}-20261204-full-replay-20261201.json`.

### Pause drawing: real caller and per-key ASCII state (2026-12-14)

Both draw frontiers now use the same focused real pause callback, formatter
and VM lookup context. The name editor reads the active ASCII manager for
each key and again for the final white-color reset. This restores the EDI
session receiver and native stack frame; its candidate grows from 355 to
358 of 360 bytes, reducing masked residuals from 268 to 144. All 19 native
fields pair with the candidate's field identities. The 1193-byte parent
now has a 1177-byte candidate (previously 1161), with 837 instead of 875
masked residuals. Its 13 calls, 64 external field identities and six local
fields are reviewed, and the 17-byte selector map matches exactly. The
backdrop zero-register choice and ranking record arithmetic still prevent
exact code generation. Neither source owner has an existing exact consumer.
Evidence: `.analysis/gpt-web-20261214-next11/pause-selected-cold.log` and
`draw-pause-*-reviewed-fields.txt` in the same directory. Strict extent
checks reject both candidates; the explicit frontier residual sets include
all new difference positions.

### Share the lookup-and-clear operation, not the lookup result

An inline helper that finds the backdrop by its ID and clears that ID on a
miss preserves both native calls. VC9 now keeps zero in EBX throughout the
lookup and overlay-color copy. Staging the replay-list counter, editor
selection, and ranking heading coordinates separately restores all three
switch entry offsets (`+0xAF`, `+0x19A`, `+0x28B`). These changes are now in
`src/PauseSessionDraw.cpp`. The configured cold link drops from 837 to 309
masked differences at the same 1,177-byte extent. Pairing all 70 linked fields
leaves 400 positioned differences, including the missing 16 bytes. The
strict comparator rejects the shorter PDB extent. `DrawPauseNameEntry` stays
at 358/360 bytes and 144 masked differences in the same image. See
`.analysis/pause-draw-next/tracked-position-cold-fields.log`.

A prefix-relative ranking record and a separate timestamp address for
`_localtime64` leave seven instruction hunks, all in the ranking lookup
before the date call or in table alignment. This candidate has 1,201 of
1,193 bytes, all 64 external field identities and all six local table
fields; the table base and default destination still move. Keep the two
live offsets separately across the timestamp test: reusing the finished
row pointer collapses address computation, while recomputing the timestamp
from scratch repeats the character multiplication. Evidence:
`.analysis/pause-draw-next/{list-position-and-name-editor-homes,ranking-prefix-view-full-hunks,ranking-field-identity-check}.log`.

### Recover the full ranking layout without repeating the group multiply

Test the timestamp as two 32-bit words and take its date address through the
ranking group. This removes the repeated character multiplication with the
native `0x10` frame, but the owner is eight bytes short. Making only the
selected-row read in the color test volatile restores **1,193 bytes** and
all six native table locations and destinations. Replaying all 70 field
roles leaves **265 positioned differences**.

The volatile read is a diagnostic: it grows the frame to `0x28`, puts the
selected row at `[esp+0x3C]` instead of `[esp+0x24]`, and changes the color
sequence from subtract/negate to compare/set. At the ranked row loop the
native `+0x24` slot is the now-dead incoming `self` argument, not a fifth
local in the `0x10` frame. The ordinary timestamp control already places
the selection there for `fild`; it moves the value into EBP only after
`DrawPauseNameEntry`. Keep the one-multiply date calculation and recover
that later stack lifetime. Evidence:
`.analysis/pause-draw-next/{ranking-selection-home-complete-roles,rank-selection-home-native-side,ranking-color-distance-and-time-split,ranking-pointer-epochs}.log`.

### Keep the ranking group base separate from the row offset

The maintained draw now computes the character group before the row offset.
It checks the two timestamp words, then passes the date field from the indexed
row table to `_localtime64`. The display record is still read again after
that call. No volatile selection read is needed for this form.

Using the relative rank offset for the low word and the finished row view
for the high word restores the target's `ADD EDI, EBX` between those reads.
Pass the player and shot selectors to the inline index calculation by
reference: passing values hoists the shot read above the color store, while
references restore the native order.

Read the high timestamp word and form the date pointer through the same
statistics base, eight bytes past the file header. With the source color
store ahead of the statistics read, this recovers the **1,193-byte** extent
and native table base. The cold comparison pairs all 70 fields and leaves
243 positioned differences, down from 260 in the 1,189-byte image. All
three active case destinations still match; the default is two bytes late.

VC9 now emits two `LEA`s for the date, but combines the row offset with the
base first, instead of the character offset. It also reverses the timestamp
word loads, leaving the call one byte early. The previous control matched
more of the timestamp test, so keep both comparisons. `DrawPauseNameEntry`
retains its 358-byte body and 19 fields. Evidence:
`.analysis/pause-draw-next/{goal5-maintained-ranking-before,ranking-full-extent-control-side,ranking-full-extent-cold-fields-goal5,goal5-maintained-name-after}.log`.

An inlined test with a relative low-word reference and a row receiver for
the high word reproduces the timestamp test in the 1,189-byte control.
Reading the undated name through the same group view as the date retains
both `LEA`s at the native offsets. They still combine the row first, and
recomputing the undated name moves the tail and table by four bytes. That
1,197-byte control pairs all 70 fields and leaves 132 positioned
differences, but cannot pass the full-extent check. Use it to isolate the
address grouping without reintroducing the undated lookup.
Evidence: `.analysis/pause-draw-next/{ranking-word-record-alias-goal7,ranking-two-leas-with-dual-address-goal7}.log`.

Indexing the same row across character groups keeps the native character
stride (`0x68D4`) explicit. Using that view for the date and the undated
name retains the full **1,193 bytes** and reduces the cold comparison to
**102 positioned / 85 masked differences**. All 70 roles pair, and the
`_localtime64` call, table base and three active case destinations match.
The first `LEA` now forms the correct character base, but before the branch;
its result is shared with the undated name lookup. The default destination
is one byte late. Strict comparison still rejects shifted field sites.
The same cold image leaves `DrawPauseNameEntry` unchanged at 358 bytes,
19 field roles and 172 positioned differences. Evidence:
`.analysis/pause-draw-next/ranking-fixed-row-cold-goal8-{fields,hunks,name-fields}.log`.

Using the fixed-row view for two undated fields leaves 119 positioned
differences instead of 102. Deriving the score and digit from the low
word's address leaves 104; the name-only view remains best.
Evidence: `.analysis/pause-draw-next/undated-cursor-sharing-goal10-fields.log`.

Taking all three undated arguments from the completed record restores the
entire undated instruction sequence. On the dated path, however, VC9 then
combines the two address calculations into `ADD` plus one `LEA`, shortens the
owner to 1,189 bytes, and shifts the table. Typing the date as an array of
character groups or rows leaves that result unchanged. Naming or referencing
the variadic values on the maintained 1,193-byte path still ties 102. The
useful 1,189-byte control is `pause-goal12-undated-record`; it isolates the
dated address calculation. Evidence:
`.analysis/pause-draw-next/{ranking-date-and-undated-address-domains-goal12-fields,ranking-undated-varargs-order-goal12-fields}.log`.

The shared `PauseSessionDraw` cold link retains the real session callback,
ASCII formatting, and animation lookup with five supports instead of ten.
The complete session draw reproduces the same 102 positioned differences
with all 70 field roles; the 358-byte name draw retains 144 masked differences.
The word-indexed date variants still shrink the draw to 1,189 bytes when the
undated path uses the complete record. Evidence:
`.analysis/pause-draw-next/{ranking-narrowed-real-context-cold-goal30,ranking-date-word-offset-goal30}.log`.

The native keyboard's first glyph reuses the ASCII manager that reset the
color to white. Only the backward edge reloads it before a glyph. Carrying
that receiver fixes the loop's color register, but VC9 moves the reload to
before the exit test and shares it with the final color reset. That produces
344 bytes instead of 360. Keep the independent reads in the maintained
358-byte owner while investigating the back-edge layout.
Evidence: `.analysis/pause-draw-next/{name-entry-first-ascii-carry-goal,name-entry-receiver-exit-goal}.log`.
