# Runtime sound device and WAV loading

The TH11 v1.00a sound-loading group uses the manager at 0x4C3E80 and the
two worker handles at +0x5218/+0x521C. The loading window is +0x5228,
completion flag +0x522C, and 46 pending WAV pointers occupy +0x5230..+0x52E7.
`RuntimeSoundInitialization.hpp` now names those previously opaque tail
fields without changing the physical layout.

| Address | Function | Complete target bytes |
| --- | --- | ---: |
| 0x448FF0 | StartRuntimeSoundLoading | 66 |
| 0x449040 | CancelRuntimeSoundLoading | 13 |
| 0x449100 | RuntimeSoundLoadingThread | 59 |
| 0x449140 | InitializeRuntimeSoundDevice | 793 |
| 0x449480 | RuntimeSoundReadThread | 107 |
| 0x4494F0 | StartRuntimeSoundReadThread | 34 |
| 0x449520 | ReleaseRuntimeSoundDevice | 306 |
| 0x449660 | FindRuntimeWaveChunk | 71 |
| 0x449790 | LoadRuntimeSoundBuffer | 822 |
| 0x449AD0 | PreloadRuntimeSoundBuffer | 34 |
| 0x449B00 | LoadRuntimeSoundFormats | 34 |

The startup entry clears the complete 0x52F4-byte manager, stores the window
and starts the loading thread, publishing its handle and thread ID. The
independent read-thread startup stores its handle but uses a local ID. The
reader loads 46 files in table order, publishing each pointer, and logs and
returns on the first failed load. Stop value 2 cancels the loop; after all
files are loaded it waits for any nonzero stop value.

Cancellation writes stop value 2 and returns zero. The single-WAV preloader
loads its filename through LoadResourceFile, publishes the pointer at
+0x5230 + index * 4 and returns zero or -1. The format-table preloader does
the same for `../../bgm/thbgm.fmt`, publishing the records pointer at +0x1F84.
The latter pathname is the target string at 0x494B60.

The loading-thread entry consumes no parameter. It initializes the published manager
with the loading window, waits until the stop flag becomes nonzero and writes
completion 1, even when initialization failed.

The initializer fills 128 buffer values and twelve effect IDs with -1,
creates a four-byte device owner and configures DirectSound. It creates a
32-KiB looping silence buffer using stereo 44.1-kHz 16-bit PCM, zeros its
locked first region, starts a 250-ms window timer and loads 46 named WAVs.
The stop value 2 cancels loading. Configuration defaults are 100/100.

The chunk finder reads each four-byte length into the caller's output, compares
four tag bytes through strncmp, and advances by length + 8. It adds no odd-byte
padding. The WAV loader returns 0 when the device is unavailable or cancellation
is requested; other failures return -1. It releases an existing destination
buffer before waiting for its pending WAV, takes and clears that pointer,
checks RIFF/WAVE, copies an 18-byte format and finds the data chunk. The scan
length is the RIFF length minus 12, preserving the target's actual arithmetic.
It creates a buffer, copies both locked regions, unlocks, frees the input and
calls the release-build trace. A failed lock leaves the newly created buffer
published. No bounds checks or PCM-format normalization are added.

Cleanup frees the music-format records, releases paired arrays of 128 source
and duplicate buffers, and frees all 46 pending WAVs. With a device owner
present, it kills timer ID 1, closes prepared music, clears the effects-device
pointer, stops/releases the silence buffer, deletes the music and device
owners, and frees sixteen prepared allocations. The ordering follows the
complete target, including the different timer ID used at creation.

The diagnostic family links real log, prepared-music cleanup and music-stream
bodies. SoundQueueTrace is linked as normal COFF so LTCG cannot erase its
observed call. Generic callers preserve all chunk, device and buffer inputs.
Compiler and profile remain VC9 RTM `/O2 /Ob1 /EHsc /GL`.

## Exact state and remaining differences

FindRuntimeWaveChunk, RuntimeSoundLoadingThread, StartRuntimeSoundLoading,
StartRuntimeSoundReadThread, CancelRuntimeSoundLoading and
LoadRuntimeSoundFormats are strict linked exact: 71, 59, 66, 34, 13 and 34
bytes, with one, seven, eight, four, one and two reviewed address fields.
All six cold-replay in one family with the real resource-file body and
generic caller.
The three existing initialization units also cold-replayed after the earlier
shared tail-view change.

PreloadRuntimeSoundBuffer is now strict exact at 34 bytes. Keeping the
loaded resource result and the two parameter reads in their native order
restores the ECX owner and EDX index allocation. Its single LoadResourceFile
call field is independently verified against 0x458400. The complete affected
sound-loading context cold-replayed all ten units successfully. Evidence:
`.analysis/gpt-web-20261214t/sound-final-cold.log` and
`preload-runtime-sound-buffer-strict.json`.

The remaining owners are source-present frontiers:

- RuntimeSoundReadThread is 112/107 bytes. VC9 replaces scaled indexing in
  the hot loop with a byte-offset induction variable, retaining a second
  index for the cold error path. Moving the failure handling after the loop
  gives 117 bytes; an explicit increment/break loop gives 128. Returning or
  breaking on cancellation produces the same 112-byte candidate.
- InitializeRuntimeSoundDevice is 793/793 bytes and 230/230 instructions.
  A 128-element integer fill produces the native REP STOSD; an equivalent
  memset had called the CRT. Clearing the description before the format
  restores the native zero-store order. Format constants still use different
  registers, despite moving the format pointer/thread stores and expressing
  block alignment and byte rate through their PCM relationships.
  The actual SDK WAVEFORMATEX uses pack(1); substituting it for the pack(2)
  view leaves all instructions unchanged. Reversing the local declarations
  also has no effect. A conventional field order, with either zeroing order,
  gives 778 bytes and loses the target's loop-alignment sequence.
- ReleaseRuntimeSoundDevice is 306/306 bytes and 103/103 instructions.
  Three pointer-loop comparisons use JB rather than target JL, and the device
  owner load crosses the final music-pointer clear. Explicit integer counts
  gave 321 bytes; pointer-difference counts gave 327. The simple pointer loops
  are retained.
- LoadRuntimeSoundBuffer is 678/822 bytes. Its frame is the native 0x5C, but
  live-register choices and merged failure tails differ. Linking the one-RET
  trace as LTCG had erased its observed call; normal COFF keeps that call.

The original TU partition and attribution remain indeterminate. No masked
match or matching length grants credit to these frontiers.

Direct Ghidra spans/functions and independent PE reviews cover all branches,
calls, returns, reached alignment instructions, incoming references and
adjacent INT3 padding. No jump table or foreign interior entry was found.
Evidence: `.analysis/runtime-sound-loading-review-20261130.txt`,
`.analysis/runtime-sound-buffer-review-20261130.txt` and
`.analysis/runtime-sound-loading-extents-20261130.txt`. Startup/read-worker
evidence is in `.analysis/runtime-sound-workers-review-20261130.txt`,
`.analysis/runtime-sound-read-thread-review-20261130.txt` and
`.analysis/runtime-sound-workers-extents-20261130.txt`. Cold replay:
`.analysis/runtime-sound-workers-cold-20261130.log`. The preload wrappers
and cancellation have no raw incoming references or foreign interior entry;
their evidence is `.analysis/runtime-sound-preloads-review-20261130.txt`,
the cancellation span in `.analysis/runtime-sound-workers-review-20261130.txt`,
and `.analysis/runtime-sound-preloads-extents-20261130.txt`. Their cold family
replay is `.analysis/runtime-sound-preloads-cold-20261130.log`.

## 2026-12-13: native WAV buffer extent and cleanup paths

Read the RIFF size through a byte cursor at file+4, then advance that
cursor by four to the WAVE tag. After the tag check, advance to the
chunk stream and capture its unsigned span as RIFF size minus twelve.
The earlier direct file+4/file+8 expressions gave a different lifetime
for the allocated input; the compiler kept it in EBP and merged most
error cleanups. The cursor form recovers EBX self, ESI index/cursor,
the saved input pointer, EBP span and EDI chunk-size address, including
the independently emitted format/data error cleanup paths.

The cold complete LoadRuntimeSoundBuffer contribution is now 822 bytes
(native 822, previously 678). All 38 address fields replay in place,
including 23 direct calls and six GS exit checks. The complete strict
comparison has twelve differing bytes at +293..298 and +408..413:
the size register load and output-size address LEA appear in reversed
order for both FindRuntimeWaveChunk calls. The selected separate span
expression also recovers ADD EBP,-12 rather than SUB EBP,12. It aligns
273 of 275 native operand-sensitive instruction keys. Separate output
sizes, pointer locals and an inline forwarding helper did not close
the scheduling gap. No new exact credit for this owner.

All six affected existing exact units cold-replay in the one sound
loading context. Evidence:
`.analysis/gpt-web-20261213h/wav-final-strict.json`,
`wav-selected-diff.log` and `wav-affected-cold.log`.

## 2026-12-13: PCM initialization scheduling

InitializeRuntimeSoundDevice now clears the extra-byte count before
setting the PCM tag and channel count, computes block alignment from
channels and bits, and then publishes the format pointer. The full cold
793-byte body retains all 24 fields, including the native WAV loader,
and improves normalized operand-sensitive instruction alignment from
218 to 226 of 230. Strict replay leaves five differing bytes
(+304, +316, +324, +339, +687): the two PCM constant register
assignments and one other encoding byte remain. Other field-order and
argument-order trials did not close the gap. The WAV loader retains
its 822-byte extent and twelve differences. All six existing exact
units affected by the source change pass cold replay in the sound
loading context. Evidence: `.analysis/gpt-web-20261213i/device-strict.json`,
`wav-after-device.json`, and `device-affected.log` in that directory.

The device failure path now tests the published owner before both deletion
and clearing the slot, matching the native branch directly to the failure
epilogue when the owner is null. Strict replay drops from five to four
differences (the two PCM constant loads and their store displacements).
The WAV loader remains unchanged at twelve differences; all six exact
consumers pass. See `.analysis/gpt-web-20261213j/device-final.json`
and `sound-affected-cold.log`. Additional PCM and private chunk argument
order trials did not improve the remaining code; read-worker local/result
variants retained 112 bytes, and routing through the preload wrapper
lost the native direct file-load body.

## 2026-12-13: exact sound device release

The complete 306-byte ReleaseRuntimeSoundDevice is now exact. The three
native array traversals compare signed 32-bit addresses within the fixed
global manager, rather than unsigned pointer comparisons. Explicit
integer address comparisons preserve those observed conditions for this
historical 32-bit owner. The native music-controller and device-owner
null branches skip both deletion and redundant null stores. Expressing
those guards explicitly also restores the native global load ordering.
The original 98/103 aligned instruction keys become 103/103; the
complete strict replay has zero differences across all 306 bytes and
25 reviewed fields. The device initializer and WAV loader remain at
four and twelve differences. The seven affected exact units cold-replay
in one context. Evidence: `.analysis/gpt-web-20261213j/release-strict.json`,
`release-fields.log`, and `release-affected-cold.log`.

## 2026-12-13: exact WAV buffer loader and chunk interface

The 822-byte LoadRuntimeSoundBuffer is exact. The remaining two
chunk-call preparation differences are resolved by expressing the
existing output length as a reference in the ordinary C++ interface:

    FindRuntimeWaveChunk(data, chunkBytes, bytes, name)

The native private ECX data, EAX span, EDI output and stacked name
convention is unchanged. The real 71-byte FindRuntimeWaveChunk
body and sole _strncmp field remain exact; both callers now load the
span before preparing the output address, as in the target. Other
parameter permutations either retained twelve differing bytes or
swapped the physical ECX/EAX arguments and regressed the helper.
The selected complete contribution matches all 275 instruction keys,
all 38 reviewed address fields and every byte. The sound initializer
still has four residual bytes and the release owner remains exact.

All fourteen exact consumers of the changed source, declaration and
probe pass scoped cold replay in six contexts. During that replay,
three frame units had stale stdcall-decorated FlushRenderBatch field
bindings; their actual maintained callee uses the existing cdecl
source symbol and the same native private ESI entry at 44FD10.
Updating those six field names restores strict replay without
changing target addresses, extents, offsets or the comparator.
The initial RunFrame failure was resolved by this binding correction.
Other unrelated contexts were not replayed or changed.

Evidence: `.analysis/gpt-web-20261213l/wav-final-strict.json`,
`wav-helper-final-strict.json`, the parameter trial diagnostics and
`wav-*-cold.log` in that directory.

## 2026-12-13: exact sound device initialization

The full 793-byte InitializeRuntimeSoundDevice now matches. The four
remaining differences were the two PCM constants and their destination
stack offsets. Assign the fixed four-byte block alignment for stereo
16-bit PCM before bitsPerSample, rather than deriving it from the latter
field. VC9 schedules the stores in the native order with this simple
constant initialization. The complete strict replay covers 24 address
fields and zero differing bytes. All nine exact units in the affected
sound-loading context pass cold replay, including the newly exact
822-byte WAV loader and the previously exact device release.
Evidence: `.analysis/gpt-web-20261213m/device-strict.json` and
`device-affected-cold.log` in the same directory.

### Retained sound-manager reset (2026-12-14)

The independent 44AB10 entry clears the complete 0x52F4-byte sound
owner, initializes the 128 buffer-value entries at +408 to -1, and
returns the same owner address. It uses the established runtime sound
layout and the ordinary initialization loop. The complete 43-byte
VC9 contribution matches, including the memset call and all three
global address references. Original nominal ownership remains open.
Evidence: `.analysis/gpt-web-20261214i/sound-reset-strict.json`.
