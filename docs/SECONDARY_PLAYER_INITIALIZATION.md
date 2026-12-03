# Secondary player initialization and storage lifetime

## Current state

| Native owner | Bytes | Current result |
| --- | ---: | --- |
| Player initializer, 0x42F8A0 | 1,557 | Frontier; earlier linked contexts 1,479 or 1,520 bytes |
| Allocation factory, 0x4301B0 | 152 | Frontier; current 150 bytes, local frame 4 versus native 8 |
| Storage constructor, 0x42F760 | 272 | Complete linked exact; ten fields |
| Storage destructor, 0x430010 | 415 | Complete linked exact; 32 fields |
| Scalar deleting destructor, 0x430250 | 18 | Complete linked exact; two fields |
| Global delete, 0x430270 | 28 | Complete linked exact; three fields |
| Generated vector constructor iterator, 0x4021A0 | 33 | Complete linked exact; no fields |
| Polar/offset constructors, 0x4021D0 and 0x433F00 | 3 each | Complete normal-COFF exact; no fields |

`SecondaryPlayerStorageLifecycle.hpp/.cpp` expresses the physical owner and
its member lifetimes. `SecondaryPlayerFactory.cpp` uses direct C++ new/delete;
the former raw-storage wrapper and handwritten iterator are removed.
`SecondaryPlayerInitialization.cpp` still owns the large nonexact initializer.
All results concern the original Japanese TH11 v1.00a and pinned VC9 RTM
21022. Physical type names and the diagnostic link do not establish original
class names, TU partition or native product closure.

## Initializer extent and current source

The original Japanese TH11 1.00a initializer occupies the complete
`0x42F8A0..0x42FEB4` extent: 1557 bytes / **348 decoded
instructions**, with two RET4 exits and 13 native calls to nine callee
targets. The sole incoming call at `0x430206` belongs to
controller construction. Direct mapped-text Ghidra review and an
independent pinned-PE instruction decode confirm there is no owned
jump table, foreign interior entry or omitted alignment beyond the
complete span. CC separates the next function at `0x42FEC0`.

The maintained C++ implementation in
`src/SecondaryPlayerInitialization.cpp` reconstructs animation file
selection (`pl00.anm` or `pl01.anm`), failure logging, pattern table
loading/ownership, two 0x24-byte update/draw chain nodes with callbacks,
VM reset/script binding, four speeds converted to fixed-point units,
selected character hitbox dimensions, bounding vectors, and three
controller timers. It uses the established physical
`SecondaryPlayerControllerView` and `SecondaryPlayerMovementView` layouts. Unknown external data symbols remain physical
observations, not asserted original source names.

Earlier initializer-only experiments produced a VC9 normal-COFF candidate of **1492 bytes with 40 relocation
fields**. A local `/GL` link of the owner with its simple caller
produces **1479 bytes, 13 calls, 2 returns**. Adding six actual
source dependency TUs (chain registration, animation document, logging,
pattern dispatch, animation VM and player callbacks) produces a
**1520-byte** linked owner but changes the call/return count to
14/3. Both remain **non-exact**, with register specialization and producer
context still unresolved.

Evidence: `.analysis/pause-next-big-20261111-review.txt`,
`.analysis/player-initialize-native-linear.txt`,
`.analysis/player-initialize-main-coff-20261111.json`,
`.analysis/secondary-player-initialization-linked.log`, and
`.analysis/secondary-player-init-helpers-linked.log`.

## Complete player member destructor (2026-12-01)

The complete owner at `0x430010..0x4301AE` is reconstructed as
`SecondaryPlayerVmOwner::~SecondaryPlayerVmOwner()`: 415 bytes, 103
instructions and 32 address fields. The physical class occupies 0x8D24
bytes and owns two `StageEmbeddedVm` members at +0x14 and +0x448. Its
ordinary member destructor supplies the native unwind lifetime and inlines
the reverse-order buffer releases at +0x848 and +0x414. Callers invoke this
member directly; the former free-function adapter has been removed.

Direct Ghidra review of handler 0x48A389 and FuncInfo 0x49F8F4 identifies
two unwind states. State 1 destroys the second VM, then state 0 destroys
the first; both native actions call the actual VM destructor at 0x402170.
The optimized parent receives its owner on the stack and returns with RET4.
A guessed thiscall decompiler signature misses that LTCG argument boundary.
The handler-address field is authenticated through the owner's MAP Static
symbol; its separate code is outside this owner's exact extent.

Keep these source and context details:

- Pass `g_ChainManager` into the inline removal helper before its null test.
  Loading it inside the helper moves both native manager reads.
- Express the retain flag branch first. This preserves native block order.
- Destroy document slot 7, reload the slot into `void *`, then delete and
  clear it. A saved document pointer loses the native post-call read.
- Retain actual document destruction, menu VM marking and the existing
  generic document probe. Their independent inputs recover the native EDI
  document and ESI renderer argument allocation.

The earlier manual buffer teardown produced a 357-byte body without the
required VM unwind frame. Merely adding `/EHs` or the real factory did not
repair it. True member lifetime recovered the frame; helper input placement,
slot reload and retain-first block order closed the remaining differences.
Useful evidence: `.analysis/player-storage-unwind-map-20261201.txt`,
`.analysis/player-storage-unwind-actions-complete-20261201.txt`,
`.analysis/player-storage-member-marker-trials-20261201.log` and
`.analysis/player-storage-member-order-trial-20261201.log`.

The current cold proof is
`.analysis/secondary-player-storage-destructor-complete-members-strict-20261201.json`.
The final family verification is summarized below.

## Complete member constructor and generated iterator (2026-12-01)

`SecondaryPlayerVmOwner::SecondaryPlayerVmOwner()` now matches all 272
bytes at 0x42F760, 71 instructions and ten fields. Its body only clears
0x8D24 bytes and publishes the singleton. Real member initialization emits
the preceding VM, timer and array construction, retaining the two VM unwind
states across all of it. Native FuncInfo 0x49F928 confirms those actions.
The constructor's owner-named EH-handler address is authenticated at
0x48A3C9; separate handler-code exactness is not included.

The physical layout contains timers at +0x930/+0x944/+0x958, 256 records
at +0x96C with stride 0x6C, eight emitters at +0x7570 with stride 0xE4,
33 damage records at +0x7C9C with stride 0x74 and the final timer at +0x8BB0.
Each emitter owns two seven-element pair arrays at +0x1C and +0x64 and a
real `StageTimerView` at +0xB8, whose flags occupy +0xC8.

A scalar flag plus an emitter constructor produced the right 272-byte
extent but 159 differences. VC9 cached the second array address in EDI,
kept the owner in EBP and spilled the emitter count to an extra stack slot.
Using the actual timer member removes that cache and restores native EDI
owner/EBP count. Modeling the other record timers gives the same complete
match. Both controls preserve the 415-byte destructor.

The pair arrays automatically emit `??_H@YGXPAXIHP6EPAX0@Z@Z`, the complete
33-byte iterator at 0x4021A0. It naturally receives base in ECX, count in
EAX, constructor in EBX and stride on the stack, returning with RET4.
All 33 bytes agree; there are no address fields. The former handwritten
iterator and callback wrappers are removed. Factory construction now invokes
the real member directly. Keep the existing normal-COFF pair constructor
lane in this family so both callback calls remain present.

The constructor, iterator and destructor pass one canonical cold family
again after the direct factory ownership change (37 seconds):
`.analysis/player-storage-final-lifetime-cold-20261201.log`.
The two debug owners retain their passes from
`.analysis/player-storage-complete-members-small-cold-20261201.log`;
that earlier run passed five units in three contexts in 81 seconds.
The six wide consumers pass five final cold contexts in 905 seconds:
`.analysis/player-storage-final-members-wide-cold-20261201.log`.
Strict proofs:
`.analysis/secondary-player-storage-constructor-strict-20261201.json`,
`.analysis/secondary-player-element-iterator-strict-20261201.json` and
`.analysis/secondary-player-storage-destructor-complete-members-strict-20261201.json`.
Useful failed control and timer comparison:
`.analysis/player-storage-typed-real-pairs-trial-20261201.log`,
`.analysis/player-storage-typed-emitter-timer-trial-20261201.log` and
`.analysis/player-storage-typed-all-timers-trial-20261201.log`.

## Exact controller deletion entries

The global delete at `430270` snapshots the published player pointer and
checks it before ordinary C++ `delete`. That explicit guard makes VC9 load
the pointer directly into ESI. Unguarded `delete` instead loads through EAX
and produces 29 bytes. With the real factory and storage destructor linked,
the same primary TU also emits the 18-byte scalar deleting entry at `430250`,
which returns the released address. Both passed scoped cold replay:
`.analysis/secondary-player-deletion-strict-cold-20261204.log`.

## Direct factory ownership and remaining frame gap (2026-12-01)

The factory now directly allocates `SecondaryPlayerVmOwner` and deletes it
when initialization fails. Removing the outer raw-storage wrapper removes
its extra construction unwind state and restores the native use of the
constructor's returned EAX. The complete primary-owner diagnostic is
150/152 bytes with all seven fields replayed and 127 differences. Its
instruction sequence agrees apart from the four-byte local frame versus
the native eight-byte frame and the resulting offsets/branch displacements.
Adding the actual initializer leaves that frame unchanged.

This remains a frontier; no storage is added to force the frame. Evidence:
`.analysis/player-factory-direct-members-full-replay-20261201.json`,
`.analysis/player-factory-direct-members-semantic-diff-20261201.txt` and
`.analysis/player-factory-real-initializer-full-replay-20261201.json`.
The current cold family's complete support contribution reproduces the
same result: `.analysis/player-factory-current-support-full-replay-20261201.json`.

Value-initializing the same user-constructed owner (`new SecondaryPlayerVmOwner()`)
also leaves the complete factory at 150/152 bytes and 127 differences after
all seven fields replay. The December 2 control uses the current family's
support objects; it rules out that spelling as the frame repair, with no source
adoption. Recipe and output: `.analysis/player-factory-value-init-20261202.{py,log}`.

## Initializer data flow and floating operand order

Native instructions at 0x42FAF2 and 0x42FB50 both read the character table
at 0x4A7AB0. The second read must not use the focus table at 0x4A7AC0.
The maintained initializer uses `g_SecondaryPlayerHalfSizeZ[character]`
for both observed uses. Evidence:
`.analysis/player-initialize-native-linear.txt` and
`.analysis/player-init-plus-*`.

The twelve native maximum-corner FADD sequences load extent before position.
Reversing the four natural `Plus` argument orders recovers eleven of them;
the final duplicate maximum's X component still differs. Copy-then-add,
scalar stores, extra vector temporaries and statement reordering worsened
scheduling or added copies. These controls remain in
`.analysis/player-init-swap-plus-args-linked.log`. This is a local operand
finding; the complete 1,557-byte initializer remains nonexact.

## Useful historical controls

- Manual allocation omitted the factory's EH frame (66 linked bytes).
  A raw-storage RAII wrapper recovered EH but introduced a second construction
  state. Direct ownership now leaves only the frame-size gap described above.
- A standalone placement-new array experiment lost the empty callback calls
  under LTCG (215 bytes, three calls). The accepted member arrays retain both
  calls using the existing normal-COFF pair-constructor support lane.
- The former inline VM prefix preserved both VM constructor calls but left
  a 278/272-byte parent. Only the complete member lifetime covers the later
  array initialization and matches the native unwind states.
- The manual iterator produced 50 normal-COFF bytes or a private 31-byte
  specialization. Its replacement is the compiler-generated 33-byte owner.
  The old source/header files have been removed.

Historical evidence remains in
`.analysis/player-storage-lifecycle-review-20261111.txt`,
`.analysis/player-storage-vector-variant-linked.log`,
`.analysis/player-storage-embedded-forced-inline-linked.log` and
`.analysis/player-array-dual-context.log`. Historical binary directories may
need restoration from the [artifact archives](ARTIFACTS.md); sources and
reports remain directly available in `.analysis/`. Earlier measurements in
those logs describe their own source versions, not the current result.
