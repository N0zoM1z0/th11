# TH11 replay-specific input repetition (2026-11-12)

The original `0x40DE10..0x40DE98` is a complete **137-byte** input-repeat
owner used by gameplay and replay recording. It is distinct from the UI
repeater at `0x459B50`: the replay input block has 32 held-frame counters
at `+0x94`, input `current/previous` at `+0x118/+0x11C`, repeat at
`+0x120`, pressed/released at `+0x124/+0x128`, and held mask at `+0x130`.
Two real callers include replay frame writer `0x435FE0`.

It advances each key's held-frame counter, turns on a held bit after eight
frames, enables repeat at 26 frames and subtracts eight, zeroes released
counters, then updates pressed/released XOR masks. Independent Ghidra review
confirms the complete loop and return, neighbors/CC padding, and lack of
foreign interior references or owned table data.

Natural `ReplayInputRepeatView` C++ source emits the exact original complete
function under pinned VC9 RTM `/TP /O2 /Ob1 /Gy /MT /Isrc`. An intermediate
codegen candidate matched 135/137 bytes, differing only in whether ESI was
copied from EAX or EDX before the final pressed-bit AND. Expressing pressed
and released as the original source-level XOR-and-mask formulas recovers
those two bytes without an ABI override or instruction patch. Canonical
`replay-input-repeat-state` strictly cold-replays **137/137 bytes, zero
relocations and zero differences**. The original source class/TU remains
unidentified; the physical fields and full code contribution are established.

## Complete 417-byte replay frame recording boss

The native `0x435FE0..0x436180` recorder is a larger 417-byte function,
called by the replay update callback at `0x436D22`. Maintained natural C++
source in `src/ReplayFrameRecording.cpp` now reproduces every branch's
intended data flow, not just the two leaf calls. In the original, the record
pointer has private EAX receiver, the active replay gate resides at
`0x4A8E88`, an input-modifier bit at runtime `+0x200` changes how
`current` and held-frame counters are updated, and the exact 137-byte input
repeater runs before writing each recorded event.

Every 30 frames the original converts a sampled float from physical
`0x4A8D80 + 0x34` with a 0.5 rounding adjustment and a 256.0 saturation
threshold, then appends one byte through the current replay segment's
`+0x18A0` cursor. Every frame it writes 3 two-byte values (current,
pressed, released) through the `+0x1518` event cursor and advances it by 6.
When 900 entries have been used, it calls the existing full
`AppendReplayWriteSegment` source using the record's selected stage at
`+0x1D4`. The real segment node is held at record `+0x9C` and the frame
counter at `+0x1CC`. These offsets are asserted in the maintained view.

Direct native Ghidra review independently confirms the complete 417-byte
boundary, 108 instructions, two calls (to `0x40DE10` and `0x437300`),
ordinary return1 and following padding. Under pinned VC9 normal COFF the
natural source emits 393 bytes; scoped `/GL` with real input support emits
389 bytes, and adding the real replay writer produces 390. Both native
calls remain and neither outcome is byte-exact. Open issues include private
EAX register ABI and x87 float-to-int control-word codegen; no bytes are
cropped or counted as exact. Retained diagnostic:
`.analysis/probe-replay-frame-recording-ltcg-20261112.log`.

## Exact complete playback and its chain callback (2026-12-02)

`PlayReplayInputFrame` at `0x436190..0x4362E8` is now exact as natural C++ in
[ReplayFramePlayback.cpp](../src/ReplayFramePlayback.cpp): all 345 bytes,
76 instructions and 13 independently reviewed fields pass strict cold replay.
Its actual chain callback `ReplayPlaybackUpdate` at `0x436D30..0x436D39` also
matches all 10 bytes and its one call field. Both are complete public primary-TU
PDB contributions in the new one-support `ReplayFramePlayback` context.

The callback receives ECX context, preserves ESI and calls playback with the
state in ESI. A normal fastcall callback calling an ordinary stdcall C++ body
lets VC9 derive this private interface without register declarations. Direct
Ghidra observes the callback address at435B4C and its call at436D33. Neither
owner has a table or an external interior reference; seven/six following CC
bytes belong to neither owner.

Playback uses the existing shared replay-state layout. Within the selected
0x24-byte stage link, +4 is the six-byte key-event cursor, +0x0C is the byte
sample cursor, +0x10 points to the stage header and +0x14 is the stage frame
count. The header's signed frame limit is at+4. Each active frame copies the
previous mask, reads current/pressed/released as unsigned16 words and stores
one sampled byte at state+1C8, preserving the upper three bytes. It advances
the key cursor by six, the sample cursor every 30 frames, and both frame counts.
The all-FFFF event calls the real continue-menu entry, then still reads the
current event and sample through fresh stage/cursor loads.

An absent game gate returns 1 without advancing. A negative selected stage
clears the three current masks and advances only the overall frame. An exhausted
stage clears those masks and advances both frame counts. These paths leave the
other input fields as observed. All accesses retain the native aliasing/reload
behavior; the source does not cache the stage across input stores.

Evidence: `.analysis/secondary-replay-input-full-review-20261202c.txt`,
`.analysis/secondary-replay-playback-callback-review-20261202c.txt` and
`.analysis/replay-frame-playback-native-review-20261202c.json`. Canonical units
`replay-frame-playback` and `replay-playback-update-callback` share the cold build
`.analysis/replay-frame-playback-two-owners-cold-20261202c.log`; strict reports
are `.analysis/UNIT-strict-20261202c.json`. The nominal original class and TU
partition remain unknown.

## Current complete recording frontier (2026-12-02)

Canonical frontier `replay-frame-recording` now reproduces the focused recording
link with the actual fastcall chain callback, real writer and append producer.
The input repeater keeps its established normal-COFF producer; recording and
writer retain /GL. No existing source or header was changed for this context.
The complete candidate has 418/417 bytes and all 23 independently reviewed fields
resolved diagnostically. The strict comparator rejects the complete contribution
size; the function remains nonexact.

Only the paired `<5` hold checks differ in instruction selection. Native loads
the first counter into ECX, compares it with immediate 5, then compares the second
counter with immediate 5. VC9 instead loads ECX with 5 and uses it in both memory
comparisons. That costs one byte and shifts the otherwise matching suffix.
The native x87 control-word byte conversion and the EBX/EDI segment append now
agree in this context.

Local snapshots, an age getter, a short-hold predicate, nested conditions,
reversed comparisons and unsigned-long literals preserve this gap. An inclusive
`<=4` expression changes the comparisons instead. Primary `/Os` replaces the
native inline conversion with an external `__ftol2` call and is rejected.
Read-only tracing now places the sharing in `Globregs`: two constant 5 operands
pass through `GrgRewriteImmedAsReg` (C2 RVA 0x74530) and receive the same temporary
symbol. Debugger and ordinary links have identical 3,209-byte text. Next inspect
immediate-register eligibility/cost in this phase. Evidence:
`.analysis/compiler-vc9/replay-recording-immediate-20261202d.txt` and
`.analysis/compiler-vc9/replay-recording-immediate-run-20261202d.log`.

Cold build: `.analysis/replay-frame-recording-focused-cold-20261202c.log`.
Complete diagnostic: `.analysis/replay-frame-recording-focused-cold-20261202c-full-replay-20261201.json`.
Native fields: `.analysis/replay-frame-recording-native-fields-20261202c.json`.
Controls: `.analysis/replay-frame-recording-{hold,limit,opt}-trials-20261202c.log`.

## Replay playback value display (2026-12-13)

The 185-byte owner at 0x436330..0x4363E8 is called at 0x436D97.
It draws only when the game exists and replay mode is one. The byte at
replay+1C8 is the same byte populated by PlayReplayInputFrame; this
owner reads it twice. The numeric display at (383,450,0) uses colors
FF5050FF below 30, FFA0A0FF below 50 and FFFFFFFF otherwise, followed
by restoring the ASCII manager's color to white. The format is "%3d".
The natural source preserves the float comparisons and links the actual
AsciiManagerPrint and append producers. The complete private EDX entry
passes all nine reviewed fields and every byte. Original provenance
remains indeterminate. Evidence:
`.analysis/gpt-web-20261213l/replay-display-review.txt`,
`replay-display-strict.json` and `replay-display-cold.log`.

## Replay pacing and draw callbacks (2026-12-13)

The native initializer takes the addresses of two previously omitted
callbacks, 0x436D40..0x436D7A and 0x436D80..0x436D9B.
The former returns six on frames not divisible by six when the game
exists, draw suppression is clear, mode is one and input mask 0x200
is held; otherwise it returns one. The latter returns one when draw
suppression is set, or tail-calls the actual 0x436330 display owner.
An ordinary address-taken callback table retains the native ECX
context ABI and the display helper's private EDX argument. Both
complete VC9 contributions (59 and 28 bytes) pass strict two-field
replay and cold comparison. The display source is unchanged.
Evidence: `.analysis/gpt-web-20261213m/replay-{pacing,draw-wrapper}-review.txt`
and the corresponding strict reports and `replay-callbacks-cold.log`.

## Segment sample and cursor operations (2026-12-13)

Three omitted owners at 437190 (37 bytes), 4371C0 (29 bytes) and
437200 (19 bytes) append a byte to the replay secondary area and test
its signed length against 30, read a held-frame counter or return 999
when its input bit is clear, and reset the stage-link playback cursors
and count. The existing segment and replay input views establish the
field offsets. Their dynamic callers recover the native EAX receivers
and DL/ECX arguments, respectively. All three complete owners contain
no address fields and pass strict cold replay, along with the five
existing segment payload units affected by the new append function.
Evidence: .analysis/gpt-web-20261213n/replay-*-review.txt and the
corresponding strict reports and replay-accessors-cold.log.

## Independent recording callback (2026-12-13)

The seven-byte owner at 436D20..436D26 is the address-taken recording
chain adapter at 435923. Its existing natural forwarding definition
moves from the diagnostic probe into ReplayRecordingCallback.cpp.
The actual RecordReplayInputFrame producer retains its private EAX
receiver, so the adapter emits the native ECX-to-EAX transfer and
tail jump. The complete primary-TU owner and its sole REL32 field
pass strict cold replay. The recorder itself remains 418/417 bytes.
The focused replay registry initializer now links this fourth real
callback as well; all six registration fields resolve to real
contributions, with unchanged 1370-byte extent and 394/406 aligned
instruction keys. Evidence: .analysis/gpt-web-20261213n/
record-callback-review.txt, record-callback-strict.json,
record-callback-cold.log and replay-init-all-callbacks-diag.log.

## Retained pacing and save-header entries

The independently retained 4362F0 worker has the same six-frame cadence
as the registered auxiliary callback at 436D40, without that callback's
extra scene-flag gate. The 4363F0 save-header helper sets the timestamp
at +0C and stage at +68; the original pause save paths independently
corroborate the current-stage/complete-stage convention. Both have
medium-confidence game origin. The two original callback registrations
(435974/435BA1 and 4359CC/435BF9) establish the pacing and draw callback
origins at high confidence.

The new natural C++ entries 4362F0, 4363F0 and 420BC0 reproduce their
53-, 44- and 41-byte bodies with all six native address fields. The
420BC0 entry clears the replay auxiliary-update and draw chain flags;
its original provenance remains indeterminate. All three pass scoped
cold replay. Evidence: `.analysis/gpt-web-origin11-20261213/
replay-protocol-cold.log` and the three strict reports.

### Complete exact replay recorder (2026-12-14)

The remaining one-byte extent gap in RecordReplayInputFrame is closed.
Express each held-frame query using the original unheld-key sentinel:
`(current & mask) ? heldFrames[key] : 999u`, then compare it with five.
This mirrors the separately exact ReadReplayInputHeldFrames helper.
The real getter inlining trials retained the unwanted shared constant
register, but the direct conditional expressions recover the native
first ECX load and both immediate comparisons without any special
compiler setting. The original focused recipe emits the full 417 bytes,
108 instructions and all 23 address fields exactly. The callback and
both affected wide contexts pass cold replay. Evidence:
`.analysis/gpt-web-20261214p/replay-frame-final-strict.json` and the
four `replay-*-cold.log` files in that directory.

### Replay registry and chain caller visibility (2026-12-14)

An independent registry/record/mode call and variable-priority draw-chain
call retain the original nonconstant registry receiver and draw registration
argument. The recording path now orders its stage number and RNG seed stores
before resetting the RNG call count. The cold focused initializer is
1372/1380 bytes, with 391 masked residuals versus 487 (the context-only
control gives 394). Newly differing positions are recorded in the frontier;
the strict comparison still rejects the complete extent. Additional volatile
bitfield and cursor variants regress and were discarded. Six exact consumers
in five wide contexts (133 or 215 support sources) remain to be replayed.
Evidence: `.analysis/gpt-web-20261214aa/replay-{final,context-only,strict}.log`.
