# Keyboard and joystick polling

Maintained source covers these medium input functions:

| Function | Complete target extent | Source/codegen state |
| --- | --- | --- |
| MergeJoystickInput | `0x00457270..0x0045759B`, 812 bytes | maintained source; linked VC9 candidate 815 bytes; non-exact |
| PollJoystickButtons | `0x004575A0..0x004576AA`, 267 bytes | canonical linked-PE exact; cold receipt and complete PDB-owned extent |
| PollKeyboardInput | `0x004576B0..0x00457A27`, 888 bytes | canonical normal-COFF exact; cold replay covers all 888 bytes |

Direct Ghidra review found contiguous bodies, no external interior references,
complete RET tails, and following CC padding. Cookie-aware temporary type
hypotheses recovered return flow that default decompilation was deleting:

```bash
scripts/repo-python scripts/ghidra.py decompile .analysis/input.c \
  cookie@0x0045FC2C u32-fast1@0x00457270 u32@0x004576B0
```

The successful cookie body at 0x0045FC2C compares ECX, returns without changing
EAX, and otherwise jumps to the failure handler. The keyboard caller explicitly
passes its mask in ECX to the joystick merge and consumes its EAX result.
Metadata hypotheses are rolled back; target bytes and saved database types are
unchanged.

## Keyboard path

The gate at 0x004C3D94 controls keyboard polling; its broader owner/meaning is
not established. Shared flags at 0x004C3810 select virtual keys versus DirectInput
scan codes with bit 0x400. The source preserves both separate key maps, arrow
and numeric-pad combinations, diagonal numeric-pad inputs, modifier/action
keys, and Acquire on DirectInput keyboard errors. It then always merges
joystick input, publishes previous/current masks, calls the exact repeat/edge
routine, and returns the merged mask. The gate does not suppress that merge.

## Legacy joystick initialization

`InitializeLegacyRuntimeJoystick` at `4571A0` polls WinMM device 0 and tries
1 only if the first request fails. Either success leads to a capabilities
query for device **0** into the 0x194-byte `JOYCAPSA` at `4C2F08`, whose
axis limits start at `4C2F2C`. Two failures log the no-pad message and
return 1. The runtime startup loop is the sole caller.

The complete 105-byte body and all six address fields match in the cold
VC9 `/GL` context with the real log writer. Ghidra's full span and the
independent PE decode agree on 33 instructions, two returns, and no
interior entry or table. Proof: `.analysis/legacy-joystick-initialization-strict-20261204.json`.

## Startup keyboard-state reset

Immediately after probing the legacy joystick, startup calls `458170` to
clear bit 7 (pressed) of every byte in the Win32 keyboard-state array. It
preserves the low toggle bits despite the existing source name,
`ClearRuntimeKeyboardToggles`. Neither API call's result controls the loop.

VC9 `/GL` reproduces all 75 bytes, including the stack-cookie check and
both USER32 imports. The complete extent and four address fields replay
without differences in `.analysis/runtime-keyboard-reset-strict-20261204.json`.

## Joystick path

Shared flag bit 0x800 selects DirectInput; the other path uses joyGetPosEx with
a zeroed JOYINFOEX, size 0x34, and flags0xFF. Five signed-short bindings map fire,
bomb, slow, pause, and skip. Negative mappings are ignored. WinMM axes compare
strictly against midpoint plus/minus one quarter of each configured range.
DirectInput reads a zeroed 0x110-byte state, uses buttons at +0x30, and compares
signed X/Y positions against the signed-short thresholds at 0x004C345E/60.

On a failed DirectInput Poll, Acquire is attempted; input-lost results permit
up to 400 additional Acquire calls, each followed by the observed hook at
0x00459BC0. The merge preserves the existing keyboard mask on this path,
including successful reacquisition; a device-state read happens on a later
poll. The hook's target body is RET and preserves the Acquire HRESULT in EAX;
the call pushes the retry counter and the format at 0x00497750,
`"error : DIERR_INPUTLOST %d\r\n"`. The declaration now carries these observed
arguments. Its production owner and register-preservation context remain open.
The target uses an 8-byte-aligned 0x110-byte DirectInput buffer, separate from
JOYINFOEX; the source models both buffers and their observed order.

## Keyboard exact proof

Separate `if (result == DIERR_INPUTLOST)` and `else if (result != 0)` error
branches reproduce the complete VC9 target layout. Combining those conditions
produces a different 891-byte body even though the high-level decisions agree.
The canonical `poll-keyboard-input` unit cold-builds the source with pinned
VC9 RTM `/TP /O2 /Gy /MT /Isrc`, recovers its complete 888-byte COMDAT extent,
and replays all thirteen declared relocations with zero byte differences.

Bindings were reviewed independently: the cookie at 0x004A2088, keyboard gate
at 0x004C3D94, backend flags at 0x004C3810, keyboard device at 0x004C32A0,
InputState base at 0x004C92A8, joystick merge at 0x00457270, repeat update at
0x00459B50, and cookie check at 0x0045FC2C. The USER32/GetKeyboardState import
was independently parsed at IAT slot 0x0048B244. The previous-mask store uses
the InputState relocation plus its original COFF addend 4. The receipt binds
source, both local headers, profile, target, tool lock, and object.

## Additional input polling owners

The native gap between `PollKeyboardInput` and `ReadMenuKeyboardSnapshot`
contains three separate owners. The 825-byte `PollInputButtons` at `0x457DC0`
is exact, with all eight normal-COFF relocations verified. It merges keyboard
and joystick buttons without writing input history or repeat state. Both this
owner and the 867-byte indexed poller at `0x457A50` omit F10 in both keyboard
backends. The original 888-byte poller still includes it and passes the same
cold object replay.

The indexed poller uses state records at a `0x148` stride and is also exact
across all 867 bytes and ten relocations. Computing the byte offset first and
initializing the caller-owned mask before forming the state address restores
the native zeroing before the state-base ADD. Expressing the Win32 X key
before Z restores the order and width of the two mask operations. Both earlier
polling owners still pass the same cold replay.

The 27-byte `PublishInputForSlot` at `0x457A30` is independently exact. An
ordinary dynamic caller and the real repeat updater let VC9 `/GL` assign the
native ECX slot and ESI mask. The state-base load and repeat-update call both
replay across the complete owner. Proof:
`.analysis/input-slot-publication-final-strict-20261204.json`.

Review: `.analysis/input-backend-gap-20261204.txt` and
`.analysis/input-gap-native-fields-20261204.txt`. Replay:
`scripts/repo-python scripts/replay-exact-units.py --file src/KeyboardInput.cpp`.
Strict proofs: `.analysis/poll-input-buttons-strict-20261204.json` and
`.analysis/poll-keyboard-input-for-slot-final-strict-20261204.json`.
Indexed controls: `.analysis/input-slot-{prologue,address-order}-20261204.log`.

## Default bindings at CRT startup

`InitializeInputBindingSlots` (`0x48ABF0`, 274 bytes) sets nine signed
16-bit bindings at offset `0x134` in each of three input slots, `0x148`
bytes apart. The slot addresses come from the same `0x4C92A8` base as the
indexed poller. The callback changes only those bindings. Slot zero's
binding block starts at `0x4C93DC`, the destination also used by the
configuration loader. The per-instance initializer at `0x459BD0` shares
these defaults and retains its exact 98-byte COFF owner.

Direct Ghidra span review and independent PE decoding find 55 instructions,
27 absolute stores, no foreign interior entries, and the reference from CRT
initializer-table cell `0x48B320`. In the cold VC9 `/GL` link, all 27 fields
and all 274 bytes match. The proof covers the callback body; the original
source form and registration in the native product's CRT table are still open.
Evidence: `.analysis/native-startup/{initializer-48abf0.txt,startup-cold-strict.json,startup-and-single-slot-cold.log}`.

## Standalone input-option readers

Six independent entries near `ReleaseRuntimeInput` read bits 6, 5, 3, 1,
0, and 2 of the option word at runtime `+200h`. They take the runtime in EAX
and return 0 or 1 in EAX. They have no known callers. Bit 4 already has a
separate exact reader at `428FF0`. The six new bodies match all 74 bytes in
one scoped cold context:
`.analysis/runtime-input-option-reads-strict-cold-20261204.log`.

## Remaining exact work

Reuse one set of WinMM bounds, center, band and position locals across the
two axes. This removes the second X-minimum load and restores native ESI for
the input mask, EDI for the retry counter and the Poll call's register setup.
The WinMM axis limits now read `wXmin` through `wYmax` from the same
`JOYCAPSA` block that startup populates. The last WinMM button binding uses
one DWORD fetch and checks the sign of its low word, as in the target. In
this link that source change also recovers the DWORD load and `cwde` index
conversion in the DirectInput skip branch, without changing its source.

The cold `/GL` candidate has 815 of 812 bytes, with 340 masked differences
instead of 352 in the earlier 816-byte candidate. All 32 field roles pair
with the target; replay at their emitted positions leaves 396 differences
instead of 412. WinMM still spills the button word before the skip binding,
and the axis calculations exchange the center and range registers. Reading
the button word once in source, by value or reference, does not change that
schedule. Evidence: `.analysis/joystick-merge-{resume.txt,field-roles.log,capability-cold.log}`
and `.analysis/native-startup/joystick-winmm-button-snapshot.log`.

The retry loop saves the Acquire result in EBX instead of comparing it in
EAX after the trace call. Linking the one-byte empty trace as ordinary COFF
keeps both the call and the EBX save. Linking it as optimized `/GL` removes
the call; disabling its optimization retains the call but gives a five-byte
trace body and still saves EBX. Keep the observed trace boundary while
working on the caller. The manifest now declares the 25 `DIR32` and seven
`REL32` fields from the complete attested body. The current cold image pairs
all 32 roles, with 18 at their native offsets. A guarded `do` retry loop and
scoped frame-pointer omission on the release trace do not recover EAX; the
caller remains 815 bytes. Evidence:
`.analysis/joystick-next/{goal15-binding-check,winmm-word-and-axis-outputs-goal15,release-trace-optimization-scope-goal15}.log`.

Partial COM/global views do not close production data ownership, platform
initialization, or native runtime behavior. Original TU partition and /GL
ownership remain open even for the keyboard normal-COFF proof.

## Input-configuration joystick buttons

PollJoystickButtons clears the128-byte array at0x004C98A0, then selects the
same joystick backend flag0x800. WinMM expands each bit of the32-bit button
mask into byte0x80. DirectInput Poll failure attempts Acquire, then up to400
additional input-lost retries; this routine does not call the trace sink.
Poll success reads0x110 bytes and copies its128 buttons from+0x30. It neither
clears the state buffer nor checks GetDeviceState's HRESULT before copying.

The function returns the array pointer in EAX. Default Ghidra inferred void,
but caller0x0043BB39 immediately indexes button bytes through EAX. Complete
raw flow and that caller were reviewed independently. Both normal COFF and
/GL probes reproduce267 bytes; canonical acceptance uses the new receipt-bound
linked-PE lane, not masked diagnostics. Its complete cold PDB contribution,
PE/MAP/PDB identity and thirteen separately reviewed fields replay exactly.
The source/header, profile, tools, producers and artifact family are bound.
