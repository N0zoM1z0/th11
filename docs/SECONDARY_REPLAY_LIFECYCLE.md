# Secondary replay stage lifecycle

These functions use natural C++. The integer-position helper and 441-byte
replay loader have strict exact proofs. The other rows below are frontiers.
The related [segment allocator](REPLAY_WRITING.md#segment-allocator-0x437300)
is already exact in the real writer link.

| Function | Address | Bytes | Comparison | Remaining gap |
| --- | --- | ---: | --- | --- |
| `ReplayRecordRegistryView::InitializeRecord` | 4356E0 | 1380 | 1381/1380 bytes (cold) | playback cursor addressing |
| `LoadReplayStageData` | 436B60 | 441 | 137/137 | Exact (cold linked-PE, 18 exhaustive fields, zero byte differences) |
| `UpdateSecondaryReplayStage` | 436DA0 | 388 | 401/388 bytes (cold) | candidate aligns its frame and keeps the state in EBX; native keeps it in ESI and copies it to EBX for the append |
| `InitializeReplayHeaderStorage` | 420D80 | 137 | 30/40 | zero-byte and version stores scheduled after the default copy |
| `SetSecondaryIntegerPlayerPosition` | 435630 | 110 | 22/22 | Exact (cold strict linked-PE zero byte differences, 2 DIR32 fields) |

## Stage transition control with the real gameplay caller

The maintained cold stage transition is 401 bytes against 388 native and
emits two extra reads of `g_StageVariant`. Capturing one selection for the
recording-slot write and focus lookup, and another for playback, removes
both redundant reads in a warm control. With the actual gameplay caller
and `AnimationVmFactory.cpp` linked, the 387-byte candidate restores the
native four-byte stack frame, ESI state, and EBX/EDI append arguments. All
23 field roles pair; 250 positioned differences remain. The wider version
of this link also preserves the 1,149-byte gameplay caller in the diagnostic
comparison. The smaller caller link does not reproduce that caller.

Preloading the power before the score store gives a 388-byte control with
231 positioned differences. Making just that load volatile gets to 166
positioned differences but loses two bytes; it is an allocation diagnostic,
not a source change. The next useful task is to restore the scoring store
registers and final recording-focus address calculation in the real-caller
graph before cold-replaying consumers. Leave the maintained C++ unchanged
until that comparison improves.

Local recipes and evidence are in `.analysis/replay-writer-next/`:
`stage-lifecycle-selection-lifetimes-goal45.py`,
`stage-lifecycle-real-caller-goal45.py`,
`stage-lifecycle-score-and-focus-goal45.py`, and
`stage-lifecycle-role-replay-goal45.log`. Under
`build/probe-ltcg/lk/secondary-replay-stage-lifecycle/`, use
`stage-life-goal45-graph-selection-real-caller-and-emitter-deps` for the
387-byte control that preserves the gameplay caller, or
`stage-life-goal45-graph-snapshot-preload-power-before-score-replay-min` for
the 388-byte stage-only comparison with that caller still linked.

## Initializer 4356E0

A thiscall member of the registry at 0x4A8D88. LTCG passes the mode in EAX;
in modes 1 and 2 `this` (whose first member is the replay filename) is the
loader's source argument. Mode 0 clears and appends the current stage's
segment list, creates the file header (memset constructor: magic `t11r`,
version 4, flags 0x100), the 0x70-byte header (its settings member constructor
runs `InitializeReplayHeaderStorage`, then the header body memsets the whole
object), and the 0x90-byte stage record. It then snapshots the stage
state, fills 20 key words with `i * 0xDEADDEAD`, and registers update,
auxiliary and draw chains at priorities 0x0B/0x1B/0x38. Mode 1 loads,
restores the settings block into `g_SecondaryDialogueSession`, copies the
stage-link cursors and restores the player state; mode 2 only loads.

### Recover the recording and playback RNG store order

An inline capture helper that takes the stage and RNG by reference puts the
recording seed and call-counter writes before the replay-mode bit update.
In playback, grouping the RNG and score stores in a helper with ordinary
references puts the seed and call-counter writes before the score load.
Neither helper needs volatile RNG accesses. Copying both playback cursors
through the stage index before binding the selected link gives a 1,381-byte
cold owner, versus 1,380 native. The masked diagnostic baseline changes from
391 to 382 differing positions; some offsets change because the later code
moves by one byte. The aligned comparison below establishes the improvement,
not the raw offset count.

After pairing all 73 address fields and replaying two local edges across the
size change, every byte outside the 29-byte cursor window `+0x36C..+0x388`
matches. Native copies the end cursor with two indexed operands, then forms
`&stageLinks[selection]` for the stage-header read and reset. The candidate
materializes `state + 36 * selection` during the copy and uses long member
displacements afterward. A word-stride view can restore the indexed copy
but either repeats the scale calculation or misses the final link `lea`.
Passing the cursor reset and stage header as separate inline arguments keeps
both end-cursor operands indexed but still folds away the final link pointer.
All eight affected exact units passed cold replay. The initializer itself
still fails the strict extent check. Evidence:
`.analysis/replay-init-next/{typed-restore-affected-cold,typed-restore-cold-fields,replay-link-terminal-field-arguments}.log`.

Replacing the stale writer object with the receipt-verified `ReplayWriterMain`
object reproduces the 1,381-byte comparison. Copying the cursors in pointer
cells and then addressing the header as a typed link preserves both indexed
copies and the final link `LEA` in the same control. VC9 computes the word
index twice, adding one three-byte `LEA` and changing the copy index from EAX
to ECX. Reusing the scaled word directly removes the duplicate but folds away
the final link address again. Both controls pair all 73 fields. Evidence:
`.analysis/replay-init-next/{goal9-current-writer-fields,stage-cursor-word-units-goal9,stage-cursor-single-scale-goal9}.log`.

The cold `SecondaryReplayInitializationCore` link keeps the real recording
and playback factory entry, the current writer, and the stage loader with
19 support objects instead of 31. It still emits 1,381 bytes; after replay
of all 73 fields and the two displaced branches, every byte outside the
cursor window agrees. The frontier now names the actual segment append,
`operator new`, and `memset` entries rather than the old diagnostic aliases.
Copying the cursor words with `memcpy` does not close the window: with a
single scaled index, VC9 folds away the final link `LEA`; with a separate
typed link expression, it scales the index twice.
Evidence: `.analysis/replay-init-next/{replay-init-core-aligned-goal38,replay-init-live-graph-and-copies-fields-goal38}.log`.

A shared byte offset for both cursor copies and the header keeps all 73 field
roles but grows the body to 1,385 bytes. Word-indexed copies followed by a
typed terminal helper give 1,381 bytes and a smaller masked count, but move
bytes outside the native cursor window. Retain the current initializer.
Evidence: `.analysis/replay-init-next/cursor-address-aligned-goal44.log`.

Reloading the stage selection for each cursor copy and the final link adds
one global read per intervening copy. Binding the selection by reference
emits the same two extra reads. Keep the value snapshot. Separate typed
cursor-pair views preserve both indexed copies, but using that index for the
header folds away the terminal `LEA`; indexing the typed link independently
keeps the `LEA` and scales the selection twice. Naming only the end cursor
source and destination ties the current 1,381-byte owner outside the cursor
window after all 73 fields and two local edges are rebased.

The saved member-view control forms the native link address, but does so
before copying the end cursor. Both end-cursor operands then use three-byte
member accesses instead of seven-byte indexed accesses, explaining the
1,372-byte result. The independent-link control puts the link address after
both copies, but repeats the scale in a separate three-byte `LEA` and emits
1,383 bytes. The remaining task is to carry the same scaled index through
the end copy and into the late link address.
Evidence: `.analysis/replay-init-next/{native-stage-cursor-window.txt,current-stage-cursor-role-replay.log,stage-cursor-width-anchor-goal94.log}`.

Relinking the initializer with the writer's recovered USER tail preserves
all 1,381 diagnostic-replayed bytes and the same 73 field sites. Deriving
the terminal record from the copied end-cursor slot also ties that body.
A shared word-index object keeps the indexed end copy but loads both
cursors before either store and still omits the late link `LEA`; a view
starting at the stage-header field grows to 1,385 bytes. Keep the typed
stage link in the current source and use the new writer donor for probes.
Evidence: `.analysis/replay-init-next/{current-writer-full-shape-goal164,terminal-link-current-writer-audit-goal163,terminal-playback-member-view-goal164.fields}.log`.

Making the indexed cursor copies explicit observations restores each load
immediately before its store. Reusing that word index still folds away the
terminal `LEA` and leaves a 1,381-byte body. The independently typed link
keeps the terminal `LEA`, but scales the index again and emits 1,383 bytes.
Both retain all 73 field roles; neither replaces the current cursor path.
Evidence: `.analysis/replay-init-next/terminal-cursor-and-volatile-view-goal208.roles.log`.

## Loader 436B60

Copies the filename to `state+0x1DC`. Without status bit 0x20 it reads
`replay/<name>` through the shared reader, checks `t11r`/version 4 with two
separate failure exits, and reads the packed payload. With the bit set it loads
the archived copy through `LoadResourceFile(source, &size, 0)`. It then
decrypts twice, decompresses and indexes each stage link. The link must include
the real file, resource, cipher and archive sources so LTCG gives those helpers
their native ESI/EDI/EAX conventions.

### Exact complete loader codegen (2026-11-19)

The observed register schedule around `malloc` was restored by retaining a
real typed `ReplayLoadFileHeader *header` local for the `rawSize` allocation.
The existing 441-byte natural C++ loader now compiles under the pinned
VC9 `/GL` source producer to **441/441 bytes and 137/137 instructions**.
The original replay path `replay/%s` at 0x4955A8 is the same content as the
compiler's C++ string literal; the manifest now binds its genuine MAP public
`??_C@_09ONNEPONB@replay?1?$CFs?$AA@` instead of an invented external
variable. All **18 independently reviewed** call, global, CRT security and
constant-field bindings resolve and replay; the strict whole-owner comparator
reports zero differing bytes. The separate selected unit
`secondary-replay-load` is cold compiled and replayed, not instruction masked.
This proves the entire complete function body, not the native TU partition
or the whole game's replay subsystem. No ASM, aliases, padding, or patched
instructions were introduced.

## Stage lifecycle 436DA0

Marks the three replay chains, then either clears and appends a recording
segment and snapshots the stage record, or restores the integer position, the
focus and special fields and resets the emitters. Both paths zero the frame
counter.

## Layout

`src/SecondaryReplayState.hpp` describes the shared replay state. Recording
stage records are at +0x1C, segment list heads `{segment, next, previous}` at
0x3C + 12 * stage, the current tail node at +0x9C, the segment count at +0xA0
and the playback stage links at +0xA4. `g_SecondaryReplayCurrent` (0x4A8EB8)
is the replay state; `g_SecondaryControllerMode` (0x4A8EB4) is the player
controller.

## Exact integer player-position helper (2026-11-19)

The complete original 110-byte `SetSecondaryIntegerPlayerPosition` owner at
0x435630 now matches the pinned VC9 `/GL` primary-TU contribution: 22 native
instructions, all 110 bytes, and both reviewed absolute fields at +1
(`g_SecondaryControllerMode`, 0x4A8EB4) and +0x1E (double 1/128, 0x497ED0).
The C++ publishes two distinct controller integer coordinates through typed
volatile member references (to preserve publication order), then reads them for x87 conversion and marks all
eight 0xE4-stride item slots active. Expressing the publication as one ordinary
aggregate assignment lets VC9 start the X conversion before the Y store,
which is different from the target. The ordered member writes recover the
native two-store boundary, while keeping the actual type, 1/128 arithmetic,
and item loop. This is natural C++ with no assembly or padding.

Replay only `secondary-integer-player-position` for this owner; its original
C++ class identity and actual translation-unit partition remain unknown.

## Real playback callback bindings (2026-12-13)

The focused 1380-byte initializer now links the actual auxiliary, draw
and playback callbacks at 436D40, 436D80 and 436D30, plus the display
owner at 436330. The two recently recovered callback names are unified
with the existing registry declarations (ReplayAuxiliaryUpdate and
ReplayDrawCallback); no duplicate forwarding owner is needed.
Five initializer fields now resolve to real public contributions, rather
than unresolved link anchors. The complete cold initializer remains
1370 bytes, 394/406 normalized instruction keys, 75 fields and 22 calls,
identical in those diagnostics to the fresh baseline. The two renamed
canonical callbacks pass cold replay; no shared registry source or wide
context is changed. Evidence: .analysis/gpt-web-20261213n/replay-init-
real-callbacks-diag.log and replay-callbacks-renamed-cold.log.
