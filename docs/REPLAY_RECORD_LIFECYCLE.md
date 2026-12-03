# Replay record lifetime and embedded stage links

The 0x2DC-byte replay record (`TitleMenuRecordView`) embeds eight 0x24-byte
`ReplayRecordStageLink` members at +0xA4. All sources are plain C++; no
`__asm`, alias or volatile tricks remain.

| Function | Address | Bytes | State |
| --- | --- | ---: | --- |
| `ReplayRecordStageLink` constructor | 437490 | 51 | Exact (`replay-record-stage-link-constructor`) |
| `ReplayRecordStageLink` destructor | 4374D0 | 37 | Exact (`replay-record-stage-link-destructor`) |
| `SumPayloadBytes` | 437500 | 79 | Exact (`replay-payload-checksum`) |
| `TitleMenuRecordView` destructor | 435C50 | 429 | Exact (`title-menu-record-destructor`) |
| `CreateReplayRecording` | 435E00 | 199 | Complete source; non-exact |
| `CreateReplayPlayback` | 435EF0 | 198 | Exact (`title-replay-playback-factory`) |
| `DeletePauseMenuReplay` | 435FC0 | 18 | Exact (`delete-pause-menu-replay`) |

## Stage link

The constructor is `memset(this, 0, sizeof *this)`, two cursor copies that
re-read memory, then the node publication; VC9 expands the memset into the
nine native stores. The destructor unlinks its node and clears both links.

## Record destructor 435C50

An ordinary out-of-line destructor that callers invoke directly; LTCG passes
`this` on the stack (`ret 4`). It frees the entry data, clears the eight stage
segment lists, frees the buffers, removes the update, secondary and draw chain
elements under critical section 0, clears `g_SecondaryReplayCurrent` if it
points here, and the compiler destroys the stage links. Buffers are released
with typed `delete`, and the chain manager is loaded after the null check.
The complete destructor matches when built as the primary TU with the real
stage cleanup, stage-link destructor and chain unregister worker. All 38
fields replay, including the owner-named EH-handler address at `48A348`;
the handler's body is a separate owner. Cold proof:
`.analysis/title-menu-record-destructor-strict-cold-20261204.log`.

## Factories

`new TitleMenuRecordView` (the member array makes the constructor
EH-protected), then `g_ReplayRecordRegistry.InitializeRecord(record, mode)`
or `LoadReplayStageData`, destroying the record on failure. The playback
factory matches all 198 bytes and ten fields with the real save-page caller,
including the owner-named EH address at `48A87B`. Both exact playback and
deletion units passed scoped cold replay:
`.analysis/menu-replay-lifetime-primary-strict-20261204.log`.

The recording factory still differs around the initializer call. With the
real initializer but a constant registry receiver, VC9 drops that receiver
from the call. A dynamic registry restores the address field, but VC9 passes
the record in EDX and mode on the stack, not the native stack record and EAX
mode. Four caller-shape controls keep the 201-byte candidate unchanged:
`.analysis/replay-recording-factory-mode-abi-controls-20261204.log`.

## Payload checksum 437500

A plain byte-sum loop over the bytes after the 8-byte header. VC9 splits it
into the two accumulators and the odd trailing byte seen in native.
