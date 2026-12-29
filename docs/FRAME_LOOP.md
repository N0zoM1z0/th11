# Frame dispatch and presentation

Three complete frame owners are now linked exact in the real application
calling context. The separate basic presentation member remains a frontier.

| Function | Complete target span | Bytes | State |
| --- | --- | ---: | --- |
| RunAdaptiveFrame | 0x446080..0x4461E5 | 358 | exact, 30 fields |
| RunFixedRateFrame | 0x446420..0x4465C1 | 418 | exact, 33 fields |
| RunFrame | 0x446650..0x446782 | 307 | exact, 28 fields |
| FrameLoopView::PresentFrame | 0x446790..0x446871 | 226 | candidate 233, nonexact |
| DisableRuntimeFog | 0x42A300..0x42A335 | 54 | exact |
| StopRuntimeThread | 0x459430..0x459494 | 101 | exact |

## Complete frame closure through WinMain (2026-12-02)

The natural WinMain reconstruction supplies the actual calls to all three
frame modes, with their state receiver at MainRuntime+0xB08. Connecting the
real clock, update/draw chains, presentation, logging, input, renderer and
whole-file bodies restores native EBP receiver storage, EBX zero reuse and
all three RET4 paths. RunFrame's last fourteen differences disappear without
changing its implementation: each early return now sets EAX before the three
register pops, exactly as in the target.

An independent manager receiver in the non-runnable probe preserves the
update-chain argument. Without it, singleton-only calls specialize that
argument away, removing the frame's manager load and EBX reuse. The actual
[update dispatcher](CALLBACK_CHAIN.md) remains independently exact.
Adaptive scheduling also reads its flags through the existing MainRuntime
window view; the former independent scalar declaration has been removed.
See [the application findings](RUNTIME_APPLICATION.md) for state ownership.

Cold VC9 RTM `/O2 /Ob1 /MT /GL` acceptance uses complete public primary-TU
PDB contributions and current source/tool/producer/PE/MAP/PDB identities.
All 91 address fields replay with zero byte differences. The latest affected
replay passes the three frames and the new 98-byte log owner in three cold
contexts, 93 seconds:
`.analysis/runtime-main-flow-log-affected-cold-20261202.log`.
Individual strict reports are:

- `.analysis/run-adaptive-frame-main-log-strict-20261202.json`
- `.analysis/run-fixed-rate-frame-main-log-strict-20261202.json`
- `.analysis/run-frame-main-log-strict-20261202.json`

The shared flag-view edit replays its one existing exact consumer in ten
seconds: `.analysis/runtime-application-shared-inputs-cold-20261202.log`.
The fresh dispatcher proof is
`.analysis/execute-update-chain-window-state-strict-20261202.json`.
The original nominal class and translation-unit partition remain open.
[WinMain](RUNTIME_APPLICATION.md#recover-the-window-metric-cache-and-chain-owner)
now has its own exact proof.

## Update admission and drawing

All three frame functions flush pending rendering, select camera1, apply its
transforms/viewport and run the update chain. Result zero stops the worker
and returns one; minus one stops it and returns two. Other results increment
a signed-byte skip counter at receiver+0x14. Drawing occurs when that counter
reaches the unsigned skip setting plus one.

Drawing opens a scene, clears the batch count and both vertex cursors, forces
the fog cache to0xFF, disables fog, executes draw callbacks and flushes the
batch. It unbinds texture0, ends the scene, clears the skip counter and presents.
The continuing path publishes clock minus frame-start time. Early exits do not.
The ordinary RunFrame path uses the basic PresentFrame member.

Adaptive mode advances nextFrame (+0x50) by 1/60 second until it catches
frameStart (+0x40), only when presentation flag0x10 is set. It does not sample
frameStart itself and draws through the exact adaptive presentation member.

Fixed-rate mode samples frameStart, resets nextFrame on rollback against
previousStart (+0x48), then updates previousStart. It sleeps one millisecond
when the deadline is at least 1.5 ms ahead. It admits updates only when the
deadline is strictly behind frameStart, advancing it in 1/60-second steps
first. Drawing uses PresentRuntimeDevice. Its idle path returns zero without
updating elapsed time.

## Target review and useful failed controls

Direct Ghidra and independent PE review cover every owner, return, incoming
call and neighboring CC padding. None of the three frame owners has foreign
interior entries or owned tables. The scheduled modes have 106/124 instructions
and sole entry calls at0x44587E/0x4458A7:
`.analysis/frame-modes-complete-review-20261202.txt` and
`.analysis/frame-modes-independent-20261202.txt`.
The basic frame/presentation and helper reviews are retained in the earlier
frame-loop evidence referenced by Git history.

The initial generic contexts gave scheduled owners at381/441 bytes, then
383/443 after the dispatcher repair: their stack-call boundary was preserved,
but eight-byte realignment changed receiver and zero registers. A direct-call
probe produced smaller367/427-byte owners while changing RET4 to RET.
Those whole-owner controls do not replace the current primary cold proofs.

After the dispatcher closure, RunFrame reached307/307 with only fourteen
return-scheduling differences. Arithmetic status returns, assigning the status
before or after thread stop, and `/EHsc` all retained that gap. Evidence:
`.analysis/run-frame-epilogue-trials-20261202.log`.
The real application call graph, rather than return spelling, closed it.

## Remaining basic presentation frame gap

PresentFrame records frame start and, only when the wait flag equals one,
checks a positive elapsed interval below1/60 second. A positive truncated
`(lastPresent + 1/60 - frameStart) * 1000 - 3.5` is passed to Sleep. It records
before-present time, handles screenshots and presents with four null arguments.
A failed HRESULT triggers release/prepare/Reset/restore/surface/state setup
and presentation state two. It then records last-present time and settles the
two guarded record/spell timing owners.

The fresh application-family primary contribution remains233/226 bytes with
all24 fields replayed and223 positional differences. Eight-byte stack
realignment and EBP restoration replace native PUSH/POP ECX; the middle code
still aligns after relocation. Complete comparison:
`.analysis/present-frame-application-20261202-full-replay-20261201.json`.
Earlier float temporaries changed rounding stores; `/fp:fast` shortened the
body but did not close it. No artificial stack reservation was adopted.

### Retained suspended-thread starter (2026-12-14)

The independent 4594E0 entry is the suspended counterpart of the ordinary
4594A0 starter. It stops the previous worker, records the callback, sets
pending and clears stopRequested, and passes CREATE_SUSPENDED to the CRT
thread creation routine. The complete 56-byte contribution matches with
the real stop routine and both reviewed call fields. Original nominal
ownership remains open. Evidence: `.analysis/gpt-web-20261214j/thread-strict.json`.

### Retained fog enable (2026-12-14)

The independent 42A2C0 owner enables fog only when the cached value differs
from one, flushing the renderer first and returning the device HRESULT.
The existing FrameRuntimeView fog field and the adjacent disable owner
corroborate the natural C++ implementation. A dynamic renderer caller
keeps the real flush routine live. All 54 bytes and both reviewed address
fields match. The original nominal class and TU remain open.
Evidence: `.analysis/gpt-web-20261214j/fog-strict.json`.

### Retained runtime worker destruction (2026-12-14)

The independent 429010 entry invokes the non-deleting ThreadInf base
destructor on the worker embedded in MainRuntime at +7F0. An ordinary
qualified destructor call emits the base vtable store and real
StopRuntimeThread call. The complete 23-byte owner matches all four
address fields. The original exit registration and nominal TU remain open.
Evidence: `.analysis/gpt-web-20261214m/worker-strict.json`.
