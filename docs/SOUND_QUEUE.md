# Audio command queue and streaming worker

Five complete source mappings cover 1,932 target bytes: the 1,460-byte audio
command/effect dispatcher, 177-byte streaming thread, 151-byte enqueue function,
19-byte first-buffer getter and 125-byte music-volume function. The getter,
enqueue and volume owners now have separate cold proofs. The dispatcher
remains inexact.

Eighteen complete boundaries and origins are reviewed. All18 origins remain
indeterminate: application state-machine, Win32 thread and DirectSound utility
roles alone do not distinguish game authorship, templates or reused sample
code. No new candidate entries are invented in this checkpoint. One existing
boundary grows from1,428 to1,460 because its complete owned switch table was
missing from the original inventory.

| Owner | Address | Full bytes | State |
| --- | --- | ---: | --- |
| ProcessSoundQueue | 44A340 | 1,460 | Full extent; 99 field roles, 897 masked differences |
| MusicStreamingThread | 44A900 | 177 | Source; 54/63 aligned (exact claim withdrawn: it relied on a volatile cast) |
| EnqueueSoundCommand | 44A9C0 | 151 | Exact;8 fields |
| FirstMusicBuffer | 45AA00 | 19 | Exact; no linked fields |
| SetMusicBufferVolume | 45AAF0 | 125 | Exact;4 fields |

## Corrected owner and physical views

The dispatcher is audio code, despite its position near ANM binding functions.
It consumes no input parameters; Ghidra's inferred fastcall parameters are not
used as a source contract. Its1,428-byte code has394 independently decoded
instructions through RET44A8D3. The following32 bytes,44A8D4..44A8F3, are an
eight-entry jump table indexed by opcode-1 with bounds0..7. Each Ghidra DATA
reference independently agrees with its target:44A3CA,44A40F,44A584,44A525,
44A5A7,44A5E7,44A605 and44A3AD. These are internal switch arms, not separate
function entries. Twelve CC bytes separate the full owner from thread44A900.
The old eight external-interior references all originate in this now-owned
table. No unexplained external interior entries remain.

The partial manager at4C3E80 has enabled610, thread ID614, thread handle618,
effect queue620, track records pointer1F84,32 command slots at1F88 and cached
filenames4108. Each command is10C bytes: opcode/value/step and256 text bytes.
Enqueue considers only slots0..30; the shift can copy slot31 as a sentinel.
The effect queue has12 IDs,12 counts and12 blocks of128 pan samples. This is
the same storage written by the `QueueEffect` member
([MESH_EFFECTS](MESH_EFFECTS.md)). New view names do not establish data ownership. The610 cell is named for the
dispatcher's nonzero gate; its underlying device/interface type remains open.

Music controller prefix fields include buffer pointer array4, unsigned count10,
fade14/18/1C, active30, decoderC and cross-thread busy78. Decoder record90 has dataSize1C and loopStart18 within a34-byte record.
The earlier loop label at1C was corrected by full decoder review; see
[MUSIC_STREAM](MUSIC_STREAM.md). Size/offset assertions check the
observed layouts. Its slot0 scalar-deleting destructor is modeled by a real
virtual destructor and virtual delete call. The later
[MUSIC_FACTORIES](MUSIC_FACTORIES.md) checkpoint supplies actual base/derived
resource cleanup and ordinary public destructor proofs.

The pinned SDK payload lacks dsound.h. The initial `SoundBuffer.hpp` used a
physical function-table view for observed calls. It now declares the full COM
method order with accurate stdcall signatures and opaque unused pointees;
[MUSIC_STREAM](MUSIC_STREAM.md) records the protocol comparison and current
proofs. No library implementation or compiler payload was imported.

## Dispatcher state machine

Section11 is conditional on runtime flags8000, with byte depth at runtime93B.
Disabled manager returns0 after the matching conditional exit. Music mode
uses runtime byte200 bit10; pause/resume use byte1E3 equal1; effect processing
uses byte1E4 nonzero. These are observed physical gates, not inferred ANM flags.

- Command1 optionally closes prepared music at step0, loads/caches the requested
  name and removes the command regardless of helper result. Nonzero internal
  step merely advances. It sets a repeat flag after loading.
- Command2 has separate prepared and decoder paths. Prepared steps0/2/5/7
  start, reset position, refill and play; step20 consumes. Decoder steps0..4
  stop, wait for not-busy/open, select a named track/record, reset/refill and
  play; step7 consumes. Failures consume only at the observed stages. Value
  becomes the record's boolean loop flag at refill. No missing-controller,
  invalid-index or decoder failure recovery is invented.
- Command3 stops with close flag1 at step0, consumes at1 and otherwise advances.
- Command4 stops, posts WM_QUIT, waits256 milliseconds, closes handles/deletes
  the controller, then consumes at10. A nonzero wait result posts again and
  decrements step before the shared increment, staying at2. Successful wait
  clears the handle before stage3, retaining the subsequent native close call.
- Command5 calls the actual inert trace boundary, rounds the signed value to
  float, multiplies by double60 and truncates to fade counters14/18, setting1C.
- Commands6/7 wait without advancing while configured music is busy, otherwise
  pause/resume when configuration equals1, then consume.
- Command8 applies current music volume when a controller exists, then consumes.
  Other opcodes leave the command stage unchanged.

Removal shifts at most31 records while the current opcode is nonzero. The
cursor advances with every copy. The command1 repeat branch reuses that
advanced cursor; it does not reset to the queue head or drain all queued loads.
This behavior is retained even though a different queue algorithm might look
more conventional. The final return reads the global head opcode after the
critical-section exit, not the advanced cursor's opcode.

Effect processing stops at the first negative ID. It clears the selected ID
before work. Negative count stops only; nonnegative count averages signed pan
samples when positive, clears count, then stops/resets/sets pan/volume/plays an
existing buffer. Global buffer cells are re-read between actual calls as in
the source path. Counts are not clamped to128 here. Signed sum uses32-bit wrap
and division truncates toward zero. No upper pan or volume clamp is added.

Effect volume uses rounded percentage `p`, rounded `1-p`, rounded cube,
rounded `1-cube`, then truncates gain times signed-short base+5000 and subtracts
5000. Configuration0 emits-10000. Music helper uses a square instead of a cube,
with the same100.0 divisor and final attenuation conversion. Combining these
curves would change the target. Base/configuration meanings beyond the
observed arithmetic are not inferred.

## Worker, enqueue and compiler experiments

The thread waits on one music event plus a0x4BF message mask. Missing controller
sets completion but still processes that wake result. Event0 updates only an
active snapshot; it sets busy1, passes a freshly read global controller to the
real543-byte UpdateMusicStream boundary, then freshly reads the global to clear
busy. Message wake1 drains PeekMessageA/PM_REMOVE, setting completion on WM_QUIT
while continuing to drain. Other wait results retain the native loop behavior.

A scoped volatile view expresses the worker's three independently observed
shared-pointer reads; the global declaration remains ordinary. Busy is a
volatile physical field used by worker writes and dispatcher reads. This does
not prove original C++ qualifiers or broader thread safety. A globally volatile
pointer reproduced the worker but enlarged dispatcher to1,668 bytes/1,133
mismatches through extra reads; that broader qualification was rejected.
Scoped reads retain full worker177 and dispatcher1,556/1,085.

The actual CreateThread callback pattern, independently observed in449E80, is
present in the probe. An ordinary direct-only call let LTCG remove the unused
thread context and RET4 contract. Retaining the real callback escape restores
the contract naturally. A switch over wake reason restores the target's
message/event branch arrangement. The plain pointer/alias context still made
worker168 bytes; the distinct shared reads close all177, including its internal
NOP. No alignment padding, fake parameter use or false callback ABI is added.

The first enqueue source omitted its critical section; complete target review
caught and corrected that error before acceptance. It now enters/exits section11,
scans31 slots and copies the full pointed string before step0. Its151 bytes and
all eight fields match. A full queue stays unchanged. The first getter candidate
differed in branch layout despite matching the pointer/count behavior; the
separate guards below recover the native layout without an indexed parameter.

Dispatcher attempts include a bool repeat flag and ordinary shared pointer
(candidate1,520/1,108), a DWORD repeat/busy view (1,552/1,081), the rejected
global-volatile experiment and the retained scoped worker-read context. All
complete target/candidate code and tables remain included. Private helper
calling contexts, stack frame and control-flow scheduling are still open;
source presence and lower diagnostic counts grant no exact credit.

## Reviewed helpers and proof scope

Fifteen called helpers were independently reviewed in full: filename lookup
4496B0/215, prepared load449C70/515, start449E80/291, close449FE0/178,
buffer recreation45A4F0/353 (earlier decoder-open label corrected), refill45A6F0/570, first buffer45AA00/19,
play45AA60/133, volume45AAF0/125, stop45AB70/129, pause45AC00/117,
resume45AC80/77, worker update45AEE0/543, reset position45B100/223 and
record configure45B2D0/130. At this queue checkpoint only getter and volume had body source. The later
[MUSIC_STREAM](MUSIC_STREAM.md) checkpoint implements most streaming/decoder
helpers and supersedes those source-open states. [AUDIO_DEVICE](AUDIO_DEVICE.md)
then reconstructs the full353-byte buffer/notification recreation owner and
corrects its earlier OpenMusicDecoder name; it performs no decoder-file open.
Remaining declarations denote real reviewed boundaries, with no fake
success implementations. All have full RET/reference/neighbor reviews and
no embedded tables or external interior entries.

Canonical new family: `build/match-linked/SoundQueue`. Three complete public
primary-TU contributions replay453 bytes and19 independently reviewed fields:
thread7, enqueue8, volume4. Fields bind runtime4C3280, section11/IAT cells,
music root4C9088, event4C908C, worker45AEE0, music volume4C9168,
double100 at497E50 and real conversion4864E0. Complete current source/header/
tool/producer/PE/MAP/PDB receipts and every byte pass with zero differences.

Separately, adding real AnimationRendererLifecycle support to the existing
renderer-dispatch family improves update candidates from231/180 and232/193
to213/170 and249/195. Native8-byte alignment is still absent; equal secondary
length is not exactness. Both existing exact owners, draw127 and allocator177,
retain full zero replay after this context change. Only these two affected old
owners plus the three new sound units were cold-replayed:5 units total,757
bytes/33 fields. No full cohort, broad behavior suite or infrastructure tests
were run; infrastructure is unchanged.

## Exact 123-byte WAV request producer (2026-11-12)

`QueueMusicWaveRequest` at `0x42A0D0..0x42A14A` now has complete maintained
C++ in `MusicWaveRequest.cpp`. The direct hash-attested Ghidra review and
independent mapped-PE decode agree on all **123 bytes, 34 instructions,
3 calls and a RET8**, with ten original call sites in eight containing
functions and no interior foreign entry or owned table. Its five following
CC bytes belong outside the owner.

The original copies the supplied pathname into a **256-byte stack array**
without extra bounds or null checks, finds the last dot with `strrchr`,
changes the next three bytes to `wav`, calls the queue with opcode 1 and
returns integer 1. It does not force a null terminator after those three
writes. The source retains that exact behavior, including the assumption
that the input contains a dot.

A restricted `/GL` compile with the queue treated as opaque produced
120/123 bytes; including real `SoundQueue.cpp` produced 116/123 because VC9
specialized the fixed opcode and global queue pointer. Linking the **actual
independent dynamic queue producer** `probes/sound-queue-context.cpp` and its
real `MusicStream.cpp` companion preserves the generic audio argument ABI:
**123/123 bytes, 34/34 instructions, 3/3 calls**, and zero nonfield
differences. The complete unique primary-TU PDB contribution has five
independently reviewed original fields: DIR32 security cookie at +7,
REL32 `strrchr` at +0x33, DIR32 queue root at +0x55, REL32
`EnqueueSoundCommand` at +0x5A and REL32 security-check helper at +0x6E.
All five rebind to the original target, leaving **zero differing bytes**.

Canonical linked unit: `queue-music-wave-request`; full cold PE/MAP/PDB
receipt and strict replay log:
`.analysis/music-wave-request-strict-20261112.log`. Focused diagnostic
recipe: `.analysis/probe-music-wave-request-20261112.py`; public producer:
`probes/music-wave-request-context.cpp`. The game-over menu entrance now
uses this real C++ function instead of an unresolved name-only dependency.
This success does not imply the 275/336-byte menu bosses are exact.

## Prepared music streaming startup

The complete 291-byte `StartPreparedMusic` at 449E80 now has natural
maintained source in `src/PreparedMusicStart.cpp`. Its authentic 92-instruction
owner checks the queue/device readiness, runtime byte +1E3, and prepared
mode at +200. File mode calls the separate 65-byte 449C20 entry using the
indexed cached filename; prepared mode requires the indexed wave buffer,
traces the requested index and uses the saved `SoundTrackRecord` block align
and sample rate to derive the notification chunk size. The source retains
original 32-bit overflow/truncation before rounding down to block alignment.

It creates the auto-reset music event and streaming callback thread with
real `MusicStreamingThread` 44A900 and the runtime context at +58. Then it
uses the existing `SoundDeviceOwnerView::CreateMemoryMusicStream` 45A1B0
with the source buffer, a reloaded track record, 16-byte stream GUID, rounded
chunk size and event. The event at `+0x520C` and the controller output at
`+0x5208` belong to the supplied manager, not the singleton. Only a
nonnegative HRESULT publishes the active slot at `+0x1F80`. The source deliberately does not add a failure
rollback or pointer/index guard missing in the original.

The two-factory link gives the maintained start body the native EDX data
argument, but the common failure exit is still at the end (303/291 bytes).
Separate readiness guards put it back at `+0x11` in a 291-byte warm control.
That leaves 47 masked differences in the final call sequence: VC9 reads the
cached record before loading the GUID and uses EDX for all four GUID loads,
where the original alternates ECX and EDX. Named cache inputs and inline
wrappers do not recover that schedule; a named GUID value adds a stack cookie.
Keep the matched factories while working on this argument sequence.

Removing the singleton output address from the startup body changed the
linked frame fade function. Binding `g_MusicController` by reference before
its four mode steps restores the native reloads without volatile reads.
The complete 255-byte fade owner and all eight fields pass strict cold
replay, as do the other three affected exact units.

Evidence: `.analysis/sound-queue-next/{prepared-start-native-goal.txt,prepared-start-and-fade-cold-goal.log,prepared-start-separate-ready-window-goal.log,prepared-start-tail-order-goal.log,prepared-start-argument-group-goal.log}`.

## Exact prepared music archive loader

The reviewed complete **515-byte** `LoadPreparedMusic` owner at 449C70 now
has maintained source in `src/PreparedMusicLoad.cpp`. This is the actual
load/cache dependency called by `ProcessSoundQueue`, rather than a stub. It
first checks whether a prepared sample exists for the requested index and
whether the incoming name equals the cached one; identical requests return
immediately. The comparison reads the supplied manager's cache, but the
copy writes the indexed 256-byte cache in the global sound manager. Disk
loading then requires runtime byte +200 bit 0x10 and the supplied manager's
prepared-audio gate.

The source retains **four distinct 16-entry tables** at manager offsets
+1E80 (record), +1EC0 (allocated wave), +1F00 (playback wave) and +1F40
(stored bytes). After freeing an old sample, the native logs the requested
index, conditionally enters runtime critical section 2 and opens the
separate archive pathname at +5108 with read/share-read, OPEN_EXISTING and
sequential-scan attributes. Failed open logs the archive path, conditionally
leaves the section and returns -1. The normal path resolves a track through
the real 215-byte `FindSoundTrack`, seeks to that track's data offset,
allocates exactly its stored-byte count, reads it and closes the handle.
The record table is read separately for seek, allocation, read and
publication; the initial record pointer is not kept across those calls.
Allocation failure closes the file, logs the path and invokes the actual
37-byte `LeaveRuntimeCriticalSection` wrapper. Successful read also invokes
that wrapper and only then publishes the indexed track, two data pointers
and byte count. No unobserved bounds validation, allocation fallback or
ReadFile-status rejection is introduced. The two logger format literals are
independently confirmed at native 497140/49715C.

The complete **515-byte** primary-TU owner matches after replaying all **28
fields** in `load-prepared-music`. It contains 153 instructions, 15 calls and
three RET8 exits. The direct Ghidra review finds one entry call in
`ProcessSoundQueue` and no owned table or foreign interior entry.

The queue-only link specializes `LeaveRuntimeCriticalSection` for section 2,
leaving a 32-byte helper and putting the loader's receiver in EDI. Keeping
an independent runtime and section argument restores the native 37-byte
unlock with EDI/ESI inputs. The loader then keeps its manager in EBX and
all 28 fields land at their target offsets. Naming the allocation size and
publishing through the four typed cache arrays restores the final reload
and store group without a volatile local. The separate queue proof still
has the full 1,460-byte extent and all 99 field roles, and its exact
`FirstMusicBuffer` consumer passed again.

Evidence: `.analysis/sound-queue-next/{loader-runtime-unlock-abi-goal.log,loader-natural-cache-goal.log,load-prepared-primary-native-goal.txt,load-prepared-primary-refs-goal.txt,load-prepared-primary-strict-goal.json,load-prepared-primary-affected-cold-goal.log}`.

## Strict 215-byte soundtrack basename/record lookup (2026-11-12)

The complete target `FindSoundTrack` at `0x4496B0..0x449786` is now
maintained as `src/SoundTrackLookup.cpp`. The original Ghidra direct
function/caller/xref review, independent PE decode and strict linked proof
cover all **215 bytes, 81 instructions, three calls** and its RET4, without
including adjacent padding. The original 3 callers include the prepared
515-byte loader and the 65-byte file-backed path.

The source extracts the final filename after the last `/`, or failing that
tries the last `\\`, copying the suffix (or entire name) into an unchecked
**128-byte local**. It walks 0x34-byte `SoundTrackRecord` names until a match
or the first empty name, returning the matched index or zero when exhausted.
It does not impose a new record-count bound or alter case sensitivity. Ghidra's
inferred `void` return was incorrect; the original callers consume the integer.

A genuine bounded VC9 `/GL` initially yielded **216/215 bytes**. Eight
source variants identified two essential C++ lifetimes: initialize `index`
before the `strrchr` calls, and keep the no-slash filename-copy path before
the suffixed path, preserving the native EDI index and conditional copy loop.
The resulting source was **213 bytes** but still optimized its final ternary
into a branchless sign/bit mask. Expressing the native fallback as
`if (!records[index].name[0]) index = 0; return index;` restored the final
CMP/JNE/XOR/JMP/MOV sequence naturally without forced registers or no-op
instructions. **All 215 bytes and 81 instructions now match exactly**.

The independent strict VC9 primary-TU proof replays all **four** native fields:
DIR32 security cookie `0x4A2088` and REL32 calls to CRT `strrchr` (twice,
`0x460560`) and `__security_check_cookie` (`0x45FC2C`). All original code
bytes and each field match with **zero differences**, current source/tool and
producer receipts. Canonical unit: `find-sound-track`; strict log:
`.analysis/find-sound-track-strict-20261112.log`; public dynamic producer:
`probes/sound-track-lookup-context.cpp`. No unrelated full cold replay was run.

## Original single-byte release tracing leaf (2026-11-12)

The independently reviewed original `TraceSoundQueue` at `0x44AB00` is
**one `RET` byte**, with callers cleaning their own variadic trace arguments.
The complete native function boundary and callers were checked directly;
following `CC` bytes are outside the owner. `SoundQueueTrace.cpp` uses an
ordinary empty variadic C++ body—no inline assembly or injected opcodes.
Its own pinned VC9 **normal-COFF** strict replay accepts the complete
one-byte auxiliary/COMDAT contribution, with **no relocation fields** and
zero differing bytes. Canonical unit: `trace-sound-queue`. This does not
establish original authorship or permit inlining away its parent calls.

## File-backed music startup dependency (2026-11-12)

`StartPreparedMusicFile` at 449C20 now has full **65-byte** source in
`PreparedMusicFile.cpp` with an independent caller in
`probes/prepared-music-file-context.cpp`. The native code tests the active
music controller at queue+5208 and returns -1 if missing. Otherwise it
calls the newly strict-exact 215-byte `FindSoundTrack`, obtains the decoder
at controller+C, passes the selected 0x34-stride `SoundTrackRecord` to
`ConfigureMusicDecoder` with offset zero, traces the index using the true
one-byte `TraceSoundQueue` and returns zero. All **21 target instructions,
three calls and two returns** belong to this complete owner.

The historical opaque-finder/generic-caller VC9 `/GL` diagnostic produced
**74 candidate / 65 native bytes**, 23/21 instructions, 3/3 calls and
four candidate address fields. This result was **non-exact and is now superseded
by the strict real-parent proof below**; its original private ESI manager and ECX
filename scheduling is not faked with incorrect calling conventions.
Private comparison: `.analysis/probe-prepared-music-file-20261112.py`.

The 291-byte `StartPreparedMusic` now calls this actual two-argument C++
boundary with the manager and cached path. Its latest full producer diagnostic
is 292/291 bytes (previously 291/291 using an opaque filename-only callee),
so it also remains non-exact. These C++ changes do not affect the independently
accepted 215-byte finder, 123-byte WAV request or one-byte logger; those two
new exact units were re-cold-replayed together with zero differences.

## Strict exact 65-byte file-backed startup (2026-11-12)

The complete `StartPreparedMusicFile` at `0x449C20..0x449C60` now passes
its own strict linked replay: **65/65 native bytes, 21/21 instructions,
3/3 calls and all four original linkage fields**. The native reads the
manager's controller pointer at `+0x5208`, returns -1 immediately when it
is absent, uses the now-exact `FindSoundTrack` to select a 52-byte WAV
record, passes its decoder at controller `+0x0C` to `ConfigureMusicDecoder`
(`0x45B2D0`), calls the genuine variadic `TraceSoundQueue` (`0x44AB00`),
and returns zero. The normal native return is a plain `RET`, not a `RET4`.

An opaque-callee build produced **78/65**, whereas the true parent
`PreparedMusicStart.cpp` together with exact `SoundTrackLookup.cpp` and
`MusicStream.cpp` causes VC9 `/GL` to allocate the receiver in ESI and the
filename in ECX, restoring the complete native owner naturally without
redeclaring an artificial register ABI. All four independently reviewed
fields replay: the three REL32 calls to the exact track finder, decoder
configuration and trace leaf, and the native trace-format DIR32 at
`0x497124`. The full owner is uniquely public in the source TU's PDB/MAP,
with current compiler/source/producer receipt and zero replay differences.
Canonical unit: `start-prepared-music-file`; log under
`.analysis/start-prepared-music-file-strict-20261112.log`. Only this scoped
producer was cold compiled; the unrelated exact cohort was not replayed.

## Exact 178-byte prepared music shutdown boss (2026-11-12)

`ClosePreparedMusic` at `0x449FE0..0x44A091` now has a complete, naturally
compiled C++ owner in `src/PreparedMusicClose.cpp`. Its source checks the
manager's extended music controller at `+0x5208`, stops playback through the
true `StopMusicStream` (`0x45AB70`, `closeFile=1`), then, if a worker exists,
posts `WM_QUIT` and repeats the original 256-ms `WaitForSingleObject` loop
with another post on each nonzero result. It closes the worker and event
handles at `+0x618/+0x520C`, zeros only the worker field, re-reads the
controller independently and invokes the native virtual scalar-deleting
destructor if present. No additional worker cancellation, wait bound,
exception cleanup or null guard was invented.

Pinned VC9 `/GL` with real `SoundQueue.cpp`, `MusicStream.cpp` and a dynamic
sound queue producer restores the original private ESI manager receiver,
Win32 import pointer loads and virtual deletion. The cold linked full
primary-TU PDB/MAP/PE owner matches all **178/178 bytes, 55/55 instructions,
8/8 call sites**, plus all four independently checked address fields:
`StopMusicStream` REL32, `PostThreadMessageA`, `WaitForSingleObject`,
`CloseHandle` DIR32/IAT roots. The source does not patch code bytes or force
an ABI declaration. The complete matched function has one RET and no
embedded table. Canonical strict unit: `close-prepared-music`; receipts and
comparison are in `.analysis/close-prepared-music-strict-20261112.log`.

The immediately related 515-byte load and 291-byte start bosses retain
complete, independently compiled sources but are **not** declared exact.
Only the closing function's local cold replay was needed here.

## Exact 178-byte prepared music shutdown boss (2026-11-12)

`ClosePreparedMusic` at `0x449FE0..0x44A091` now has maintained, complete
C++ in `src/PreparedMusicClose.cpp`. Its **178 bytes, 55 decoded instructions,
eight calls and ordinary RET** cover the *entire* native owner. It first
checks the manager's current controller at +0x5208, invokes the actual
`StopMusicStream(controller, 1)`, then performs the original background-worker
shutdown if `thread` is nonnull. It sends `WM_QUIT`, calls
`WaitForSingleObject(thread, 256)` and repeats the message/wait cycle until
`WAIT_OBJECT_0`. It closes both the worker handle and the music event at
+0x520C, clears the thread slot, re-reads the controller and invokes the
real virtual scalar-deleting destructor before clearing +0x5208. Neither
invented early termination on wait failure nor extra cleanup is introduced.

An isolated source link emitted 178 bytes but 56 instructions and 47
positional nonfield differences. Adding actual `MusicStream.cpp` restored the
55-instruction shape, while linking its true parent `SoundQueue.cpp` with the
independent dynamic queue caller recovered the native ESI manager register and
all remaining instructions. The complete real-producer contribution is now
**strict 178/178 exact** after pinned VC9 `/GL` cold compilation, unique
primary-TU PE/MAP/PDB ownership and exhaustive independent field replay.
The four original linkages are REL32 `StopMusicStream` (45AB70) and DIR32
IAT entries for `PostThreadMessageA` (48B27C), `WaitForSingleObject`
(48B0F0), and `CloseHandle` (48B0A0). All **four fields and every code byte**
match exactly, with current source/compiler/producer receipts. Canonical unit
`close-prepared-music`; strict evidence:
`.analysis/close-prepared-music-strict-20261112.log`, bounded experiment
`.analysis/probe-prepared-music-close-20261112.py` and public dynamic producer
`probes/prepared-music-close-context.cpp`. No full cold replay was run.

## Exact release-only audio and input no-op entries (2026-11-12)

The independently reviewed complete `InputNoOpEntry` (`0x459BC0`) and
`TraceMusicStream` (`0x45B5A0`) both consist of a single `RET` byte.
`src/AudioNoopLeaves.cpp` now defines their ordinary release-build
C++ bodies. The latter retains a variadic source signature for its actual
music stream tracing callers without inventing a formatter implementation.
Both are independently **1/1 byte exact** under pinned VC9 normal COFF,
with zero relocation fields and complete current object receipts. Their
canonical units are `input-noop-entry` and `trace-music-stream`.

## FirstMusicBuffer block order (2026-11-28)

`FirstMusicBuffer` (0x45AA00, 19 bytes) builds to the native size in the
`SoundQueue` context, but the nested ternary puts the shared `return 0`
block last; native falls through to it right after the null test
(`test; jne; xor eax, eax; ret`) and reaches it again from the unsigned
count test (`jbe`). An early `if (!self->buffers) return 0;` is the likely
source shape. `SoundQueue.cpp` is linked by many contexts, so try it together
with other shared-source changes.

## Shared command refill/result paths (2026-12-13)

The complete 1460-byte dispatcher now has an explicit canonical frontier,
with 1428 code bytes and its eight-entry table. Independent original
instruction/operand decoding establishes 99 fields (20 REL32 and 79 DIR32,
including the table operand and eight table cells). The original inventory
missed the immediate at `+0x560`: `cmp ebx, 0x4C4500` tests the effect count
cursor against the first pan row, which is also the one-past count address
(`g_SoundManagerQueue + 0x680`). The volume-record view,
manager offsets, actual import slots and fade/attenuation constants are
bound to their original addresses.

In the current pinned toolchain the minimal focused context produced
1536 bytes and 224/394 aligned operand-sensitive instruction keys. Linking
the actual prepared-load/start/close/file and track lookup functions, plus
the ordinary trace implementation, reached 1528 bytes and 246 keys.
Reordering the switch arms alone increased the extent to 1540. Sharing
the real prepared/decoder refill call reduced the extent to 1492; sharing
the subsequent HRESULT sign check with prepared reset and preserving the
original arm order reaches 1476 bytes, 249 aligned keys, 91 fields and
19 relative calls. Both refill paths still acquire their own buffer and
perform the original value/reset operations before joining. No exact
claim: the strict comparator rejects the remaining 16-byte extent gap.
The compiler still hoists controller reads and merges the play paths;
the original entry has an eight-byte frame versus the candidate's
20-byte frame. Generic audio-engine provenance remains unresolved.

All 54 exact consumers of the changed SoundQueue.cpp passed scoped cold
replay in 18 compilation contexts. See
`.analysis/gpt-web-origin5-20261213/sound-native-fields.json`,
`sound-selected-diag.log`, `sound-selected-strict.log` and
`sound-affected-*.log`.

### Recover the effect-pan countdown and the small frame

The target averages the samples with a guarded, pointer-walking countdown
at `44A797..44A7B6`. With the existing cold support objects, a guarded
`do ... while (--remaining)` prevents VC9 from unrolling the accumulation.
It restores the eight-byte frame and the native `add`, pointer increment
and decrement loop. A count-down `for` still unrolls. The `do` form leaves
out the second positive-count test before division and is only 1,396 bytes.

Combining that loop with local controller snapshots in opcode 2 restores
some of the missing per-phase loads. It yields 1,464 bytes, with 49
instruction-alignment hunks instead of the tracked 1,476-byte owner's 84.
Moving the command shift's opcode test into a post-tested loop recovers the
full 1,460-byte extent. In the best aligned control, the shift walks at most
31 entries with a countdown: 883 byte positions differ after field masking,
and all eight switch cells decode. Only 37 fields share a native offset
and type, so strict replay rejects the layout. No source change is retained.

The candidate keeps constant 1 in EDI across the initial queue-enabled
guard. The native prologue saves only EBX and ESI there. Next, isolate that
constant's lifetime and keep the native second positive-count test before
IDIV. Use the post-tested shift as a size-matched control, not as proof of
matching table destinations or argument setup.

Evidence: `.analysis/sound-queue-next/{dispatcher.txt,baseline-cold.log,pan-average-loop.log,guarded-pan-command-composition.log,remove-command-joins.log,matched-extent-fields.log}`.

### Publish the loop flag during refill argument setup

With the exact refill callee, the tracked queue cold-links at 1,472 of
1,460 bytes and passes the controller in EBX again. The earlier 1,460-byte
control grows to 1,496 in this graph. In both phase-2 paths, placing the
assignment to `command->value` in the refill argument recovers the native
push/store/push order and eliminates the re-read of that command field.
The call still merges across both paths. This warm body is 1,484 bytes;
it uses ESI for the streamed buffer and reloads a spilled EBX after refill.
The target uses EBX for that buffer until it loads the controller, and
carries no zero value through the call. Keep the argument control, but do
not replace the tracked queue with it.

An early null return followed by an explicit unsigned nonpositive count
return also matches all 19 bytes of `FirstMusicBuffer` in the warm queue
graph. A ternary folds the early return into the late tail instead. This
getter does not change the queue residual; retain it for the next shared
source checkpoint.

Evidence: `.analysis/sound-queue-next/{post-refill-dispatch-compare.log,refill-new-context-calls.log,refill-argument-tail.log,remove-after-refill.log,first-buffer-closed-window.log}`.

### Isolate the effect-volume lane from the queue layout

In the current refill graph, folding the pan loop back to a guarded
countdown recovers the eight-byte frame. After aligning the enabled-volume
lane and replaying its six fields, 114 of 116 bytes match, including the
entire x87 calculation and `FIMUL`. The two differences name EBX instead
of EBP for the buffer's vtable. Separate references to the intermediate
rounding values change the stack homes and lose `FIMUL`.

The guarded loop by itself leaves a 1,428-byte owner with eight controller
reads and one play call still merged. Combining separate count/pan cursors
with the refill-argument control retains all 89 external roles and the same
near-native volume lane, but yields 1,480 bytes and one surplus address
field. Explicitly sharing the repeat word with the pan cursor emits the same
code. Keep these controls private and recover the per-phase controller loads
before tuning the tail further.
Evidence: `.analysis/sound-queue-next/{effect-rounding-owner-fields,dispatch-and-effect-work-cells,sound-effects-current-pan-tail}.log`.

Scoped controller reads restore both play calls and all native external
roles when the effect loop uses independent count and pan cursors. In the
verified-input warm link, the pointer-bound control pairs all 99 fields
at their emitted sites; it is 1,488 bytes rather than 1,460. The narrower
1,464-byte control still merges four controller loads. In both, the enabled
volume lane matches 114 of its 116 bytes after replaying its six fields.
The sentinel is not an extra field in the pointer-bound control. Keep that
control for recovering the command and loop layout. Evidence:
`.analysis/sound-queue-next/{queue-late-controller-and-cursors-goal,queue-corrected-sentinel-fields}.log`.

### Restore the complete queue extent and close the first-buffer accessor

Keep the controller snapshots in their own command phases. The streamed
reset reads the decoder again after the call, while the prepared refill
reuses its phase's controller. The pan loop uses independent count and pan
cursors, a guarded sample countdown, and the one-past count bound. Reading
the saved repeat flag after the copy prevents it merging into the command
registers. Together these give the native eight-byte frame and full
1,460-byte extent. The cold owner pairs all 99 fields at their emitted sites;
25 sites and two switch destinations already align. The enabled-volume lane
matches all 116 bytes after its six fields are replayed. The rest of the
owner still has displaced fields and 1,192 positioned differences. Start
with the duplicate argument setup before `LoadPreparedMusic`: VC9 merges it
ahead of the call where the original joins only after pushing both words.

Writing the two opcode-1 load calls separately keeps both native push
sequences and lets VC9 join at the call. The ordinary form is 1,472 bytes;
keeping the disabled-path track load separate with a volatile read gives a
1,460-byte diagnostic with 567 masked differences and all 99 field roles.
The remaining difference inside the argument setup is the callee receiver
(EDI instead of EBX). The refill branches still share arguments too early;
spelling those calls separately changes the prologue and grows the owner
again. Keep the 1,460-byte trial private until the next queue source change.
Evidence: `.analysis/sound-queue-next/{queue-prepared-argument-join-entry-goal,queue-prepared-argument-join-fields-goal,queue-prepared-and-refill-joins-goal}.log`.

The exact loader's generic unlock context now gives the prepared-load call
its native EBX input. Put the refill call on each of the prepared and
streamed edges and pass the assigned loop value directly. VC9 then joins
after the pushes while retaining all 99 field roles. The warm control is
**1,460 bytes with 367 masked differences**, using ordinary track reads;
`LoadPreparedMusic` retains its full matching body in that link. The refill
group's remaining instruction differences are in the streamed path: it
carries the buffer in ESI rather than EBX and tests the decoder size against
EBX rather than EAX. Removing volatile qualification from the busy reads
or computing the fade duration before its flag store did not improve the
whole body. The saved image is
`build/probe-ltcg/lk/process-sound-queue-frontier/queue-exact-loader-both-refills-unguarded-track-snapshot`.
Evidence: `.analysis/sound-queue-next/{queue-refill-with-exact-loader-goal,queue-refill-after-stack-join-window-goal,queue-busy-and-fade-joins-goal}.log`.

Compare the count cursor and sentinel as signed addresses to recover the
native `JL` without moving the loop or losing any of the 99 fields. The
complete warm comparison goes from 367 to 366 masked differences. Expressing
it as a signed distance from the first slot instead drops the sentinel
field and adds a stack slot. Changing the first pan guard from positive to
nonzero grows the body to 1,464 bytes. The streamed refill still carries
the buffer in ESI even with a separate zero or decoder pointer in source.
Evidence: `.analysis/sound-queue-next/{queue-effect-cursor-and-pan-goal,queue-streamed-refill-carriers-goal}.log`.

In the exact-loader donor graph, loading the pan loop's countdown from the
count slot rather than copying the initial count recovers the full 116-byte
nonzero-volume lane after replaying its six address fields. The complete warm
queue remains 1,460 bytes with all 99 field roles and improves from 366 to 338
masked differences. VC9 now folds away the second positive-count test and
loads the buffer before clearing the count; neither matches native. The same
source in the configured support graph gives 1,476 bytes and loses the volume
match, so retain the tracked queue. Separate reset/loop-flag helpers did not
recover EBX for the streamed buffer. Keep the pan-countdown control at
`build/probe-ltcg/lk/process-sound-queue-frontier/queue-exact-loader-goal11-pan-count-and-sample-inline`.
Evidence: `.analysis/sound-queue-next/{queue-streamed-reset-and-pan-countdown-goal11,queue-pan-source-in-configured-graph-goal11}.log`.

In the current configured cold image, the 116-byte volume lane also matches
when rebased three bytes later and its six fields are replayed. The deficit
is in the preceding pan lane: the second positive-divisor guard is absent
and the buffer load precedes the count clear. A pretested nonempty countdown
recovers the second guard but swaps the sample and countdown registers and
uses `JE` for the first guard. Returning the buffer through a count-clear
helper emits the same lane as the baseline.

Observing the count clear and buffer slot through volatile references restores
store-before-load without changing the 1,460-byte extent. In that control,
spelling the second guard `count >= 1` keeps both checks and the native
sample/countdown registers, but emits `CMP EBP,1; JL` instead of `TEST EBP,EBP;
JLE` and grows the full function to 1,464 bytes. Keep the maintained source.
In the verified loader graph, rereading the divisor from its queue slot
instead of retaining the count grows the owner to 1,468 bytes. Naming the
streamed loop value before the refill call ties the 338-byte masked
comparison; binding the returned buffer by reference grows it to 1,472
bytes. The loader's 515-byte masked comparison is unchanged in these links.
Evidence: `.analysis/sound-queue-next/pan-and-refill-snapshots-goal39.log`.
Evidence: `.analysis/sound-queue-next/{current-queue-pan-native-cold-goal18,queue-pan-variant-local-windows-goal18,queue-pan-local-order-goal27,queue-pan-with-clear-goal27}.log`.

In the configured graph, keeping count-clear before buffer-load and making
entry unsigned preserves the native countdown registers and the second
`TEST EBP,EBP; JLE`. The accumulation, division and count clear align
one byte late, with `JE` instead of the first `JLE`. The whole owner grows
to 1,464 bytes. A signed entry with an explicit loop exit keeps all 1,460
bytes and loses the second guard again. Both retain all 99 field roles
and the rebased 116-byte volume match. Evidence:
`.analysis/sound-queue-next/pan-exit-and-buffer-goal55-{fields,local}.log`.

The same cold family proves `FirstMusicBuffer` at `0x45AA00` using both
actual queue calls and the independent controller caller. Separate null
and unsigned positive-count guards preserve the early exit and ECX input.
The complete 19-byte primary-TU PDB contribution matches with no fields.
All existing exact consumers of `SoundQueue.cpp` passed the affected cold
replay. Evidence: `.analysis/sound-queue-next/{queue-goal-scoped-cold-fields.log,queue-goal-scoped-positioned.log,first-buffer-goal-strict.json,scoped-consumer-cold-goal.log}`.

### Retained music fade starters (2026-12-14)

The independent 44AA60 and 44AA80 entries set fade mode one and
initialize both fade frame counts from seconds times double 60.0.
The latter obtains the controller from the existing RuntimeSoundOwnerView
music field and skips an absent controller. Natural chained assignment
preserves the native countdown-first store order. The complete 31- and
43-byte contributions match all four address fields. Original nominal
class and TU ownership remain open.
Evidence: `.analysis/gpt-web-20261214i/start-retained-*-fade-strict.json`.

### Retained prepared buffer cleanup (2026-12-14)

The independent 44AAD0 entry frees and clears the indexed loaded buffer
at manager+1EC0, leaving the cached track and playback buffer untouched.
The prepared-music loader and sound shutdown corroborate this array.
The complete 32-byte linked contribution matches the free call at +13
and all remaining bytes. Original nominal ownership is open.
Evidence: `.analysis/gpt-web-20261214k/music-cleanup-strict.json`.

### Retained music pointer reads (2026-12-14)

The independent 44AAB0 and 44AAC0 entries read the already established
track pointer at decoder+90 and decoder pointer at sound owner+C.
Their complete 7- and 4-byte contributions match without address
fields in the dynamic linked context. The exact physical reads do
not establish original nominal owner or TU identity.
Evidence: `.analysis/gpt-web-20261214n/read-retained-music-*-strict.json`.
