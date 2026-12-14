# Complete screen-effect initialization

InitializeSecondaryHudScreenEffect at448A90 now has complete natural C++ for all
nine modes, registration and state initialization. Its full1168-byte owner passes
the canonical linked Oracle: cold /GL primary-TU contribution, complete PE/MAP/PDB
ownership and all54 reviewed address fields replay with zero byte differences.
The actual 80-byte factory at 4489E0 is its real unknown-mode caller and has
a separate canonical exact unit in the same cold family. Original class/TU
origins remain indeterminate.

## Effect-local timer construction (2026-11-26)

The 80-byte factory requires the timer-member constructor's flag clear at
object `+0x40` before the whole-object `memset`. Removing the default
constructor from `StageTimerView` in `9abb56f` left this factory at 76 bytes;
the missing instruction was not caused by the later interpreter changes.
`SecondaryHudScreenEffect::Timer` now supplies that constructor locally while
the shared physical timer view remains POD. The existing 0x44-byte size and
0x30 timer-offset assertions remain valid.

A fresh canonical cold build accepts both `create-secondary-hud-screen-effect`
(80 bytes, three call fields) and `initialize-secondary-hud-screen-effect`
(1,168 bytes, 54 fields), each with zero byte differences. Evidence:
`.analysis/gpt-6.1-sol-screen-effect-timer-cold.log`. The affected
`SecondaryHud.hpp`/interpreter replay subsequently completed without remaining
failures; see [the interpreter checkpoint](ANIMATION_EXECUTION.md#interpreter-abi-in-exact-caller-contexts).

## Full extents and interfaces

Fresh direct mapped-text-attested Ghidra reviews, complete code disassembly,
references and independent PE decoding establish:

| Owner | Reachable code | Alignment | Owned table | Full extent |
| --- | ---: | ---: | ---: | --- |
| Initializer448A90 | 1129 /342 instructions | 3 | 36 /9 cells | 448A90..448F1F /1168 |
| Factory4489E0 | 80 /32 instructions | 0 | 0 | 4489E0..448A2F /80 |

The automatic1129 span omitted the table at448EFC. All nine apparent foreign
DATA references into the code are its owned selector cells. The table has only
the initializer's jump reference; no foreign code interior entry was found.
Following448F20 begins separate code immediately after the last cell. The
factory's following448A30 is separate unreviewed code and is not absorbed.
The three alignment bytes before the table remain part of the full owner.

Initializer inputs are six stack words: self, mode, duration, color0, color1 and
draw priority. It returns void through one RET18; EAX's incidental color word
is not a return API. Its callers are405130,41B380 and4489E0. The factory takes
five stack words and returns its object pointer or0 through two RET14 paths.
The decompiler's five/four-parameter signatures omit a real input in each case.

The0x44 physical effect view retains flags0, update/draw pointers8/C, mode10,
unknown14, value18, duration1C, color words20/24, value28, unknown2C and timer30.
The constructor's timer member initialization, whole-object clear and flags2
remain separate from this initializer. These are physical field names, not a
recovered original class declaration.

## Complete mode and registration behavior

| Mode | Update callback | Draw callback |
| ---: | --- | --- |
| 0 | 447F10 /Update0 | 448390 /Draw0 |
| 1 | 448720 /Update1 | unchanged |
| 2 | 448420 /Update2 | 4484B0 /Draw2 |
| 3 | 447F10 /Update0 | 4484B0 /Draw2 |
| 4 | 448610 /Update4 | 4486C0 /Draw4 |
| 5 | 448420 /Update2 | 448390 /Draw0 |
| 6 | 448500 /Update6 | 448580 /Draw6 |
| 7 | 448500 /Update6 | 4485C0 /Draw7 |
| 8 | 448830 /Update8 | unchanged |

Each update is registered at priority14; each draw uses the last input. HUD's
clear-frame180 path supplies mode5/duration200/colors0/0/draw priority0x43. The
older description of0x43 as an initializer kind was wrong. Mode3 stores255 at18
before allocation. Other modes preserve18. Modes1/8 retain an existing draw
pointer, and the default path retains the existing update pointer. No mode
clamp or default-node allocation is added.

Every node is a0x24 allocation. Its actual constructor clears only ownership
bit0, clears the three callback slots and priority, installs its self link and
zeroes next/previous. Context20 is set when registering. The local constructor
adapter uses the shared physical ChainElement interface without changing that
shared header or claiming the original inheritance hierarchy. The existing raw
chain removal uses operator delete on the allocation address.

Binding sets the selected callback, clears0C/10, installs the effect context,
sets node flag bits0/1 and calls the real AddToUpdateChain/AddToDrawChain. The
node pointer is published to the effect after registration. Constructor guards
and the following unconditional writes preserve the observed unchecked paths.
After mode selection, only the update node receives cleanup callback4489A0 in
slot10. The cleanup callback and release owner are reconstructed below;
four opacity updates and shake mode 1 are exact in [SCREEN_EFFECT_CALLBACKS](SCREEN_EFFECT_CALLBACKS.md).
Shake mode 8 is source-present at 362/361; all five draw callbacks are exact in
the separate ScreenEffectDrawing family. The declarations follow the observed
ECX context and ChainCallback interface.

Timer30 is lazily initialized only when its flag bit0 is clear: fraction/current0,
previous-999999, scale4A7948 and flag bit0. The subsequent reset sets previous-1,
current/fraction0 while retaining an already installed scale pointer. It then
publishes mode, clears28 and copies duration/color0/color1 in the observed order.

## Whole-owner codegen evidence

The pinned VC9 RTM21022 /O2 /Ob1 /GL family uses the actual HUD caller and the
actual factory, with real ChainRegistration support. Full source and target
both have342 reachable instructions,1129 code bytes,3 alignment bytes and all
nine cells. Physical calls are identical:14 allocations,6 update registrations
and1 draw registration. The six-stack-word interface and RET18 are also restored.

An explicit post-allocation initialization helper first gave1036 bytes with an
EDI self argument and RET14. Expressing the observed initialization as a real
node constructor recovered1168 bytes, the stack self input and150 differences.
Reviewed native entry order places5 before4 and reduced differences to95.
Callback/priority clears before ownership-bit initialization reduced them to65.
Keeping a derived pointer through callback assignment or spelling ownership as
a bitfield is byte-identical; those variants are not retained.

The remaining65 differences occupied five13-byte windows beginning at448AC0,
448B02,448B44,448CF2 and448D81. Target MOV ESI,EAX followed the four callback/
priority clears; source scheduled it before them. Factoring the three actual
link-member writes into InitializeScreenEffectLink and force-inlining it restores
that ordering at every site. No field, guard, ABI, instruction or padding was
added. A ChainNode aggregate temporary and assignment instead produced1224
bytes/1142 full differences and is not retained. These compiler observations do
not identify the original helper, class or inheritance structure.

The public canonical unit initialize-secondary-hud-screen-effect uses
src/ScreenEffectInitialization.cpp,47 public support sources and
probes/screen-effect-initialization-context.cpp. Its entry still reaches the real
HUD callback and the factory still supplies the unknown-mode initializer call.
Primary/support /GL ownership and ordinary callback/entry compilation are
preserved. A fresh cold build and compare-linked-function.py accept the complete
1168-byte public primary PDB contribution with54 exhaustive fields and zero
differences, including all alignment and nine table cells. This grants one exact
unit/1168 bytes. Original TU partition and nominal type identity remain unknown.

The factory has the separate canonical unit
`create-secondary-hud-screen-effect`, sharing this cold family and replaying
all 80 bytes after its three reviewed call fields. HUD retains4652/frameC/4101 full
differences, all104 fields and all27 calls in this fuller dependency context.
No native product, original TU, callback-body or runtime closure follows.

A bounded static argument replay checks all nine selectors and both unsigned
default edges for callbacks, priorities, cleanup and copied/reset fields. It uses
symbolic successful allocations and an initially uninitialized timer. It is not
an execution, allocation-failure, concurrency or multiframe suite, and does not
prove the callback bodies. No unchanged Oracle infrastructure tests or unrelated
caller regressions were run. The only affected canonical unit is the new
initializer; no existing exact unit depends on the changed primary source or
new context. Totals are234 exact functions/27,546 bytes (9 COFF/225 linked).

The range-RNG and AnimationTween.cpp updates were checked in affected canonical
contexts. The complete1168-byte initializer and all54 fields replayed with zero
differences. Rebuild `initialize-secondary-hud-screen-effect` for new work.

## Complete chain release and cleanup (2026-11-30)

ReleaseSecondaryHudScreenEffect at 0x448F20 now matches all 166 bytes and
19 address fields. It unregisters the update then draw node, taking a fresh
chain-manager pointer for each. For a nonnull node, it enters section zero
only when runtime flag 0x8000 is set, increments the byte depth, unregisters
the node and conditionally leaves/decrements. It retains both member pointers.
The target caches EnterCriticalSection in EBP and the second test mask in EBX;
the natural inline helper reproduces this scheduling without changing shared
types. The owner receives self in EAX and returns no value.

ScreenEffectCleanup at 0x4489A0 matches its complete 27 bytes and two call
fields. It accepts the callback context in ECX, tolerates null, releases both
chains, deletes the allocation and returns zero. A diagnostic context that
only called this callback directly let LTCG move the context to ESI, producing
23 bytes. Publishing its address in a ChainElement auxiliaryCallback field,
as the target initializer does at 0x448EA3, restores ECX and the complete body.

The small ScreenEffectRelease family links real ChainRemove with generic
manager/element callers. No existing initialization context or shared header
changes. Direct Ghidra span and independent PE reviews cover every instruction,
call, branch, return, entry/reference and adjacent INT3 padding; neither owner
has an interior entry or table. The 0x4489C0 deletion helper and 0x448FD0 RNG
wrapper are separate and receive no credit here. Evidence:
`.analysis/screen-effect-release-review-20261130.txt`,
`.analysis/screen-effect-cleanup-review-20261130.txt`, the corresponding
`-extents-20261130.txt` files, and
`.analysis/screen-effect-release-cold-20261130.log`.

The independent deleting entries at 4489C0 and 448A30 now have exact
19-byte owners. The first releases both registered chains and deletes the
object, returning its saved address; the second checks null and returns
void. Their real release/delete calls account for two reviewed fields each.
Both pass scoped cold replay in `.analysis/gpt-web-20261214z/effect-cold.log`.
Original nominal ownership remains indeterminate.
