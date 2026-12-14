# Callback chain reconstruction

All five maintained functions covering ordered registration, frame dispatch
and removal are now canonical linked exact. The two dispatchers include their
reviewed switch tables in addition to the instruction ranges initially
reported by Ghidra.

| Function | Complete target owner span | Source/codegen state |
| --- | --- | --- |
| AddToUpdateChain | 0x00456B70..0x00456C02, 147 bytes | canonical linked-PE exact |
| AddToDrawChain | 0x00456C10..0x00456CA2, 147 bytes | canonical linked-PE exact |
| ExecuteUpdateChain | 0x00456CB0..0x00456E0F, 352 bytes | canonical linked-PE exact |
| ExecuteDrawChain | 0x00456E10..0x00456F2B, 284 bytes | canonical linked-PE exact |
| UnregisterChainElement | 0x00457080..0x004570F1, 114 bytes | canonical linked-PE exact |

## Observed count and next-node snapshot close update dispatch (2026-12-02)

The native dispatcher reads and writes its count and saved next-node pointer
in stack storage. Declaring those two locals volatile preserves exactly those
accesses. With the real scheduled-frame callers, VC9 RTM `/O2 /Ob1 /MT /GL`
then places the manager in EBX, caches EnterCriticalSection in EBP and emits
the two native stack locals. Its complete 352-byte public primary-TU PDB
contribution matches every byte, including all 316 code/alignment bytes and
the 36-byte nine-entry switch table.

All 26 fields are independently inspected in
`.analysis/update-chain-target-fields-20261202.txt`: the shared flag, lock,
depth and import cells, real UnregisterChainElement call, local table base
and nine case cells. The strict cold proof, with current receipt and matching
PE/MAP/PDB ownership, is
`.analysis/execute-update-chain-strict-20261202.json`; build log:
`.analysis/update-chain-primary-cold-20261202.log`.

Keeping only next-node in observed storage leaves a 312-byte support owner.
Both locals are needed for the full match; merely expressing lock accesses
through MainRuntime leaves the old frame callers unchanged. The useful
private control is `.analysis/frame-modes-count-next-snapshot-trial-20261202.log`.
The initial match was a complete support contribution; acceptance uses the
separate primary source context `execute-update-chain`.

The four existing exact consumers pass three affected cold contexts in
16 seconds: draw dispatch, unregister, fog disable and thread stop.
Evidence: `.analysis/update-chain-affected-cold-20261202.log`.
Original nominal class and TU partition remain open. The scheduled frame
callers still have their separate stack-alignment/receiver gaps.

`Chain.hpp` models the target's 0x24-byte element: priority +0, flags +4,
fastcall main callback +8, initialization callback +0xC, auxiliary callback
+0x10, embedded three-pointer node +0x14, and callback context +0x20. The
manager has update and draw sentinels whose next pointers are +0x18 and +0x3C;
the update dispatcher also reads a pause field at +0x48. These observations do
not close the manager's complete lifetime or data ownership.

TH10's MIT-licensed Chain implementation supplied source-structure reference.
TH11 boundaries, flags, callbacks, registers, globals and return-code paths
were reviewed independently in the pinned TH11 target. TH11 conditionally
locks on shared flag bit0x8000; its update dispatcher also has pause handling
and return code8. TH10 is not an exactness Oracle for these functions.

## Dispatch behavior

The main callback receives element +0x20 in ECX and returns a code in EAX.
Dispatch caches the next node before invoking the callback, permitting removal
of the current element. A null main callback skips the element entirely. A
nonnull but disabled callback still contributes one to the count. Bit1 of the
element flags enables callback execution.

| Return code | Draw | Update |
| --- | --- | --- |
| 0 | unregister current element, count it | unregister current element, count it |
| 1 or other unhandled value | count current element | count current element |
| 2 | retry after rechecking enabled bit | retry after rechecking enabled bit |
| 3 | finish with1 | finish with1 |
| 4 | finish with0 | finish with0 |
| 5 | finish with-1 | finish with-1 |
| 6 | count current element | restart update list and reset count |
| 7 | count current element | call auxiliary callback if present, then count |
| 8 | count current element | finish with0 |

Enabled update elements also use the auxiliary path while manager +0x48 is
nonzero. The conditional chain lock is released around the main callback and
reacquired afterwards. Auxiliary callbacks execute with the lock held. Each
lock operation retests the shared flags and adjusts the byte at0x004C3BB0;
the critical section is at0x004C3A90. The manager pointer is at0x004C3234.

## Registration and removal

Registration snapshots the global manager, calls a nonnull initialization
callback before locking, then clears that callback. It returns the callback's
result even when nonzero; the result does not suppress insertion. Nodes are
inserted before the first element with equal or higher signed priority. Tail
insertion leaves the new node's existing next field unchanged, so callers
must supply a cleared node. No extra validation was added to the source.

Removal searches both sentinel lists. A match with no previous node is left
alone. Otherwise it repairs neighboring links, clears both links and disables
the main callback. Ownership bit0 additionally clears all three callbacks and
calls operator delete. The independently reviewed delete entry at0x0045FD49
is a cdecl tail jump to CRT free at0x0045FC3B.

## Shutdown list drain

The runtime chain destructor calls `456F30` once for each list. The drain
starts after the sentinel and saves `next` before unregistering the current
element because unregistering can unlink or delete it. Null elements are
skipped. Each unregister operation tests the runtime lock flag separately
on entry and exit and updates depth byte zero when the lock is active.

The full 106-byte owner matches in a cold `/GL` context with the real
unregister routine and both list heads. VC9 recovers the head in EAX, the
manager on the stack, and the cached lock import pointers. All nine
address fields are checked in `.analysis/runtime-chain-drain-strict-20261204.json`.

## Runtime chain owner destructor

`4451B0` stops the frame worker, pauses and executes the update chain, then
drains both lists. Two actual sentinel members clear the draw and update
callbacks in reverse order on exit. They also account for the two native
unwind actions at `48A150` and `48A158`, which dispatch to the same sentinel
cleanup with receivers at offset zero and `+0x24`.

The complete destructor matches 127 bytes with its real stop, update and
drain callees. The linked proof binds seven fields, including the
owner-named handler at `48A163`; the handler and unwind thunks are separate
owners. The sentinel destructor that both thunks call at `456B20` also
matches as a separate 12-byte contribution with no address fields in the
same cold family. Proofs: `.analysis/runtime-chain-owner-strict-20261204.json`
and `.analysis/runtime-chain-head-strict-20261204.json`.

## Complete exact extents

Draw's initial259-byte instruction range ends at0x00456F12. Its owned COMDAT
also contains one NOP at0x00456F13 and six table entries at0x00456F14..2B,
for284 bytes total. An explicit byte-by-byte padding/table reference scan
found only the local indexed jump; the six table-to-case references stay
inside this owner. Following four CC bytes precede the next function.

The cold VC9 RTM `/TP /O2 /Gy /MT /Isrc` proof covers every owned byte and all24
relocations. These bind shared flags, manager, critical section, depth byte,
KERNEL32 Enter/LeaveCriticalSection slots, UnregisterChainElement, the local
table base, and each of its six reviewed case labels. The import slots were
independently parsed from the original PE. The 114-byte removal proof includes
its sole reviewed REL32 to operator delete. Both receipts bind their source,
shared header, profile, target, tools and object.

Update's352-byte reviewed span contains304 Ghidra instruction addresses,
twelve alignment bytes and a36-byte nine-entry table. Its normal member
candidate was348 bytes. The actual target manager arrives in EBX; the current
linked proof above recovers it with an ordinary member declaration.
Registration targets receive element in ESI
and priority in EBX. Their ordinary two-argument stdcall declarations now
reproduce that private convention naturally in the canonical /GL caller
context.

## Focused verification

Only the two new exact units were cold-replayed:

```bash
scripts/repo-python scripts/replay-exact-units.py \
  --unit execute-draw-chain --unit unregister-chain-element
```

## Registration exactness and shared runtime storage

Both registration functions now cold-replay exactly across147 bytes each.
Their common /GL context uses ordinary calls with independent unknown
arguments, provided by `probes/chain-registration-context.cpp`. VC9 assigns
ESI/EBX itself; no register ABI is manually imposed. The primary source object
owns both complete PDB contributions, and the context is cold-built once for
its two canonical units. Each has nine independently reviewed DIR32 fields.

The decisive source correction is the partial physical `MainRuntimeView`
rooted at0x004C3280. Startup stores the application instance there and passes
that base to window setup. D3D interface/device cells are at+4/+8. Startup
initializes twelve critical sections at0x004C3A90 with stride0x18. Flags,
critical sections and depth counters use these reviewed offsets:

| Member | Offset from0x004C3280 | Observed address |
| --- | --- | --- |
| flags | +0x590 | 0x004C3810 |
| criticalSections[0] | +0x810 | 0x004C3A90 |
| criticalDepth[0] | +0x930 | 0x004C3BB0 |

The last depth byte at0x004C3BBB also has five reviewed read/write references.
The view retains opaque storage between known fields; its0x93C extent is a
partial view, not a recovered complete class size. It preserves the target's
flag read after publishing both list links. Earlier independent-scalar views
let VC9 move that read ahead of the stores. Volatile and small-wrapper probes
also differed and were discarded. The common physical view reproduces every
byte using ordinary accesses.

Canonical fields bind `g_MainRuntime` to its base with the original member
addends, alongside the chain-manager pointer and the two KERNEL32 imports.
A public negative control also rejects a wrong member addend even when a
compensating target-base change would make the rewritten bytes agree.
Original TU partition and full runtime data ownership remain open. Existing
standalone views in other units have not been migrated in this checkpoint.

```bash
scripts/repo-python scripts/replay-exact-units.py \
  --unit add-to-update-chain --unit add-to-draw-chain
```

Only these changed registration units were rebuilt; the prior nine exact
units were not replayed.


## ChainElement::SetCallback (459C60)

The 12-byte uncalled function at 459C60 is the dead out-of-line copy of an
inline `ChainElement::SetCallback(value)` that stores the callback and clears
the +0C and +10 callbacks. Chain registrations throughout the game inline it.
Declared in `Chain.hpp` and used by the ASCII lifecycle's chain helper, its
copy is byte-identical; the unit lives in the AsciiLifecycle family. Other
registrations still spell the three stores out and can switch to the member
when their owners are revisited.

### Retained chain-manager initialization (2026-12-14)

The independent 456B30 entry initializes both ChainElement sentinel heads.
It clears only flags bit zero, the three callbacks, priority and the node
neighbors; each node payload points to its own enclosing element. The two
context pointers are untouched. The final store clears updatesPaused at +48.
The maintained natural source uses the existing ChainElement callback
setter. Its complete 57-byte linked contribution has 19 differing bytes
and no address fields: the compiler computes the second sentinel's address
early and uses that address for the second flag clear. Four split-store
variants produce 60 bytes instead. Original constructor identity remains
open. Evidence: `.analysis/gpt-web-20261214f/chain-selected-strict.json`.

### Retained chain shutdown (2026-12-14)

The independent 456FA0 entry stops the runtime worker, sets updatesPaused,
executes the update chain, then drains the update and draw sentinels.
Unlike the adjacent recovered destructor logic, this owner does not destroy
the sentinel objects. The full 46-byte candidate uses the real stop,
dispatch and drain functions. Its only non-address diagnostic differences
are the order of the final draw-head LEA and manager push (four bytes).
Explicit head pointers, references and the owner-view variant produce
the same schedule. Original nominal ownership remains open.
Evidence: `.analysis/gpt-web-20261214k/chain-shutdown-selected-diag.log`
and `chain-shutdown-selected-strict.json`.

### Retained element release and registration (2026-12-14)

The independent 457100 entry clears the three callback fields, releases
the element storage and returns its former address. The four entries
457120/40/60/80 allocate an owned element, set or clear bit 2, publish
the supplied context, and register it with the update/draw chain.
They call the actual CreateOwnedChainElement and AddToUpdate/DrawChain
bodies. Their native register inputs and stacked context arise from
ordinary source declarations. All five complete contributions (23
and four 31-byte owners) match the nine reviewed call fields.
Original nominal ownership remains open.
Evidence: `.analysis/gpt-web-20261214p/chain-cold.log`.
