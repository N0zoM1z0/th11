# Runtime sound device and WAV loading

The TH11 v1.00a sound-loading group uses the manager at 0x4C3E80 and the
two worker handles at +0x5218/+0x521C. The loading window is +0x5228,
completion flag +0x522C, and 46 pending WAV pointers occupy +0x5230..+0x52E7.
`RuntimeSoundInitialization.hpp` now names those previously opaque tail
fields without changing the physical layout.

| Address | Function | Complete target bytes |
| --- | --- | ---: |
| 0x449100 | RuntimeSoundLoadingThread | 59 |
| 0x449140 | InitializeRuntimeSoundDevice | 793 |
| 0x449520 | ReleaseRuntimeSoundDevice | 306 |
| 0x449660 | FindRuntimeWaveChunk | 71 |
| 0x449790 | LoadRuntimeSoundBuffer | 822 |

The thread entry consumes no parameter. It initializes the published manager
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

FindRuntimeWaveChunk and RuntimeSoundLoadingThread are strict linked exact:
71 and 59 bytes, with one and seven reviewed address fields. The three
existing initialization units also cold-replay after the shared tail-view
change. Only these two compilation families are affected.

The remaining owners are source-present frontiers:

- InitializeRuntimeSoundDevice is 793/793 bytes and 230/230 instructions.
  A 128-element integer fill produces the native REP STOSD; an equivalent
  memset had called the CRT. Clearing the description before the format
  restores the native zero-store order. Format constants still use different
  registers, despite moving the format pointer/thread stores and expressing
  block alignment and byte rate through their PCM relationships.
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
`.analysis/runtime-sound-loading-extents-20261130.txt`.
