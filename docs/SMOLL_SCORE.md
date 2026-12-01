# Numeric popup manager

The singleton at 0x4A8EC0 manages numeric gameplay popups. Its existing
`ReplayFileBrowser*` source names are legacy view labels; the earlier replay
browser interpretation is withdrawn. Link order associates this owner with
`.\src\game\smollscore.cpp:59 SmollScoreInf` at 0x495908. That association is
an inference; no original C++ symbol table is available.

The 0x78C-byte object holds its animation document at +10, ring cursor at +14,
an embedded 0x434-byte VM from +18, and thirteen 0x40-byte popup records from
+44C. Startup's thirteen flag clears from +478 address those records' timer
flags. The legacy allocation at +418 is the embedded VM's vertex pointer at
VM+400. This layout explains the existing lifetime source without replay-file
storage.

| Address | Complete bytes | Observed operation |
| --- | ---: | --- |
| 0x437D00 | 58 | Standalone storage constructor; six following INT3 bytes |
| 0x437D40 | 7 | Implicit slot timer constructor; nine following INT3 bytes |
| 0x438020 | 162 | Update thirteen popup slots; fourteen following INT3 bytes |
| 0x4380D0 | 845 | Draw numeric glyphs; three following INT3 bytes |
| 0x438420 | 7 | ECX-to-EAX update adapter, tail jump |
| 0x438430 | 7 | Push ECX and call the stack-owner draw, RET |
| 0x438440 | 225 | Publish numeric popup; includes negative-value tail after RET |

Publication wraps cursor values >=10 to zero and selects slot +44C+cursor*40.
It stores decimal digits least-significant first, with one zero digit for zero
and glyph ten for any negative value. It sets active +38 and digit count +39,
copies color +18, resets the timer +1C with `SetFrame(-1)`, copies position +C,
and advances the cursor. All nine observed calls come from gameplay code,
including eight pickup paths in the item updater.

Update scans all thirteen slots. Active slots move upward by
`g_AnimationTimeScale * 0.5`, advance their own timer through the usual
0.99/1.01 scale window, and become inactive strictly after frame 60. Draw uses
spacing `8.0 / timer.fraction` before frame 8 and 8.0 afterward. Its distance
alpha is 48 within squared distance 4096, 208 above 16384, and a signed integer
interpolation in between. Digits use sprite base C4, then CF from frame 52 and
D9 from frame 56; glyph ten keeps C4. It emits digits most-significant first,
sets their UVs and width, builds the real VM quad and draws it. Fog disable
uses the existing cached state and D3D9 render-state path.

Direct Ghidra span/reference review is
`.analysis/smollscore-runtime-span-review-20261201.txt`; complete decompilation
hypotheses for publication/draw are
`.analysis/smollscore-runtime-decompile-20261201.c`. Independent per-owner
review is `.analysis/smollscore-runtime-extents-20261201.txt`. Combined-span
outside references all target the listed entries. Raw apparent interior
pointers in other code are ModRM/offset byte windows; the data window at
0x49839D crosses floats 265.0/2.0. They are not foreign entries.

The update and both adapters now have complete exact linked proofs in
`src/SmollScoreRuntime.cpp`, with five/one/one reviewed fields. The family
links the real registration producer, VM reset, sprite binding, render batch
and renderer owner. The physical runtime view preserves the legacy global
pointer and callback types without changing existing lifetime sources.

The update needs an ascending thirteen-iteration loop: VC9 naturally emits
the target's descending register counter. Explicit descending loops instead
add a separate TEST or change the return sequence. In the scaled timer path,
assign `time.fraction` before converting that field to integer. A temporary
`advanced` value emits the same length but reverses the x87 load/add operands.
The lower scale bound is the double conversion of `0.99f`, not the double
literal `0.99`.

Publication and the complete draw now have maintained natural source but
remain frontiers. Publication emits 221 bytes against 225, with two fields
replayed and 156 differing byte positions. Its negative-glyph block stays
before the positive loop instead of after RET. Reversing the
condition or using tail labels does not recover the native layout. Draw's
837-byte source owner compares against all 845 native bytes, with all 22
candidate fields replayed and 574 differing positions. Open work is
player/alpha/digit pointer allocation, sprite-source aliases and
the renderer's private VM/flags convention. An explicit renderer-member trial
adds a dynamic alignment frame; `/Oy` does not remove it. Keep that failed
trial separate from the simpler maintained renderer API call.

Exact registration is recorded in
`.analysis/smoll-score-runtime-registration-20261201.log`; affected cold replay
is `.analysis/smoll-score-runtime-cold-20261201.log`: all three units in one
context pass in eight seconds. Complete frontier field
replays use `.analysis/draw-small-score-popups-full-replay-20261201.json` and
`.analysis/show-small-score-popup-full-replay-20261201.json`. Existing lifetime
bodies and their exact singleton delete remain under the legacy names in
[REPLAY_FILE_BROWSER](REPLAY_FILE_BROWSER.md).

## Owning lifetime model and EH cleanup

The original destructor's state-zero unwind action is 0x48A2D0. It retrieves
the owner, adds 0x18 and tail-calls the independently exact VM destructor at
0x402170. Handler 0x48A2DB uses FuncInfo 0x49F868 and unwind map 0x49F860;
there is one cleanup state. This directly confirms the embedded VM lifetime.
Evidence is `.analysis/smoll-score-eh-unwind-review-20261201.txt` and
`.analysis/smoll-score-eh-metadata-20261201.txt`.

A private `NumericPopupOwned` model uses a real `StageEmbeddedVm` and thirteen
slot timers. Its factory removes the manual placement-construction null guard
and emits 119 bytes against 117. The remaining detour saves EDI, moves the
owner into EDI for initialization and restores EDI, instead of passing EAX.
Changing initialization to a class member still chooses EDI and emits
219/230 bytes; that conversion alone does not solve the convention.

With the support profiles unchanged, `/EHsc` emits a 209-byte destructor
without the target EH frame. `/EHs` emits 281/273 bytes with the target stack
receiver and EH frame. Its extra eight-byte
store sets the EH state to -1 before inline VM cleanup; the target leaves
state zero armed. It also schedules the zero register earlier. Next establish
which lifetime or cross-TU exception assumption retains the target frame
without that final state write.

The owning models remain private in
`.analysis/SmollScoreLifetime-owned-20261201.cpp` and
`.analysis/SmollScoreLifetime-method-20261201.cpp`. Their build logs are
`.analysis/smoll-score-lifetime-owned-ehs-build-20261201.log` and
`.analysis/smoll-score-lifetime-method-ehs-build-20261201.log`.
The maintained lifetime sources and exact receipts are unchanged.

A separate digit-formatting helper returning the count emits 212/225 bytes
and changes the count/owner/position registers. Passing the count by reference
restores the 221-byte frontier but keeps the same negative-block placement.
Both failed trials are in `.analysis/SmollScoreRuntime-format-*-20261201.cpp`.

## Standalone constructors are exact

`SmollScoreStorage.cpp` adds the previously unlisted constructor at
0x437D00. With an ordinary out-of-line constructor definition, VC9 `/Ob1 /EHsc /GL` emits the complete 58-byte public primary-TU contribution. Real
VM construction and the thirteen slot constructors precede the whole-object
clear, flag-2 update and singleton publication. All three fields bind the VM
constructor at 0x402270, `memset` at 0x46A720 and singleton at 0x4A8EC0.

The same compilation emits the implicit `NumericPopupSlotView` constructor
as a complete seven-byte primary-TU owner matching 0x437D40. It returns the
slot pointer and clears bit zero of its timer flags at +2C. No new slot body
or shared-header edit is needed. The original slot class identity remains
unknown; its origin classification is kept indeterminate.

Both native owners have no observed incoming or foreign interior references,
no tables and separate INT3 padding. Direct Ghidra and PE extent evidence is
`.analysis/smoll-score-constructor-gap-review-20261201.txt` and
`.analysis/smoll-score-constructor-gap-extents-20261201.txt`. Exact registration
and affected cold replay are `.analysis/smoll-score-storage-registration-20261201.log`
and `.analysis/smoll-score-storage-cold-20261201.log`; both units pass in
one context in 23 seconds.

Compiling the real chain-removal support with `/EHs` while keeping the private
owner under `/EHsc` still emits a 209-byte destructor without EH. That support
profile alone does not explain the 273-byte target. The private diagnostic is
`.analysis/smoll-score-lifetime-callee-ehs-diagnostic-20261201.txt`.
