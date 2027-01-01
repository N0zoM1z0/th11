# Secondary ECL program browser

The complete native browser-update owner at `0x438AC0..0x438E65` (**934
bytes, 267 instructions, 22 calls**) and the 83-byte filename cleanup at
`0x438570..0x4385C2` now have maintained C++ in
`src/SecondaryProgramBrowser.cpp/.hpp`. Both were mapped from the original
Japanese TH11 v1.00a executable and compiled with pinned VC9 RTM. These are
**source-present, non-exact** owners, not binary-exact claims.

## Physical browser view

The state is at +0x30, filename array +0x34, count +0x38. Three distinct
`SecondaryDebugSelectionView` objects begin at +0x3C, +0x114, and +0x1EC;
their `count` and `wrapEnabled` fields are kept separate. The display origin,
scale and offset are at +0x2C4/+0x2C8/+0x2CC, the timer +0x2D0, flags
+0x2D4, the ECL program +0x2D8 and the active script manager +0x2DC.
Compile-time layout checks cover these addresses. No original class name or
translation-unit partition is inferred from this view.

The 83-byte filename owner receives its browser in the native private ESI
register; it frees individually non-null names, clears their slots, then
frees and clears the pointer table without modifying the existing count.
Its two real native callers are at 0x438710 and 0x438AC0. Independent full
PE/Capstone decoding establishes 29 instructions, two `_free` calls, one
terminal RET, no embedded data and no foreign interior references. The
preceding CC bytes and following alignment are not part of its 83-byte span.

## Complete browser state machine

Mode **0** releases any old list, enumerates `../../data/*.ecl` via
`FindFirstFileA`/`FindNextFileA`, counts the first result, closes the handle
without adding a new invalid-handle test, allocates the filename table and
copies each discovered name. It initializes category, filename and subroutine
selections to counts 3, discovered-count and 1, with wrap enabled. It then
enters mode 1, sets the display timer to 1000, and initializes the observed
float display fields (0/32/0).

Mode **1** copies the category's current selection into its previous field,
then moves with the down/up 0x20/0x10 bits from pressed *or* repeat input.
Category 0 navigates filenames on right/left 0x80/0x40 and, upon confirm
press 0x80001, clears flags bit 2, starts the existing script-load thread
and enters mode 2. Category 1 navigates subroutines only when a program is
present; its **released** confirmation bit (rather than pressed) deletes any
prior manager and constructs one from the selected subroutine name, entering
mode 4. Category 2 requests runtime mode 3 on confirmation.

Mode **4** ticks the manager through `UpdateSecondaryScripts` with delta
1.0f. If the main script's instruction pointer remains non-null, the browser
stays in mode 4. Otherwise it invokes the manager's existing virtual
deleting-destructor path, clears the pointer and returns to mode 1. The
native calls the scheduler before the manager-null check. All modes return 1.
The source does not invent null checks for file allocation, filename copies
or manager objects, and leaves the actual `CreateSecondaryManager` owner at
0x45DB90 as an independent unresolved dependency.

## Focused codegen and next questions

Pinned VC9 `/O2 /Ob1 /Gy /MT /EHsc` normal COFF initially generated
**855 bytes** for the browser and 93 for cleanup. In a narrow genuine-source `/GL` diagnostic
with a compile-only independent callback, the browser is **859 bytes/249
instructions/22 calls**, versus native **934/267/22**; cleanup is **87
bytes/30 instructions**, versus native **83/29**. Including the real menu
selection and gameplay-support TUs changes browser codegen to 843 bytes,
with the same 22 call sites. These browser candidates remain non-exact.

For the 83-byte cleanup, introducing the naturally reused local
`char *filename = self->filenames[i]` before the null test changes the
original linked 87-byte form to the native **83 bytes/29 instructions**.
Strict cold Oracle `secondary-program-browser-clear` independently compiles
that source, verifies complete primary-TU PE/MAP/PDB ownership and current
compiler/producer receipts, exhaustively binds the two `_free` REL32 calls
at native offsets `0x1C` and `0x3D` to `0x45FC3B`, and replays **zero byte
differences**. See `.analysis/secondary-browser-clear-strict-proof-20261111.log`
and `build/match-linked/SecondaryProgramBrowserClear/`. No full cohort was
cold-replayed.

The selection-count initialization previously folded away branches even
though native code reloads object fields after writing them. The scoped
codegen restoration below addresses this gap, while the overall browser
and manager ABI remain non-exact.

Private diagnostic recipe and result context:
`.analysis/probe-secondary-program-browser.py`,
`.analysis/browser-direct-producer.cpp`, and
`build/probe-ltcg/SecondaryProgramBrowser-*`. No full cold replay was run.

## Real loader thread and 277-byte file selection (2026-11-11)

The source-open browser's state-1 file confirmation originally registered
`0x438900` as its thread callback (a DATA xref at `0x438CBE`), not the
separate generic debug loader. Its complete eight-byte native body is
`CALL 0x438910; XOR EAX,EAX; RET`, with one preceding CC byte, eight
following CC bytes, and no other references into its interior. Ghidra
originally labeled it `LAB_00438900` instead of including it as a function;
complete PE/Capstone review now establishes a separate function candidate.
`SecondaryProgramBrowserLoadThread` in
`src/SecondaryProgramBrowserThread.cpp` is the exact C++ callback selected
by the maintained browser state machine.

`LoadSecondaryProgramSelection` at `0x438910..0x438A24` is the real
**277-byte** loader. Its new natural C++ in
`src/SecondaryProgramSelection.cpp` formats the selected filename in a `MAX_PATH` buffer through
`"%s"`, deletes the previous manager, frees the old browser input blob
at +0x2E0, loads a fresh resource in disk mode 0, constructs a 0x1098-byte
`SecondaryProgramView`, calls its virtual Install slot, publishes the
new subroutine count and resets the selected subroutine and browser state.
The source retains the original two manager-null assignments and the lack
of new allocation-failure guards. The base program's vptr/memset order and
actual original TU partition remain open, so the source is not treated as
an executable runtime guarantee.

The loader now uses the observed Windows `MAX_PATH` (260) local buffer,
which restores the original `0x108` stack allocation instead of `0x104`.
A natural three-way zero/positive/negative selection rule preserves the
original signed zero checks without inventing additional error paths.
Compiling its genuine `ResourceFile.cpp` dependency with the existing archive,
cipher and critical-section support produces **277/277 bytes, 81/81 decoded
instructions, and all 8 native calls**. Of the full native span, **18
non-address-field bytes still differ**; the remaining discrepancies cluster
around the constructor vptr-store order and final selected-index register
allocation. This is improved source codegen, *not* an exact claim.

The unchanged resource loader itself reproduces its full **466/466** body
with 36 reviewed fields and no nonfield differences in this targeted context.
`secondary-program-browser-load-thread` was separately cold-replayed after
the loader edit and remains strictly exact **8/8**, with its one REL32 call.
Proof logs: `.analysis/secondary-loader-full-resource-current-20261111.log`
and `.analysis/secondary-program-load-thread-after-loader-change-20261111.log`.
The rejected natural variants remain under `.analysis/probe-loader-*20261111.py`.


The new eight-byte callback has separately passed strict cold-linked Oracle
`secondary-program-browser-load-thread`: unique primary-TU PE/MAP/PDB owner,
one independently reviewed REL32 call field at offset +1 to `0x438910`,
current source/producer/tool receipts, and **8/8 exact with zero differences**.
The pre-existing `secondary-program-browser-clear` 83-byte exact owner was
cold-rechecked in the same scoped run after the shared header/caller edits
and remains **83/83 exact**. Evidence:
`.analysis/secondary-loader-two-scoped-exact-20261111.log` and
`build/match-linked/SecondaryProgramLoadThread/`. No full cohort replay.

## Selection-count control-flow restoration (2026-11-11)

The complete 934-byte `UpdateSecondaryProgramBrowser` owner now retains the
native post-store **count reload** in its three menu-selection initializers.
The existing helper had passed the literal counts `3`, `count`, `1`, allowing
VC9 /GL to fold the zero/positive/negative branches. The maintained C++
reads the just-stored physical field through a volatile-qualified view
(once per initializer) and spells distinct zero, positive, and negative
paths. The negative DEC is expressed through defined unsigned subtraction
so the original 32-bit wrap does not become a signed-overflow assumption.
These are actual selection state operations, not padding or ABI shims.

Scoped pinned VC9 `/GL` against the real native extent now yields **912/934
bytes**, **267/267 decoded instructions**, and **22/22 call sites**. Before
this change the same narrow producer yielded 859 bytes, 249 instructions
and 22 calls. The 53 additional bytes and 18 restored instructions recover
previously lost codegen paths. The owner remains strictly **non-exact**:
659 non-address-field positional byte differences remain, as do branch-layout
and register-selection differences. The real menu selection support context
produces a separate 896-byte diagnostic and must not be mistaken for proof.

The affected-only exact cold replay of `secondary-program-browser-clear` also
passed **83/83**, two CRT free bindings and **zero byte differences** after
the shared source change; no unrelated or full-cohort cold build ran.
Diagnostics: `.analysis/secondary-program-browser-restored-count-20261111.log`,
`.analysis/try-browser-selection-count-codegen-20261111.py`,
`.analysis/try-browser-branch-early-return-20261111.py`,
and `.analysis/secondary-program-browser-leaf-recheck-20261111.log`.

## Exact 77-byte manager factory (2026-11-11)

The browser's factory at `0x45DB90..0x45DBDC` is now natural C++ in
`SecondaryProgramManagerFactory.cpp`. It allocates the real 0x103C-byte
`SecondaryManager`, initializes the embedded VM stack fields, publishes the
program at `+0x102C`, resolves the selected subroutine and stores the
initial instruction and time through `current`. Under the real browser and
`SecondaryScript.cpp` `/GL` producer the complete function is **77/77
bytes exact**. Its three fields are `operator new` REL32 at `+7` to
`0x45FCE4`, manager vtable DIR32 at `+22` to `0x494058`, and
`FindSecondarySubroutine` REL32 at `+54` to `0x45DB10`. The cold-linked
PE/MAP/PDB primary owner and all three bindings replay with zero differences;
see `create-secondary-manager` and
`.analysis/secondary-manager-factory-strict-20261111.log`.

The shared `SecondaryVm` constructor now writes `stack.top` then
`stack.frame` as two normal assignments, matching the native ordered zero
stores. **All 28 affected exact units** that consume the changed shared header
or browser callback/factory source have passed selected-only cold replay with
**zero final byte differences**. The exactness log is
`.analysis/secondary-manager-shared-header-exact-20261111.log`. The neighboring 934-byte
browser and 277-byte deferred loader retain their own non-exact status.

## Restored manager-lifetime double check (2026-11-11)

The native state-4 flow keeps two separate manager tests around VM
completion. The earlier source guarded the deleting destructor only inside
the first manager-null check, allowing VC9 to collapse the second test. It
now snapshots `manager` to check the current instruction, but reads the
browser's `manager` member again before deleting it. This is the native
state transition, not a fake guard or a patched branch.

With the real `SecondaryProgramManagerFactory.cpp`,
`SecondaryScript.cpp`, menu selection and ECL-debug caller visible, the
complete pinned VC9 `/GL` browser improves from **915 bytes / 259
instructions / 629 nonfield positional differences** to **928 bytes / 262
instructions / 412 differences**, retaining **22/22 native calls**. The
first state-4 branch path now has the native instruction boundaries and
both null checks; relative jump distances still differ because later
paths remain non-exact. The older narrower 912/934 producer is a separate
context and does not supersede this genuine-caller result.

Both directly affected strict owners, the **83-byte** filename cleanup and
**77-byte** manager factory, passed affected-only cold PE/MAP/PDB replay
with zero differences. Compare
`.analysis/secondary-browser-mode4-real-context-20261111.log` and
`.analysis/secondary-browser-mode4-affected-exact-20261111.log`.

## ASCII overlay boss and neighboring callbacks (2026-11-11)

The complete `0x438E70..0x439093` **548-byte, 130-instruction** ECL browser
ASCII overlay now has natural C++ in `SecondaryProgramBrowserDraw.cpp`. A direct
Ghidra decompile and independent complete PE/Capstone decode agree on its 11
calls, three returns and contiguous reviewed extent. It appends the `Spt Test`
header, draws filename/ECL state, `Quit` and a category arrow for state 1,
prints the loading filename in state 2, or the two converted position fields
in state 3. The actual AsciiManager color is set for loading and position
lines and restored to white. The arrow Y is category*10+16. The source uses
the existing browser layout and `AsciiManagerPrintSmall` rather than a mock draw.

Correction (2026-11-22): all nine native print calls target 0x401600,
`AsciiManagerPrintSmall`. The source previously called `AsciiManagerPrint`
(0x4015A0) while the manifest declared each call's target as 0x401600, so
the comparator replayed the right bytes for the wrong callee. The source and
manifest now name `AsciiManagerPrintSmall`. `validate-tracking.py` rejects
this pattern: a symbol owned by an exact unit must target that unit's
address.

Historical diagnostic (superseded by strict exact proof below): the first
pinned VC9 `/GL` source cached the ASCII singleton across all calls. This forced a competing long-lived register, and linking the real
`AsciiFormatting.cpp`/`AsciiAppend.cpp` TUs then generated just 445 bytes
and 10 calls (native 548/11). The original owner reloads the global pointer
after opaque print calls. The maintained source now does so, restoring the
native ESI browser receiver and the original complete opening x87 position
setup. With actual ASCII support, the scoped result improves to **526/548
bytes, 123/130 instructions and 11/11 native call sites**, reducing nonfield
positional differences from 298 to 262. The narrow external-callee context
separately builds 550/548 and 11 calls. These two earlier diagnostics were non-exact; the two producer
contexts remain distinct. The final case-local version below is exact.
The native `0x4390B0..0x4390B9` draw adapter is a separate 10-byte
PUSH-ESI / MOV-ESI,ECX / CALL / POP-ESI / RET owner. Earlier context-isolated experiments generated either a seven-byte
call/return or a five-byte JMP. Under the original chain-registration
producer, its private ESI forwarding is now reproduced exactly.

The adjacent `0x4390D0..0x4390D5` six-byte size query was previously
associated with this browser because of its placement after the draw
adapter. The original RTTI and vtable identify it instead as a
TitleInf virtual size query; see [TITLE_MENU_LIFECYCLE.md](TITLE_MENU_LIFECYCLE.md).
Its renamed canonical exact unit is `title-menu-storage-size`. The
maintained browser callback TU retains the independent size query
for its existing linked compilation contexts; this does not establish
an original shared TU.


## Recovered 5-byte update-chain callback (2026-11-11)

Independent native PE reference review located the real update-chain
registration at `0x4386A2`: it stores the entry `0x4390A0`. That complete
five-byte owner is a single JMP REL32 to the existing 934-byte
`UpdateSecondaryProgramBrowser` at `0x438AC0`. Ghidra's initial function
inventory omitted the entry. It is isolated by CC padding from the overlay
at `0x438E70..0x439093` and the draw-chain callback at `0x4390B0`.

`SecondaryProgramBrowserUpdateCallback` in
`SecondaryProgramBrowserCallbacks.cpp` forwards the ordinary browser context
to the real update source. Under the pinned VC9 `/GL` producer, it naturally
becomes the complete **5/5 byte** tail JMP, with one native REL32 at `+1`.
Strict cold PE/MAP/PDB acceptance reports **zero byte differences**. The
same affected-only run rechecked the six-byte storage-size getter, also
exact; see `.analysis/secondary-browser-update-callback-exact-20261111.log`.
The neighboring ten-byte draw adapter was subsequently recovered in the
genuine registration context and is exact; see below.

## Exact ten-byte draw callback and reconstructed chain registration (2026-11-11)

The previously open `0x4390B0` draw callback now reproduces **all 10 native
bytes** under the genuine source producer: `PUSH ESI`, `MOV ESI,ECX`, `CALL
0x438E70`, `POP ESI`, `RET`. The real browser chain-registration source and
the distinct 548-byte ASCII draw owner make VC9 `/GL` select the native
private browser-in-ESI convention naturally. A narrow callback probe had
emitted seven bytes, while the draw body alone produced a five-byte JMP.
The strict linked `secondary-program-browser-draw-callback` unit verifies a
unique complete primary-TU PE/MAP/PDB owner, an independently reviewed REL32
CALL at offset `+4`, current tool/producer receipts and **zero byte
differences**. Both neighboring exact 5-byte update and 6-byte size callbacks
also passed affected-only cold replay.

That producer is now maintained in `SecondaryProgramBrowserRegistration.cpp`.
The newly inventoried **173-byte** owner at `0x438660..0x43870C` allocates
one 36-byte update-chain element and another draw-chain element, initializes
their nodes, registers priorities **5** and **44**, and stores them at
browser offsets `+8` and `+C`. It binds the original update callback
`0x4390A0` and draw callback `0x4390B0`, invoking `AddToUpdateChain`
`0x456B70` and `AddToDrawChain` `0x456C10`. Full original PE/Capstone review
finds 60 instructions, four calls and a final RET4, with CC separating its
entry and neighbors; Ghidra did not autodefine this native owner. Initial VC9 `/GL` diagnostics produced **159/173 bytes** when the chain
helpers were external, or **153/173 bytes** with only their real
implementations visible: VC9 specialized the fixed priorities instead of
passing them through the native EBX convention. Adding an independent caller
with live chain elements and *dynamic priorities* keeps the chain helpers
generic, restoring the real browser-in-EBP, priority-in-EBX and element-in-ESI
register lifetimes. Separating `link.next = 0` and `link.previous = 0` into
two natural assignments also restores the native construction store order.

The resulting full **173-byte, 60-instruction, four-call** source owner is now
**canonical strict exact**. Its six reviewed fields are two operator-new
REL32 calls (native `0x45FCE4`), the exact update/draw callback pointers
(`0x4390A0` and `0x4390B0`), and two REL32 calls to `AddToUpdateChain`
(`0x456B70`) and `AddToDrawChain` (`0x456C10`). The selected cold PE/MAP/PDB
proof `secondary-program-browser-chain-registration` replays every byte with
zero differences and verifies its unique primary-TU ownership. The affected
10-byte exact draw callback also re-cold-replayed with zero differences.
Evidence: `.analysis/secondary-browser-chain-registration-exact-20261111.log`.
The genuine independent caller lives in
`probes/secondary-browser-registration-generic-probe.cpp`.

Diagnostic source is `.analysis/try-secondary-browser-registration-20261111.py`
and `.analysis/probe-secondary-browser-update-callback-20261111.py`; the
strict callback proof is retained in
`.analysis/secondary-browser-draw-callback-exact-20261111.log`.

The shared browser view now names the actual update and draw chain pointers
at offsets `+8` and `+C`, without changing other field offsets. The six
existing affected exact owners that consume these headers or callback TUs
were cold-recompiled together as a selected family, all with zero byte
differences. See
`.analysis/secondary-browser-registration-affected-exact-20261111.log`.

## Exact 142-byte browser storage constructor (2026-11-11)

The separate native owner at `0x4385D0..0x43865D`, which Ghidra initially
omitted, is now reconstructed in `SecondaryProgramBrowserStorage.cpp`.
It initializes the worker at `+0x10`, three physical menu selections and
their original 999/count and wrap fields, clears the full **0x2E4-byte**
browser with `memset`, sets its primary flag bit 2 and publishes
`g_SecondaryProgramBrowser`. The original worker data/vtable pointer at
`0x4978D0` is represented as an external observed data dependency; the
unrecovered original C++ virtual class is not guessed.

The complete **142-byte, 32-instruction, one-call** owner has now passed
strict cold VC9 `/GL` comparison under the ordinary independent browser
construction producer, without a custom register declaration. Three
reviewed address fields bind the worker data at `0x4978D0` (DIR32 +5),
`memset` at `0x46A720` (REL32 +0x7B), and the browser singleton at
`0x4A8EC4` (DIR32 +0x87). The independent full primary-TU PE/MAP/PDB
contribution and all original bytes replay with **zero differences**.
The target's function ends in a plain RET at `0x43865D`; two CC bytes
separate the neighboring independently exact 173-byte chain registration
at `0x438660`. The canonical unit is
`secondary-program-browser-storage-constructor`; evidence is
`.analysis/secondary-browser-storage-constructor-strict-20261111.log`.
No whole-program cold replay was run.

## 439-byte browser destruction boss now source-present (2026-11-11)

The full native ECL browser destructor at `0x438710..0x4388C6` is now
implemented in `SecondaryProgramBrowserDestruction.cpp`. Direct Ghidra
and independent complete Japanese PE/Capstone review establish **439 bytes,
116 instructions, 16 calls and one RET4**, with SEH setup at entry and no
embedded tables. The source frees its already exact filename owner, removes
both update and draw chain nodes under the game critical-section protocol,
frees the ECL blob and program/manager objects, destroys document slots
**6 then 5**, clears the browser singleton and stops its worker thread.
It retains both independent chain-lock scopes and the observed null guards.

The full source compiles with pinned VC9 `/O2` and `/GL`. Focused independent
probe linking gives **455/439 bytes, 112/116 instructions, all 16 calls**.
Bringing the real script program, chain removal, ANM cleanup and thread
lifecycle implementations into the same producer changes private register
and EH lowering to a distinct **372/439, 91/116, 16-call** candidate.
Neither diagnostic is exact; original EH and private receiver lifetime
remain unresolved. Logs/recipe:
`.analysis/secondary-browser-destructor-20261111.txt` and
`.analysis/probe-secondary-browser-destructor-20261111.py`.
The neighboring 142-byte storage constructor and 173-byte registration
remain separately strict exact and are not modified by this source-only work.

## 439-byte browser worker EH-lifetime restoration (2026-11-11)

The previous natural browser destructor explicitly stopped the worker at the
end of the function, but the native 439-byte owner has a nontrivial member
destructor and an SEH frame. It now uses a scoped `BrowserWorkerGuard` whose
C++ destructor restores the observed worker table pointer and invokes
`StopRuntimeThread`. This preserves worker cleanup through normal return and
exceptional unwinding, without adding hand-written SEH or dummy instructions.

In the narrow direct-caller `/GL` producer, the candidate improves from
**458/439 bytes, 114/116 instructions** to **445/439, 119/116**, retaining
all **16/16 native calls**. A separate independent indirect-call producer
lets the genuine `__stdcall` browser pointer escape through a caller-provided
function-pointer slot, avoiding an over-specialized ECX receiver: the
canonical current source then generates **448/439 bytes, 118/116
instructions, 16/16 calls** with the original SEH entry shape and terminal
`RET 4`. Its positional non-address-field mismatch count is **233**.
The original caller and this independent ABI-retaining diagnostic are not
equivalent, and this function remains **source-present, non-exact**. The
remaining gaps include program destructor inlining, two animation document
release calls, and several register lifetime decisions.

Evidence: `.analysis/probe-secondary-browser-destructor-lifetime-20261111.py`,
`.analysis/probe-secondary-browser-destructor-indirect-20261111.py`, and
`build/probe-ltcg/SecondaryBrowserDestructor-maintained-*`.

## Exact 548-byte ASCII overlay via state-local vectors (2026-11-11)

The full `DrawSecondaryProgramBrowser` owner at `0x438E70..0x439093`
is now **canonical strict exact: 548/548 bytes, 130/130 decoded
instructions and 11/11 calls**. The preceding singleton-reload fix
restored the private browser-in-ESI and ASCII manager-in-ECX conventions, but
the compiler still omitted some Z stores in modes 1/2/3. The original
function builds **a fresh local three-float position for each state**,
reinitializing the full XYZ vector even if the header's earlier position
is already zero. The maintained natural C++ now creates a distinct scoped
`float position[3]` in each `switch` case. VC9 `/GL` recovers the original
x87 `FLDZ` / `FSTP` lifetime, all control flow and all return sites.

The strict `secondary-program-browser-ascii-draw` linked unit compiles
actual `AsciiFormatting.cpp` and `AsciiAppend.cpp` alongside the independent
browser draw caller, preserving all nine real ASCII printing calls plus two
CRT `__ftol2_sse` conversions. **All 43 original address fields** were
independently checked before acceptance: 11 REL32 calls, 12 DIR32 accesses
to `g_AsciiManager` (`0x4A8D58`), nine native ASCII string literals
(verified byte-for-byte at their original `.rdata` addresses), and eleven
binary-identical float/double literals. These are the entire native field
inventory; no embedded table or cropped boundary was excluded. A fresh cold
build and complete primary-TU PE/MAP/PDB contribution replay returned
**zero differing bytes**, with current source/tool/producer receipts.
Evidence: `.analysis/secondary-browser-ascii-draw-strict-20261111.log`,
`build/match-linked/SecondaryProgramBrowserAsciiDraw/`,
`probes/secondary-program-browser-draw-context.cpp`, and the independently
reviewed manifest fields in `config/match-units.toml`.

The neighboring 10-byte draw-chain adapter and 6-byte storage-size getter
retain their own strict acceptance units. Neither the larger 934-byte
browser update nor the 439-byte browser destructor is thereby declared exact.

## Exact 56-byte worker thread starter (2026-11-11)

The browser's real thread-start dependency at `0x4594A0..0x4594D7`
(`StartSecondaryDebugThread`) is now separately reconstructed. It stops the
previous worker, stores the dynamic callback at `worker+0x18`, sets pending
and stop flags, calls CRT `_beginthreadex(0,0,callback,context,0,&worker+8)`,
and publishes the new handle. The complete native body has **56 bytes,
19 instructions, and two calls**. Its source in `SecondaryDebugThread.cpp`
uses `StopRuntimeThread` rather than copying the stop implementation.

A pinned real `FrameRuntime.cpp` producer plus an independent dynamic
callback caller naturally recovers native private EAX worker and EDI entry
registers. The strict `start-secondary-debug-thread` cold unit passes its
full unique primary-TU PE/MAP/PDB proof with exactly two reviewed native
REL32 fields: call at `+4` to `StopRuntimeThread` `0x459430`, and call at
`+0x2A` to CRT `__beginthreadex` `0x46184B`. The complete original body is
**56/56 strict exact, zero byte differences**; see
`.analysis/start-secondary-debug-thread-strict-20261111.log`. This also
identifies the genuine callee for the larger non-exact 934-byte browser
state machine without manufacturing register arguments.

## Real mode and worker producers for the 934-byte browser (2026-11-11)

State 2 of `UpdateSecondaryProgramBrowser` invokes the real
`SetSecondaryGameplayRuntimeMode` owner at `0x40DEA0`. Its source was already
present in `src/SecondaryGameplaySupport.cpp`, but the browser's literal
mode 3 allowed VC9 `/GL` to specialize away native register setup. A real
independent dynamic-mode caller, now tracked as
`probes/secondary-gameplay-mode-dynamic-context.cpp`, keeps this 30-byte
helper generic with the private **EAX runtime / ECX mode** convention.
The complete 30-byte owner (6 instructions, 2 returns, no relocation fields)
passes its separate `set-secondary-gameplay-runtime-mode` strict cold oracle:
**30/30 exact, zero differences**; receipt
`.analysis/secondary-gameplay-mode-strict-20261111.log`.

The genuinely reconstructed 56-byte `StartSecondaryDebugThread` and
101-byte `StopRuntimeThread` are also visible as real dependencies of the
934-byte browser. With both dynamic mode and worker callers, the compiler
restores state-2 `LEA ECX,[EDI+3]; MOV EAX,runtime; CALL` and state-1
`LEA EAX,worker; MOV EDI,callback; CALL`. The fully scoped browser remains
**non-exact** at **928/934 bytes, 262/267 instructions and 22/22 calls**,
but positional non-address-field differences fall from **412** (without
both true producers) to **173**. The remaining five-instruction gap begins
in state-0 selection reset code around `+0x2E0`, where the native control
flow retains distinct zero, positive and negative branches. Merely
reordering the three equivalent `if`/`goto` branches did not restore them;
those unsuccessful probes were not applied to canonical source.

Reproduce it with
`scripts/repo-python scripts/build-match-unit.py --unit secondary-program-browser`, which
uses the actual pinned VC9 `/GL` TUs, the two tracked independent callers,
and verified native target bytes. Recorded result:
`.analysis/browser-mode-thread-tracked-20261111.log`. Its linked image
also confirms **83/83** filename cleanup, **56/56** worker-start,
**101/101** worker-stop, and **30/30** mode-setting bodies remain exact.
Only the 934-byte update owner itself remains non-exact.

## State-0 branch-layout probes under genuine producers (2026-11-12)

The 934-byte browser update was re-examined in the already established real
mode-setting/worker-thread producer context, not an isolated stub link. The
original state-0 selection reset uses distinct zero (`JZ`), positive (`JG`)
and negative (`DEC`) branches, and writes wrap flags and category/file/subroutine
counts in a precise register order. The maintained C++ preserves these
semantics but VC9 reorders the zero/positive stores and hoists a count reload.

Five bounded natural C++ variants (goto labels, nonzero-nested, negative
fallthrough, zero-positive and positive-negative) were compiled and compared
against the complete native 934-byte body. The goto variant reproduced the
current **928/934, 262/267 instructions, 22 calls, 173 nonfield differences**;
the others either retained 928 bytes without improvement or shortened to
915 bytes by merging branches. No variant earned exact credit, and the
canonical source was left unchanged. The next actionable question is the
original compiler's count/branch register lifetime, not another equivalent
conditional spelling. Evidence: `.analysis/try-browser-state0-20261112.py`
and `.analysis/try-browser-state0-20261112.log`.

### Keep the clamped cursor separate from the selection count

In the 934-byte browser, the native initialization tail begins at `+0x2E0`.
The earlier 928-byte cold link emitted the zero arm first. A separate
cursor local in the nonzero arm restores all three `JZ` / `JG` / `DEC`
sequences, including the `XOR EAX,EAX` and separate store on the positive
path. Keeping the volatile count reread for all three initializers puts
that control eight bytes over the native extent.

Using the enumerated count directly for the file selector removes its
reload but reuses EBX to compute the cursor instead of copying it to EAX.
Keeping the category wrap store before the count reread then gives 936
bytes and 167 masked differences, versus 179 in the 928-byte cold link.
The category still materializes `1` late, and using literal `1` directly
for the subroutine selector folds away its branches. Recover the two
count-to-EAX copies without losing the three-way clamp before changing
the source.

Evidence: `.analysis/program-browser-next/{native-selection-init.txt,current-cold.log,nonzero-local-index-side.log,local-index-stores-side.log}`.

The maintained source now shares the clamp, but takes the file selector's
input from the enumeration count rather than reloading the stored count.
Binding that input as a local reference and keeping the category wrap store
before its count reload recovers the three-way clamp in all three selectors.
The cold owner is **940/934 bytes**, with 150 masked and 155 positioned
differences (previously 179 and 185). All 12 affected exact units passed.
The browser keeps all 41 field roles; only the scale constant and
security-cookie call move. The file clamp still decrements EBX instead of
copying it to EAX; VC9 gives the bound reference a stack home. The subroutine
clamp rereads the stored count instead of copying ECX to EAX. Together these
shifts leave the exit six bytes late. An earlier file-count value yields
936/934 bytes but increases the masked differences to 167; moving only the
reference earlier ties the maintained baseline. Evidence:
`.analysis/program-browser-next/{selection-link-fields,named-selector-cold-fields,named-selector-cold-tail,named-selector-scoped-cold,file-count-before-selection-store}.log`.
The manifest now declares all 41 native sites: 14 relative calls and 27
absolute operands, including the cookie, Win32 imports and input-state
addends. The complete attested Ghidra listing agrees with an independent PE
decode. The two file-pattern operands share one string. Giving that string
external linkage as `g_SecondaryProgramFilePattern` makes it identifiable in
the warm MAP without changing any positioned difference. The manifest uses
that name; the maintained TU still pools it anonymously. Keep the named
variant for when the selection tail is ready for a cold source checkpoint.
Evidence: `.analysis/program-browser-next/{goal6-native-complete-ghidra,browser-named-pattern-and-clamp-boundaries-goal}.log`.

## Loader construction and selection-register evidence (2026-11-12)

The full native 277-byte `LoadSecondaryProgramSelection` at `0x438910`
was compared instruction by instruction to the complete 277-byte, 81-op
VC9 `/GL` real-resource producer (`LoaderFullResource-standard`). Its
**18 nonfield byte differences** are confined to two groups. At relative
`+0x9F..+0xA2`, the native stores the program vptr to `[EDI]` **before**
pushing the zero-fill's `EBX`/`EDI` arguments; the linked code pushes both
arguments first, then stores the same vptr. Both proceed with the same
`+0x1090/+0x1094` zero writes and `memset` call. At `+0xDB..+0xF8`, the
native loads the program's subroutine count into `ECX`, copies to `EAX`,
uses `EBX` for the negative-case selection and reloads the stack cookie
*before* its final selected-index store. The linked code uses `EAX` and
`ECX` for those roles and reloads the cookie afterward. The native eight
calls and the real 466-byte resource loader remain independently aligned.

Six ordinary constructor formulations were tried with the genuine bounded
resource/worker dependency set. The established trailing-field initializer
and explicit-before-clear, char-pointer and inline-helper formulations all
preserved **277 bytes, 81 instructions and the same 18 nonfield differences**.
Moving trailing-field clears *after* `memset` kept 277 bytes but regressed
to 34 nonfield differences; removing the separate initializers reduced the
candidate to 276 bytes with 149 nonfield differences. None changed the
canonical source or shared `SecondaryScript.hpp` header. Evidence:
`.analysis/try-loader-constructor-order-20261112.py`, the paired log, and
complete native/candidate private PE disassembly. The open question is
constructor/vptr scheduling and the eventual count register-lifetime under
the original translation-unit context, not another equivalent clear call.

## Loader selection object and branch-register trials (2026-11-12)

Five additional natural C++ formulations of the complete 277-byte
`LoadSecondaryProgramSelection` were cold-linked with the genuine program
browser thread and archive/resource producers. Naming the target selection
object as a reference or pointer, testing `count != 0 && count <= 0`, and
reloading the value from the written selection-count field all keep
**277 bytes, 81 instructions, eight original calls and the same 18
non-address-field byte differences**. A `switch` with negative-case
selection instead produces 275 bytes/80 instructions and 53 nonfield
differences. The first four therefore have no improvement over the
maintained source, and the `switch` version is worse; none was promoted.

All variants share the same four-byte constructor-vptr/push ordering gap at
+0x9F..+0xA2 and register/cookie scheduling gap at +0xDB..+0xF8.
This further narrows the issue to original constructor/LTCG allocation and
private register lifetime, not selection-container access syntax or a missing
branch. Focused experiments and raw output are retained in
`.analysis/try-loader-new-selection-20261112.py` and its log. The canonical
loader, real resource producer and already exact units were not modified;
no broad cold replay was run.

## Retained browser factory at 438A30 (2026-12-13)

The original 68-byte factory allocates 2E4h bytes, invokes the real browser
storage constructor and registers both chains. Failure destroys and deletes
the allocated browser if present; registration still receives a null result
if allocation returns null. The original call destinations establish the
constructor, registration and destruction relationships missed by Ghidra.

Separate natural storage and constructed-browser locals reproduce the
original allocation-result lifetime. Keeping the actual callable stdcall
cleanup contract through the independent probe prevents LTCG from
specializing the destructor's stack argument into ECX. The first candidate
was 65 bytes; the selected ordinary C++ factory has all 68 bytes and five
native REL32 fields exact after cold replay. The factory has medium-confidence
game origin; its original incoming entry and TU are not established.
Evidence: `.analysis/gpt-web-origin9-20261213/browser-factory-cold.log`
and `browser-factory-final-strict.json`.

### Canonical real-resource loader frontier (2026-12-14)

The historical 277-byte/18-residual resource-linked diagnostic is now
reproducible from `load-secondary-program-selection-backlog` itself. The
primary loader links the maintained archive, resource, program, manager
and worker bodies instead of a standalone unresolved loader. All ten
native linked fields are reviewed; nine have the native offset and the
program vptr is displaced by two bytes. The other differences remain the
selection-index register and GS cookie reload scheduling. Eight selection
variants and four allocation/constructor variants produced no better
candidate, so the existing natural C++ is retained. This updates the
canonical frontier, not the previously documented historical best or
exact credit. No existing exact compilation recipe or source was changed.
Evidence: `.analysis/gpt-web-20261214-next12/loader-real-cold.log`,
`loader-fields.txt` and `loader-strict.log`.
