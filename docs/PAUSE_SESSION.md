# Pause session lifetime (0x4A8EB0)

The in-game pause session is a 0x2E0-byte `PauseContinueMenuView` published
at 0x4A8EB0 (the same object `PauseSecondaryGameplayBoss` pauses). Its
`PauseMenuView` state selects the active menu. Source: `src/PauseSession.cpp`,
context `build/match-linked/PauseSession` (`/EHs`; links `ChainRegistration`,
`ChainRemove`, `StageTimer` and `TitleMenuRecord` for their native private
conventions).

Exact (2026-11-28), all from the shared manager template:

| Address | Function | Notes |
| --- | --- | --- |
| 0x42BBF0 | `PauseContinueMenuView()` | ESI this. Timer member constructors, both selection initializers (+0x8C 0, current 0, excluded 0, wrap 1, count 999, as the program browser storage), then memset, flag 2 and publication |
| 0x42BC60 | `InitializePauseSession` | EDI session. Update priority 9 (0x42C600), draw priority 58 (0x42C610), both timers `SetFrame(-1)` |
| 0x42BDC0 | `~PauseContinueMenuView()` | EAX this. Chains unregistered, the 25 replay records deleted, global cleared |
| 0x42BEA0 | `CreatePauseSession` | Calls by 0x41FC7F |
| 0x42BF10 | `DeletePauseSession` | No direct caller |
| 0x42C610 | `PauseSessionDrawCallback` | Forwards to `DrawPauseSession` at 0x42C150 |

0x42BEF0 is the compiler's scalar deleting destructor for this class
(dtor, delete, return this; no caller).

The constructor needs `AnimationVmId` to be default-constructible without
writing anything: the native constructor stores nothing at `root`/`backdrop`
before the memset, so `AnimationVmId() {}` is empty.

Frontier: `PauseContinueMenuView::Update` (0x42BF30) dispatches state 0
(open the pause menu when the pause key, bit 0x100 of the pressed input, or
input flag 0x10 is set, the stage flag 0x20 is clear, the dialogue state
allows it and the game has run 30 frames), 1..11 (`UpdatePauseMenu`), 12..19
(`UpdatePauseContinueMenu`) and 20..26 (`UpdatePauseGameOverMenu`), then
advances both timers. The body matches except the session register: native
receives it in EAX and keeps it in EBX (so the update callback 0x42C600 is a
`mov eax, ecx; jmp`), VC9 here passes and keeps it in EDI. Making it a member
function, linking `SecondaryDialogueStateQuery.cpp`, the pause entry and the
three menu sources did not change the choice.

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

One cold VC9 `/GL` context uses the real callback, formatter and VM lookup.
The draw candidate is 1,177/1,193 bytes with all 13 calls and 70 address fields.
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
