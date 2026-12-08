# ASCII formatting and full glyph drawing

Five further owners have complete source, covering2,007 target bytes. Direct
local Ghidra reviews attest the full mapped TH11 text and inspect callers,
references, instructions and adjacent bytes. All origins were reviewed: the
four ASCII owners are authored-game code; the shared ANM UV setter remains
indeterminate. AsciiInf class/string evidence and its already reviewed
callbacks connect the formatting/drawing paths to the same game object.

| Function | Address | Complete target bytes | Source |
| --- | --- | ---: | --- |
| AsciiManagerPrint | 4015A0 | 83 | AsciiFormatting.cpp |
| AsciiManagerPrintSmall | 401600 | 106 | AsciiFormatting.cpp |
| DrawAsciiManager | 401670 | 1,636 | AsciiDrawing.cpp |
| DrawAsciiOverlay | 401CE0 | 101 | AsciiDrawing.cpp |
| SetAnimationSpriteUv | 401E40 | 81 | AnimationSpriteBinding.cpp |

## Corrected complete owner

The old DrawAsciiManager inventory stopped at RET8 at401CC1: a1,618-byte
bounding code span with six skipped alignment bytes at4016BA..4016BF. Its
switch at4018D5 indexes a table at401CC4. All four table entries point back
into the body, to4018DC/401953/4019CA/401AB5. The complete owner therefore
includes two alignment bytes401CC2..401CC3 and all sixteen table bytes through
401CD3:1,636 bytes total. The next twelve bytes are CC padding, followed by the
separate401CE0 function. The four apparent external interior references in
the initial review originate inside this owned table; no other external
interior reference was found.

The complete1,618 code bytes were independently decoded with pinned Capstone,
and also reviewed by Ghidra's explicit code-span query. Table values and
adjacent bytes were independently read from the verified PE. The first attempt
to decode code and table together as instructions failed at the data tail;
it is not used as a successful extent proof. Do not crop the owned table or
repeat the old1,618-byte extent in an exact claim.

## Formatted append and a field correction

Both formatters use an unbounded `vsprintf` into a256-byte local buffer and
then call the maintained queue appender. Keep the original GS-cookie codegen;
no truncation or new capacity handling is introduced. The small-font wrapper
subsequently writes1 to the last record's style at+120. Native displacement
`count*130 + 86C` is `strings[count-1].unknown120`, not the+128 draw-channel
field. An initial overlay interpretation was disproved by that displacement.
It marks the existing last record even when an already-full320-record queue
rejects the append; no guard is invented.

## Drawing flow and physical views

The manager's text VM begins at+14. Drawing starts by replacing flag bits280000
and setting140001. It filters records by their+128 channel. Each selected
record supplies position, scale, color, font style+120, camera selector+11C
and shadow flag+124. Position is VM+3DC, scales+3C/+40, dimensions+4C/+50,
selected sprite+3AC, flags+404, and color+374. The latter is diffuse ARGB:
resetting it toFFFFFFFF means white. The default glyph advance reads drawMode184A4 as a signed integer, matching
the native FILD; the lifecycle view's unsigned storage label must not trigger
an unsigned-to-float correction. The drawing source explicitly reads its
signed value. The historical `AnimationVmView` name
`spriteIndex` for374 is misleading; the signed16 sprite marker is at39C.
The drawing source uses a separate accurately named partial view.

The runtime camera view uses alternate camera+204, normal camera+31C, current
pointer+54C and camera mode+550, rooted at the existing4C3280 runtime object.
Changing the record camera flushes the current renderer, applies the chosen
perspective camera and its viewport, then records normal/alternate state.
When the last logical camera selector is nonzero, the function flushes and
restores normal camera state. Empty/no-selected-record cases also follow this
restoration path. The overlay function deliberately flushes, draws channel1,
flushes again, and restores normal state again before returning1.

Both draw functions return1, not a glyph count. The renderer calls are not
ordinary external stack-ABI calls: target BuildAnimationVmQuad (44FE30) uses
the private LTCG assignment ESI=VM, EBX/EDI=third/fourth vertex, with the
first two vertex pointers on the stack; DrawAnimationVm (44F880) uses
ECX=renderer, EAX=VM, with flag1 on the stack. A controlled VC9 /GL
build that exposed only AnimationVmDraw.cpp still selected a different
private assignment (EAX=renderer, EDI=VM). Exposing the actual
AnimationVmRendererOwner.cpp owner graph and calling the member method
directly reproduced both target call-site assignments. The 632-byte
BuildAnimationVmQuad owner is already exact; the 1112-byte draw method
remains a non-exact support body, not an exactness claim.

## Fonts, whitespace and shadows

| Style | Initial advance | Line height | Sprite selection |
| --- | --- | --- | --- |
| 0 | manager drawMode times scale X | 14 | byte minus32 |
| 1 | 7 times scale X | 9 | byte plus66 |
| 2 | 7 times scale X | 10 | byte plus179, with substitutions below |
| 3 | 12 times scale X | 16 | byte plus195, with substitutions below |

Style2 substitutes `/ + - * % $` with237/238/239/240/241/260. A period uses242
and changes the current advance to4 times scale X; following spaces retain
that advance until another non-whitespace glyph resets it. Style3 maps
slash/period/lowercase-s to253/254/255. Newline advances Y by scale Y times
line height and resets X to the record's original X. Space advances X without
binding/drawing a sprite. Unrecognized styles preserve the previous sprite;
no fallback glyph or bounds behavior is added.

After binding, dimensions come from the selected sprite. Optional shadows use
black with half the record alpha, draw at X/Y+2, and then restore position by
subtracting2. The normal glyph uses the complete record color and advances X.
The UV setter updates only the sprite pointer and all four UV corners. It
does not change dimensions, matrices or the signed16 marker.

## Private reproduction evidence

Current exact contexts are declared in `config/match-units.toml`.

`probes/ascii-drawing-context.cpp` supplies independent manager/mode, sprite,
format/variadic, renderer and camera inputs. Real appender, UV setter, flush
and camera sources remain support code. The image is a diagnostic link
context, not a runnable game. Profiles stay VC9 RTM
`/TP /O2 /Ob1 /Gy /MT /Isrc /EHsc /GL`. Complete source and diagnostic byte
similarity grant no exact credit; only complete primary-TU cold proofs count.

## Exact checkpoint and open codegen

Four complete public primary-TU contributions cold-replay with zero byte
differences: Print83, PrintSmall106, Overlay101 and SetUv81, adding371 bytes.
The formatters each replay four reviewed fields: cookie4A2088,
vsprintf45FDD2, appender4014E0 and cookie check45FC2C. Overlay replays eleven
reviewed renderer/call/runtime-field bindings, including runtime+31C/+54C/
+8/+550. The UV setter has no relocation/control-transfer fields. Complete
extents, source/tool/artifact receipts and PE/MAP/PDB ownership all agree.

The canonical families are `AsciiFormatting`, `AsciiDrawing` and
`AnimationSpriteBinding`. Initial seven-unit cold proof also refreshes the
three directly affected lifecycle units; the final four-unit cold proof uses
the signed drawMode conversion. No full-cohort replay was run.

Main glyph drawing remains non-exact. The original 1,208-byte / 1,358-difference
diagnostic baseline is superseded: with the original renderer-owner graph
visible and the member call made directly, the current PDB contribution is
1,536 bytes against the complete 1,636-byte target owner. Both renderer call
sites now use the target's private register assignments. The style0/1 paths
also inline all eight UV corner stores with the target field offsets and x87
temporary load/store sequence.

The fetched glyph is represented as unsigned char, not unsigned int. VC9
therefore emits mov al, byte ptr [...] and byte-register comparisons rather
than prematurely zero-extending with movzx, matching the target's AL-width
character tests. Sprite-table indexing is now held in a separate unsigned
int local: this preserves the '$' mapping to sprite index 260 instead of
truncating it back to an 8-bit glyph value. C2 allocates that spriteIndex local
to EAX. The manager now uses EBX, matching retail; the record cursor remains
EDX instead of ESI, and the character cursor remains ECX instead of EAX. The
frame, loop, font mapping and register/scratch scheduling still differ. This
is compiler-context progress, not exactness. No bytes were padded, cropped or
patched.

## VC9 C2 register-allocation trace

The pinned C2 backend was traced live during the DrawAsciiManager Color
pass, using the exact linked primary/support object set and locked c2.dll
hash. The current source keeps the record cursor as a natural pointer
induction variable (record++, stride 0x130) and saves/restores it through
a volatile local around the camera-switch calls. This variant preserves
the retail empty-queue branch and deferred VM base setup.

The current linked PDB contribution is 1,536 bytes versus the 1,636-byte
retail owner. Its prologue now agrees with retail on the manager parameter:
EBX holds the manager, the stack frame is 0x1c, the empty-record test occurs
before the VM base is formed, and EBP is established as manager+0x14 only
after a matching record is found. The record base is also manager+0x87c
with the correct 0x130 pointer stride. The remaining prologue mismatch is
the record cursor register: candidate EDX, retail ESI.

A live trace of this exact candidate recorded 43 GENSYM and 35
ChoosePhysReg events, plus 2 CLRBIT and 3 SBVAND calls. The C2 decisions were:

| C2 symbol | Priority | Chosen register |
| --- | ---: | --- |
| _manager$ | 79 | EBX |
| _record$ | 353 | EDX |
| _vm$67397 | 2,364 | EBP |
| _glyph$67423 | 360 | EAX |
| _spriteIndex$67426 | 216 / 168 | EAX |
| _character$67418 | 56 | ECX |
| _cameraMode$ | 24 | EDI |
| _row$67388 | 32 | EAX |

The record's ChoosePhysReg candidate set is {3, 4, 7, 8}; the pinned
register-descriptor table maps these to EDX, EBX, ESI and EDI. Thus ESI is
not excluded by the current candidate's register mask: C2 chooses EDX even
though ESI is also in the set. This narrows the remaining mismatch to the
allocator's relative register costs / live-range context, not a hard
register prohibition. Retail instead keeps the record cursor in ESI and
uses EAX for the character cursor; the candidate uses EDX and ECX.

The trace is candidate-side compiler evidence only. It does not establish
the retail compiler's internal priority values and grants no exactness
credit. The full manager owner remains non-exact; no bytes were padded,
cropped or patched.

An explicit cached sprite pointer and a SetSprite member form failed to close
the existing389-byte binder; it remains388/289. An out-of-line definition
marked inline was not emitted by VC9 and failed linking, so it was rejected.
Independent camera/renderer parameters, unlike global-only support, recover
the native101-byte overlay owner. The632-byte coordinate helper now has a complete cold exact proof, and the
1,112-byte44F880 submission body has complete source preserving its current
rounding mode through the verified CRT primitive. See
[VM submission](ANIMATION_VM_DRAW.md). This older ASCII family still uses
opaque renderer calls; no caller-wide replay is required merely because the
dependency acquired source.

The main drawing function remains non-exact.

## Character-cursor lifetime across camera changes (2026-12-06)

The retail body initializes its character cursor before the camera-switch
sequence: the record base is copied to a stack home before the renderer flush
and camera calls, then EAX reloads that home for the character tests and
increments. The current source initialized the cursor after those calls.
Moving the natural `character` pointer initialization above the camera switch
changes the pinned C2 allocation from ECX to EAX and reduces `_record$`
priority from353 to339, while `_manager$` remains EBX. This is the first
source-level change in this investigation that reproduces the retail
character-cursor register role.

A second control makes the character pointer, row counter and camera mode
volatile while retaining the pre-camera cursor initialization. C2 then has
no global register assignment for the character pointer, as expected for a
stack-backed cursor, and `_record$` priority falls further to287. However,
its candidate set remains EDX/EBX/ESI/EDI, EDX and ESI both have zero cost,
and C2 still selects EDX; `_manager$` remains EBX. Removing the volatile
`savedRecord` snapshot or making that snapshot non-volatile changes the
allocation in the wrong direction: record takes EBX and manager takes EDX.
The snapshot's lifetime therefore remains part of the current manager-register
constraint.

The next useful experiment is to separate the volatile row/record induction
home from a non-volatile current-record pointer that spans the camera calls,
then trace whether C2 can allocate that pointer to ESI while preserving the
manager in EBX. Do not repeat the already measured plain `register` hint,
loop-local pointer/reference, direct array indexing, or explicit do-while
controls; none produced the retail record register.


## Follow-up: flush private ABI and ESI record cursor

The retail DrawAsciiManager loop uses ESI as the record-base induction pointer:
its initial value is manager+0x87c and its row stride is0x130. The text is
inline at record offset0; ESI is therefore the record base, not a pointer to
the position subobject. The camera-switch path saves this base to a stack home
before reusing ESI for the renderer call, then restores the record base.

The renderer call is now independently verified. Retail 0x0044FD10 consumes
the renderer through implicit ESI (Ghidra reports `unaff_ESI`); the caller loads
g_RenderBatch into ESI and calls it without a stack argument. The current
linked FlushRenderBatch support body uses the same private ESI parameter, and
the linked DrawAsciiManager call site also loads the renderer into ESI. The
remaining record-register mismatch is therefore not caused by a missing
renderer owner or an ordinary stack-ABI wrapper.

A focused live VC9 C2 experiment separated a volatile record induction home
from a non-volatile current-record pointer spanning the camera calls, then
split the position aggregate copy into its three scalar fields. C2 still
assigned the record-base pointer to EDX, kept manager in EBX, and assigned a
position-subobject temporary to ESI. The record-base ChoosePhysReg candidate
set remains EDX/EBX/ESI/EDI; EDX and ESI have equal zero cost at the decision,
so the backend's candidate order selects EDX before ESI. This is concrete
allocator evidence, not a guess about register preference.

The next useful experiment is to identify a natural, high-priority live value
that occupies EDX before record-base allocation, using the live Spillcosts
trace. Do not repeat the rejected loop-local alias, direct-index, or explicit
do-while variants; do not use inline assembly, padding, or byte patching.
The full DrawAsciiManager owner remains non-exact.

## DrawAsciiManager C2 allocation follow-up (2026-12-06)

The current C2 traces narrow the manager/record register mismatch to the
allocator's candidate masks and live ranges, rather than a lack of source-level
`register` hints.

- With the ordinary record induction pointer, C2 can keep `manager` in EBX and
  chooses EDX for the record pointer. The record pointer's candidate list is
  `[EDX, EBX, ESI, EDI]`; the measured pre-choice costs make EBX expensive,
  while EDX and ESI are both zero-cost, so the allocator takes the first
  candidate, EDX.
- A loop-carried `CameraVector *position` whose value is the record's position
  field is restricted to `[ESI, EDI]` and naturally lands in ESI. When a
  separate record-base alias is introduced, that alias still lands in EDX.
  This confirms that a loop-carried, call-live pointer can produce the desired
  callee-saved register, but the pointer's value/use pattern must still be the
  record base to match retail.
- Splitting a volatile record induction home from a non-volatile
  `currentRecord` pointer does not solve the layout: C2 constrains
  `currentRecord` to EBX, which moves the manager argument to EDX (or to ESI
  when the manager is explicitly aliased as a register local).
- Adding a `const float *scale` alias also constrains that alias to EBX. With a
  register-local manager argument, the manager moves to ESI and the record
  remains EDX. Recasting the scale alias as a byte pointer does not change that
  allocation.

Do not repeat these variants as-is. The next useful step is to find a natural
source-level temporary that C2 assigns to EDX before the record pointer is
chosen, while leaving the manager argument eligible for EBX. The trace should
show the record pointer's EDX cost or candidate mask changing before treating
any new register layout as progress. Continue to verify the resulting linked
function against retail; none of these allocation experiments is yet exact.


A selected-sprite local pointer was tested across the glyph switch and reused
for UV binding and dimensions. The focused comparison did not improve the
committed DrawAsciiManager baseline, so this source variant was discarded and
preserved under `.analysis/th11-c2-trace/`.


### Inline text cursor and ESI reuse

The retail `AsciiStringRecord` is an inline-text record: `text` begins at offset `0x00`, the position vector is at `0x100`, scale at `0x110`, camera mode at `0x11c`, font style at `0x120`, outline state at `0x124`, mode at `0x128`, and the record stride is `0x130`. This matters because the target's ESI value is both the record base and the initial address of the character stream; the character cursor is copied to its own stack home and advanced independently.

The target loop keeps the record base in ESI, stores a copy of that base for the character cursor, and advances the record cursor by `0x130`. Around the camera switch it saves the record base to its stack home, reuses ESI for the LTCG-private `FlushRenderBatch` argument, then restores the record base. The `FlushRenderBatch` target uses the private ESI argument convention, so this is a genuine register-lifetime/ABI interaction rather than a simple preference for a callee-saved register.

The recent C2 experiments have not yet reproduced the target's `manager=EBX, record=ESI` allocation. In particular, using a separate position-subobject pointer has tended to leave the record pointer in EDX or force the manager into another register. A byte-pointer induction variable over the inline text base is now being tested because its value and stride correspond directly to the retail ESI cursor. Treat this as an experiment, not an exactness claim.


## DrawAsciiManager ChoosePhysReg tie-break and record-base follow-up (2026-12-06)

A fresh pinned-C2 trace of the focused `draw-ascii-overlay` build confirms the
current checkpoint (`c0104c4`) keeps the manager argument in EBX, but still
chooses EDX for the record-base pointer. The trace is tied to the current
`src/AsciiDrawing.cpp` source hash and the focused linked-unit receipt; no full
cold replay was run.

The allocator's decision is now independently explained from the pinned C2
machine code, rather than inferred from the `costs_before` array:

- Integer class 0's ordered register list is `[EAX, ECX, EDX, ESI, EDI, EBX,
  EBP]`, represented by register IDs `[1, 2, 3, 7, 8, 4, 6]`.
- `ChoosePhysReg` walks the class list at C2 RVA `0x36bb0`, checks each
  candidate against the symbol's conflict bitset, then reads its cost from
  `[0x51259730 + register_id * 4]`.
- At RVA `0x36c22` the candidate cost is compared with the current best. The
  `jge` at `0x36c29` skips the update when the new cost is greater than or equal
  to the best, so equal-cost candidates retain the first candidate in class
  order. This is the exact tie-break.
- For `_recordBase$67392`, the candidate set is `[3, 4, 7, 8]`, i.e.
  `[EDX, EBX, ESI, EDI]`. Its cost vector at the decision is
  `[0, 0, 0, 6900, 0, 0, 0, 0]` for IDs 1 through 8: EDX costs 0, EBX 6900,
  ESI 0, and EDI 0. EDX and ESI therefore tie, and EDX wins because it occurs
  first in the candidate list. ESI is not prohibited; EDX is not being chosen
  because it has a lower cost than ESI.

A useful positive control is a register pointer to the record's `unknown120`
field: C2 restricts that field pointer to `[ESI, EDI]` and selects ESI. However,
using the same pointer as a general record-base view broadens its candidate set
to `[EDX, EBX, ESI, EDI]`, after which the same EDX-first tie-break applies.
The field pointer's value is `recordBase + 0x120`, so it is not itself a valid
substitute for the retail record cursor.

Additional focused controls were measured and should not be repeated unchanged:

- A loop-carried `AsciiStringRecord *`, a loop-carried byte cursor, and a
  loop-carried `CameraVector *` whose value is the record base all still select
  EDX for the record pointer.
- Adding `register` to the per-row current-record pointer or directly to the
  record-base pointer does not change the candidate set or selection.
- Register aliases for the text pointer at offset zero, animation pointer,
  animation member slot, sprite base, and mode value either fold away or leave
  the record pointer in EDX.
- A `CameraVector *` initialized from the position subobject and adjusted back
  by `0x100` bytes does not preserve the ESI-only candidate mask when it becomes
  the sole record-base view; C2 again chooses EDX. Keeping a separate record-base
  alias instead makes that alias take EBX and moves the manager parameter to
  EDX. A register byte pointer to the first `text` member (offset zero) is
  coalesced with the record-base value rather than becoming an independent ESI
  global.
- Moving the character cursor before the camera switch and removing the local
  glyph copy changes priorities and temporary allocation, but does not occupy
  EDX before record-base selection.

The maintained checkpoint now has the desired manager/EBX assignment and a
receipt-verified natural C++ implementation. The record-base/ESI mismatch and
the remaining body-size/byte differences are still open; `DrawAsciiManager`
remains non-exact and receives no exactness credit. The next experiment must
produce a real, higher-priority global-register candidate that occupies EDX
before `_recordBase$67392` is chosen, or otherwise change its candidate mask
without disguising progress with assembly or padding.


## Follow-up: live C2 Spillcosts and record-reference regression (2026-12-06)

A focused live trace of the position-as-record-base candidate now records both
`Spillcosts` and the physical-register choice. The pinned C2 backend executes
nine `Spillcosts` calls and 112 cost-update operations for this function. At
the `_position$` `ChoosePhysReg` entry, the candidate set is `{EDX, EBX, ESI,
EDI}` and the global cost table is `[0, 0, 0, 6100, 0, 0, 0, 0]` in physical
register-id order. Thus EDX and ESI are both zero-cost, while EBX is expensive;
C2 chooses EDX because it is the first zero-cost candidate. This confirms the
remaining pointer mismatch is a real allocator tie, not an ESI prohibition.
The `Spillcosts` symbol accumulator totals (264 for `_position$`, -484 for
`_input$`) are recorded as diagnostic totals only; they are not themselves a
per-register cost vector. The `ChoosePhysReg` table is the direct evidence for
the tie.

Several natural-source controls were also traced against the same locked C2:

- A loop-local `AsciiStringRecord&` without the saved record-base pointer
  reverses the desired roles: `_record$` has only EBX as a candidate and is
  assigned EBX, while `_input$` moves to EDX. It is not a replacement for the
  saved pointer across the private renderer call.
- A register-local copy of the channel argument is optimized into the existing
  parameter use and does not create a separately allocated channel symbol. It
  lowers the record-base priority but leaves the record pointer in EDX.
- A color-field pointer/scalar alias is allocated to ESI, but that value is the
  address/value of the color field, not the record base. The record pointer
  remains EDX, so this does not reproduce the retail ESI induction cursor.

The no-saved-record reference experiment is preserved as
`.analysis/th11-c2-trace/AsciiDrawing.reference-no-savedrecord.cpp`; the active
source returns to the last committed, compilable pointer/snapshot candidate.
No full cold replay, inline assembly, byte patching, or padding was used. The
manager remains non-exact. The next experiment is a pointer-to-inline-text
array view, which keeps the record's actual base address while changing the
C++ type and loop-induction representation presented to C2.


## Follow-up: pointer representation and position-value controls (2026-12-06)

Further focused C2 controls tested the same record-base value using a pointer
to the inline `text[256]` array, direct position-field reads, and a local
`CameraVector` value. None changed the selected record register:

- The pointer-to-inline-text-array induction still gives `_recordBase$` the
  candidate set `{EDX, EBX, ESI, EDI}` and chooses EDX. Its pre-choice costs
  are EDX=0, EBX=6900, ESI=0, EDI=0. Changing the C++ pointer type while
  preserving the actual record-base address is therefore insufficient.
- Removing the separate position-pointer alias and reading the position
  aggregate directly raises `_recordBase$` priority from248 to280, but the
  candidate set and EDX/ESI tie remain unchanged; C2 still chooses EDX.
- Materializing a local `CameraVector` raises record-base priority to360, but
  C2 still chooses EDX. The three float components are separately allocated
  to EAX, ECX and ESI. Their candidate masks exclude EDX (the X component's
  set is `{EAX, ECX, EBP, ESI, EDI}`), so these position temporaries cannot
  occupy EDX to force the record cursor into ESI.
- Hoisting `fontStyle` into a local lowers record-base priority to224, but the
  record cursor remains EDX. The font-style local itself is call-live, has
  only ESI/EDI candidates, and takes ESI; retail instead reloads the style
  through ECX. This is a measurable regression, not a candidate to keep.

The mutable-record-pointer control and the no-saved-record reference control
both reverse the required allocation: the record pointer takes EBX and the
manager input takes EDX. Their source snapshots remain in `.analysis/` for
reproduction. The active source is restored to the last committed, compilable
pointer/snapshot version. All of these runs compiled and traced only the
DrawAsciiManager primary translation unit and its existing support objects;
no full cold replay was run. The function remains non-exact.

### 2026-12-06 follow-up: register-allocation controls and probe validity

Additional source-level controls were compiled and traced for `DrawAsciiManager`:

- A non-`const` `AsciiStringRecord *` does not change the C2 choice from EDX. `const` and non-`const` record references instead change the candidate set/order enough to move the record reference to EBX and the incoming manager pointer to EDX; neither resembles retail.
- A value-semantic `CameraVector` copy and a three-word copy do not produce the retail EDX/EAX/ECX position-copy path. The generated components use EAX/ECX/ESI while the record base remains EDX.
- A color-field pointer alias is restricted to ESI/EDI; it cannot occupy EDX ahead of the record base. A register character cursor likewise does not become the required EDX occupant.
- A non-LTCG `/O2` COFF control produced a 1532-byte `DrawAsciiManager` with manager/VM/record in EBP/ESI/EDI. That is substantially unlike retail and is not a viable replacement for the LTCG lane.

**Historical validation caveat (superseded 2026-12-07):** the earlier one-shot probe stopped after the first `Color` return, so it did not establish equivalence with a completed link. Its 1,493-byte PDB observation and EBP/ESI/EDI prologue belonged to that earlier candidate and must not be mixed with the current source. The 2026-12-07 final-link harness below continues through LINK exit, validates the PE/MAP/PDB, and ties the C2 allocation trace to the final PDB contribution.

The earlier source snapshots and traces remain under `.analysis/th11-c2-trace/`. The active source is now a new, measured `DrawAsciiManager` candidate; see the 2026-12-07 section below.


## DrawAsciiManager: original register evidence and C2 allocation

The original TH11 function at `0x00401670` has a distinct register layout that must be kept separate from the C2 probe's temporary allocations:

- `EBX` holds the `AsciiManagerObject *` parameter.
- `ESI` is the current `AsciiStringRecord`/byte-record base. The prologue computes it with `lea esi, [ebx + 0x87c]`; the outer loop advances it by `0x130`.
- `EBP` is a pointer to the embedded text VM (`lea ebp, [ebx + 0x14]`), not a frame pointer. The function uses ESP-relative locals and preserves EBP before using it as a general register.
- `ECX` carries the mode argument at the record-mode comparison.
- The character scan pointer is kept in an ESP-relative local, separate from the outer record pointer.

The pinned VC9 C2 trace for the current manager/VM/raw-record-pointer probe establishes `manager -> EBX` and `vm -> EBP`, but chooses the outer record cursor as `EDX`. At its `CHOOSE_ENTRY`, the cursor's allowed candidates include `EDX`, `EBX`, `ESI`, and `EDI`; the observed cost array gives `EDX=0`, `ESI=0`, and `EBX=5900`. C2 therefore takes the first equal-cost candidate (`EDX`). This is a measured tie-break, not evidence that ESI is unavailable.

A separate position-pointer alias can occupy ESI, but that only moves the wrong variable into the target register. Likewise, adding a redundant record-base alias can produce an ESI allocation while leaving the manager in EDX or EBX. Those variants do not match the oracle and are not accepted as source progress.

The `/Oy-` probe is not representative: the original function does not establish an EBP frame. Its EBP use is the embedded VM pointer. Continue with the unit's default `/O2 /Ob1 /Gy /MT /EHsc /GL` profile, and keep the focus on this function until the manager/VM/record/character roles match the oracle without assembly or padding.

## 2026-12-07: final-link C2 trace and outer-loop reconstruction

The active target remains `DrawAsciiManager` at `0x00401670`. Its native
ownership extent is 1,636 bytes (1,612 bytes of instructions plus the local
switch-table tail). The native register roles are manager EBX, record cursor
ESI, and VM base EBP. The native outer loop checks `stringCount <= 0` before
entering, then increments the row and record cursor at the bottom of the loop.

The final-link trace harness now continues past every `DrawAsciiManager`
`Color` return and allows LINK to exit normally. It removes stale PE/MAP/PDB
outputs before each run, validates the resulting entry, and reads the final
PDB-owned `DrawAsciiManager` contribution. This closes the earlier gap where
a debugger trace could be mistaken for evidence about a completed linked
image. The pinned C2 backend hash is
`215c21b66b7769e65fff3ca6a9af498c5a896695abdf69e2412f3c2cacd73c5b`.

The best current source checkpoint has SHA-256
`6cdb88e37ec9bb6917b6a05805c9c7d6dfb318c0c3e058f9b7e1074d11933219`.
Its final linked PDB contribution is 1,528 bytes (362 decoded instructions),
versus the 1,636-byte native owner. The C2 trace captured one `Color` pass and
the final PE, MAP, and PDB all validated. This is a useful candidate, not an
exactness claim.

The outer-loop rewrite from a pre-tested `for` into a positive-count guard
and `do/while` now matches the native entry guard and bottom-of-loop row and
record increments. Removing the inner-loop `register AnimationDocumentView *`
alias keeps the source access expressed through `manager->animation` rather
than a separate local register alias; the final instruction sequence still
requires exact comparison. The resulting candidate is
1,528 bytes. Its remaining major allocation mismatch is `_record$`: C2 gives
it candidates EDX/EBX/ESI/EDI, with EDX and ESI tied at zero cost and EBX at
9,400, then selects EDX by class order. The native record cursor is ESI.
The candidate also materializes `cameraMode` through EBP before the count
guard, while the native code stores it directly to its stack home and delays
saving EBP until the VM base is needed.

Controlled negative results retained for comparison:

- Replacing the `CameraVector` aggregate copy with three scalar float
  assignments emitted `FLD/FSTP`, unlike the native integer-register copy;
  that edit was reverted.
- Hoisting the volatile saved-record pointer outside the camera-change branch
  split the record live range into ECX and EDX and produced a 1,476-byte
  contribution; it did not reproduce native ESI allocation and was reverted.
- Adding `register` to the record pointer was byte-identical to the
  saved-record-hoist variant. Changing `cameraMode` between volatile and
  non-volatile initialization forms did not remove the early EBP use.

Next, test a volatile record-pointer local (pointer volatile, pointee const)
without a separate saved-record alias. Measure its C2 candidates, spill costs,
and final PDB code before deciding whether to keep it. Continue with this
single function until its complete native extent and code generation are
exact; do not run a repository-wide cold replay.

## 2026-12-07 follow-up: record-pointer allocation experiments

The 1,528-byte do/while candidate remains the active baseline. Additional
controlled variants were linked and then reverted:

- Making the record pointer itself volatile removed it from the global
  `ChoosePhysReg` candidate set and forced repeated stack reloads; the final
  PDB contribution grew to 1,556 bytes. This is not the native ESI live range.
- Removing `const` from the record pointee did not change the generated code:
  the final contribution remained 1,528 bytes and the record cursor remained
  EDX.
- Adding the `register` storage-class hint to the record pointer did not
  change the saved-record-hoist candidate. The compiler ignored the hint for
  this allocation decision.
- Hoisting `savedRecord` outside the camera-change branch created two split
  record symbols, allocated to ECX and EDX; it did not select ESI. That variant
  was reverted.
- Changing `cameraMode` alone between volatile/non-volatile initialization
  forms did not remove the early EBP temporary. The combined change that makes
  both `cameraMode` and `row` ordinary local `int`s does delay EBP saving into
  the non-empty path and moves the record-pointer stack home to the native
  offset. It still leaves the record cursor in EDX, and EBP is saved after the
  first `fld` rather than at the native loop-entry boundary.

The next compiler investigation should attribute each `REG_COST` node back to
its C2 symbol and capture `Spillcosts` in the completed final link. The key
question is which live ranges are absent from EDX/ESI at `_record$` allocation,
not whether another pointer qualifier can be guessed into place. Keep the
1,528-byte do/while candidate as the rollback point while doing that trace.


## 2026-12-07: outer-loop checkpoint and final-link-bound C2 trace

The maintained `DrawAsciiManager` source now expresses the outer record traversal
as an explicit non-empty guard and a `do`/`while` loop. The source-level
checkpoint is saved in `gpt-web: reconstruct DrawAsciiManager outer loop`, with
the follow-up mode-loop work saved in `gpt-web: reconstruct DrawAsciiManager
mode loop`. These are progress checkpoints, not an exactness claim.

The focused final-link lane now has a reusable trace entry point:

```sh
./scripts/repo-python scripts/trace-ascii-manager-c2.py \
  --source src/AsciiDrawing.cpp --tag current
```

The script compiles only the selected primary translation unit, reuses the
existing `draw-ascii-overlay` support objects, runs the pinned VC9 linker under
GDB, observes the live `c2.dll` `Color`, `GENSYM`, `ChoosePhysReg`, and register
cost updates, then allows the link to finish. It validates the final PE/MAP/PDB
entry and reads the complete `DrawAsciiManager` PDB contribution. It does not
run a full cold replay. The tag isolates build and trace outputs under
`build/probe-ltcg/AsciiManagerC2Trace-*` and `.analysis/th11-c2-trace/`.

The current checkpoint's final PDB contribution is 1,528 bytes (367 decoded
instructions), against the retail 1,636-byte ownership extent (1,612 bytes of
instruction body). The manager and VM assignments are already recovered:
`_input$` selects EBX and `_vm$` selects EBP. `_glyph$` selects EAX. The
remaining high-impact mismatch is `_record$`, which still selects EDX instead
of retail ESI.

The final-link C2 trace explains that decision directly. At `_record$`
`ChoosePhysReg`, the allowed integer candidates are EDX, EBX, ESI and EDI; the
cost table is zero for those candidates at the decision. The integer register
class visits EDX before ESI, so the equal-cost tie selects EDX. ESI is not
forbidden. The next source experiment must make EDX unavailable or more costly
before `_record$` is selected, without changing the manager/VM assignments or
misrepresenting a different pointer as the record base.

Several controls have been measured and should not be repeated unchanged:

- Removing the saved-record snapshot makes the record pointer call-live, but
  reverses the required layout: the record moves to EBX and the manager input
  moves to ECX. Keep the save/restore semantics while changing the candidate
  set.
- A nonvolatile row counter, `&manager->strings[0]`, a pointer-to-one-record
  array, a row-local record reference, a second `recordBase` alias, and a
  volatile record pointer do not recover ESI.
- Re-expressing the position copy with `memcpy` or three integer bit copies,
  and wrapping the copy in an inline `__fastcall` helper, does not recover the
  target layout. The position-copy register sequence changes, but `_record$`
  remains in EDX (or a separate alias is assigned elsewhere).
- Hoisting row metadata and changing `cameraMode` volatility/initialization
  does not change the `_record$` selection.
- The first font-style `switch` and the equivalent `if`/`else if` chain both
  lower to the same subtract/conditional-branch sequence under this VC9 build;
  source syntax alone is not a reason to change that region.

Keep `DrawAsciiManager` as the active focus. Exactness still requires a complete
final-linked comparison against retail; neither the current size nor the
intermediate allocator trace earns exactness credit.


## 2026-12-07 follow-up: local counter semantics and native stack setup

The maintained `DrawAsciiManager` now uses ordinary local `int` variables for
`cameraMode` and `row` instead of `volatile int`. Both values are function-local,
are not address-taken, and have no observable volatile side effects. The
focused final-link C2 run confirms that this is a semantics-preserving source
change with a measurable code-generation effect:

- The linked `DrawAsciiManager` contribution is 1,528 bytes / 366 decoded
  instructions; the final PE, MAP and PDB all validate.
- EBP is no longer saved in the function-entry prologue. Its save is delayed
  until the non-empty record path, matching the retail split-prologue shape.
- The record-pointer stack home moves from `[esp+0x18]` to `[esp+0x14]` after
  the delayed EBP save, matching the retail local layout. `cameraMode` and `row`
  are initialized with direct immediate stores.
- `_input$` remains EBX and `_vm$` remains EBP. `_record$` still selects EDX;
  its candidates are EDX/EBX/ESI/EDI, with EDX, ESI and EDI tied at zero cost
  and EBX at 9,600. The allocator still selects EDX by integer-class order.

This is a real stack/prologue recovery, not an exact function. Retail saves EBP
before the first loop-body `fld`, whereas the current candidate saves it after
that `fld`; retail also uses ESI for the outer record cursor. The next experiment
therefore remains focused on the source live range that occupies EDX before
`_record$` allocation, while preserving the recovered manager/VM roles and
plain local counter semantics.


## 2026-12-07: recover the ESI record cursor in DrawAsciiManager

The maintained `DrawAsciiManager` now carries a byte cursor for the per-record
position fields alongside the typed `AsciiStringRecord` cursor. It starts at
`manager->strings[0].position` and advances by `sizeof(AsciiStringRecord)` in
the `do`/`while` condition. The byte pointer is used only for the position and
scale fields; the typed record pointer remains responsible for mode, style,
color, and text fields. Byte-pointer arithmetic keeps the stride operation
within the record-array object representation.

This is a measured C2 allocation change, not a register-name guess. The focused
final-link trace now shows:

- `_input$` -> EBX (manager)
- `_vm$` -> EBP
- `_glyph$` -> EAX
- `_positionCursor$` -> EDX
- `_record$` -> ESI

At `_record$` allocation, EDX is no longer a candidate because the independent
position cursor owns it. The remaining candidates are ESI and EDI, and the VC9
class order selects ESI. The same source produces a 1,508-byte PDB contribution
(370 decoded instructions), down from 1,528 bytes for the previous maintained
source. The focused final-link trace is saved as
`DrawAsciiManager-maintained-esi-cursor-final-link-regcost.jsonl` with its
matching disassembly in `.analysis/th11-c2-trace/`.

This is a source checkpoint, not exactness. Retail owns 1,636 bytes (1,612
instruction bytes); this candidate still has a 0x20-byte stack frame rather
than retail's 0x1c frame, and its EDX position cursor is still used as an
address base where retail loads the position words directly from ESI. Continue
from this checkpoint by reducing that cursor's stack lifetime without giving
EDX back to `_record$`. Do not run the full cold replay for these focused
compiler experiments.

## 2026-12-07 follow-up: final-link Spillcosts and position-pointer lifetime

A focused final-link `Spillcosts` trace was captured for the maintained
`1523ffb` source and for the no-position-cursor control. Both traces are tied
to the pinned C2 hash, the completed VC9 link, and the final PDB contribution;
neither uses a full cold replay.

The maintained source has a 1,508-byte contribution and selects
`_positionCursor$ -> EDX`, `_record$ -> ESI`, `_input$ -> EBX`, and
`_vm$ -> EBP`. At the record allocation, its candidate set is only `{ESI,
EDI}` because the loop-carried position cursor already owns EDX. The source
therefore reproduces the retail record register, but it also keeps a distinct
position cursor alive through the camera-switch calls. The linked prologue
stores that cursor in an additional stack home and uses a `0x20`-byte frame;
retail has no such cursor and uses a `0x1c`-byte frame.

The no-position-cursor control confirms the allocator dependency. Removing
the independent loop-carried pointer restores EDX to `_record$`'s candidate
set and C2 chooses EDX. A loop-local `const float *position =
record->position` does not create a distinct global C2 symbol: the optimizer
folds its uses into the record-base pointer, leaving `_record$` in EDX. A
copy-only `const float *` control behaves the same. Both controls produce a
`0x1c` frame and a 1,528-byte contribution, but neither reproduces the ESI
record cursor.

The first `Spillcosts` mask reduction on the maintained source is the
independent position cursor's register-class interaction: the cursor's
candidate set is `{EDX, ESI, EDI}` and C2 selects EDX; the record base is then
restricted to `{ESI, EDI}`. This is not an unexplained equal-cost tie. In the
no-cursor control, the record base again has `{EDX, EBX, ESI, EDI}` and the
measured cost/tie-break chooses EDX. The target's EDX use is a short-lived
position-word scratch after the record cursor is already established, not a
second row cursor.

The next experiment is a distinct, call-dead per-record position view (or
integer component temporary) that occupies EDX during C2 allocation but does
not need a second loop-carried stack home. It must remain a real value used by
the position/scale copy, not an unused register hint or artificial padding.
The early character-cursor source already produces the target `0x1c` frame;
combine that lifetime with the new position temporary and inspect both the
C2 mask reductions and final linked instructions. `DrawAsciiManager` remains
non-exact.

## 2026-12-07 follow-up: non-call-live position induction value

A new focused final-link experiment replaces the long-lived `positionCursor`
with a position pointer that is re-established from the next record *after*
the camera/glyph path:

- `position` is used only for the current record's pre-camera filter, vector
  copy, scale, and font advance setup.
- The glyph loop after the camera calls reads the record fields directly.
- The loop tail increments `record` and then assigns `position =
  record->position` for the next iteration.

This is a substantive lifetime improvement. The final linked function returns
to the retail `sub esp, 0x1c` frame and keeps the manager base in EBX, while
retaining a distinct position-base pointer. C2 assigns the position pointer to
ECX and the record cursor to EDX; the linked filter correspondingly loads the
mode argument into EAX and compares it against `[ECX+0x28]`. The target instead
uses ECX for the mode value, ESI for the record cursor, and EDX for field
loads. Thus the stack/frame problem is solved, but the register assignment is
not yet exact.

The key difference from the failed persistent-cursor experiment is that the
old position value dies before the camera calls; the next position is
recomputed from the already-advanced record afterward. The C2 dump shows a
real `_position$` live range (priority 258) and a separate `_record$` live
range (priority 143). `_position$` currently wins ECX; `_record$` then takes
EDX. This provides a direct next test: vary only the filter expression's
operand order / parameter value lifetime to see whether C2 can put the mode
operand in ECX and the position pointer in EDX, which would remove EDX from
the record candidate set and naturally move the record cursor to ESI.

The candidate has not been promoted to maintained source. It is not exact:
final-link contribution is 1,492 bytes versus the target 1,484-byte function
size reported by the target trace, and the loop body/register sequence still
differs. The focused trace is tied to the pinned C2 hash and final PDB; no
full cold replay was run.

## 2026-12-07 follow-up: indexed records and the ESI allocation

A new focused final-link candidate expresses the outer traversal as a row-indexed
`for` loop and obtains the current record from `manager->strings[row]`. The row
is a normal signed counter; the per-row record view is local to the iteration.
A separate position byte cursor is initialized from the first record and
re-derived from the current indexed record in the loop increment expression.
Its position/scale reads occur before the camera-switch path; glyph-loop reads
use the current record view. This avoids carrying the previous position
pointer value through the camera calls.

The pinned VC9 C2 trace now recovers the two principal target assignments
without using the old long-lived position cursor:

- `_input$` (manager) -> EBX
- `_vm$` -> EBP
- `_record$` -> ESI
- `_positionCursor$` -> ECX
- `_cameraMode$` -> EDI
- `_character$` -> EAX

The `Spillcosts` trace explains why `_record$` selects ESI: before its
`ChoosePhysReg` event, EDX has already been consumed by a C2-generated
field-base temporary. Its address is manager+`0x99c`, i.e. record+`0x120`; the
mode field is read at `+8` from that base, and the camera selector is at its
base. `_record$` is consequently restricted to `{ESI, EDI}` and C2 selects
ESI. This is not a guessed register preference or an equal-cost tie.

This candidate is still not exact. Its linked frame is `0x20` rather than the
retail `0x1c`, the mode argument is not in the retail ECX role, and the EDX
field-base temporary is not present in the retail instruction sequence. A
non-const record pointer produced the same layout. Top-level-const pointer and
reference controls reduced the frame to `0x1c`, but collapsed the record base
to EAX and retained field-base temporaries, so they are not replacements.

The next step is to remove the synthetic `record+0x120` base while retaining a
real EDX value that corresponds to the target's short-lived position-word
copy. Test scalar/object-representation copies and field-access ordering under
the same final-link `Spillcosts` trace; do not treat this intermediate ESI
assignment as exactness. All experiments remain isolated under
`.analysis/th11-c2-trace/`; the maintained source is not replaced by a worse
candidate.

## 2026-12-07 follow-up: record/position split and the remaining frame slot

The strongest natural-C++ allocator result so far comes from deriving the
per-row position view from `manager->strings[row].position` while keeping
`record` as the incrementing record cursor, and keeping the position view live
through the camera/glyph path. With a normal row counter, the final-link C2
trace assigns:

- manager (`input`) -> EBX
- record cursor -> ESI
- position view -> EDX
- mode argument -> ECX

This is the first candidate in this exploration to recover all four desired
register roles together. `register` on the position pointer preserves this
assignment. `__restrict` also preserves it and reduces the linked function's
size to 1,484 bytes, but it does not fix the stack frame: the prologue still
allocates `0x20` bytes rather than the retail `0x1c`.

The final disassembly explains the remaining four bytes. C2 materializes the
position view in EDX and stores it in a stack slot (`[esp+0x20]`) so it survives
the camera-switch calls. The record cursor is separately saved/restored around
those calls. The retail code instead saves only the record cursor; it does not
carry a second position pointer through the call boundary. A short-lived
position expression that dies before the camera calls returns the frame to
`0x1c`, but C2 folds it into the record base and assigns the record cursor to
EDX, moving the mode argument out of the desired role. Thus the remaining
problem is specifically a C2 live-range split / stack-slot reuse problem,
not a lack of a source shape that can produce ESI/EDX/ECX.

Further controls were negative but informative:

- Marking only the function parameter `register` does not change the chosen
  registers.
- A local register/volatile copy of the mode does not promote it ahead of the
  position view; C2 continues to load it into EAX when ECX is occupied.
- Removing the row counter in favor of an end pointer makes the end pointer
  occupy ECX, so the mode moves to EAX. That loop shape is not a solution.
- Recomputing the same position expression after the camera calls is hoisted
  or merged by C2 unless the two paths become distinct; forcing volatile
  reads instead changes the register assignment and/or increases the frame.

The best candidate remains experimental only. No maintained source was
replaced. Next focus: retain the position view in EDX for the pre-camera field
copy, but split/recompute its value at the camera branch so no position value
is live across the calls; preserve the record cursor in ESI and leave ECX
available for the mode load. Continue to use the pinned final-link `Spillcosts`
trace and inspect the exact `ChoosePhysReg` candidate/cost set for each
variant. No full cold replay was run.

## Corrected Ghidra text-cursor lifetime (2026-12-07)

The earlier note that placed the text cursor before the camera-mode branch was
incorrect. The retail Ghidra decompilation at `0x00401670` shows the order
explicitly: the current record supplies position/scale and camera-mode data;
the camera-switch branch runs; only after that branch does the function assign
`text = (byte *)record` and enter the glyph loop.

The disassembly is consistent with this control flow. The record cursor is
saved across the camera calls and restored to ESI; the text cursor home is
populated from the restored record after the camera branch. It is not an
independent pre-camera cursor that must survive the calls.

The active `row-position-byte-after-filter` source preserves this ordering and
retains the target register roles (manager EBX, record ESI, position EDX, mode
ECX), though its position pointer remains live through the glyph path and the
frame is still `0x20`. The `pre-camera-only` experiment that moved text-cursor
initialization ahead of the camera branch is rejected: C2 changes the register
allocation to record EDX, position ECX, and mode EAX. Future source experiments
must follow the Ghidra-proven post-camera text-cursor initialization order.

## Direct record fields and C2's EDX/ESI tie (2026-12-07)

A further natural-source reduction removes the independent position cursor and
reads position/scale directly from `record`. The pinned final-link trace for
`DrawAsciiManager-direct-record-fields-camera-1.cpp` produces a `0x1c` frame,
keeps the manager in EBX, and keeps the mode argument in ECX. This removes the
four-byte position-view spill from the earlier ESI/EDX/ECX candidate. It is
still not exact: C2 assigns the record cursor to EDX, whereas retail keeps that
loop-carried cursor in ESI. The linked function is 1,528 bytes; size alone is
not an extent or codegen exactness claim.

The allocator trace is useful here: the record's `ChoosePhysReg` candidate set
contains EDX, EBX, ESI and EDI, and C2 chooses EDX. Changing the record pointer
from `const` to non-const, adding `register` to it, and marking the row counter
volatile do not change that decision. Reordering the scale assignments also
does not change the record register. Thus the remaining EDX/ESI mismatch is not
caused by the record's cv-qualification or an explicit `register` hint.

A separate control recovers ESI for the record by deriving the position cursor
as `manager->strings[row].position` while keeping a separate incrementing
record cursor. However, that shape emits `imul row, 0x130` and an indexed
address calculation before loading position. Retail instead reads the fields
straight from `[esi+0x100]` / `[esi+0x110]` and advances the record cursor by
`0x130` at the loop tail. Do not keep the indexed form as a candidate merely
because its register name matches.

Scale-field ordering is another confirmed codegen lever: assigning scale Y
before scale X makes C2 load `record->scale[1]` before `record->scale[0]`, as
retail does. Introducing a named saved-scale-Y local adds a stack spill and
moves the VM scale-Y store after the scale-X store, but its current home is
`[esp+0x1c]`, not retail's `[esp+0x18]`; it is not yet the target sequence.

Next experiment: retain the `0x1c` direct-field frame and make EDX unavailable
only during the record cursor's live range, without adding a second row-index
address calculation or a new stack home. Compare the full C2 `ChoosePhysReg`
live/cost records and the final-link instruction sequence after each small
source change. No maintained source was replaced and no full cold replay was
run.

## Reconstructing the retail record/character cursor handoff (2026-12-07)

The retail final-link disassembly gives a more precise lifetime contract than
our earlier source-only models. At loop entry ESI is the current record cursor
and is saved in a stack home. The record's text pointer is separately saved
before the camera branch. The camera-switch calls may clobber ESI; immediately
afterward the saved record cursor is restored to ESI while the text cursor is
loaded from its own home. At the loop tail ESI advances by `0x130`, and the
updated record cursor is saved back. The `0x1c` frame also holds the camera-mode
state, row counter, advance, and line-height values; there is no extra
row-derived position-pointer home.

This explains the current candidate trade-off:

- The direct-field candidate with the retail-sized `0x1c` frame keeps the
  manager in EBX and the mode argument in ECX, but C2 chooses EDX for the
  record cursor. A separate volatile saved-record copy does not change that
  allocation.
- The row-derived cursor candidate with a normal row counter gets the desired
  manager=EBX / record=ESI assignment and the natural `add esi, 0x130` loop
  advance. However, it allocates `0x20` bytes, keeps the row-derived position
  pointer in a stack home, and moves the mode load to EDX because ECX is
  occupied by that pointer.
- Making the row counter volatile reduces the frame to `0x1c` and preserves
  manager=EBX / record=ESI, but C2 lowers the row access to `imul row, 0x130`.
  That indexed calculation is not present in retail and is not an acceptable
  reconstruction.
- Separating the position pointer from the character cursor, or ending the
  position pointer's lifetime before the camera calls, returns the direct-field
  allocation to record=EDX. Merely declaring the character cursor before the
  branch does not recover ESI.

The next source-level target is therefore the retail's *single record cursor
home plus separate text-cursor home*: keep the record pointer in ESI through
field reads, save it across camera calls, and initialize the text cursor before
those calls, without materializing a second row-derived position pointer or
introducing an indexed multiply. Continue comparing the C2 `ChoosePhysReg`
sets and final-link instructions; do not accept a candidate on frame size or
register names alone. These experiments remain under `.analysis/`; maintained
`src/AsciiDrawing.cpp` is unchanged and no full cold replay was run.

## 2026-12-07: fresh DrawAsciiManager cursor-allocation controls

A fresh final-link trace was run against the maintained `src/AsciiDrawing.cpp` at HEAD `fc1da8ab1708fa708e4b997fb4d4f2867a98d98e`. The source SHA-256 is `20153cbc26f3f14f995777c7308dac8af3b3896fe7a6a9a534ebe15d3c0ac706`; the pinned VC9 C2 SHA-256 is `215c21b66b7769e65fff3ca6a9af498c5a896695abdf69e2412f3c2cacd73c5b`. The maintained source links a 1508-byte `DrawAsciiManager` contribution with a `0x20` frame. Its principal roles are manager `EBX`, record cursor `ESI`, position view `EDX`, and filter argument `ECX`. This is not exact: the position view is an additional stack-held cursor and the frame is four bytes larger than retail.

The retail Ghidra disassembly independently confirms a 1612-byte instruction body plus a 24-byte jump-table extent (1636 bytes total). The record cursor is `ESI`; the character cursor has its own stack home and is loaded for the glyph loop after the camera transition. The record cursor is restored after the camera calls. These are separate lifetimes, not one pointer reused for both position data and text.

A byte-pointer record/text candidate with a volatile saved-record home and a separate text cursor links at 1528 bytes and uses a `0x1c` frame, but C2 assigns the record cursor to `EDX`, not retail `ESI`. Its record symbol has priority 285 and an equal zero-cost choice between `EDX` and `ESI`; C2 takes the first candidate, `EDX`. Reversing the filter comparison operands did not change this allocation.

The row-derived position-view control provides the complementary result. In that trace, C2 assigns temporary `tv1234` (priority 138) to `EDX`, then restricts the record symbol to `[ESI, EDI]` and chooses `ESI`. However, the row-derived view remains live into the glyph path and occupies an additional stack home, producing a `0x20` frame. Making that view dead before the camera transition removes the `EDX` temporary from the global allocation trace; C2 then gives `EDX` back to the record cursor. Marking the pointer `register` does not change that result.

A volatile-row variant with a single cursor can reach a `0x1c` frame and keep the record in `ESI`, but it reuses the cursor for position and text and lowers the row lookup to `imul row, 0x130`; the mode argument also moves to `EDX` while the position view uses `ECX`. The separate-text-cursor volatile-row control retains the desired manager/record/mode/position register roles, but still has the extra position-pointer stack home and a `0x20` frame. These are useful negative controls, not candidates for promotion.

The remaining compiler problem is now narrow: reproduce the retail's short-lived `EDX` pressure during the initial position copy while keeping the record and text cursors independent, without carrying a row-derived position pointer through calls or adding a stack slot. Do not promote any of these experiments to `src/AsciiDrawing.cpp` until the per-function linked bytes and canonical replay agree.

## 2026-12-07: short-lived row-position and scalar-copy controls

Further focused VC9 C2 final-link controls tested whether a position view could
occupy EDX only during the pre-camera field copy, while the record/text cursors
remain separate.

- A volatile row counter removes the loop-carried position pointer home and
  returns the frame to `0x1c`, but C2 computes `row * 0x130` with `imul`, puts
  the row-derived position pointer in ECX, moves the mode argument to EAX, and
  leaves the record cursor in EDX. The linked contribution is 1,512 bytes.
- Moving the row-derived position calculation before the filter comparison
  does not fix the allocation: the mode is still loaded into EAX and the
  position pointer is formed in ECX. A register local copy of the mode, both
  before the pointer calculation and immediately after it, does not reserve
  ECX; the final instructions remain `imul`/`lea` into ECX followed by the
  record-vs-mode compare using EAX.
- Replacing the byte position cursor with a separate `AsciiStringRecord *`
  view leaves the position base in ECX and record in EDX. With a volatile row
  and an in-loop mode copy, the linked contribution grows to 1,548 bytes while
  preserving the same register roles and indexed multiply.
- Replacing the position pointer with three row-derived scalar locals produces
  a 1,540-byte contribution and a `0x20` frame. C2 spills several scalar
  position values into stack homes rather than reproducing the retail EDX/EAX/
  ECX load-and-store sequence.
- A volatile position-pointer local also grows the contribution (1,556 bytes)
  and keeps the extra `0x20` frame. A by-value `CameraVector` local changes the
  x/y/z temporaries to EAX/ESI/EDI but retains a position base in ECX, record
  in EDX, and the `0x20` frame (1,516 bytes).
- The scale-Y-before-flags control still reproduces the order of the first
  floating-point loads, but C2 stores the temporary at `[esp+0x1c]` rather
  than retail `[esp+0x18]`; record remains EDX. It is not an exact stack-slot
  match.

These controls narrow the remaining problem. The normal-row indexed view
wins EDX early enough to move record to ESI, but its value becomes a loop-carried
stack home. The volatile-row view kills that induction but is assigned ECX,
which displaces the mode argument to EAX. Scalar and aggregate copies have not
yet created a C2 local with the needed EDX interference and a call-dead lifetime.
The next experiment should target that exact allocation/lifetime pair, not add
more pointer aliases or force a register with inline assembly. All candidates
remain isolated under `.analysis/th11-c2-trace/`; `src/AsciiDrawing.cpp` is
unchanged, and no full cold replay was run.

## 2026-12-07: volatile record cursor breakthrough

A new source-level shape removes the separate `savedCursor` copy and makes the record cursor itself a volatile pointer, while keeping the text cursor independent. With the text cursor typed as `const char *`, the pinned VC9 final-link trace produces a 1504-byte contribution and a `0x1c` frame. The manager remains in `EBX`, the record cursor is in `ESI`, the VM pointer is in `EBP`, and camera mode is in `EDI`. This recovers the retail record-register and frame combination without ASM, padding, or a second record-pointer local.

The filter argument is still loaded into `EAX`, whereas retail uses `ECX`; the position-word temporary order also remains under investigation. Reversing the filter operands, using a register local copy, making the mode parameter volatile, and changing its type to `unsigned int` did not move the argument out of `EAX`. Changing only the text cursor from `unsigned char *` to `char *` reduced the contribution from 1516 to 1504 bytes; changing the record cursor's character signedness did not further change the result.

This candidate was promoted to `src/AsciiDrawing.cpp` and a focused `draw-ascii-overlay` comparison was invoked. Its receipt/verdict still must be inspected; this checkpoint does not claim exactness. Next, resolve the mode/position register order from C2's final-link trace, then inspect the focused comparison and iterate only on `DrawAsciiManager`.

## 2026-12-07: restore the ESI/EDX/ECX allocation baseline

The `gpt-web: use separate volatile record and text cursors` checkpoint was
replayed with the pinned final-link C2 trace before further edits. It produces
a 1,540-byte contribution and a `0x1c` frame, but the record cursor is
stack-homed and the mode argument moves to EAX. This is not the retail register
allocation, so it is not the active reconstruction baseline.

The maintained source has been returned to the earlier row-position candidate
that yields the target's four key roles together:

- manager -> EBX
- record cursor -> ESI
- row-derived position cursor -> EDX
- mode argument -> ECX

Its final-link contribution is 1,508 bytes and its frame is `0x20`, four bytes
larger than retail. The position cursor remains live through the camera and
glyph path; C2 gives it an EDX register and consequently moves the record
cursor to ESI. The additional stack home is the remaining visible mismatch.

A critical correction from the latest lifetime controls: the
`row-position-byte-pre-camera-only` and inner-scope variants do **not** retain
this allocation. Once positionCursor is made call-dead, C2 puts the position
base in ECX, the record cursor in EDX, and the mode argument in EAX. The
volatile-row and register-hint controls show the same trade-off. Register
float locals and a by-value `CameraVector` copy spill to stack and do not
recreate the retail EDX/EAX/ECX coordinate-copy sequence.

The active source is therefore deliberately back on the best register-role
baseline, not the smaller-frame but worse-register volatile-cursor checkpoint.
No candidate is exact. Next target: replace the long-lived position pointer
with a call-dead scalar temporary that still occupies EDX at the record
cursor's `ChoosePhysReg` decision, allowing the `0x20` frame to collapse to
`0x1c` without moving mode out of ECX. Continue with focused C2 final-link
traces; no full cold replay.

## 2026-12-07: correct the active register baseline after the call-dead test

The active maintained source was corrected after comparing the final C2 traces.
The call-dead `row-position-byte-pre-camera-only` variant does not preserve the
ESI/EDX/ECX assignment: it moves the position base to ECX, record to EDX, and
mode to EAX. The same loss occurs with a block scope, const pointer, for-loop
form, register hints on row/position, and a register mode parameter. A
register `CameraVector` value and register scalar position locals also fail to
reserve EDX; C2 instead uses an ECX position base and spills or uses EAX/ESI/EDI
for the copied values.

The maintained source is now on the earlier `row-position-byte-after-filter`
shape, which retains the position cursor through the glyph loop. Its fresh
final-link trace is 1,508 bytes with a `0x20` frame and the desired roles:
manager EBX, record ESI, position EDX, mode ECX. This is the best register
allocation baseline, but it is not exact: the position pointer is live across
the camera calls and requires the extra four-byte stack frame. The previous
volatile-cursor source checkpoint was also rejected (1,540 bytes, `0x1c`
frame, record stack-home, mode EAX); its commit remains in history as a tested
negative control.

The remaining target is now narrowly defined: preserve EDX interference at
`_record$` allocation without carrying a second pointer through the calls.
The next source experiment must create a short-lived, C2-visible scalar live
range in EDX; merely shortening the position pointer or replacing it with a
by-value vector loses the desired register roles. No full cold replay was run.

## 2026-12-07 continued: target-bound C2 lifetime controls

A fresh run against the maintained `src/AsciiDrawing.cpp` at HEAD
`d3b984583b8aaec6ae5355e6833e1e242bdc662f` records source SHA-256
`343f51f774a7b86315c7f9167ce6a3ab1dfdfe14a8cf0365dc6eb3bcb43ecb13` and
pinned VC9 C2 SHA-256
`215c21b66b7769e65fff3ca6a9af498c5a896695abdf69e2412f3c2cacd73c5b`.
The maintained source still links a 1,508-byte contribution with a `0x20`
frame. Its roles are manager `EBX`, record `ESI`, row-derived position view
`EDX`, and filter argument `ECX`.

The original Ghidra disassembly at `0x00401670` is the authority for the
register/lifetime comparison: `EBX` is the manager, `ESI` is the record cursor
initialized from manager+`0x87c`, `ECX` carries the mode at the record filter,
and `EBP` is the VM base. `EDX` is not a persistent position pointer. It is
reused for short-lived word transfers during the initial three-component
position copy. The record cursor is saved/restored around the camera calls;
the character cursor has its own stack home and is established for the glyph
loop after the camera transition.

Additional isolated C2 controls sharpen the allocator/lifetime distinction:

- A row-derived position pointer used only before the camera transition is
  assigned `ECX`; mode moves to `EAX`, record moves to `EDX`, and the frame
  remains `0x20`. Moving its initialization before the filter and introducing
  a `register int` mode copy do not change that allocation.
- A pointer derived directly from `record->position` is likewise assigned
  `ECX` while record takes `EDX`. A short-lived camera-mode scalar does not
  reserve `EDX` for the record/position path.
- Replacing the persistent position cursor with three direct scalar component
  assignments changes the first coordinate transfer to x87 `FLD`/`FSTP`
  instructions, leaves record in `EDX`, and reduces the frame to `0x18`. This
  is not the retail integer `MOV` sequence and is rejected.
- A row-indexed scale view in the glyph loop is hoisted into a loop-carried
  `ESI` pointer and stored in a stack home. Making the row volatile removes
  that hoisted pointer but leaves record in `EDX`; it does not recover the
  retail roles.
- A reference-to-record loop shape links at 1,484 bytes with a `0x1c` frame,
  but changes the manager to `ECX`, retains record in `EDX`, and introduces a
  different base pointer in `EBX`. It is a negative control, not a candidate.

The important allocator conclusion is that the persistent row-derived view
wins `EDX` early enough to force `_record$` into `ESI`; when that view is
call-dead, C2 gives `EDX` back to `_record$`. A plain scalar copy currently
fails to become the required early global-register candidate and also changes
the coordinate-copy instruction class. The next experiment must trace the
actual `Spillcosts`/conflict inputs for the DrawAsciiManager symbols and find a
natural short-lived integer temporary that is selected before `_record$`,
without turning the position view into a loop-carried pointer. No experimental
source was promoted, no canonical replay acceptance is claimed, and no full
cold replay was run.


## 2026-12-07 continued: split scale view and end-pointer checkpoint

The maintained `DrawAsciiManager` source is now a natural C++ end-pointer loop
with a typed `AsciiStringScaleView` beginning at each record's `scale` field.
It advances that view by `sizeof(AsciiStringRecord)` alongside the record
cursor, and obtains the initial `CameraVector` by viewing the 16 bytes before
the scale pair. The view supplies scale, font-style, and camera-mode fields
before the camera transition; glyph-loop reads continue through the record
view. This is a source-level layout view, not inline assembly or padding.

The focused final-link C2 trace for this source reports a 1,512-byte
`DrawAsciiManager` contribution and a `0x1c` frame. Core assignments are
manager `EBX`, record `ESI`, mode `ECX`, and VM `EBP`; the scale-view cursor is
held in `EDX` and has a stack home for the outer loop. The retail extent is
1,636 bytes (1,612-byte body plus 24-byte jump-table extent), and retail uses
`EDX` for short-lived position-word transfers rather than a persistent scale
view. Thus this is a meaningful frame/register checkpoint, not an exact body.

The focused C2 `Spillcosts` trace clarifies the earlier allocation crossover.
On the maintained pre-change source, `Color` called `Spillcosts` 11 times (2
class-1 and 9 class-0 calls): the position-view temporary `tv1234` finished at
priority 138 and `_record$` at 55, so the temporary took `EDX` first and record
took `ESI`. In the call-dead pointer control, `_record$` finished at 123 while
`tv1244` finished at 102; record therefore took `EDX` first and the pointer
was assigned `ECX`. This proves the failure is not merely a tie-break: the
short-lived view must outrank the record live range, and its candidate order
must leave `EDX` available.

The new split-view/end-pointer source compiles with the target's manager,
record, mode, and VM registers and restores the `0x1c` frame, but the
persistent `EDX` view and 124-byte contribution-size gap remain. The current
source SHA-256 is `7484a84130b82487d87d1216145cdea74a83b6273685ab0577716fe89a86676b` (checkpoint base HEAD `40aef9bdbac15587b7e6de57b3dfbed265d2d87f`). No canonical replay
acceptance is claimed; only the focused C2 final-link/allocator trace was run.
Next: replace the persistent scale-view cursor with a naturally generated
short-lived transfer while preserving the proven EBX/ESI/ECX/EBP assignments,
then compare the complete instruction stream against `0x00401670`.

## 2026-12-07 continued: restore the typed position source and relink

The previous `AsciiStringScaleView` checkpoint retained one stale
`positionCursor` expression after removing that local. The maintained function
now sources its three-component camera position from `record->position`, which
is the actual `AsciiStringRecord` field at `+0x100`; this restores a valid,
natural C++ expression and avoids reintroducing a second cursor.

A fresh focused final-link trace against `src/AsciiDrawing.cpp` (source SHA-256
`61763e8832a17885aa88003f7b15bc343e585091f372cc8a83336491c638a208`) completed
with the pinned C2 backend. The PDB-owned contribution is 1,516 bytes and the
prologue frame is `0x1c`. The allocator assigns manager EBX, record ESI, the
scale/style view EDX, mode ECX, and VM EBP. This restores the native manager,
record, mode, and VM roles and the native frame size, but it is not exact: the
scale/style view remains a separate EDX pointer, while retail obtains the
position words from the ESI record base and uses EDX only for short-lived
transfers. The focused trace is compiler evidence, not an accepted canonical
replay receipt. Continue on `DrawAsciiManager` only; no full cold replay was
run.


## 2026-12-07 continued: inline mode predicate restores the retail row loop

The maintained source now uses a small ordinary C++ inline predicate:
`inline bool AsciiRecordMatchesMode(int mode, const AsciiStringRecord *record)`.
The helper is called with the mode first and record second, then inlined by
the pinned VC9 LTCG link; the final PDB contains 1 separate
`AsciiRecordMatchesMode` function contribution(s). The body itself remains a
plain row-count `do/while` with `++row`, `++record`, and the native record
stride. No assembly, padding, or binary patching is used.

The focused maintained-source C2 link reports a 1532-byte
`DrawAsciiManager` contribution (retail extent 1,636 bytes, including its
24-byte jump-table extent). The prologue retains the retail `0x1c` frame and
manager `EBX`, record `ESI`, filter mode `ECX`, and VM `EBP` roles. The inline
predicate is a compiler-visible C++ boundary, not an out-of-line call.

The matching focused `Spillcosts` run recorded 11 calls
(3 class-1 and 8 class-0).
The record allocation evidence is:

- `CHOOSE_ENTRY`: CHOOSE_ENTRY name='_record$' sym=02943e20 priority=255 class=0 live=[38, 39, 11, 14, 47, 48, 54, 55, 56, 26, 68, 86, 87, 88, 92, 93] candidates=[3, 4, 7, 8] costs_before=[0, 0, 0, 0, 0, 0, 0, 0] class_list=778ac3fc class_words=[1, 2, 3, 7, 8, 4, 6, 0, 2385037, 1233978347, 0, 39821] live_details=[(38, 13, 0, 4294966848, 0, 'unassigned', '0x2944ae0'), (39, 4, 11, 44, 0, 'unassigned', '0x2944b40'), (11, 13, 0, 4294967048, 0, 'unassigned', '0x29440c0'), (14, 13, 0, 4294967241, 0, 'unassigned', '0x29441e0'), (47, 4, 14, 216, 0, 'unassigned', '0x294fc30'), (48, 4, 14, 168, 0, 'unassigned', '0x294fc78'), (54, 4, 6, 4294967223, 0, 'unassigned', '0x294fe28'), (55, 13, 0, 4294967284, 0, 'unassigned', 
- `CHOOSE`: CHOOSE n=17 name='_record$' priority=255 class=0 chosen=3 reg=edx live=[38, 39, 11, 14, 47, 48, 54, 55, 56, 26, 68, 86, 87, 88, 92, 93] conflict_symbols=[3, 4, 7, 8] costs=[0, 0, 0, 9800, 0, 0, 0, 0]
- manager/input `CHOOSE`: CHOOSE n=22 name='_input$' priority=165 class=0 chosen=4 reg=ebx live=[33, 34, 38, 39, 11, 14, 51, 52, 54, 55, 56, 68, 87] conflict_symbols=[4] costs=[0, 0, 0, 400, 0, 4294967295, 0, 0]

Instruction alignment summary: `TARGET_INSTRUCTIONS=28 CANDIDATE_INSTRUCTIONS=370 MATCHED_KEYS=9 RATIO=0.0243`. Full focused comparison is
retained at `.analysis/th11-c2-trace/retail-vs-plain-inline-row-loop.txt`;
C2 allocation trace is retained at
`.analysis/th11-c2-trace/ascii-manager-plain-inline-row-loop-spill-regcost.jsonl`.
This is still not declared exact: the linked contribution remains shorter
than the retail extent, and the complete body/jump-table comparison must pass.
Current source SHA-256: `62e12ba056c5530ee0feb13a80cddb66c8f2e0aee7ac4586acaec5c78f4245a9` (checkpoint base HEAD `67f2ffec736a7dfc33153feec599a7e73843e725`).
Next: align the remaining glyph-mode switch, camera transition, and final
cleanup/tail instructions against the original; keep this one function active.


## 2026-12-07 continued: initialize the glyph cursor after camera selection

The maintained `DrawAsciiManager` now establishes the character cursor in the
`for` initializer immediately after the per-record camera transition. This
matches the native control-flow order: the original first reads the record's
camera mode, performs any camera flush/setup, and only then initializes the
glyph cursor from the record base. The cursor is no longer live across the
camera calls. The change is ordinary C++ and does not alter the inline mode
predicate or row-count loop.

Focused C2 final-link contribution: 1528 bytes; separate
`AsciiRecordMatchesMode` PDB contributions: 1. The maintained
source retains the `0x1c` frame and manager `EBX`, record `ESI`, mode `ECX`,
VM `EBP` roles. Focused `Spillcosts` calls: 11
(3 class 1, 8 class 0).
CHOOSE_ENTRY name='_record$' sym=02943e20 priority=273 class=0 live=[38, 39, 11, 14, 47, 48, 54, 55, 56, 26, 68, 85, 86, 87, 91, 92] candidates=[3, 4, 7, 8] costs_before=[0, 0, 0, 0, 0, 0, 0, 0] class_list=778ac3fc class_words=[1, 2, 3, 7, 8, 4, 6, 0, 2385037, 1233978347, 0, 39821] live_details=[(38, 13, 0, 4294966850, 0, 'unassigned', '0x2944ae0'), (39, 4, 12, 56, 0, 'unassigned', '0x2944b40'), (11, 13, 0, 4294967050, 0, 'unassigned', '0x29440c0'), (14, 13, 0, 4294967239, 0, 'unassigned', '0x29441e0'), (47, 4, 14, 216, 0, 'unassigned', '0x294fc18'), (48, 4, 14, 168, 0, 'unassigned', '0x294fc60'), (54, 4, 6, 4294967225, 0, 'unassigned', '0x294fe10'), (55, 13, 0, 4294967284, 0, 'unassigned', 
CHOOSE n=17 name='_record$' priority=273 class=0 chosen=3 reg=edx live=[38, 39, 11, 14, 47, 48, 54, 55, 56, 26, 68, 85, 86, 87, 91, 92] conflict_symbols=[3, 4, 7, 8] costs=[0, 0, 0, 9400, 0, 0, 0, 0]

The normalized instruction comparison is retained at
`.analysis/th11-c2-trace/retail-vs-character-cursor-after-camera.txt`
(summary: `SOURCE_SHA256=62e12ba056c5530ee0feb13a80cddb66c8f2e0aee7ac4586acaec5c78f4245a9 (active source not candidate)`). This is a source-lifetime correction and a focused
compiler checkpoint, not an exactness claim. Current source SHA-256: `b5eb353cd788ecdc5f6a0a6e6c43e1c9a64a02807ae696bf17a4d486c7bed88c`
(checkpoint base HEAD `b2b8dcb5644a6b1abdce49ea73768d37dbfbf9ad`). Continue comparing the glyph dispatch and
outline/draw tail against the native body before moving to another function.


## 2026-12-07 continued: glyph cursor scoped to the character loop

The glyph cursor is now declared in the `for` initializer after the camera
transition rather than as a function-scope local. This matches the retail
order and narrows the C++ lifetime to the glyph loop. The inline mode
predicate, row counter, record cursor, and field accesses remain unchanged.

Focused maintained-source C2 contribution: 1528 bytes; separate
`AsciiRecordMatchesMode` PDB contributions: 1. The `0x1c` frame
and manager `EBX`, record `ESI`, mode `ECX`, VM `EBP` roles remain intact.
Focused `Spillcosts`: 11 calls
(3 class 1, 8 class 0).
Instruction alignment summary: `PDB_SIZE=1528 HELPERS=1 TARGET_INSTRUCTIONS=28 CANDIDATE_INSTRUCTIONS=367 MATCHED=9 RATIO=0.0245`; detailed report:
`.analysis/th11-c2-trace/retail-vs-loop-scoped-character.txt`. The contribution
remains non-exact against the retail 1,636-byte extent; no exactness is claimed.
Current source SHA-256: `5e149e40331a29da5660b5dd0a129dc927fb9e510b6e0be1839734f750ea40f9` (checkpoint base HEAD `d92aeb4c9a8382d04fc670b529c4ba609c93cb58`).
Next: use the first unmatched instruction blocks to focus on glyph UV setup,
outline drawing, and camera restore without changing the recovered register
roles.


## 2026-12-07 continued: choose glyph-loop form by normalized instruction alignment

Three semantically equivalent glyph-cursor forms were linked and compared
against the retail `DrawAsciiManager` instruction stream: function-scope
`for`, loop-scoped `for`, and prechecked `do/while`. The retained source is
`active-loop-scoped-for` because it ranked highest in the
normalized mnemonic/operand alignment matrix. Its matrix result: active-loop-scoped-for: PDB 1528 bytes, matched 9/367 normalized instructions, ratio 0.0245.
The full matrix is `.analysis/th11-c2-trace/character-loop-variant-matrix.json`.

The maintained final-link contribution is 1528 bytes; separate
`AsciiRecordMatchesMode` PDB contributions: 1. The prologue is
`00401130: sub      esp, 0x1c | 00401133: push     ebx | 00401134: mov      ebx, dword ptr [esp + 0x24] | 00401138: mov      eax, dword ptr [ebx + 0x418] | 0040113E: and      eax, 0xffd7ffff | 00401143: or       eax, 0x140001 | 00401148: cmp      dword ptr [ebx + 0x1847c], 0 | 0040114F: push     esi | 00401150: lea      edx, [ebx + 0x87c] | 00401156: mov      dword ptr [ebx + 0x418], eax | 0040115C: push     edi | 0040115D: mov      dword ptr [esp + 0x18], 1 | 00401165: mov      dword ptr [esp + 0x10], edx | 00401169: mov      dword ptr [esp + 0x20], 0 | 00401171: jle      0x4016c0 | 00401177: fld      qword ptr [0x406110] | 0040117D: push     ebp | 0040117E: mov      ecx, dword ptr [esp + 0x34]`. Focused `Spillcosts`: 11 calls
(3 class 1, 8 class 0).
This selection is only a compiler/code-shape improvement; the function is
still non-exact against retail extent 1,636 bytes. Source SHA-256: `5e149e40331a29da5660b5dd0a129dc927fb9e510b6e0be1839734f750ea40f9`.
Next: work from the remaining unmatched instruction blocks, especially the
glyph mode dispatch and camera/draw tail. Do not move to another function.

## 2026-12-07 continued: recover ESI record allocation with the typed row view

The helper-based, row-counter checkpoint is superseded as the active C2
candidate. A fresh trace of that version showed `_record$` priority 273 with
candidates `[EDX, EBX, ESI, EDI]`, and C2 selected EDX. The earlier note that
this version had restored ESI was incorrect; its own allocator trace selected
EDX. The helper's mode argument remained ECX, but it did not reserve EDX for
the position transfer.

The active source now uses a typed `AsciiStringScaleView` beginning at the
record's `scale` field, while retaining direct `record->position` access and
initializing the glyph cursor only after the camera transition. The focused
pinned-C2 final-link trace completed successfully:

- source SHA-256: `b39a71139b11ea8399fcad349a6abaea70a5ebbcc32665f43b9feb80bb107fc5`
- PDB-owned `DrawAsciiManager`: 1,516 bytes; 383 decoded instructions
- stack frame: `0x1c`
- manager EBX, scale/style view EDX, record ESI, mode ECX, VM EBP
- 10 `Spillcosts` calls and 200 priority updates

The allocator trace explains the register choice rather than merely observing
it: `_scaleView$` has priority 152 and candidates `[EDX, ESI, EDI]`, so it is
assigned EDX first; `_record$` then has priority 69 and candidates `[ESI, EDI]`,
so it is assigned ESI. This restores the retail record register and the mode
register while retaining the retail-sized frame.

A separate normalized mnemonic/operand sequence diagnostic (intra-function
branch targets normalized) matched 138 of the retail 380 instructions (36.3%),
versus 116/380 (30.5%) for the helper-based row-loop candidate. This is an
alignment heuristic, not a canonical byte-replay verdict. The candidate is
still 120 bytes shorter than the retail 1,636-byte extent and still differs
substantially: EDX is currently a scale/style pointer, whereas retail uses EDX
as a short-lived coordinate value and reads scale/style through ESI. No full
cold replay was run. Continue on `DrawAsciiManager` only.

## 2026-12-07 continued: position-origin view, corrected field layout

The active `DrawAsciiManager` source now uses a typed view beginning at the
record's `position` member rather than beginning at `scale`. The layout is
explicitly checked at `0x2c` bytes and includes the otherwise easy-to-miss
`unknown10c` word between the three-float position and `scaleX`. Relative to
the view base (`record + 0x100`), the fields are position `+0x00`, unknown
`+0x0c`, scale X `+0x10`, scale Y `+0x14`, unknown `+0x18`, camera mode
`+0x1c`, font style `+0x20`, outline state `+0x24`, and filter mode `+0x28`.
This preserves the actual record offsets; omitting `unknown10c` would silently
read the wrong scale/style values and is not an acceptable layout.

A fresh pinned-C2 final-link trace of the maintained source completed with
source SHA-256 `4797981adff09c61022c0737cd8449f9c279908fe884b99227869b5d01754705`.
The PDB-owned `DrawAsciiManager` contribution is 1,512 bytes (383 decoded
instructions), with a `0x1c` frame. The compiler selects manager EBX, record
ESI, position-origin view EDX, mode ECX, and VM EBP. The allocator trace
records `_positionView$` priority 200 with candidates `[EDX, ESI, EDI]`,
choosing EDX; `_record$` then has priority 21 and candidates `[ESI, EDI]`,
choosing ESI. This is measured C2 allocation evidence, not a register hint.

The diagnostic mnemonic/operand alignment, after normalizing absolute
addresses, matches 227 of the retail 380 decoded instructions (59.7%). The
candidate is 124 bytes shorter than the complete 1,636-byte retail owner and
is not exact. The principal remaining mismatch is now explicit: retail uses
ESI as the record base and EDX as a short-lived position transfer, whereas
this source retains a separate EDX view pointer for the position/scale suffix.
The first position copy consequently loads through `[edx]`, `[edx+4]`, and
`[edx+8]`, rather than loading through `[esi+0x100]` into EDX/EAX/ECX. The
camera/glyph transition and outline tail also remain instruction-different.
No full cold replay was run. Continue only on `DrawAsciiManager`.

## 2026-12-07 continued: reorder scale setup and establish glyph cursor before camera

The maintained `DrawAsciiManager` now preserves the `0x2c`-byte position-origin
view (including `unknown10c`) and ESI record induction, but changes the source
lifetime/order around row setup to better match retail. It copies the three
position components directly from `record->position`, loads `scaleY` into a
short-lived local before assigning `scaleX`, sets the VM flags between the two
scale stores, and establishes the glyph cursor before the font-style and camera
branches. This matches the retail ordering where the row cursor is saved before
style dispatch and before a possible camera transition.

Fresh pinned-C2 final-link trace of the promoted source:

- source SHA-256: `2bcbc8da7a0b3f811c6f61761e5c50ad690cd6ec82bedf7dc3606c1393a56ac2`
- PDB-owned `DrawAsciiManager`: 1,524 bytes; 385 decoded instructions
- stack frame: `0x1c` (retail frame size)
- principal allocation: manager EBX, record ESI, position-view cursor EDX,
  mode ECX, VM EBP
- normalized mnemonic/operand `SequenceMatcher`: 235 matching instructions
  out of the 380 retail instructions (61.8% of retail instruction count;
  sequence ratio 61.44%)

This improves the previous position-origin candidate's 227/380 match count
(59.7%) and restores the target frame size while retaining ESI for the record
cursor. It is not exact. The main remaining early mismatch is still the
coordinate transfer: this candidate uses EAX/ECX/EAX for the three loads,
whereas retail uses EDX/EAX/ECX. The position-view cursor is already live in
EDX at that point, which explains the conflict. A volatile-row experiment
frees EDX and reproduces the retail EDX/EAX/ECX transfer, but expands the frame
to `0x20`; it is not promoted. Continue investigating that C2 live-range and
stack-slot tradeoff, then the camera/glyph and outline/draw tail. No full cold
replay was run.

The affected `draw-ascii-overlay` exact unit was rebuilt and replayed in
isolation: 1/1 passed. This validates the linked overlay wrapper/build context;
it is not a byte-exact verdict for the internal `DrawAsciiManager` body.

## 2026-12-07 continued: use the record base for font-style dispatch

A one-expression source change improved the maintained C2 instruction alignment:
the first (font-style) switch now reads `record->unknown120` directly instead
of `positionView->fontStyle`. The glyph-format switch already used the record
field, so both dispatches now name the same natural record member. C2 emits
`mov eax, [esi+0x120]` before the font-style comparisons, matching retail's
record-relative access while retaining the position-view cursor for scale and
camera fields.

Fresh pinned-C2 trace of the promoted source:

- source SHA-256: `a3c7a7b31358602013e70089f6a87f90e26e4e66cd512d060a7dd7d7f5805cab`
- PDB-owned `DrawAsciiManager`: 1,528 bytes; 385 decoded instructions
- stack frame: `0x1c`
- manager EBX, record ESI, position-view cursor EDX, mode ECX, VM EBP
- normalized mnemonic/operand alignment: 238/380 retail instructions (62.63%;
  SequenceMatcher ratio 62.22%), up from 235/380 (61.84%; 61.44% ratio)

This is a small but measured improvement, not exactness. Attempts to switch the
camera-mode read or glyph advance/newline scale reads to the record base caused
C2 to swap the record and view registers (or reduced alignment); those variants
were not promoted. The coordinate transfer remains EAX/ECX/EAX rather than
retail EDX/EAX/ECX. Continue debugging that live-range conflict and the camera,
newline, and glyph/draw tail; keep the same function as the sole target.

The isolated `draw-ascii-overlay` unit passed 1/1 after promotion (single-unit
cold replay, 26 seconds; execution not requested). This checks the affected
build/link context, not byte-exactness of `DrawAsciiManager`. No full cold
replay was run.

## 2026-12-07 continued: recover the record position as CameraVector

The `AsciiStringRecord` position member is now typed as `CameraVector` rather
than an unstructured `float[3]`. Its offset (`0x100`), size (`0x0c`), and the
record size (`0x130`) remain unchanged and are still guarded by the existing
layout assertions. `DrawAsciiManager` now copies `record->position` directly
and uses `record->position.x` for the newline reset. `AsciiManagerAppendString`
retains the same 12-byte copy using `memcpy(&record->position, ...)`.

The focused C2 trace completed successfully. The `DrawAsciiManager` output
remains 1,528 bytes / 385 instructions with the same register assignment and
alignment as the direct font-style checkpoint; this type correction did not
change generated instructions. The two affected exact units passed in
isolation: `ascii-manager-append-string` and `draw-ascii-overlay`, 2/2 in
23 seconds (execution not requested). This is a semantic/type recovery, not an
exactness claim or an instruction-alignment gain. No full cold replay.

## 2026-12-07 continued: end the position cursor before camera transition

`DrawAsciiManager` now uses a row-local record reference plus a short-lived
position cursor. The cursor starts at `&manager->strings[0].position`, advances
by one `AsciiStringRecord` per row, and is used only for the position copy and
pre-camera scale setup. After the camera transition, newline positioning and
special-font advances read the typed record fields directly (`record.scale`
and `record.position.x`). This is the key lifetime boundary: keeping the
position cursor live through the camera calls made C2 spill it and expanded
the frame; ending it before those calls restores the compact allocation.

Fresh pinned-C2 trace of the promoted source:

- source SHA-256: `0ad2a6846d5d2e6755427cbfad50eba0aa9ab992196d3affd43fec5439149753`
- PDB-owned `DrawAsciiManager`: 1,420 bytes; 347 decoded instructions
- stack frame: `0x1c`, matching retail
- register allocation: manager EBX, pre-camera position cursor ECX, channel ESI,
  record style-field cursor EDX, VM EBP
- normalized instruction alignment: 244/380 retail instructions (64.21% of
  retail instruction count; SequenceMatcher ratio 67.125%), up from the
  maintained 1,528-byte / 385-instruction candidate's 238/380 (62.63%;
  SequenceMatcher ratio 62.22%)

The candidate's decoded instruction sequence is byte-for-byte identical to the
older `channel-record-reference` experiment, but the maintained source now
uses the recovered `CameraVector` record field and direct typed record reads
after the camera transition. `AsciiManager.hpp` additionally asserts the
position, color, scale, and camera-mode offsets (`0x100`, `0x10c`, `0x110`, and
`0x11c`).

The affected exact units passed in isolation: `ascii-manager-append-string`
and `draw-ascii-overlay`, 2/2 in 22 seconds (execution not requested). This is
a significant C2/codegen recovery, not byte-exactness: the manager remains
216 bytes shorter than the 1,636-byte retail owner and has not passed the
function-level oracle. No full cold replay. Continue on `DrawAsciiManager`.

## 2026-12-07 continued: restore retail row-scale materialization order

The maintained row setup now materializes `scaleY` into a local before writing
`scaleX`, sets the VM flag between the two scale stores, then writes the saved
`scaleY` and establishes the character cursor before font-style dispatch. The
position cursor still dies before camera transition; newline and glyph advance
reads remain direct typed record accesses after the transition. This preserves
the previous cursor-lifetime recovery while matching two additional retail
instructions in the row setup.

Fresh pinned-C2 trace:

- source SHA-256: `bf2edf13562263c2b3dc6ad75f6a0db6576f98f6ad9270f5692a4d4739e06e54`
- PDB-owned `DrawAsciiManager`: 1,444 bytes; 351 decoded instructions
- stack frame: `0x1c`
- normalized alignment: 246/380 retail instructions (64.74%; SequenceMatcher
  ratio 67.305%), up from 244/380 (64.21%; 67.125%) on the prior checkpoint
- allocation remains manager EBX, position cursor ECX, channel ESI, record
  style-field cursor EDX, VM EBP

The extra 24 bytes / four instructions are the natural local-scale materialize
and restore sequence; this is not padding. The two affected exact units passed
again in isolation: `ascii-manager-append-string` and `draw-ascii-overlay`,
2/2 in 24 seconds (execution not requested). This remains non-exact and is
192 bytes shorter than retail. No full cold replay. Continue on
`DrawAsciiManager`, focusing on the remaining cursor/mode register conflict and
camera/glyph tail.

## 2026-12-07 continued: use manager-relative VM position and flags

The glyph loop now accesses VM position and flags through the owning
`manager->textVm` object instead of routing those accesses through the
`AsciiDrawingVmView *text` alias. The two views describe the same storage, but
C2's generated addressing differs materially: position updates now use the
manager-relative `+0x3f0/+0x3f4` locations and flag updates use `+0x418`, matching
retail's base register and offsets. The text view remains for scale, UV, sprite,
width/height, and color fields where it continues to produce better codegen.

Fresh pinned-C2 trace:

- source SHA-256: `684e1af81b0ae447470d12b27f07eb2d0ce003dc85a3ae325a4bacb5d76b3e01`
- PDB-owned `DrawAsciiManager`: 1,456 bytes; 359 decoded instructions
- stack frame: `0x1c`
- normalized alignment: 263/380 retail instructions (69.21%; SequenceMatcher
  ratio 71.177%), up from 246/380 (64.74%; 67.305%) on the previous checkpoint
- allocation: manager EBX, position cursor ECX, channel ESI, record style-field
  cursor EDX, VM EBP

A separate experiment changed color accesses to the `AnimationVmView` base as
well. That caused C2 to reassign the manager base to EBP and sharply reduced
alignment to 163/380; it was rejected. Keep the text-view color accesses for
now. The affected focused units passed again: `ascii-manager-append-string`
and `draw-ascii-overlay`, 2/2 in 26 seconds (execution not requested). This is
not exactness: the function remains 180 bytes shorter than the 1,636-byte
retail owner. No full cold replay. Continue on `DrawAsciiManager`.

## 2026-12-07 continued: branch-local glyph sprite UV selection

The glyph-format switch no longer funnels all cases through a shared
` spriteIndex ` value and common UV call. Cases 0 and 1 set the ASCII glyph
sprite directly; cases 2 and 3 select and set their special-font sprite within
the corresponding branch. The dot-width adjustment remains local to the
case-2 dot branch. This is ordinary C++ control flow and preserves the same
sprite indices and advances while giving C2 a branch layout closer to retail.

Fresh pinned-C2 trace:

- source SHA-256: `1508e4690798eeef9f0882109387c1c3366c5ced69506c7537535d90edd71446`
- PDB-owned `DrawAsciiManager`: 1,592 bytes; 378 decoded instructions
- stack frame: `0x1c`
- normalized alignment: 270/380 retail instructions (71.05%; SequenceMatcher
  ratio 71.24%), up from 263/380 (69.21%; 71.177%) on the prior checkpoint

The body is now 44 bytes / two decoded instructions shorter than retail, while
matching seven more instructions than the previous candidate. The focused
`ascii-manager-append-string` and `draw-ascii-overlay` units passed again,
2/2 in 24 seconds (execution not requested). This is still not byte-exact.
No full cold replay. Continue on `DrawAsciiManager`, especially the camera
transition and outline/draw tail.

## 2026-12-07 continued: remove channel and position cursors

The current `DrawAsciiManager` source now compares the record's channel directly
with the incoming `mode` and uses the typed `CameraVector position` and `scale`
fields. The separate `channel` local and `positionCursor` induction variable
are gone. The loop retains a row index and a record reference, while VM
position/flags remain manager-relative `AnimationVmView` accesses. Sprite UV
selection dispatches directly from each glyph branch instead of routing all
branches through a shared `spriteIndex` temporary.

Fresh pinned-C2 trace of the promoted source:

- source SHA-256: `35124f54f20ede3e93fd71a8deb66fe35c6d6b32a03515113cfbd4d6a4886f79`
- PDB-owned `DrawAsciiManager`: 1,592 bytes; 379 decoded instructions
- retail: 1,636 bytes; 380 decoded instructions
- normalized instruction alignment: 274/380 retail instructions (72.11%;
  SequenceMatcher ratio 72.20%), up from 269/380 on the previous no-cursor
  candidate and 244/380 on the earlier channel/cursor candidate
- allocator: manager EBX, row field cursor EDX (record base is EDX-0x11c),
  incoming mode ECX, VM EBP

The function is now within 44 bytes and one decoded instruction of retail, but
is not byte-exact. The main remaining compiler-shape differences include the
row field cursor/base split, camera-transition save/restore, glyph sprite
selection, and outline/draw tail. Focused exact-unit replay passed
`ascii-manager-append-string` and `draw-ascii-overlay`, 2/2 in 21 seconds
(execution not requested). No full cold replay.

## 2026-12-07 continued: camera helper locals improve inlined C2 shape

Kept the explicit `currentCamera` and `device` locals in both
`ApplyNormalAsciiCamera` and `ApplyAlternateAsciiCamera`. Although these are
small helpers, they are force-inlined into `DrawAsciiManager`; making the
viewport receiver and device explicit changes the enclosing function's C2
register allocation and instruction scheduling. This was a real dirty source
change, so it was preserved rather than cleaned away.

Fresh pinned-C2 trace of the complete current source:

- source SHA-256: `5a7ffc51abcba3a713aa638e5a8610c0bfbbdd558103d3635f8ea239ce9d5186`
- PDB-owned `DrawAsciiManager`: 1,588 bytes; 377 decoded instructions
- normalized alignment: 278/380 retail instructions (73.16%; SequenceMatcher
  ratio 73.448%), up from 274/380 before the helper-local change
- the function is 48 bytes and 3 decoded instructions shorter than retail

Focused exact-unit replay passed `ascii-manager-append-string` and
`draw-ascii-overlay`, 2/2 in 22 seconds (execution not requested). This remains
compiler-shape progress, not function-level exactness. No full cold replay.

## 2026-12-08: recover record and scale-view register lifetimes

The current `DrawAsciiManager` now walks `AsciiStringRecord` with a pointer and
uses a typed `AsciiStringScaleView` for the contiguous scale/camera/font fields.
The view is exactly 0x1c bytes. `cameraMode` is an ordinary local `int` (not
volatile); a volatile saved record pointer preserves the record base across the
camera transition calls. This is a natural C++ representation of the record
layout and the observed lifetime boundaries, not register or assembly forcing.

Fresh pinned-C2 trace of the promoted source:

- source SHA-256: `bb3047718106dd65d892eecd54e8ef5db7afdc1da22e663fab305addf46f1eff`
- PDB-owned `DrawAsciiManager`: 1,712 bytes; 418 decoded instructions
- retail: 1,636 bytes; 380 decoded instructions
- normalized instruction alignment: 295/380 retail instructions (77.63%;
  SequenceMatcher ratio 73.935%), up from 278/380 on the previous best
- allocator map: manager EBX, record ESI, incoming mode ECX, scale view EDX,
  VM EBP, camera mode EDI, glyph cursor EAX

The non-volatile `cameraMode` is the key delta from the preceding 286/380
pointer/view candidate. It improves matching by nine retail instructions and
restores the camera-mode value to a register without losing the ESI record
pointer. This remains a useful high-alignment alternative, but its 38-instruction
excess and 24 total call instructions are structurally farther from retail.
A later direct disassembly of retail's `0x401e40` helper corrected the earlier
hypothesis: its body is instruction-identical to the `SetAnimationSpriteUv`
body produced by the current LTCG build. The mismatch was duplicated call sites,
not a different or inlined UV operation.

Focused exact-unit replay passed `ascii-manager-append-string` and
`draw-ascii-overlay`, 2/2 in 25 seconds (execution not requested). No full cold
replay.


## 2026-12-08: coalesce special-font UV binding

Promoted a natural C++ sprite-selection form for font styles 2 and 3. The dot
special case binds sprite 242 and applies its narrower advance immediately;
other special glyphs select an `AnimationSpriteView *` in the switch and share
one `SetAnimationSpriteUv(vm, sprite)` call after the switch. Styles 0 and 1
retain their inline ASCII UV assignments. The source has no assembly, padding,
or forced register assignments.

The retail helper at `0x00401e40` was disassembled directly from
`resources/th11.exe`. Its instruction body matches the C2-linked
`SetAnimationSpriteUv` helper at `0x00401bc0`: it stores the selected sprite
pointer and copies the four UV coordinates. This resolves the helper semantic
question; the important shape is the two glyph-binding call sites (dot and
shared special-font path), rather than twelve branch-local calls.

Fresh pinned-C2 trace of the promoted source:

- source SHA-256: `663163e5798986b0360559e6b3e9e7ccaa442e909cc0a2d189b3f6f3bfa7a3cf`
- PDB-owned `DrawAsciiManager`: 1,620 bytes; 393 decoded instructions
- retail: 1,636 bytes; 380 decoded instructions
- normalized alignment: 257/380 retail instructions (67.63%; SequenceMatcher
  ratio 66.4942%)
- total call instructions: 14, matching retail's 14
- stack frame: `0x1c`
- allocator: manager EBX, record ESI, incoming mode ECX, scale view EDX,
  VM EBP, camera mode EDI, glyph cursor EAX

This candidate trades the previous 295/380 instruction-alignment score for a
much closer function size and call count. It is not exact: 13 extra decoded
instructions remain, and the row-loop progression, camera/scale setup, and
glyph branch layout still differ. Focused exact-unit replay passed
`ascii-manager-append-string` and `draw-ascii-overlay`, 2/2 in 22 seconds
(execution not requested). No full cold replay.


## 2026-12-08: restore row-counter iteration

Promoted a source-level array traversal that keeps an explicit `row` counter
and increments the current `AsciiStringRecord *` once per iteration. This
replaces the prior pointer-end comparison and avoids a saved-record temporary
around camera transitions. The C2 optimizer folds the scale view back into
record-relative field loads, and coalesces the special-font UV setter into the
same two glyph-path calls observed in retail. No assembly or padding is used.

Fresh pinned-C2 trace of the promoted source:

- source SHA-256: `de479aca84f5391385a152d7b95e3d6767cd3823f801e025f611802778164635`
- PDB-owned `DrawAsciiManager`: 1,616 bytes; 373 decoded instructions
- retail: 1,636 bytes; 380 decoded instructions
- normalized alignment: 274/380 retail instructions
  (72.11%; SequenceMatcher ratio 72.7756%)
- total call instructions: 14, matching retail's 14
- stack frame: `0x1c`; manager EBX, current record base EDX, VM EBP,
  camera mode EDI, row counter on stack

This improves the previous 257/380 checkpoint to 274/380 and
reduces the function from 393 to 373 instructions. The remaining
register mismatch is the record base (retail ESI, current C2 EDX); row/camera
setup and glyph dispatch still need exacting. Focused replay passed
`ascii-manager-append-string` and `draw-ascii-overlay`, 2/2 in 22 seconds
(execution not requested). No full cold replay.

## 2026-12-08 continued: C2 record/scale pointer priority experiment

Recompiled the historical `7155fcd` source shape with the current TH11 VC9 C2
trace harness, then compared it against the current row-counter checkpoint and
several direct-field variants. This isolates the Record register choice to the
allocator's real live-range/priority ordering rather than a `register` keyword
or declaration-order effect.

The decisive C2 trace from the adapted `7155fcd` candidate reports:

- `_scaleView$`: priority 152; candidates EDX/ESI/EDI; `ChoosePhysReg` selects
  EDX
- `_record$`: priority 69; EDX is already occupied, so `ChoosePhysReg` selects
  ESI
- `_character$`: priority 52; selects ECX
- allocator pass: 10 `Spillcosts` calls and 200 priority updates

By contrast, the current row-counter checkpoint (`5bb63a0`) has no independent
scale-view global competing with Record. `_record$` has priority 296, all three
candidate costs are zero, and C2 selects EDX. A row-indexed scale-view pointer
also failed to reproduce the allocator shape: the pointer was materialized via
a stack slot, Record remained EDX, and the function grew to 1,708 bytes with a
`0x20` frame. Extending that experiment with cached scale scalars grew the
function to 1,652 bytes and a `0x30` frame, still with Record in EDX.

The `7155fcd` result proves that an independent loop-carried value can force the
required ESI Record allocation. It is not itself an exact solution: its
scale-view pointer remains live through the glyph path, unlike the retail
instruction stream, which reloads position/scale fields from the ESI Record and
uses EDX for short-lived values. Do not promote this candidate as-is.

Next experiment: retain the useful independent loop-carried C++ value that
wins EDX during Record allocation, but make the row's scale values available
as ordinary scalar temporaries so the EDX pointer can be reused for the retail
position/scale transfer sequence. Continue to compare allocator decisions and
the complete linked function; function size alone is not an acceptance test.
