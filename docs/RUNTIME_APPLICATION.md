# Application entry and frame dispatch

`RuntimeApplication.cpp` reconstructs the complete 2,193-byte WinMain owner at
0x445510..0x445DA0. Direct hash-attested Ghidra and independent PE review cover
all 597 instructions, the sole CRT caller at 0x461AAD, one RET16 exit, adjacent
CC padding and no foreign interior entry or owned table. The CRT call and
RET16 establish the ordinary four-argument Win32 entry signature; only the
instance argument is consumed, and the final result is zero.

The current cold VC9 RTM `/O2 /Ob1 /MT /GL` frontier is 2,150 bytes. Its complete
public primary-TU PDB contribution has all 212 address fields replayed and
1,771 differences. The 0x12C-byte aligned frame agrees. Remaining gaps include
critical-section loop induction, allocation/null publication, chain-head
construction scheduling, session-result block placement, display-interval
selection and cleanup register choices. WinMain has no exact credit yet.

## Startup and session lifetime

Startup stores the process instance, enables the one-millisecond timer period,
allocates the observed four-byte process token, enables runtime locking and
initializes twelve critical sections. It appends the startup log and creates
the named `Touhou 11 App` mutex. The cell at 0x4C9898 is that HANDLE, rather
than the formerly unidentified integer gate. Duplicate-instance errors take
cleanup; the path checker independently rejects a null mutex result.

After configuration loading, option0x100 or the Shift key opens dialog203.
Presentation flags0x60 abort startup. Otherwise the saved display mode is
published and the executable checksum is computed. Each session creates two
chain heads and a pause field, initializes joystick/keyboard/input state,
records keyboard/joystick availability in bits10/11, stops the session worker,
creates D3D9, the main window, sound loading, the device and the renderer.
The observed frame clocks are initialized before foregrounding the window.

The message loop drains queued messages before testing device cooperation.
A normal device dispatches adaptive frames when flag0x10 is set; otherwise
interval-one with no configured skip uses RunFrame, and other settings use
the fixed-rate path. A nonzero frame result ends the session. Display changes
and a device needing reset take the native release/prepare/Reset/restore path.
DEVICELOST retries; other reset errors exit. Fullscreen and three window sizes
preserve their native styles, rectangles, IME calls and cursor-count loops.

Session exit stores display mode and window position, releases scene state
and destroys the chain manager. Common cleanup stops sound, destroys the
renderer, releases three surfaces and both D3D interfaces, destroys the window
and restores the cursor. Status two clears the log, pumps sixty message
attempts, clears flags0x180 and starts another session. Other statuses write
configuration, end the timer period, flush the log, delete all twelve critical
sections, restore power-saving settings/IME and release the process token.

## Shared frame state and compiler findings

The frame receiver passed by WinMain is MainRuntime+0xB08 (0x4C3D88):

| Receiver offset | Observed field |
| --- | --- |
| +0 / +4 | window handle / quit request |
| +0x14 | signed skipped-frame counter |
| +0x38 / +0x3C | presentation flags / reset countdown |
| +0x40 / +0x48 / +0x50 | frame start / previous sample / next deadline |
| +0x60 / +0x68 | last present / before present |

Adaptive frame scheduling now reads those flags through the existing
MainRuntime window view, removing the independent scalar declaration.
Accessing the application view directly instead of retaining a local root
reference removes the cached root pointer and restores WinMain's 0x12C frame.
Typed input-availability bits recover the native SETNE/XOR publications;
separate constructor assignments and clock chains preserve observed write
order. Physical layout is established here; original class/TU identity is open.

The real application context connects all three frame bodies with the existing
clock, chain, presentation, logging, input, renderer and whole-file code.
An independent chain receiver in the non-runnable probe also retains the
manager argument that singleton-only callers can erase. This context restores
all three complete frame owners, including RunFrame's previously misplaced
early return assignments. Their primary-TU acceptance is recorded in
[FRAME_LOOP](FRAME_LOOP.md).

## Evidence

- Full direct review: `.analysis/runtime-main-driver-full-span-20261202.txt`
  and `.analysis/runtime-main-driver-independent-20261202.txt`.
- Current WinMain build and complete comparison:
  `.analysis/runtime-application-canonical-cold-20261202.log` and
  `.analysis/runtime-application-canonical-20261202-full-replay-20261201.json`.
- Useful initial/reference controls:
  `.analysis/runtime-application-initial-20261202-full-replay-20261201.json`
  (2,213 bytes, 0x134 frame) and
  `.analysis/runtime-application-callgraph-trials-20261202.log`.
- Affected existing exact owner after the shared flag-view edit:
  `.analysis/runtime-application-shared-inputs-cold-20261202.log` and
  `.analysis/execute-update-chain-window-state-strict-20261202.json`.
