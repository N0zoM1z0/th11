# Frame dispatch, presentation and direct runtime helpers

## Scheduled frame modes (2026-12-02)

`RuntimeFrameModes.cpp` now covers two additional complete owners:

| Function | Target span | Target bytes | Canonical candidate | Replayed fields |
| --- | --- | ---: | ---: | ---: |
| RunAdaptiveFrame | 0x446080..0x4461E5 | 358 | 383 | 30 |
| RunFixedRateFrame | 0x446420..0x4465C1 | 418 | 443 | 33 |

Both use a signed skip counter at +0x14 and the existing camera/update/draw
sequence. Update result zero stops the worker and returns one; minus one
stops it and returns two. Successful work publishes elapsed frame time only
after the update/draw path. Their game-specific camera, renderer and callback
integration supports authored-game origin independently of codegen.

The adaptive mode advances nextFrame (+0x50) by 1/60 second until it catches
frameStart (+0x40), but only when bit0x10 of the cell at 0x4C3DC0 is set.
It presents through the already reconstructed adaptive presentation member.
It does not sample frameStart itself.

The fixed-rate mode samples frameStart, resets nextFrame on clock rollback
against previousStart (+0x48), then updates previousStart. It sleeps one
millisecond when the next deadline is at least 1.5 ms ahead. It runs updates
only when nextFrame is strictly behind frameStart, advancing that deadline
in 1/60-second steps first. Drawing uses `PresentRuntimeDevice`. An idle
call returns zero without updating elapsed time.

Direct Ghidra review covers all 106/124 instructions, three RET4 exits in
each owner, sole incoming calls at 0x44587E/0x4458A7, following CC padding
and no foreign interior entries or owned tables:
`.analysis/frame-modes-complete-review-20261202.txt`.
Independent full PE decoding and field inventory are in
`.analysis/frame-modes-independent-20261202.txt`.

The two maintained frontier units share one cold pinned VC9 `/GL` family.
The current build follows the update-chain closure:
`.analysis/frame-modes-after-update-exact-cold-20261202.log`.
Complete primary-owner comparisons replay every candidate address field and
leave 362/421 differences respectively. Reports use
`.analysis/{run-adaptive-frame,run-fixed-rate-frame}-after-update-exact-20261202-full-replay-20261201.json`.
The generic probe preserves the observed stack-call/RET4 boundary through
ordinary function addresses. It also emits dynamic eight-byte stack
alignment, changing the receiver allocation, register saves and zero reuse.
The update manager now correctly arrives in EBX. These remain source-present
owners with no exact credit. The initial source addition changed no previous
executable input; the subsequent dispatcher change passed its affected exact
consumers as recorded in [callback chains](CALLBACK_CHAIN.md).

The initial direct-call families produced 367/427-byte owners but specialized
their receiver into a register and returned with RET. Their smaller size
does not close the native boundary. Expressing just the update dispatcher's
lock accesses through the shared MainRuntime view leaves both maintained
callers unchanged; that private control was not adopted. The useful next
work is the real 0x445510 dispatcher and the remaining frame alignment.
The complete update-chain callee is now independently linked exact.

## Existing frame dispatch and helpers

Direct Ghidra review covers four complete contiguous bodies in the attested
original Japanese TH11 v1.00a. Returns, incoming/callee references and adjacent
return/CC padding were reviewed; there are no tables or external interior
references. Default decompiler register inputs were reconciled with native
instructions and actual callers.

| Function | Complete target extent | Bytes | Current source candidate |
| --- | --- | ---: | --- |
| `RunFrame` | 0x00446650..0x00446782 | 307 | 307, 14 differences |
| `PresentFrame` | 0x00446790..0x00446871 | 226 | 233, non-exact |
| `DisableRuntimeFog` | 0x0042A300..0x0042A335 | 54 | 54, exact |
| `StopRuntimeThread` | 0x00459430..0x00459494 | 101 | 101, exact |

The first three routines coordinate custom game camera, renderer, callback
and runtime state, supporting authored-game origin. Thread-stop origin remains
indeterminate: a generic Win32 stop/wait wrapper plus its state layout does
not independently distinguish authored from bundled support code. Origin
classification and exact codegen are separate claims.

## Update and draw dispatch

`RunFrame` takes one stack argument and returns with RET4. It flushes pending
rendering, selects camera1, applies its transforms/viewport, and runs the
update chain. Result0 stops the runtime worker and returns1; result-1 stops
the worker and returns2. Other results advance the signed-byte skip counter.
Drawing occurs when that counter reaches unsigned skip-setting+1.

A draw opens a scene, clears the batch count and both vertex cursors, forces
the fog cache to0xFF, disables fog, executes draw callbacks and flushes the
batch. It unbinds texture0, ends the scene, clears the skip counter and presents.
The continuing path publishes current clock minus frame-start time; the two
early exits do not. BeginScene/EndScene and texture-stage HRESULTs are ignored
as observed. No null-renderer fallback or counter-saturation rule was added.

The update-chain closure now restores native EBX at that call boundary.
A fresh cold `run-frame` family gives the complete 307/307-byte owner with
all 28 address fields replayed. Only fourteen bytes differ: each early return
loads its status after popping EDI/ESI/EBP, while native loads it before those
three pops. All other instructions and bytes agree after field replay.
Evidence: `.analysis/run-frame-after-update-exact-cold-20261202.log` and
`.analysis/run-frame-after-update-exact-20261202-full-replay-20261201.json`.
The earlier 315-byte generic family and 308-byte global-only specialization
are superseded by this complete comparison.

## Presentation

The native receiver is in ESI. The source uses an ordinary nonvirtual
`FrameLoopView::PresentFrame` member; it does not declare a private register
ABI. It records frame-start time and, only when wait flag equals1, checks a
positive elapsed interval below1/60 second. A positive integer result from
`(lastPresent + 1/60 - frameStart) * 1000 - 3.5` is passed to Sleep.

It records time before presenting, handles the screenshot hotkey and calls
D3D Present with four null arguments. Every negative HRESULT triggers the
observed release/prepare/Reset/restore/surface/render-state sequence and
assigns presentation state2. Reset's HRESULT is ignored. It then records the
last-present time and invokes each of two guarded global post-present hooks.
The first is now identified as `UpdateRuntimeFrameTiming` through the record
timing pointer at 0x4A8D80; the second is `SettleSecondarySpellStageTime`
through the spell pointer at 0x4A8D6C. The source uses these real symbols.
See [RUNTIME_PRESENT](RUNTIME_PRESENT.md) for the separate presentation helper
and complete exact record-timing implementation.

The timing literals were independently read: double1/60 at0x00497F68,
1000 at0x00497EA8 and3.5 at0x004983F8. The integer conversion is emitted by
the compiler and calls target0x004864E0. Callee entry review confirms zero
explicit inputs for the reset/post-present hooks, except the runtime surface
helper at0x0042B530, which takes a stack receiver. The decompiler's apparent
incoming ECX to0x00447270 is not a native input.

The earlier field-based context produced224 bytes without the target's
PUSH/POP ECX temporary frame;126 unrelocated diagnostic bytes differ after
that shift. Double time locals produced233 bytes with8-byte realignment;
a float elapsed temporary produced235 with rounding stores absent from the
target. `/fp:fast` removed those stores but returned224. A member declaration
also left224. The source keeps the ordinary precise profile and double
state fields. No dummy local, inert stack reservation or executable bytes
were introduced to force the missing frame.

### Current linked frontiers (2026-11-30)

`present-frame` now provides a reproducible small context with the real frame
clock and record-timing implementations. The 65 instructions between the
prologue and epilogue align in the diagnostic comparison with hex addresses
normalized, but VC9
emits PUSH EBP/MOV EBP,ESP/AND ESP,-8 and restores EBP instead of the target's
PUSH/POP ECX. The complete candidate is 233 bytes versus 226. A generic
one-frame caller, two independent frame callers and `/EHsc` all retain this
gap. The final context keeps both ordinary frame calls and `/EHsc`.

At that checkpoint, `run-frame` provided the larger camera/render/chain context
with the real clock and timing source. Its candidate was 315 versus307 bytes
with the update manager on the stack. The December 2 comparison above
supersedes that gap. Both frame functions remain frontier
units with no exact credit. Logs are
`.analysis/frame-loop-timing-build-20261130.log`,
`.analysis/frame-present-two-callers-build-20261130.log` and
`.analysis/frame-present-eh-build-20261130.log`. Final diagnostic comparisons
are `.analysis/frame-loop-final-diff-20261130.txt` and
`.analysis/frame-present-final-diff-20261130.txt`. The source-symbol correction
only affects the two existing FrameRuntime exact consumers; their selected
cold replay is `.analysis/frame-loop-affected-cold-20261130.log`.

## Runtime views and helper behavior

`FrameRuntimeView` overlays additional observed fields at MainRuntime root
0x004C3280. The original `MainRuntime.hpp` stays unchanged. These are partial
physical views, not a recovered complete owner size or native allocation.

| MainRuntime offset | Observed field |
| --- | --- |
| 0xF4 | D3D presentation parameters |
| 0x1E6 / 0x1EB | unsigned skip setting / wait flag |
| 0x31C | camera1, consistent with base0x204 and stride0x118 |
| 0x54C / 0x550 | active camera pointer / index |
| 0x574 | presentation state |
| 0x7F0 | worker view |
| 0x990 | fog cache, root address0x004C3C10 |
| 0x9B8 | elapsed-frame double |

Frame state has a signed counter+0x14 and doubles at+0x40/+0x60/+0x68.
Compile-time offset checks cover the views.

Fog disable returns0 without a call for zero cache. Otherwise it flushes the
current renderer, clears the cache and returns SetRenderState(FOGENABLE,0).
The natural linked convention puts its receiver in EDI.

Thread stop skips a null handle. Otherwise it writes stop-request1/pending0,
waits200ms, and on WAIT_TIMEOUT repeats those writes, sleeps1ms and waits
again. Any other wait result closes the handle and clears handle+4 and the
unknown DWORD+0x18. Other fields are left untouched. The receiver naturally
arrives in ESI; no volatility or extra synchronization was invented.

## Focused strict reproduction

One cold family puts both helpers in their real primary source TU,
`FrameRuntime.cpp`, with complete separate public PDB contributions. All155 owned bytes replay with zero differences. All five
independently reviewed bindings are declared: renderer cell0x004C3268,
batch submitter0x0044FD10 and WaitForSingleObject/Sleep/CloseHandle IAT cells
0x0048B0F0/0x0048B080/0x0048B0A0. The pinned VC9 RTM profile is
`/TP /O2 /Ob1 /Gy /MT /Isrc /GL`; receipt-bound full replay is required.

```bash
scripts/repo-python scripts/replay-exact-units.py \
  --unit disable-runtime-fog --unit stop-runtime-thread
```

Only these two new units are replayed, sharing one cold family. Previous25
canonical units' inputs remain unchanged. Their sources used as direct
support do not receive new credit or replay those canonical proofs.

The surface initializer/release and animation reset/binder now have maintained
source; reset303 and release80 have exact proofs. See
[`RUNTIME_SURFACES.md`](RUNTIME_SURFACES.md) for their current state.
Device-state reset778 and renderer texture recreation162 now have exact
proofs; preparation135 remains two bytes different. Full-dependency caller
diagnostics remain non-exact. See [`RENDER_STATE_RESET.md`](RENDER_STATE_RESET.md).

Native frame/device/resource ownership and whole-game runtime closure remain
open.
