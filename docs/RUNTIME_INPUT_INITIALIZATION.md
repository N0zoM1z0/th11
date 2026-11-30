# Runtime DirectInput initialization

Nine functions now reproduce their complete TH11 v1.00a bodies under VC9 RTM
`/O2 /Ob1 /EHsc /GL`, using the real log-buffer implementation.

| Address | Function | Bytes | Reviewed fields |
| --- | --- | ---: | ---: |
| 0x447AB0 | InitializeRuntimeInput | 422 | 25 |
| 0x42B7F0 | ReleaseRuntimeInput | 23 | 0 |
| 0x447C60 | RefreshRuntimeInput | 79 | 7 |
| 0x447CB0 | EnumerateRuntimeJoystick | 54 | 3 |
| 0x447CF0 | ConfigureRuntimeInputAxis | 100 | 1 |
| 0x447D60 | ReinitializeRuntimeInput | 79 | 7 |
| 0x447DB0 | GetRuntimeInput | 4 | 0 |
| 0x447DC0 | ClearRuntimeInputReference | 8 | 0 |
| 0x447DD0 | RuntimeInputSlot | 4 | 0 |

The input view shares the runtime root at 0x4C3280. Its interface pointer is
+0xC, keyboard +0x20, joystick +0x24, 44-byte capabilities +0x2C and window
alias +0x58. Compatibility options are +0x200; bit 3 disables initialization.
The DirectInput factory uses the process instance at the global root +0xB10.
The observed GUIDs identify IDirectInput8A and the system keyboard. The data
format pointers are 0x48B55C/0x48B764 for keyboard/joystick.

## Initialization and enumeration

The initializer returns -1 for disabled input or any keyboard setup failure.
It creates the interface, creates the keyboard, selects the keyboard data
format and sets cooperative flags 0x16. Failure cleanup progressively clears
the interface, keyboard/interface, or keyboard followed by the out-of-line
interface-release helper. Keyboard Acquire is called and its result ignored.

It then enumerates attached game controllers. The callback creates a device
only while the global joystick pointer is null. Creation failure returns
TRUE to keep searching; success or an already populated slot returns FALSE
to stop. With a joystick present, initialization selects its data format,
sets cooperative flags 0xA, requests capabilities in the global view and
enumerates its objects. These joystick setup results are ignored.

The object callback tests the axis type bits, constructs a 24-byte range
property with a 16-byte header, and sets -1000..1000 by object ID. The property
identifier is the standard DIPROP_RANGE reference value 4; the header uses
DIPH_BYID value 2 and the object's dwType. A failed SetProperty stops object
enumeration. Non-axis objects and successful range updates continue it.

Both refresh owners clear availability bits 0x400/0x800, call initialization
on the global root, then publish keyboard/joystick pointer presence through
the two bit fields regardless of initialization's return value. Existing
pointers are not preemptively released. The 23-byte helper releases only the
interface and clears its member slot.

The three following pointer helpers respectively read the interface, clear
its slot without a COM call and return the slot's address. Each is a complete
two-instruction owner with EAX self, a plain RET and no address field. Their
unreferenced target entries have separate reviewed padding up to the next
function; they are not slices of initialization or release.

## Code generation and evidence

The first source matched five bodies immediately. The initializer also had
the native 422-byte length but loaded HINSTANCE later. Initializing that local
before the options check restores the target's TEST/MOV/JE ordering and all
160 instructions. Both enumeration callbacks keep their two stack arguments
and RET8 boundaries; LTCG gives initialization EAX self and release ESI self.

The pinned Windows SDK lacks dinput.h. New, narrow protocol views declare the
observed standard COM prefixes and data fields, checked against the target
slots and a local DirectInput header reference. The shared input headers stay
unchanged. Generic log-buffer/format callers preserve AppendLog's receiver,
and actual COM enumeration calls publish both callback addresses.

Every strict linked comparison covers the complete public primary-TU PDB
contribution, PE/MAP/PDB identity and all 43 address fields. All nine cold-replay
in one small compilation context. Direct Ghidra and independent PE reviews
cover every branch, call, return, incoming entry and adjacent INT3 padding;
no foreign interior entry or owned table was found. Evidence:
`.analysis/runtime-input-review-20261130.txt`,
`.analysis/runtime-input-release-review-20261130.txt`,
`.analysis/runtime-input-extents-20261130.txt` and
`.analysis/runtime-input-cold-20261130.log`. Pointer-helper extent evidence and
the final nine-unit replay are `.analysis/runtime-input-pointer-extents-20261130.txt`
and `.analysis/runtime-input-pointer-cold-20261130.log`.
