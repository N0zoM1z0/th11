# TH11 ThreadInf virtual destruction (2026-11-12)

The original Japanese v1.00a binary has a separately bounded **16-byte**
virtual `ThreadInf` member destructor at `0x459410..0x45941F`. Direct
mapped-text-attested Ghidra review shows `PUSH ESI`, `MOV ESI,ECX`, a
virtual-table store at `this+0`, `CALL 0x459430`, `POP ESI` and plain `RET`.
There are five incoming exception-unwind calls and no external references
into the function interior; the following bytes are CC padding. The vtable
is the observed `0x4978D0` root, and the callee is the independently reviewed
101-byte runtime-thread stop routine.

The maintainable source in `src/ThreadInfLifecycle.cpp` uses a **real virtual
C++ destructor**, which delegates to the existing `StopRuntimeThread` with a
physical `RuntimeThreadView` layout, and a small ordinary owner caller. Under
isolated VC9 compilation this destructor was 13 bytes, not matching the
original. When `src/FrameRuntime.cpp` participates as the **real `/GL`
producer**, pinned VC9 RTM restores ESI as the private receiver and emits
**all 16 original bytes and six instructions**. The generated vtable has the
same physical interpretation without assuming a proven original class name.

Canonical `threadinf-virtual-destructor` compares the complete public
primary-TU PDB contribution with full source/PE/MAP/tool receipts and the
two reviewed fields: DIR32 at +5 to `0x4978D0`, REL32 at +10 to
`StopRuntimeThread` `0x459430`. Its affected-only cold Oracle replay reports
zero differences. This is exact code generation for this single owner, not
proof of the original translation-unit partition. The adjacent 36-byte
*deleting* destructor at `0x4593E0` and full runtime-thread stop producer
remain independent areas for investigation.

## Three-member lifecycle recovery and deleting-owner limitation

The maintained `ThreadInfView` now has a real four-field constructor and
inline virtual destructor. In a genuine VC9 `/GL` context with
`FrameRuntime.cpp`, construction, scalar deletion and non-deleting destruction
compile to the complete original **21/21**, **36/36**, and **16/16** bytes
respectively. The native constructor at `0x4593C0..0x4593D4` was omitted
from the initial inventory: independent Ghidra review confirmed 21 contiguous
bytes, seven instructions, a `RET` and CC neighbors, with vtable field at +4.
It writes `vtable`, zeroes fields +4/+8/+C/+10, and deliberately does not
clear the final two member words. Canonical `threadinf-constructor` now cold
replays that complete 21-byte PDB/MAP owner.

The scalar deleting destructor at `0x4593E0..0x459403` preserves the original
conditional storage deletion, worker shutdown, and `RET 4`. Three native
address fields are aligned (vtable at +5, worker stop at +10, scalar delete
at +23); all 36 compiled code bytes match the original when replayed.
**It is nevertheless not a canonical exact match**: this actual historical
VC9 link publishes *both* `??_EThreadInfView` and `??_GThreadInfView`
functions at the same 36-byte entry in MAP, so the strict linked oracle
rightly rejects ambiguous ownership. No field masking, symbol filtering or
modified oracle was used to claim success. The deleting function remains
source-mapped/non-exact until a unique production owner can be established.

Only the 21-byte constructor and 16-byte normal destructor carry canonical
exact credit. All three mappings and the dirty worktree are preserved.

## Separate eleven-byte global publication entry

A further explicit Ghidra span revealed a distinct function at
`0x459420..0x45942A`, immediately between the 16-byte virtual destructor
and the 101-byte worker-stop routine. It consists of `MOV DWORD PTR
[0x4A577C],1; RET`, followed by five alignment CC bytes. No incoming
reference or code/data overlap has been established. The meaning of the
`0x4A577C` global, nominal original class and translation unit are unknown.

The minimal natural source `SetRuntimeThreadFlagA577C` encodes exactly
that physical operation. Pinned VC9 normal-COFF produces a unique 11-byte
owner and its single reviewed DIR32 field at +2. The canonical
`runtime-thread-global-flag-a577c` unit strictly replays all bytes and the
field with zero differences, without inferring behavioral semantics.

A separate `ThreadInfDeletingView` experiment was checked during the
2026-11-13 handoff cleanup. Its ordinary VC9 COFF candidate was **37/36
bytes**, so it does not resolve the existing 36-byte `??_E`/`??_G` MAP alias
ambiguity. The duplicate nominal source was **not** added alongside the
already maintained `ThreadInfView`. The small experimental files are retained
under ignored `.analysis/handoff-threadinf-deletingview-20261113/` for local
reference, and the canonical deleting owner remains **nonexact**.

## D3DThreadInf derived deleting destructor (2026-12-13)

The native RTTI complete-object locator at 0x49E7AC points to the type
descriptor at 0x4A7E20, named `D3DThreadInf`, with a two-entry hierarchy
including `ThreadInf` at zero base offset. The derived vtable at 0x496650
contains 0x4430C0; the base vtable at 0x4978D0 is the one stored during
destruction. Global construction at 0x443080 initializes the four base
members and publishes the derived vtable at 0x4A5770. The existing
FrameTickWorkerView begins at global +0x20 and extends to +0x50.

The complete 36-byte deleting destructor is reconstructed with real C++
inheritance in D3DThreadInfLifecycle.hpp/.cpp. The implicit derived virtual
destructor invokes the existing base destructor; VC9 emits the native
base-vtable store, real StopRuntimeThread call and conditional operator
delete. No hand-written vtable or destructor instructions are used.

The pinned cold /GL context proves the full primary-TU PDB contribution,
with three independently reviewed fields (+5 base vtable, +10 worker stop,
+23 operator delete) and zero byte differences. The same-start vector
deleting compiler alias shares that one contribution; the existing strict
Oracle checks the unique requested public, full extent and lack of
interior public entries. Original source-file provenance remains unknown.
Evidence: `.analysis/gpt-web-20261213c/threadinf-copy-review.txt`
and `.analysis/gpt-web-20261213c/d3dthread-strict.json`.

The adjacent, previously omitted non-deleting entry at 0x4430B0..0x4430BF
is a distinct complete 16-byte owner. Explicit attested Ghidra span review
and independent PE decoding find its plain RET, preceding CC run,
separate next entry, and no external interior references. The real derived
C++ destructor emitted by the same context takes the object in EAX rather
than the base destructor's ECX. Both complete contributions now pass
strict cold replay, including the normal destructor's two fields (+5
base vtable and +10 worker stop). Evidence:
`.analysis/gpt-web-20261213c/d3dthread-normal-review.txt` and
`.analysis/gpt-web-20261213c/d3dthread-normal-strict.json`.

## D3D frame-tick startup and entry (2026-12-13)

The previously omitted complete owners at 0x4430F0..0x443135 (70 bytes)
and 0x443200..0x443211 (18 bytes) have explicit target-attested Ghidra
span reviews, independent PE decoding, complete returns and CC neighbors.
The startup clears the lower three tick flags and completed-tick count,
stops the prior thread, stores the thread entry and pending/stop flags,
then calls the actual CRT beginthreadex with a null context. Both references
to 0x443200 are independently checked. The entry calls the frame-tick
loop at 0x443140, publishes 1 in the already recovered stop-request cell
0x4A577C (D3DThreadInf base +0xC), and returns zero. It consumes no stack
argument, as confirmed by its plain RET and complete body; the thread
creation call retains the callback cast used by the other thread source.

D3DThreadInfWorker.cpp preserves these operations in ordinary C++ with
the recovered inherited object layout. The real FrameRuntime, FrameTickWorker
and FrameClock producers are linked in its scoped context. The complete
70- and 18-byte public primary-TU contributions pass strict comparison,
including four and two independently reviewed fields, respectively. The
181-byte frame-tick loop remains a separate nonexact owner. Existing shared
sources and exact contexts have not been changed.
Evidence: `.analysis/gpt-web-20261213d/d3d-thread-{start,entry}-review.txt`
and `.analysis/gpt-web-20261213d/{start-d3d-frame-tick-thread,d3d-frame-tick-thread-entry}-strict.json`.

## Global D3DThreadInf construction (2026-12-13)

The omitted 38-byte entry at 0x443080..0x4430A5 initializes the existing
global derived object at 0x4A5770 and returns its address. The four inherited
members at +4/+8/+C/+10 are cleared; the derived vtable at 0x496650 is
published, and the remaining state is untouched. The complete Ghidra span
and independent PE review agree on the RET, neighboring CC runs and absence
of foreign interior entries.

Ordinary placement new invokes the existing D3DThreadInfView constructor.
With the real base and derived constructors under /Ob1, the producer emits
a ten-byte forwarding body. The separate /Ob2 /GL context inlines both
constructors, eliminating the intermediate base-vtable store and emitting
the complete native global initialization. All seven reviewed fields,
including the four member offsets and genuine derived vtable, replay with
zero differences. The existing destructor context retains its /Ob1 profile.
The global and both affected destructor owners pass cold replay.
Evidence: `.analysis/gpt-web-20261213e/d3d-global-strict.json` and
`d3d-global-affected.log`; the target span review is in the preceding
`.analysis/gpt-web-20261213d/` directory.
