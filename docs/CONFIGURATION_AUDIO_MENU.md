# Complete configuration audio menu

The audio settings owner43AAD0 has complete natural C++ source for all3,836
bytes. Its state/input caller43A6F0 has complete source for the992-byte owner,
including all five dispatch cells. The3,836-byte apply owner is canonical
linked exact; the caller remains non-exact. The two shared state setters are
supporting source, with no separate leaf acceptance units.

## Target ownership and actual interfaces

Direct mapped-text-attested Ghidra review and independent complete PE CFG
establish43AAD0..43B9CB:1,136 reachable instructions/3,777 code bytes and59
internal layout bytes. Those59 contain57 bytes of no-op LEAs and one unreachable
two-byte jump to the following loop header; all remain in the comparison.
There is no table or foreign interior entry. Four CC separate43B9D0. The owner
receives the menu in EBX, saves EBP/ESI/EDI, uses four bytes of float scratch and
has two plain RET paths. Its four call targets have84 physical sites:
70 VM lookups,12 sprite binds, one sound enqueue and one float-to-integer helper.

The caller owns43A6F0..43AACF=969 code bytes/285 instructions, three bytes of
no-op alignment and20 bytes in the five-cell table at43AABC. Every apparent
foreign DATA reference is one of these owned cells; no other foreign interior
entry remains. The next owner starts immediately at43AAD0. Native input is EAX,
with six plain RET paths returning1. The maintained conventional C++ signatures
leave private register allocation to the real /GL compiler.

State setter439140 owns82 bytes/16 instructions and page setter4390E0 owns85
bytes/17 instructions. Each has one plain RET, no table or foreign interior
entry, and following CC. Inputs are EAX menu/ECX state or page. Both reset the
real timer at2B0, including its lazy initialization and previous=-1. The page
setter additionally clears state20 and writes page1C. Original nominal class,
source partition and authorship remain unknown for all four owners.

## Complete source operations

The physical view uses the existing animation VM, selection and timer layouts.
The root ID at2C8 retains the existing AnimationVmId value type through factory
assignment, missing-ID reset and lookup copies; no new constructor is introduced.
The adjacent2C4 value ID is the primary page root; its secondary file18 and
root67C now have full target review in [MENU_PRIMARY.md](MENU_PRIMARY.md).
Settings are signed bytes at existing MainRuntime+1E8/1E9. Applying them writes
the separate music/effect mirrors and enqueues opcode8/value0/text SetVol.
The second mirror controls the zero gate, but the attenuation formula actually
reads the first mirror. Its five float-round stores and two squarings give a
fourth-power curve before the double-5000 multiplication and integer cast.
This observed cross-setting behavior is retained, without asserting the other
consumers of the separate4C9170 scalar.

The renderer is cached once. Every digit first looks up the root, clears a
missing root ID, traverses its draw node by signed16-bit script, then performs
the second lookup even for ID0. The original unchecked root traversal remains.
Each digit setting is read after lookup and its sprite bind is child-guarded.

| Setting | Low-palette children | High-palette children | Sprite bases |
| --- | --- | --- | --- |
| Music |1D,1E,1F|21,22,23|2A,34|
| Effects |25,26,27|29,2A,2B|2A,34|

Each triplet uses hundreds, tens and units in that order. Afterwards the two
leading positions in both palettes are hidden below10, only hundreds are hidden
below100, and all are shown otherwise. These visibility writes have no invented
null guard. Actual shared tails account for70 lookup calls rather than72.

The caller covers opening delays, five-item selection and repeats, cancel-to-back,
periodic sound preview, signed-byte increments/decrements in steps of5, default
100/80/0 reset, both closing-animation paths, delayed page transitions, and
selection stack push/pop. The close-to-back path is shared by cancel and confirm.
The selection and signal/execute operations now have supporting source bodies.
Their private register assignments arise from ordinary C++ under /GL linking.

## Compiler findings and current comparison

The complete public /GL primary contribution now matches all3,836 bytes:
3,777 reachable code bytes/1,136 instructions and59 internal layout bytes.
All110 independently inventoried address fields replay with zero differences
through compare-linked-function.py --unit apply-configuration-audio-menu.
Cold family receipts and PE/MAP/PDB identity agree on the unique complete
primary source.ltcg.obj owner. The84 calls, four-byte float scratch, EBX menu,
cached ESI renderer, both plain RET paths and all internal layout bytes remain.

The former unsigned root field required reconstructing an ID from its scalar
value on each lookup. That source emitted EAX loads, hoisted a renderer setup
and gave3,836 bytes/1,137 instructions/291 differences. Storing the ID as the
existing four-byte AnimationVmId and copying that value restores every native
EDX/ECX load and the exact branch/alignment layout. No register declaration,
inert storage, target instruction bytes or profile change is involved. This
compiler result does not establish the original menu class or TU identity.

The caller now has the complete native992-byte shape:969 reachable code bytes/
285 instructions, three-byte no-op alignment and all five table cells/20 bytes.
All61 fields replay with nine full byte differences. The28 calls and six plain
RET paths remain. Only EBP save/default-path restoration differs: native saves
EBP before the state-range comparison; the candidate saves it after the explicit
out-of-range return. No prefix is cropped or normalized for acceptance.

A nested conditional selection assignment restores both count-zero and clamped
stores. A local selection view restores EBP-relative previous/current accesses.
The two close paths select sound11/10 and share their actual sound/state-reset
tail. An inline ID-value/short-event operation recovers both copies' event/root
registers. The final ten-frame comparison is >=10, matching the native spelling.
An explicit range return gives nine differences; switch-default, implicit or
positive-range spellings give639 in the same complete extent. A member-function
model also leaves nine differences and is not retained.

The two state setters remain zero only diagnostically after one field each,
without new exact credit. The caller's sole original owner4399B0 passes its
stack menu from EBP into EAX and keeps EBP live. That complete1,224-byte owner
and its sixteen selector cells now have full source and real callback context;
the audio caller still has the same nine differences. The parent alone does not
explain register-save placement. See [MENU_CONTROLLER.md](MENU_CONTROLLER.md).

## Required shared operations

ConfigurationMenuSelection.cpp supplies the real movement/history operations:

| Operation | Target bytes | Current support bytes/differences | Observed interface |
| --- | ---: | --- | --- |
| MoveSecondaryDebugSelection459160 |121|121 /40|EAX selection, stack amount, RET4|
| PushConfigurationSelection4590F0 |61|63 /20|EAX selection, RET|
| PopConfigurationSelection459130 |48|**48/48 strict exact**|EAX selection, RET|
| SignalAndExecuteConfigurationAnimation456280 |95|95 /0 after4 fields|DI event, stack ID, RET4|

The movement helper's native ABI was reconfirmed during the 2026-11-13 pause
boss investigation: EAX selection pointer, one stack-passed signed delta,
EAX result and `RET 4`. The existing 121-byte C++ body still has 40
non-address differences. A throwaway naked implementation reproduced
121/121 bytes with no relocations in a normal-COFF structural comparison, but
has no accepted canonical receipt and was not adopted. The source declaration
remains nominal `__stdcall`; do not treat it as an ABI-faithful ordinary
two-stack-argument function or change it globally without accounting for the
shared caller set.

The physical selection storage retains16-entry histories at0C/4C, depth8C,
exclusions90, wrap flagD0 and exclusion lengthD4. Movement wraps/clamps then
retries exclusions; nonpositive count leaves current unchanged. Push caps depth
at15 after writing, while pop decrements before loading. Those observed details
are retained without added escape/bounds behavior. All four full boundaries,
references and adjacent bytes have fresh mapped-text-attested Ghidra review.

The animation operation executes the root before reading/traversing its related
list, then signals/executes each child when marker18 is zero. Its source changes
77 to95 bytes with zero diagnostic differences when the real12056-byte
interpreter body is present: the actual callee restores the native8-byte caller
alignment. Interpreter exactness and runtime closure are not inferred.

The compile-only arbitrary-input support probe prevents period60, event3 and
sound constants from specializing their shared interfaces. Timer ECX/stack
period is retained. Explicit slot-pointer/index traversal in QueueMeshEffectSound
restores its native ESI parameter, replacing EDX in the minimal indexed context.
The complete queue was later made exact as a sound manager member
([MESH_EFFECTS](MESH_EFFECTS.md)). The zero48/95-byte
support contributions receive no independent leaf acceptance units.

A generic digit divisor followed by a separate integer remainder loses the
original byte-expression optimization context. The complete3948-byte candidate
had eight extra multiply-based remainder sequences. Direct byte expressions for
hundreds, tens and units recover all eight native IDIV10 sequences. A focused
pinned VC9 COFF experiment independently shows signed-char %10 and byte /10%10
use IDIV, while unrestricted int %10 uses multiply/subtract. This experiment is
compiler evidence only; it grants no normal-COFF credit to the /GL owner.

Returning the actual child-ID value object restores native late success blocks;
an initially zeroed scalar result instead produced1190 instructions. A remainder
wrapper does not improve the complete candidate and is not retained. Explicit
inline close logic and a common back label recover the caller's two physical
lookup sites and all call counts. A direct general-input /GL probe lets its EAX
input/plain RET arise naturally; taking its address in a normal stdcall function
pointer would force stack input/RET4 and is not the target's observed interface.

## Reproduction and evidence limits

The context is the exact unit `apply-configuration-audio-menu` in
`config/match-units.toml`. It includes the selected real /GL implementations plus arbitrary-input probes. The
authoritative110-field acceptance list is in config/match-units.toml. This
diagnostic image is not a game executable. From the repository root:

```sh
scripts/repo-python scripts/build-match-unit.py --unit apply-configuration-audio-menu
scripts/repo-python scripts/compare-linked-function.py --unit apply-configuration-audio-menu
```

All four menu functions are compared as complete primary-TU PDB contributions.
The main owner is accepted only by the strict linked Oracle; caller/support
diagnostics grant no additional exact credit. Every call/global/string/literal
and owned table field is inventoried, with all other bytes and layout retained.
Behavioral, native-product, original data ownership and original-TU equality
remain separate. The current update changes
ConfigurationAudioMenu.cpp/.hpp and MeshEffects.cpp within the prior203 frozen
inputs, adding the three public support files. Only eight directly affected
accepted units in five compilation families are cold-replayed; no full cohort
or broad runtime suites are required. No new leaf acceptance units are added.

## Exact 48-byte configuration selection pop (2026-11-12)

The shared `0x459130..0x45915F` pop operation decrements the saved-selection
stack depth (clamping below zero), restores the previous current/count values
from their true fixed arrays, and clears excludedCount without mutating the
previous selection. Direct Ghidra reviews confirm all 48 bytes, 13 native
instructions, no interior entry/table and the normal plain `RET`.

Isolated normal VC9 COFF compiled the same source to 54 bytes because its
public declaration takes a stack pointer argument. Under a genuine dynamic
caller in `probes/configuration-selection-pop-context.cpp`, pinned VC9 RTM
`/GL` naturally passes the receiver in native EAX and emits **all 48 bytes
and 13 instructions**. The canonical `pop-configuration-selection` linked
Oracle confirms one public source.ltcg.obj PDB/MAP contribution, zero
relocation fields, and a complete byte-for-byte cold replay with zero
differences. The neighboring push function still differs and receives no
credit; the larger 992-byte configuration audio page also remains nonexact.

### Retained selection, ending and renderer controls (2026-12-14)

Eight independent physical entries now cold-replay exactly in
`RetainedSelectionAndRenderControls.cpp`. The selection count and current
accessors at 40DF70/40DF80 use the established selection layout. The
42F360/42F370 movement adapters forward the signed amount to the maintained
selector; 42F3E0 appends an excluded index and increments the exclusion count.
The two ending text flag queries use bits 1 and 2 at +0x74. The render batch
reset at 44FCE0 clears the quad count and restores both vertex cursors to the
embedded vertex array. All eight entries and three linked fields pass scoped
cold replay. Original nominal ownership remains open. Evidence:
`.analysis/gpt-web-20261214-next17/leaves-cold.log`.
