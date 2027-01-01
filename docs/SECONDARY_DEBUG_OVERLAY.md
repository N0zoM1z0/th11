# TH11 auxiliary debug display and VM overlay (2026-11-12)

The previously unsourced **761-byte owner at 0x40DAC0..0x40DDB8** now has
natural C++ implementation in `src/SecondaryDebugOverlay.cpp/.hpp`. Its real
session storage (`SecondaryEclDebugView`) has the state selector at `+0x30`,
filename array and count at `+0x34/+0x38`, selection records beginning at
`+0x3C`, source position floats at `+0x6FC/+0x700`, render mode at `+0x70C`,
conditional VM draw at `+0x2C8`, and three destination coordinate floats at
`+0x6A4`. The ASCII destination is the existing `0x4A8D58` manager, the
renderer is `0x4C3268`, and the active script list can be reached through
the independently observed master root at `0x4A8D7C`.

The complete original owner prints a `SprtView` label and dispatches four
modes. Mode 1 prints selected file status and ECL name/index, a quit entry and
selection marker, restores ASCII color, then optionally draws the VM. Mode 2
colors and prints an in-progress loading filename. Mode 3 displays two
float-to-integer position values, restores color and conditionally draws the
VM. Mode 4 displays the enemy count. The renderer path targets
`DrawUnrotatedAnimationVm`; the ASCII path targets `AsciiManagerPrintSmall`.
Mode 1 keeps X at 42 for the file, ECL and Quit
labels, using Y coordinates 16, 26 and 36. The marker uses X=32 and
Y=`16 + 10 * selections[0].current`, with the native double-precision
calculation before rounding to float. Mode 3 prints `value6fc` before
`value700` (the native variadic pushes evaluate them in reverse order).
No defensive bounds checks have been added to the original unchecked
filename or script selections.

The complete native Ghidra owner contains an indirect four-mode switch.
Its four apparent foreign *interior* references are all DATA cells in the
separate **16-byte jump table at 0x40DDBC..0x40DDCB**, with native targets
`0x40DB5E`, `0x40DAFC`, `0x40DCF5` and `0x40DCB1`. They are not separate
entry functions. The code body ends at `0x40DDB8`; alignment and table bytes
remain separately accounted rather than expanding or truncating that bound.
The **10-byte** adjacent callback `0x40DDE0..0x40DDE9` preserves ESI, calls
the 761-byte owner and returns. Both boundaries were reviewed with the
hash-pinned original mapped executable and direct Ghidra instructions.

## Exact registered callback

The real registration producer together with the formatter and renderer lets
VC9 choose the native private ESI ABI. The ordinary forwarding callback in
`src/SecondaryDebugOverlay.cpp` now matches all ten bytes, including its
`REL32` at `+4` to the overlay. The cold unit is
`render-secondary-debug-overlay-callback`. The isolated overlay graph emits
a five-byte tail jump from the same source.

## Overlay comparison

The comparison extent includes the three alignment bytes and the 16-byte
switch table: 780 bytes through `0x40DDCB`. Direct Ghidra and independent PE
decode agree on 60 fields (48 `DIR32`, 12 `REL32`), including the table base
and four cells. The isolated graph grew from 720 to 772 bytes after the label
correction, reducing masked differences from 528 to 501. The configured
frontier now shares the callback's real cold link: 740/780 bytes, 480 masked
differences and all 60 native field roles, with an extra call where the
native paths share one draw tail. Its header call passes the manager in ECX
and position in EBX at the native offsets.

The shared-tail warm control is 756 bytes with 237 masked differences. C2
merges the mode-1 renderer load and Z write into the mode-3 tail. A separate
volatile renderer read recovers the missing field; a mode-1 scalar Z reload
from the position scratch gives a **776-byte control with 142 masked
changes**, all 60 roles and 46 of the 55 external fields at native offsets.
The registered callback still compares equal in that link. These are
scheduling controls, not a source change: mode 1 still loads the renderer
too early and uses `FLD`/`FSTP` instead of copying the Z word. Taking a fresh
Z snapshot and copying its bytes reaches 780 bytes but grows the original
`0x0C` frame to `0x10`, displacing unrelated code. Repeating the two draw
calls loses the native shared call site.

Keep the 776-byte control and look for an ordinary source expression that
copies Z within mode 1 without introducing a separate stack slot. The
renderer leaf's canonical proof remains separate from this 49-byte support
copy. Evidence: `.analysis/debug-overlay-next/`
(`preview-state-local-depth-fields-goal22.log`,
`preview-state-local-depth-hunks-goal22.log`,
`preview-depth-receiver-position-goal22.log`, `preview-scalar-copy-goal22.py`).
