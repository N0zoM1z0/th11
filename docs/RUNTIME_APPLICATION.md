# Application entry and frame dispatch

`RuntimeApplication.cpp` reconstructs the complete 2,193-byte WinMain owner at
0x445510..0x445DA0. Direct hash-attested Ghidra and independent PE review cover
all 597 instructions, the sole CRT caller at 0x461AAD, one RET16 exit, adjacent
CC padding and no foreign interior entry or owned table. The CRT call and
RET16 establish the ordinary four-argument Win32 entry signature; only the
instance argument is consumed, and the final result is zero.

`runtime-application-entry` now matches the complete 2,193-byte public
primary-TU contribution under cold VC9 RTM `/O2 /Ob1 /MT /GL`. All 208 reviewed
fields replay with zero byte differences. The aligned `0x12C` frame and
four-argument `RET 16` are unchanged. See [the exact entry](#recover-the-window-metric-cache-and-chain-owner).

The startup joystick check and keyboard-state reset have their own
[exact proofs](INPUT_POLLING.md#legacy-joystick-initialization), as do the
[runtime chain owner destructor and list drain](CALLBACK_CHAIN.md#runtime-chain-owner-destructor).

## Log output and the four-argument entry boundary

The 98-byte FlushRuntimeLog owner at 0x445270..0x4452D1 is now complete
linked exact. It appends the separator only when the accumulated log is
nonempty, displays flagged errors through MessageBoxA, then writes the exact
string length to `./log.txt`. Direct Ghidra and independent PE review cover
all 29 instructions, the sole WinMain caller, one shared RET and following CC
padding. All 13 independently reviewed fields replay with zero differences
in the cold public primary-TU proof:
`.analysis/flush-runtime-log-primary-strict-20261202.json`.
Its generic logging role leaves authorship indeterminate.

This real variable-length call preserves WriteWholeFile's filename and size
arguments. With only configuration callers, LTCG could specialize both away;
the log restores native EDI filename/EBX size and WinMain's final loop registers.
The three existing exact frame owners and the new log owner pass three cold
contexts in 93 seconds:
`.analysis/runtime-main-flow-log-affected-cold-20261202.log`.

The old direct `/GL` probe also allowed WinMain's three unused arguments to
disappear, emitting RET4. The native CRT caller pushes four arguments at
0x461AA5..0x461AA8 before its call at 0x461AAD. The ordinary-COFF entry probe
now preserves that actual stack-call boundary and candidate RET16 while
WinMain itself remains `/GL`.

Private field replay also needs the log's full member offsets. Its end pointer
and error byte are at +0x2000/+0x2004, beyond the four-KiB diagnostic anchor.
An unrelated anchor can have the same candidate address. Current comparisons
bind the observed log member from its source operation, rather than adopting
the nearest public symbol; the strict log unit declares both addends explicitly.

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

## Standalone runtime defaults reset

`ResetRuntimeDefaults` (`42B9F0`, 41 bytes) clears the `9C4h`-byte prefix
at the runtime root, enables flags `40h`, `200h`, and `4000h`, and returns
the root. Writing the three flags separately lets VC9 combine them into
one load, register OR, and store. A single compound OR instead emits a
36-byte body with a memory OR. The complete function and all five fields
passed `.analysis/runtime-defaults-strict-cold-20261204.log`.

## Exact startup dialog callback

`RuntimeStartupDialog` at `0x447910..0x447AAF` handles dialog 203. WinMain
passes it to `DialogBoxParamA` at startup. The callback initializes the
checkbox and display-mode radio buttons from the runtime settings, then
saves those selections on command 208. That command calls EndDialog and
falls through to the shared close path, which calls EndDialog again. The
source keeps both calls and the distinct initialization/close flag updates.

The complete 416-byte owner includes the four display-mode switch cells at
`0x447AA0`. Cold VC9 `/GL` replays all 22 fields with zero differences. The
probe preserves the native four-stack-argument callback by passing its address
to `DialogBoxParamA`. This new unit does not change the current WinMain link
context.

Evidence: `.analysis/runtime-input-window-gap-20261204.txt`,
`.analysis/runtime-startup-dialog-native-fields-20261204.txt` and
`.analysis/runtime-startup-dialog-final-strict-20261204.json`. Replay with
`scripts/repo-python scripts/replay-exact-units.py --unit runtime-startup-dialog`.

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

Useful controls are `.analysis/runtime-main-flow-trials-20261202.log`
(individual early-error, captured-flag/interval and countdown forms),
`.analysis/runtime-main-combined-flow-trial-20261202.log` and
`.analysis/runtime-main-log-trial-20261202.log`.

## Evidence

- Full direct review: `.analysis/runtime-main-driver-full-span-20261202.txt`
  and `.analysis/runtime-main-driver-independent-20261202.txt`.
- Current WinMain build and complete comparison:
  `.analysis/runtime-main-session-primary-cold-20261202.log` and
  `.analysis/runtime-main-session-primary-20261202-full-replay-20261201.json`.
- Useful initial/reference controls:
  `.analysis/runtime-application-initial-20261202-full-replay-20261201.json`
  (2,213 bytes, 0x134 frame) and
  `.analysis/runtime-application-callgraph-trials-20261202.log`.
- Affected existing exact owner after the shared flag-view edit:
  `.analysis/runtime-application-shared-inputs-cold-20261202.log` and
  `.analysis/execute-update-chain-window-state-strict-20261202.json`.

## Session release and frame-timing ownership

ReleaseRuntimeSession at 0x429650 owns a reviewed 431-byte body, with 148
instructions and no incoming interior references. It drains ProcessSoundQueue,
sets the sound stop state to two and stops the worker at MainRuntime+0x7F0.
That worker is distinct from the startup worker at 0x4A58E4. The freed pointer
at MainRuntime+0x9A4 holds the th11_0100a.ver version-marker data, published by
the loader at 0x4294B0 with its size at +0x9A0. It is not the screenshot buffer.
Scene owners and the frame-timing singleton are then released, followed by
the renderer's world vertex buffer, a real sound command (4, 0, "dummy"),
text, four fonts, input devices, the archive session and three embedded VMs.
Preserve each input-device reread after Unacquire and the VMs' actual optional
storage destructor before operator delete.

The complete cold primary candidate is 431 bytes with 35 fields and twelve
entry-byte differences. VC9 places PUSH EBP/ESI/EDI after the sound-drain loop;
the original saves them before it. Every subsequent byte agrees after complete
field replay. Explicit timing destruction followed by operator delete retains
native ESI for the saved owner; a direct delete expression introduces a
one-byte instruction-selection difference. Independent sound arguments retain
the two stack arguments that a constant-only caller removes. Loop-break and
EHsc variants retain the entry gap; empty `do`, conditional `for`, explicit
nonzero comparison and a direct backward `goto` also retain all twelve
differences. Those complete 431-byte/35-field trials are in
`.analysis/runtime-release-entry-loop-trials-20261202.log`. Duplicating the
initial sound call grows the body to 447 bytes. `/Zi` and `/EHa` each also
retain 431 bytes, all 35 fields and the same twelve differences:
`.analysis/runtime-release-prologue-profile-trials-20261202.log`. `/Os` gives
352 bytes and introduces a different deleting-destructor call, while leaving
register saves below the loop. Retain the established profile and frontier.

The frame-timing destructor at 0x419C90 is complete linked exact: 95 bytes,
23 instructions and eleven fields under pinned VC9 RTM `/O2 /Ob1 /GL`.
It removes its chain element at +0xC under runtime critical section zero and
clears g_PauseRecordTiming. The maintained type describes only the consumed
physical prefix. Both owners are in RuntimeSessionRelease.cpp, with actual
application, sound, VM, text and archive callees in the non-runnable context.

Evidence: direct Ghidra `.analysis/runtime-session-release-review-20261202.txt`,
independent PE `.analysis/runtime-session-release-independent-20261202.txt`,
cold build `.analysis/runtime-session-release-primary-cold-20261202.log`,
strict `.analysis/runtime-frame-timing-primary-strict-20261202.json` and full
frontier replay `.analysis/runtime-session-release-primary-20261202-full-replay-20261201.json`.

## Untyped allocation results preserve publication and null merging

WinMain now captures the chain-manager and renderer allocations in `void *`
locals before publishing their typed views. VC9 retains each allocation's
common result store and native XOR EAX null path; direct global assignment
splits the publication into two paths. Explicit placement new keeps a different
receiver and does not improve the complete owner. Preserve normal new and
its real constructors. Testing the persisted display-mode byte also recovers
the native byte-sized AND/store/branch sequence, and unsigned `mode > 0u`
recovers JBE in the resize helper. A byte view of the reloaded presentation
flags restores the native CL load. A separate interval local preserves its
publication after the refresh-rate store.

The application family now includes the real 431-byte release callee and its
independent sound-command context, recovering the native EBX receiver at the
WinMain call. All five affected exact owners pass four cold contexts in
168 seconds: `.analysis/runtime-main-session-affected-cold-20261202.log`.
Their refreshed strict reports use
`.analysis/{run-adaptive-frame,run-fixed-rate-frame,run-frame,flush-runtime-log,runtime-frame-timing-destructor}-session-family-strict-20261202.json`.
At that checkpoint, the WinMain primary contribution was 2,176 bytes, with
209 candidate fields and 1,194 positioned differences. The release frontier
still had its twelve entry-byte gap.
The private flattened chain-owner constructor moves both flag masks ahead of
the first head's clears and changes second-head addressing; keep the existing
member constructors. Controls: `.analysis/runtime-main-allocation-trials-20261202.log`
and `.analysis/runtime-main-owner-trials-20261202.log`.

## Recover the window metric cache and chain owner

Compute the full height separately in each window-mode branch, after the
frame height. VC9 then merges the caption query but keeps `GetSystemMetrics`
in ESI through that call, height in EBX, and width in EDI. Computing the
full height only after the branches retains the native width and height
registers but calls through the import slot again, shifting the style and
position calls. The native merged tail has no second import-slot field.

Construct and delete the same `RuntimeChainOwner`. Binding the intrusive
node in the head constructor gives the native flag clear and sentinel
stores for both heads. The delete expression retains the allocation in ESI
and passes the original EAX receiver to the real stack-argument destructor.
An explicit call followed by `operator delete` instead passes ESI and is
one byte short. The chain destructor keeps its separate canonical proof.

The canonical WinMain replay covers 597 instructions and 208 fields (161
absolute fields and 47 direct relative calls). The relative targets,
MainRuntime members, import cells, startup data and log strings were checked
against the native PE and existing field contracts. Evidence:
`.analysis/application-next/{caption-metric-tail,real-chain-owner-cold,winmain-field-pairs}.log`
and `.analysis/application-next/winmain-canonical-strict.json`.

## Complete session callback registration

InitializeRuntimeSession at 0x4298C0..0x429BA1 owns 738 bytes and 224
instructions. Its sole entry call is WinMain; there are no foreign interior
references or owned tables. It sets current scene to -2, next scene to zero
and clears the field at +0x560. The update element uses priority one and
InitializeRuntimeSessionResources as its initialization callback; a nonzero
registration result exits immediately. Eight draw callbacks follow, with
priorities 1, 11, 13, 35, 37, 46, 47 and 68. Their registration results are
ignored. Every allocated element retains the observed constructor, low flag
bits set to three, callback fields and MainRuntime context.

The cold primary candidate has the complete native 738-byte extent and all
40 address fields. Separating update setup from draw setup fixes eight of the
nine context stores and reduces the difference from 150 to 14 bytes. Configure
the draw callbacks before storing their context, but retain the early context
assignment on the update element; this keeps the flags value 3 in EBP rather
than caching MainRuntime there. The sole remaining difference is the update
context store: native places it after the callback and auxiliary writes, while
the candidate puts it before both. Moving the update assignment past its flag
write instead yields 713 bytes and 32 fields. The initializer still has no
exact credit.

Cold diagnostic: `.analysis/runtime-session-binding-final-20261204-full-replay-20261201.json`.
Moving only the address evaluation to an entry local, using the scene view's
address or binding a small callback record all keep the shorter 713-byte form.
Adding the real WinMain and all nine registered callbacks to the link leaves
both layouts unchanged: early store 738 bytes/40 fields, late store 713/32.
The setup order, not a missing callback body, drives whether VC9 caches the
MainRuntime address in EBP. Controls: `.analysis/runtime-session-binding-order-20261204.log`
and `.analysis/runtime-session-init-real-bindings-20261204.log`.

The update initializer at 0x429560 is a missed 226-byte function, independently
reviewed through direct Ghidra `review_span` without changing the database.
The only incoming reference is the initializer address stored at 0x429924.
It resets speed/color and clock/RNG state, starts RuntimeSoundReadThread,
invokes the frame-timing factory, initializes the renderer buffer and text,
and constructs three 0x434-byte VMs. The call at 0x429561 loads archive/version
data; the call at 0x42957D uses the complete exact
[camera-startup body](RENDER_CAMERA.md#complete-runtime-camera-startup).

Two standalone state helpers also match. `ReadRuntimeWindowed` (`42B7A0`,
seven bytes) returns the BOOL at `+114h`, as used by main window code.
`ResetRuntimeSceneSelection` (`42B7D0`, 21 bytes) writes −2 to the current
scene and zero to the next scene at runtime `+554h/+558h`, as session
initialization does. Neither has a known caller. Both passed one cold
context: `.analysis/runtime-critical-and-state-helpers-strict-cold-20261204.log`.
The complete callback now also passes primary exact acceptance, as below.

Evidence: `.analysis/runtime-session-initialize-review-20261202.txt`,
`.analysis/runtime-session-initialize-independent-20261202.txt`,
`.analysis/runtime-session-resources-span-20261202.txt`,
`.analysis/runtime-session-initialize-primary-cold-20261202.log` and
`.analysis/runtime-session-initialize-primary-20261202-full-replay-20261201.json`.
Private compiler controls use `.analysis/runtime-session-initialize-{trials,last-trials,order-trials,context-position}-20261202.log`
and `.analysis/runtime-session-initialize-self-20261202-full-replay-20261201.json`.
This new isolated frontier changes no existing exact unit's compilation inputs.

## Complete resource-initialization callback

InitializeRuntimeSessionResources at 0x429560..0x429641 is complete linked
exact: 226 bytes, 58 instructions and 27 fields. The cold primary family
includes the real camera startup, VM constructor, renderer-buffer initializer
and text initializer. The three VM allocations use untyped result snapshots
before publication, preserving the native shared null-result paths. The current family also includes the real version loader; the timing factory
and sound-reading thread retain their reviewed call boundaries. The callback ignores the version loader's status and
returns zero after clearing both post-draw callbacks, as the original does.

The sound worker handle store uses g_SoundManagerQueue+0x521C (0x4C909C).
A four-KiB diagnostic anchor for that large sound owner can overlap the log
anchor, initially suggesting a three-byte mismatch at an unrelated log field.
The actual source member and native store identify the correct root/addend;
the canonical unit declares it explicitly and strict replay agrees. Never
bind a large-owner member solely through the nearest candidate public symbol.

Evidence: `.analysis/runtime-session-resources-span-20261202.txt`,
`.analysis/runtime-session-resources-correct-member-20261202-full-replay-20261201.json`,
`.analysis/runtime-session-resources-primary-cold-20261202.log` and
`.analysis/runtime-session-resources-primary-strict-20261202.json`.
The unchanged complete camera contribution also agrees in this family:
`.analysis/runtime-camera-resources-support-20261202-full-replay-20261201.json`.
Before separating update and draw setup, linking both real bodies in the
738-byte parent still gave nine context-store moves and 150 differences:
`.analysis/runtime-session-initialize-real-resources-20261202-full-replay-20261201.json`.
A volatile flag reference and an inline context setter also retain the shorter
713-byte context-last form; a volatile context reference gives 716 bytes.
Controls: `.analysis/runtime-session-initialize-qualified-trials-20261202.log`.

## Complete archive and version loading

LoadRuntimeVersionData at 0x4294B0..0x42955D is complete linked exact:
174 bytes, 47 instructions and 15 fields, including the security cookie and
both compiler cookie-check calls. It opens th11.dat, formats th11_0100a.ver,
loads that marker and publishes size/data at MainRuntime+0x9A0/+0x9A4. It
returns zero on success and -1 after distinct archive/version errors. The
resource callback deliberately ignores that result.

The Pbg opener's owned-stream reload and the real standard path duplicator
restore its native ECX session/EAX pathname arguments. An explicit negative
missing-version branch recovers the native error block before the success
return; the positive early-return form places it afterward. All bytes then
agree in the cold primary proof:
`.analysis/runtime-version-data-primary-strict-20261202.json`, built by
`.analysis/runtime-version-data-primary-cold-20261202.log`. The pathname
helper's independent proof is `.analysis/pbg-path-standard-primary-strict-20261202.json`.

The caller's canonical resource family now includes this real version loader.
The changed Pbg source and that expanded family pass seven exact owners in
six cold contexts, 163 seconds:
`.analysis/pbg-owned-stream-affected-cold-20261202.log`.
Current strict reports use `.analysis/{pbg-resource-session-release,run-frame,run-adaptive-frame,run-fixed-rate-frame,flush-runtime-log,runtime-frame-timing-destructor,initialize-runtime-session-resources}-owned-stream-strict-20261202.json`.
At that checkpoint, the affected diagnostics retained WinMain's 2,176/2,193
bytes, 209 fields and 1,194 differences, and release's 431 bytes, 35 fields
and twelve entry-byte gap:
`.analysis/runtime-main-owned-stream-20261202-full-replay-20261201.json` and
`.analysis/runtime-release-owned-stream-20261202-full-replay-20261201.json`.
The complete camera support contribution remains equal:
`.analysis/runtime-camera-owned-stream-20261202-full-replay-20261201.json`.
A private whole-startup graph also leaves WinMain unchanged:
`.analysis/runtime-main-startup-graph-20261202-full-replay-20261201.json`.

## Complete scene-owner release source (2026-12-02)

`RuntimeSceneOwners.cpp` reconstructs `ReleaseRuntimeSceneOwners` at
`0x429830`. It captures the game pointer before clearing the title/menu thread
state at `0x4C3E00`, then destroys and frees the saved game, title/menu, Front
HUD, ending and replay-record allocations in that order. Each later pointer
is loaded immediately before its own null-guarded cleanup. The destructors
own their global resets, so the allocation pointer must survive each call.
The thread-state word is distinct from title initialization state.

The complete native owner has 141 bytes, 47 instructions, five conditional
branches, one plain RET and 16 address fields. Three direct callers occur in
session release and scene dispatch. Direct hash-attested review:
`.analysis/runtime-scene-owners-full-review-20261202gm.txt`; independent full
PE/field review: `.analysis/runtime-scene-owners-native-review-20261202go.json`.
There is no owned table or foreign interior entry; three trailing INT3 bytes
precede `0x4298C0`. Ghidra's unused ECX argument comes from its ending-destructor
hypothesis; native passes that object's receiver in EBX, and the three call
sites provide no ECX argument.

The canonical `release-runtime-scene-owners` frontier includes the actual four
member-destructor sources, retaining the ending owner's established `/EHs`
profile. Its cold complete primary-TU contribution is 139 bytes with all 16
fields resolved and 118 differing byte positions. The structural gap is two
bytes: native saves EBX and reserves a scratch word at entry, restoring both
at exit; source saves/restores EBX only around the ending block. The other
instructions and call sequence agree after accounting for those shifts.
Cold build: `.analysis/runtime-scene-owners-initial-cold-20261202go.log`;
strict extent rejection: `runtime-scene-owners-initial-strict-20261202go.log`;
complete diagnostic and instruction comparison:
`.analysis/release-runtime-scene-owners-initial-20261202go-full-replay-20261201.json`
and `release-runtime-scene-owners-initial-20261202go-semantic-diff-20261201.txt`.

Ordinary delete expressions, early pointer declarations, `/EHs`, the explicit
CRT free contract, debug records, real thread bodies and both actual caller
TUs leave the same 139-byte shape. Size optimization instead calls scalar
deleting-destructor thunks, and disabling global optimization grows the owner
to 275 bytes. Keep the maintained profile and explicit lifetimes. Bounded
controls are `.analysis/runtime-scene-owners-{delete,eh,debug,save-placement}-controls-20261202g*.log`,
`runtime-scene-owners-thread-context-20261202gq.log` and
`runtime-scene-owners-caller-context-20261202gu.log`. The three new files select
no existing exact consumer: `runtime-scene-owners-existing-exact-consumers-20261202gv.log`.
A bounded `/Oy-` control also retains 139 bytes/16 fields/118 differences:
`.analysis/runtime-scene-owners-frame-policy-control-20261202gy.log`.
Read-only inspection of pinned C2 finds an `HCO Shrink Wrap` phase and its
eligibility gate, but does not establish which decision produced this owner.
Private disassembly is under `.analysis/compiler-vc9/c2-shrink-wrap-*-20261202gx.txt`.
A useful next compiler step is to observe that gate on this function before
trying further options or source lifetimes.

## 2026-12-13: exact session callback registration

The 738-byte session initializer is now complete linked exact. Express the
update element's callback, auxiliary callback, context, flags and initialization
callback as distinct member assignments. The existing constructor already
clears the callback fields, so this does not require the common SetCallback
helper for this special registration. The optimizer schedules the flag OR
first, uses EBP=3 for every registration, and publishes the update callback,
cleared auxiliary slot, MainRuntime context and initializer in native order.
Moving the flag OR ahead of the member assignments instead reintroduces the
713-byte form with a cached MainRuntime pointer; the former context-first
form retains the 738-byte extent but moves the update context store.
The draw setup and failure return are unchanged.

The selected pinned cold primary-TU PDB contribution matches all 738 bytes.
Independent review covers all 40 fields: three MainRuntime scene members,
nine operator-new calls, ten callback addresses (including the auxiliary
initialization entry), nine MainRuntime context publications, and nine
chain registration calls. All replay to the native addresses with zero
differences. The canonical unit is `initialize-runtime-session`; no prior
exact unit used the changed source. Evidence:
`.analysis/gpt-web-20261213d/session-field-review.txt` and
`.analysis/gpt-web-20261213d/session-strict.json`.

## Legacy Windows version encoding (2026-12-13)

The omitted 271-byte owner at 0x458FE0..0x4590EE clears the complete
OSVERSIONINFOA object, writes its size and calls GetVersionExA without
testing its return. Platform Win32s returns 31; Win9x major 4 returns
95 or 98 depending on whether the minor number is zero, otherwise
major*100+minor. NT major 5 returns 2000, otherwise
(major*100+minor)*10. Unknown platform returns -1. These are legacy
observed codes, not current Windows detection recommendations.

The ordinary C++ switch emits all six native GS return paths under
pinned VC9 RTM normal COFF. All nine fields (cookie, memset, GetVersionExA,
six cookie-check calls) replay with zero differences. The explicit span
review found no observed incoming or foreign interior references.
Evidence: `.analysis/gpt-web-20261213g/os-version-review.txt` and
`os-version-cold.log` in the same directory. Original source provenance
remains indeterminate.

## Independent window class query (2026-12-13)

The omitted 16-byte owner at 0x458FD0..0x458FDF returns an integer
0/1 from FindWindowA(className, 0), with the class name in private EAX.
The USER32 import descriptor starts at IAT 0x48B204; decoding its fifth
import-name entry confirms FindWindowA at 0x48B214. The natural C++
implementation and dynamic caller emit the entire native contribution,
including its integer Boolean conversion. The one import field replays
with zero differences. The explicit Ghidra span has a distinct RET and no
observed entry or foreign interior references. Evidence:
`.analysis/gpt-web-20261213i/window-helper-review.txt` and
`window-class-strict.json` in that directory.

## Version resource record search (2026-12-13)

The omitted complete owner at 0x42A410..0x42A4F0 searches the version
resource published by LoadRuntimeVersionData at MainRuntime+9A0/9A4.
It returns zero for absent data and the two native debug comparisons.
Otherwise it searches for a five-byte name prefix and parses two
integers following the six-byte prefix, returning zero on a matching
pair and -1 on exhaustion. The original subtracts the distance from
the current cursor to the byte after the newline, including its observed
six-byte cursor advance only in the matching-prefix path. The implementation
retains these native operations without introducing new parser checks.

Separate early-return checks reproduce the native layout, whereas a
combined Boolean condition emits 227 bytes. The complete 225-byte
VC9 /GL contribution uses the private EAX runtime receiver and three
stack arguments. All eight reviewed string and CRT call fields replay
with zero differences. The explicit span has four RET12 paths, CC
neighbors and no observed entry or external interior references.
Evidence: `.analysis/gpt-web-20261213j/version-record-review.txt`,
`version-record-strict.json` and `version-record-cold.log`.

### Independent retained device and music entry points (2026-12-14)

The 45-byte entry at 446AB0 creates Direct3D9 using SDK version 32, publishes
runtime+4, and logs the original failure message at 49685C through the real
error logger. The 40-byte entry at 449FB0 starts the prepared music controller
at sound manager+5208 and publishes its supplied value at +5210 only after
success. The real SoundQueue/MusicStream caller context restores the latter's
private EAX controller argument. Both complete natural C++ owners in
`RetainedRuntimeDeviceHelpers.cpp` pass cold strict replay, with five and one
reviewed linked fields respectively. Original nominal ownership is open.
Evidence: `.analysis/gpt-web-20261214v/device-cold.log`.

### Retained auxiliary and frame-timing lifetime entries (2026-12-14)

Six retained physical owners now cold-replay exactly in
`RetainedRuntimeOwnerEntries.cpp`. The 19-byte auxiliary and frame-timing
storage release entries at 40E2A0 and 419D50 invoke the maintained real
cleanup functions, free the saved allocation and return its old address.
The adjacent 29-byte singleton deletion entries at 40E2C0 and 419D70
preserve their native null guards and the real destructor's global clear.
The frame-timing initializer at 419C10 clears the complete 0x8C-byte
allocation, raises bit 1 and publishes the singleton; the separate 41A240
entry returns the observed spell clock word used by HUD drawing. All six
complete contributions and 13 linked fields pass scoped cold replay in
the real lifetime context. Original nominal ownership is indeterminate.
Evidence: `.analysis/gpt-web-20261214-next11/owner-leaves-cold.log`.

### Retained game-object storage release entries (2026-12-14)

Six complete physical entries now match: 4064B0 auxiliary stage, 4087E0
bullet manager, 40F060 ending text, 40F0E0 ending sequence, 423510 item
manager and 437FE0 numeric popup storage. Each invokes its maintained
real destructor, passes the original allocation to operator delete and
returns the saved address. The focused independent caller families
preserve their native private receiver interfaces without modifying the
existing destructor sources or recipes. All 112 bytes and twelve call
fields pass scoped cold replay. This proves the wrapper bodies, not the
still nonexact auxiliary destructor. Evidence:
`.analysis/gpt-web-20261214-next15/owners-cold.log` (five passes) and
`owners-ending-final-cold.log` (both ending entries after correcting the
manifest's text-entry call offsets).

### Retained front, HUD and chain releases (2026-12-14)

Four independent release entries at 41AF10, 41B340, 428E90 and 445DB0
now cold-replay exactly. They invoke the maintained HUD dialogue cleanup,
HUD destructor, front destructor and runtime-chain destructor respectively,
free the saved allocation and return its original address. All 75 bytes
and eight native call fields agree. The adjacent replay-record release
at 435ED0 instead emits 19/18 bytes in both tested contexts because the
destructor receiver becomes EAX instead of stack; its trials remain private.
Evidence: `.analysis/gpt-web-20261214-next16/owners-cold.log` and
`owners-title-real.log`.
