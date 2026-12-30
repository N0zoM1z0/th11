# Ending scene and text construction

## Complete 687-byte text-player constructor

`EndingTextPlayerConstructor` at `0x40F1D0..0x40F47E` is primary exact under
TH11 v1.00a / VC9 RTM `/O2 /Ob1 /EHsc /GL`. The cold linked contribution has
687 bytes and all eighteen address fields replay with zero differences.
Canonical unit: `ending-text-player-constructor`; current strict report:
`.analysis/ending-text-player-constructor-lifetime-strict-20261202.json`.
The current cold family also includes the real scene lifetime and text destructor.
The initial primary proof used `.analysis/ending-text-primary-cold-20261202.log`.

The 0xF0-byte object contains three real StageTimer members at +04/+18/+2C,
five VM IDs at +40, a script pointer at +54 and a real ThreadInf at +D0.
Default member construction precedes the whole-object memset. ThreadInf's
virtual table and constructor cleanup explain the native EH region; compiling
its support TU with `/Ob2` exposes the same inline construction. The other
family inputs retain `/Ob1`. The real ending initializer supplies the private
stack-this/script boundary and RET8.

Construction creates five VMs from the file at MainRuntime+588, scripts
0x44..0x48, layer 22, using the existing section-9 lock protocol. For each ID,
three separate searches write bytes +41C/+41D to 0x10 and set bit 1 at +408
(`flags2`). It then initializes the script, resets the three timers to -1,
sets its flag bit 0 and selects white text.

The lookup must return immediately on a match in either renderer list; an
outer wrapper clears a missing ID. Accumulating a nullable result and guarding
the second search instead generated 727 bytes and 462 differences. The early
return form recovers all native registers, searches, loop alignment and timer
code. Its first 687-byte candidate differed only because it wrote +404 instead
of +408; correcting the actual field completes the match.

Direct Ghidra review:
`.analysis/ending-text-full-span-review-20261202.txt` and
`.analysis/ending-lifetime-review-20261202.txt`. Independent PE decoding covers
220 instructions. The complete range includes three 3-byte `LEA ECX,[ECX]`
alignments at 40F24D/40F34D/40F38D, omitted from Ghidra's sparse function body.
There are no external interior references; the sole call is 40EE9B. A CC byte
separates the final RET8 from the next entry at 40F480.

The eighteen bindings cover the owner-qualified EH handler at 48A57E,
security cookie, ThreadInf vtable, memset, MainRuntime flags/section/depth,
the source file, VM allocation/initialization/publication, renderer and timer
scale. The handler address is authenticated through MAP Static symbols;
separate handler-code exactness remains open.

## Complete ending lifetime owners

Four more complete owners are primary exact under the same VC9 RTM `/GL`
toolchain:

| Canonical unit | Target | Bytes / fields |
| --- | --- | --- |
| ending-text-player-destructor | 40EA90..40EB41 | 178 / 4 |
| ending-sequence-destructor | 40EEC0..40F054 | 405 / 36 |
| create-ending | 40F080..40F0DF | 96 / 5 |
| delete-ending | 40F100..40F11A | 27 / 3 |

Each current strict report is `.analysis/UNIT-strict-20261202.json`. The three
scene owners share one cold primary family:
`.analysis/ending-sequence-lifetime-three-cold-20261202.log` (32 seconds).
The text destructor shares the constructor's cold primary family; both current
strict reports accept its receipt and complete contributions.

The text destructor first stops its actual ThreadInf member, then scans the
renderer lists for each of five IDs. It sets VM+404 bit 0x04000000; when +18
is null, it also follows the +14 node list and marks those VMs. Each ID is
cleared, including missing IDs. Automatic member teardown then publishes the
ThreadInf vtable and calls StopRuntimeThread again. Keeping that real C++
member recovers the second stop and its saved member pointer without an
artificial cleanup call. The full 178 bytes include the seven-byte loop
alignment at 40EAB9 and one-byte alignment at 40EB0F.

The 405-byte scene destructor unregisters its update and draw chains under
section 0, destroys and frees the text player, releases renderer file slots
**28 through 31**, frees the message and clears the singleton and menu state.
Those slots use the existing AnimationDocumentSlotsView: physical +435130
is slot 28 of the array beginning at +4350C0. Both actual destructor bodies,
chain removal and document cleanup participate in the linked context. The
scene primary TU uses `/EHs` and the true nonthrowing CRT free declaration;
support TUs retain `/EHsc`, with ThreadInf's existing `/Ob2` override.

The factory clears the ten DWORDs of a 0x28-byte scene, sets flags 2, publishes
the singleton, and destroys/frees it if initialization fails. Its full range
ends at 40F0DF; a separate adapter starts at 40F0E0. DeleteEnding snapshots
the singleton and explicitly destroys/frees that local. A direct delete of
the global retained an unnecessary ESI copy and produced 31 bytes; the concrete
local restores all 27 native bytes while preserving the same object lifetime.

Direct Ghidra evidence is `.analysis/ending-cleanup-review-20261202.txt` and
`.analysis/ending-lifetime-review-20261202.txt`. Independent full PE decoding
is `.analysis/ending-lifetime-native-extents-20261202.json`: 64/106/38/10
instructions respectively, complete returns, reviewed neighbors and no foreign
interior entry points. All four source bodies use genuine C++ lifetimes.

## Complete message processor, replacement and async loading

The processor at 40F4A0 owns **1,648 bytes**: 465 instructions occupying
1,576 bytes, followed by its eighteen-entry jump table at 40FAC8..40FB0F.
All eighteen table pointers land on reviewed instruction starts. Its two
entry calls are 40F125 and the missed adapter at 40F484. The next distinct
function starts immediately at 40FB10. Evidence:
`.analysis/ending-script-full-code-review-20261202.txt` and
`.analysis/ending-script-owned-table-20261202.json`.

The canonical `process-ending-text-instructions` unit matches the full
1,648-byte contribution, including the complete switch table. All 91 address
fields and all bytes pass strict replay. See
`.analysis/ending-text-exact-strict-20261204.json`.

The initial deadline comparison reads the frame directly through the script
header; dispatch and subsequent argument accesses use the typed cursor.
Reading both through the cursor let VC9 remove the loop-header pointer reload,
putting case 3 three bytes early. A local frame snapshot, inline getter and
negative guard did not restore it. Passing the typed lookup ID directly helps
retain the blank-line loop's native argument registers.

Case 6 spells out both completion paths: optional sound, timer reset, line reset
and menu-state reset. VC9 merges the common tail and places the sound call after
it, matching the native backward jump. An explicit backward goto to a shared
source label put the sound call before that tail instead.

Each variable record has uint16 frame, uint8 opcode and uint8 payload length.
The cursor advances by four plus that byte length, independently of the
three-word payload view used for fixed arguments.

| Opcodes | Observed operations |
| --- | --- |
| 0; 1/2/default | Return -1; advance without another operation |
| 3/4 | Decode and format five text lines; send VM events 2/3 |
| 5/6 | Wait, accept input/eligible skipping, finish a text page |
| 7 | Load an animation document asynchronously in renderer slot 28+index |
| 8; 15/16/17 | Replace a VM; gate the latter cases on difficulties 1/2/3 |
| 9/10/11 | Set text color, queue music/mark track 15 or 16, fade for 3.0 |
| 12 | Replace the message, clear the player and reset three timers |
| 13/14 | Create screen effects 0/5 at draw priority 67 |

Keeping one typed cursor throughout the processor restores the native
evaluation order around VM replacement. Capture the old ID slot before
release, then evaluate the returned ID before re-reading the destination
index. Four independent factory sites and result buffers must survive.
The earlier accessor-based assignment captured an old destination index and
merged three conditional creation blocks. Named ID locals recovered four
sites but loaded their values from stack slots; the direct typed-record
expression recovers the native return-pointer loads.

This family uses the ordinary `/GL` definition in StageTimerSet.cpp rather
than the inline definition in StageTween.cpp. Under LTCG, the latter expands
the three reset calls after memset even when the caller sees a plain header
declaration. The standalone body preserves the observed calls and itself
matches all 59 bytes/one field in the cold support diagnostic:
`.analysis/ending-script-set-timer-cold-20261202-full-replay-20261201.json`.
The timer already has a canonical exact owner; this adds no duplicate credit.

Two new helpers are complete primary exact in this same cold family:

| Unit | Target | Bytes / fields |
| --- | --- | --- |
| replace-ending-message | 40EB70..40EBD8 | 105 / 6 |
| load-ending-animation-file | 40FB10..40FB59 | 74 / 4 |

Reports are `.analysis/UNIT-strict-20261202.json`. Both helpers remain exact
in the current seven-unit cold family described below.
The replacement routine releases the previous bytes even if the new load
fails. The worker uses the current ending player, publishes the selected
document, clears loading bit 4, signals the ASCII transition VM and clears
the same captured ID reference. Its 74-byte extent was missing from the
auto inventory; direct review is
`.analysis/ending-animation-loader-review-20261202.txt`.

The actual RET-only TraceAnimationLoad implementation restores Acquire's
private ECX slot input and closes the loader's final two register bytes.
An unresolved logging anchor instead selected EAX. This does not close the
separate AcquireAnimationDocument body frontier.

UpdateEndingSequence at 40F120 has complete source in the same TU. Its full
primary candidate is 114/116 bytes, five fields and 48 diagnostic differences:
`.analysis/ending-script-five-owners-update-cold-20261202-full-replay-20261201.json`. The shared return
block and scene-selection temporary register still differ.

The changed header's seven exact consumers pass three cold contexts in 78
seconds: `.analysis/ending-script-header-affected-cold-20261202.log`.
The later message-processing changes affect only this TU's linked family.

## Ending update wrappers and loading completion

Five more complete public primary-TU owners are exact in the same VC9 RTM
`/O2 /Ob1 /GL` cold family:

| Unit | Target | Bytes / fields |
| --- | --- | --- |
| ending-sequence-update-callback | 40F1B0..40F1B9 | 10 / 1 |
| ending-sequence-draw-callback | 40F1C0..40F1C5 | 6 / 0 |
| update-ending-text-player | 40F480..40F49F | 32 / 2 |
| load-ending-animation-for-player | 40FB60..40FBA3 | 68 / 3 |
| finish-menu-transition-overlay | 40FBC0..40FBDA | 27 / 2 |

Direct Ghidra review recovered the three missed entries without changing the
private database. The update and draw callbacks have six CC bytes between
them; those bytes belong to neither function. The text update wrapper ends
immediately before the processor. Evidence:
`.analysis/ending-player-adapters-review-20261202.txt`,
`.analysis/ending-player-step-span-20261202.txt`,
`.analysis/ending-chain-callbacks-span-20261202.txt` and the independent full PE
decode `.analysis/ending-five-owners-native-fields-20261202.json`.

The text wrapper converts processor termination to 1, otherwise advances the
first timer and returns 0. Its natural inline definition also supplies the
scene update's existing logic. The inline receiver-based loader supplies both
its retained 68-byte body and the global thread callback's exact 74-byte body.
These additions leave the processor at 22 differing bytes and the scene update
at 114/116 bytes with 48 differences.

For the standalone transition completion, capture the ASCII manager pointer
before taking the field address. VC9 then loads it into EAX before saving ESI
and forms the ID address with LEA, matching all 27 bytes. A direct field
reference gives 28 bytes with MOV ESI/ADD. Conversely, the loading bodies need
that captured field reference: inlining the manager-pointer form shrinks them
to 67/73 bytes and changes their registers. They retain their own completion
sequence.

Seven complete strict comparisons, including the two earlier helpers, pass
against one cold build:
`.analysis/ending-five-owners-seven-strict-20261202.log` and
`.analysis/UNIT-strict-20261202.json`.
The 83-second build is recorded in
`.analysis/ending-five-owners-seven-cold-20261202.log`; its initial comparisons
rejected missing ledger entries. The strict reports use those same cold
artifacts after the reviewed boundaries were registered.

In the earlier non-exact processor build, the differences were local: its
clear-event, VM lookup, formatted-text, text-decoder and missing-ID support
bodies each had complete
zero-difference diagnostics in this context:
`.analysis/ending-script-support-register-diagnostics-20261202.log`.
Changing the line helper to a member/pointer form or a counted pointer loop
leaves the 22-byte gap; raw payload/opcode accesses make the body worse.
Scene-update ternary/nested-return/result-local variants also leave its return
layout open.

A typed wait-payload union and DWORD color access retain the processor's same
22 differences. A forced-inline line formatter with a referenced index also
retains 22; passing the index by value gives 24 differences. Without forced
inlining the formatter becomes an extra call with no native counterpart, so
it is not assigned a target binding. No maintained source change is adopted.
Controls: `.analysis/ending-process-register-20261202c.log` and
`.analysis/ending-process-register-inline-20261202c.log`.

That earlier canonical artifact replayed all 91 fields with a 22-byte
mismatch: `.analysis/ending-process-current-strict-20261202ev.json`.
Returning the lookup ID as a value object, routing lookup through a renderer
member, returning the VM through an output reference, and passing the wait
duration by reference each retain 1,648 bytes/91 fields/22 differences. Changing
only the primary's inline policy to `/Ob2` also retains those metrics. No source
or profile change is adopted. Controls are
`.analysis/ending-process-value-lifetimes-20261202ew.log` and
`ending-process-inline-policy-20261202ex.log`. Regular and stdcall member
forms of the entire processor reproduce the same remaining 22 differences.
Naming the wait-timer reference makes the address appear too early, shifting
later case bodies. Controls: `.analysis/ending-processor-scheduling-20261204.log`.

The wait case's remaining register choices were driven by the preceding
text case, not its own timer expressions. Decode the non-first line's text,
then capture its ID by reference and its color by value before formatting.
This restores all six wait-case bytes; the compiler still forms the ID
address too early in the formatting call. Capturing the line index by value
instead changes both the wait registers and the final timer's x87 order.
One cold build verified all seven exact consumers:
`.analysis/ending-text-line-snapshot-affected-20261204.log`.
Source controls: `.analysis/ending-text-local-arguments-20261204.log` and
`.analysis/ending-text-combined-args-20261204.log`.

### Formatter arguments and the final timer update

Passing the typed lookup ID and decoding text in the formatter's last
argument closes the case-3 differences. VC9 evaluates the decode before
the line lookup, as the native owner does.

The final four differing bytes were the `FLD`/`FADD` operands at `40FAA4`.
The native slow path samples the live scale again before adding the timer
fraction. Qualifying just that read preserves its load order; qualifying the
range comparisons as well changes their codegen. Reversing the expression
or promoting the sum to double had not changed the instruction pair.
All eight units in the affected context passed cold replay:
`.analysis/ending-text-exact-affected-cold-20261204.log`.

## Complete source for the 559-byte ending initializer

`InitializeEndingSequence` at `0x40EC90..0x40EEBE` is exact. The last
addressing difference is described under [Index the first seen byte by
its displacement](#index-the-first-seen-byte-by-its-displacement).
It registers update/draw callbacks at priorities 28/52, acquires the transition
VM, selects one of twelve e00.msg..e11.msg files, updates persistent seen and
completion cells, loads the message and constructs its text player.

The index is `3 * selection0 + selection1`, plus six when the DWORD at
4A573C is zero. The statistics pointer at 4A8EBC supplies indexed bytes at
+2DDEA and an aggregate byte at +2DDF6. The source retains existing global
aliases; the +6 condition alone does not identify good versus bad endings.
The containing scene allocation at 40F080 is 0x28 bytes and publishes 4A8D78.

Full target/reference/neighbor evidence is
`.analysis/runtime-vm-caller-40ec90-review-20261202.txt`.
The first complete primary cold contribution had 559 bytes and all 27 fields
replayed, with seven differences:
`.analysis/ending-sequence-initialize-lifetime-strict-20261202.json`.
The initial frontier's full diagnostic was
`.analysis/ending-sequence-seven-primary-cold-20261202-full-replay-20261201.json`;
the header-affected cold build was
`.analysis/ending-sequence-initialize-lifetime-cold-20261202.log`.
Reversing the chained callback/link assignments restores the native store
order. Dynamic priority calls in the producer also prevent LTCG from
specializing registration to just 28/52. The original support candidate was
562 bytes/299 differences, recorded in
`.analysis/ending-sequence-text-family-cold-20261202-full-replay-20261201.json`.

Real ResourceFile/LogBuffer bodies restore their native private EAX filename
and ECX log receiver. Snapshotting the ending index before reading the
statistics pointer prevents an early shared address calculation. Keep the
script-address expression inside `new`: a preceding local calculates it before
allocation, while the target calculates it after allocation. Naming the message
filename also preserves its load before the shared buffer is cleared.

The difficulty address must remain available to aliases in this compilation
context. Passing it through the real variadic log boundary restores the native
statistics store before the difficulty comparison. Without that address escape,
VC9 moves the comparison earlier, leaving twelve additional differing bytes.
This is an observed compiler requirement; the target's original aliasing source
is still unknown. Evidence: `.analysis/ending-alias-trials-20261202.log`.

The remaining bytes are six at 40ED8F..40ED94, where the free positioned-VM
interface reverses file/hidden-result argument preparation, and one SIB byte
at 40EDD2: `[ECX+EAX+2DDEA]` versus `[EAX+ECX+2DDEA]`. Both complete ranges
remain in the comparison. A natural file-member candidate fixes stack roles
but leaves four temporary-register bytes and the SIB byte; it does not close
the factory's own 151/153-byte gap. Evidence:
`.analysis/ending-sequence-member-20261202-full-replay-20261201.json`.
Pointer spelling, typed statistics, unsigned index and reference-returning byte
wrappers did not improve this comparison.

## 2026-12-13: transition factory file lifetime

Capture the ASCII manager's animation file in a local
DirectPositionAnimationFileView pointer before the positioned member
factory call. The cold 559-byte initializer now reproduces the native
EAX file load, hidden-result/position setup and EDX returned-ID load.
The previous current contribution had five strict byte differences;
all 27 fields still replay and only +322 remains. This is the commuted
base/index SIB byte in the first statistics seen test at 0x40EDD2.
All thirteen affected exact units pass in three cold contexts.
Local result-value and reference forms changed the extent; equivalent
pointer/index spelling did not change the SIB. Evidence:
`.analysis/gpt-web-20261213k/ending-selected-strict.json` and
`ending-{lifetime,instructions,text}-cold.log`.

### Independent ending state and construction entries

The four previously omitted entries at `40EC30`, `40EC40`, `40EC50`,
and `40EC60` read state flag bits zero/one, return the statistics trailer
at +2DDD4, and initialize the complete 0x28-byte ending object, respectively.
The latter clears the object, sets mask 2 and publishes the singleton,
matching the initialization sequence already inlined into CreateEnding.
The independently maintained storage initializer does not change that
existing factory context. The complete 12/9/6/40-byte owners pass one
scoped cold replay with both reviewed singleton fields and zero differences.
Original class/TU attribution remains unknown. The flag access names describe
state bits, not a positive assertion that the ending is already completed.
Evidence: `.analysis/gpt-web-20261213z/ending-access-*-review.txt` and
`ending-access-cold.log`.

The adjacent `40EBE0` owner is the independent 74-byte copy of the already
matched animation worker at `40FB10`. It loads the document into slot
28+loadingSlot, clears the loading flag, signals the ASCII transition ID,
and clears that ID. The separate TU links the real document acquisition and
animation signal producers and preserves the native private argument
interfaces. All four fields and the complete extent pass scoped cold
replay; no original entry reference or nominal TU has been established.
Evidence: `.analysis/gpt-web-20261213z/ending-load-copy-{review.txt,cold.log,strict.json}`.

### 2026-12-14: typed ending statistics cells

The 559-byte initializer now uses a physical EndingStatisticsView. The
statistics trailer at +0x2DDD4 (also used by the statistics writer and
EndingStatisticsTrailer) contains twelve ending flag bytes at +0x16 and the
completion byte at +0x22. The typed view verifies their absolute offsets
at compile time. It preserves the original nonzero test, index snapshot,
subsequent index reloads, assignment of 1 and difficulty-dependent OR of
0x10. The menu's unlock path independently fills sixteen bytes starting at
the same ending-flag array; the meaning of the remaining trailer bytes is
not established.

The full cold owner remains 559 bytes, 27 strictly replayed fields and
one differing byte at +322 (the commuted SIB in the first flag test).
Reference, pointer, offset, helper and aggregate source alternatives did
not close that difference. All thirteen affected exact units passed in
three cold contexts. No exact credit is added.
Evidence: `.analysis/gpt-web-20261214/ending-typed-final-strict.json`,
`ending-typed-final-build.log`, `ending-typed-affected-cold.log` and
the `ending-new-*-strict.json` trials in the same directory.

### Index the first seen byte by its displacement

Compute the first seen byte's displacement as `ending + offsetof(...,
endingFlags)` and index the statistics record's byte representation. VC9
then emits the native base/index order at `0x40EDD2`; indexing the typed
member directly or rebasing the pointer before the field offset leaves the
commuted SIB. The subsequent writes still use the typed array and reload
the ending index.

The complete 559-byte `initialize-ending-sequence` contribution matches
with all 27 fields replayed. Evidence: `.analysis/ending-flag-offset-strict.json`
and `.analysis/ending-flag-offset-affected-cold.log`.
