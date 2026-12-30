# Secondary script interpreter and typed stack

**Current state (2026-12-27):** `RunSecondaryScript` and `EnterSecondaryScriptFrame`
are 208 and 2 bytes from exact, and `StartSecondaryThread` is exact. The table shows
current results; the dated sections report their own checkpoints.

Twenty-two complete source mappings cover9,160 target bytes, including the full
interpreter7,093 and frame-transfer584. Nine new unique public primary-TU owners
add296 raw-equal exact bytes. Twenty-two further boundary/origin reviews plus
six earlier owners rechecked cover28 complete target spans. The omitted83-byte
typed pop entry is recovered; all reviewed origins remain indeterminate.
Subsequent program/selector work and current affected cold proof are recorded
in [SECONDARY_PROGRAM](SECONDARY_PROGRAM.md).
Current extension/trace source, diagnostics and affected proof are in
[SECONDARY_EXTENSION](SECONDARY_EXTENSION.md). The latest large-interpreter
caller, operand-storage, angle evaluation and affected cold proof are in
[SECONDARY_INTERPRETER_CODEGEN](SECONDARY_INTERPRETER_CODEGEN.md). Other helper
diagnostics below retain their recorded independent context.

| Owner | Address | Full bytes | Current source / diagnostic differences |
| --- | --- | ---: | --- |
| RunSecondaryScript | 45B860 | 7,093 | 7,093 / 208 |
| EnterSecondaryScriptFrame | 45B610 | 584 | 584 / 2 |
| UpdateSecondaryScripts | 45D420 | 142 | Exact; three call fields |
| ReadSecondaryIntArgument | 45D4B0 | 146 | 146 /2 (focused VC9 context; 2026-12-15) |
| ReadSecondaryFloatArgument | 45D550 | 175 | Exact; two call fields and one constant field |
| ReadSecondaryIntReference | 45D600 | 100 | Exact; one field |
| ReadSecondaryFloatReference | 45D670 | 145 | Exact; three fields |
| SecondaryIntDestination | 45D710 | 48 | Exact; no fields |
| SecondaryFloatDestination | 45D740 | 89 | Exact; two fields |
| StartSecondaryThread | 45D7A0 | 147 | Exact; three fields |
| FindSecondaryThread | 45D840 | 36 | Exact; no fields |
| StopSecondaryThreads | 45D870 | 31 | Exact; no fields |
| FindSecondarySubroutine | 45DB10 | 126 | Exact; no fields |
| PushSecondaryValue | 45DC30 | 71 | 70 /15 |
| PopSecondaryValue | 45DC80 | 83 | Exact; both negative stack-cursor decrements |
| BeginSecondaryStackFrame | 45DCE0 | 64 | Exact; no fields |
| EndSecondaryStackFrame | 45DD20 | 41 | Exact; unsigned negative cursor decrement |
| RelativeAddress | 45B5C0 | 15 | Exact; no fields |
| SecondaryStackAbsoluteAddress | 45B5D0 | 3 | Exact; no fields |
| SecondaryStackTop | 45B5E0 | 7 | Exact; no fields |
| SetTop | 45B5F0 | 7 | Exact; no fields |
| SecondaryScriptTable | 45B600 | 7 | Exact; no fields |

## 2026-12-15: integer argument typed-pop cursor

`ReadSecondaryIntArgument` now spells out its `-1` reference pop at the
argument boundary instead of routing through the generic `PopInt` wrapper.
The source retains the native order: check the first DWORD, decrement and
publish `stack.top`, read the value, decrement and publish the type-tag cursor,
then convert only an `f`-tagged value to integer. If the first DWORD is absent,
the original argument index is retained, matching the generic pop's failure
contract.

The dedicated `read-secondary-int-argument-backlog` link remains exactly
146 bytes and reduces the residual from four bytes to two, at offsets `0x52`
and `0x53`. The only remaining difference is the equivalent compiler choice
`sub esi, 4` versus native `add esi, -4`; no bytes are patched. All 22 exact
units whose primary translation unit is `SecondaryScript.cpp` passed cold
replay across four contexts. The large actor-dispatcher incremental diagnostic
was also relinked with the updated `SecondaryScript.cpp` support object: its
16,556-byte extent and 2,540 residual offsets are unchanged. That reused-object
link is diagnostic only, not a cold receipt or exact acceptance.

Applying the same unsigned `Add` helper to either local cursor decrement
in the argument reader does not change its two-byte residual. Decrementing
`stack->top` directly instead makes VC9 use `lea ecx,[esi-4]` and carry ECX
into both the slot store and the tag lookup. That emits four differing bytes.
The shared typed pop's field update therefore does not carry over to the
inlined argument-reader cursor. Evidence:
`.analysis/interpreter-last/{integer-argument-pop-add,integer-argument-pop-fields}.log`.

The frontier now binds the single direct conversion call to `__ftol2_sse`
at `+0x6A`; the other call is indirect. A current cold comparison reproduces
the two-byte residual after strict field replay. Deriving both offsets from the
original top emits `LEA ESI,[ECX-8]` and leaves three differences. Publishing
the tag through a separate field cursor leaves four. See
`.analysis/interpreter-last/{int-reader-native-extent.txt,int-reader-reviewed-field.log}`.

### 2026-12-15: exact stack-pop cursor arithmetic

`PopSecondaryValue` now routes both four-byte stack-cursor decrements through
the existing unsigned `Add` helper. This preserves the natural C++ arithmetic
while making VC9 emit the native `add reg, -4` encoding rather than `sub reg,
4`. Its independent 83-byte linked function now has zero differing bytes,
including its one external `__ftol2_sse` relocation. All 22 exact units sharing
`SecondaryScript.cpp` passed targeted cold replay across four contexts after
the change.

`EndSecondaryStackFrame` now uses the same unsigned `Add(top, -4)` cursor
expression before restoring the saved frame. Its independent 41-byte linked
function is exact, and the same 22-unit, four-context cold replay passed after
this change as well.

## The float reader uses the typed-pop result without initializing a fallback

`ReadSecondaryFloatArgument` (`0x45D550`) has a single extra store in the
179-byte build: it explicitly copies the operand index into the result slot.
The native `PUSH ECX` already reserves that slot, and its `-1.0f` operand
reads the result of an unchecked typed pop. This is also the form used by
TH10's `EclVmContext::ReadFloat`. Valid stack operands must already have pushed
an item. In the emitted native code, an underflow leaves the bytes from
`PUSH ECX` in the slot; it is not a separate source-level fallback.

Declare `float result` in the pop branch and let `PopFloat` fill it. This
preserves EAX VM / ECX index / ST0 return and cold-matches **all 175 bytes**
with both `__ftol2_sse` calls and the `-1.0f` constant replayed. Explicit
fallbacks retain extra stores or branches. Using the index's own address
instead makes VC9 pass the index on the stack, moving dispatcher call sites.
The clean build in `$HOME/th11-reader175` passed all 73 affected exact owners
in 38 contexts. Its cold wide link retains the identical dispatcher body
after replay: 195 selectors, 770 fields, and 200 differences. Evidence under
`.analysis/gpt-6.2-sol-boss190/resume/` is `reader175-promote-oracle.json`,
`reader175-affected-cold.log`, `reader175-dispatch-digest.txt`, and
`dispatch-float-reader-fallback.log`.

## Script scheduler: preserve the first-thread flag and unlink order

In `UpdateSecondaryScripts` (`0x45D420`), use an integer first-thread flag.
VC9 then keeps the flag in EBP and the next-node snapshot in EBX, as in the
native scheduler. Clear `next` before `previous` after unlinking the node;
these two store operands were the last two differing bytes.

The clean candidate passes all 142 bytes and three `REL32` bindings in the
cold `RunSecondaryScriptFrontier` primary-TU context. The narrower independent
script probe realigns the stack and grows the scheduler to 158 bytes. In the
wide dispatcher relink, the exact scheduler preserves the old updater body
and its unaligned frame, so the scheduler's register and store differences
were not responsible for that frame. All 72 affected exact units passed in
37 contexts, separate from the scheduler's own cold proof. The cold dispatcher
retains all 195 selectors and the same 200 strict residual bytes after replaying
all 770 fields. The unrelated float-reader experiment was not part of these
builds. Evidence: `actor-scheduler-cold-exact.json`,
`actor-scheduler-cold-affected.log`, and `actor-scheduler-cold-dispatch-offsets.txt`
in `.analysis/gpt-6.2-sol-boss190/resume/`.

## 2026-11-27: interpreter source forms and context

Unit `run-secondary-script-frontier` compiles `SecondaryScript.cpp` as the
primary TU inside the wide gameplay context and adds
`probes/secondary-script-push-context.cpp`. Without that dynamic caller every
`PushSecondaryValue` call passes a constant, VC9 drops the callee's `if (type)`
test and moves the type to the stack; native keeps the test and passes the
type in DL. (The small `SecondaryScript` context has the probe but gives the
interpreter a 64-byte-aligned EBP frame of 0x134; native and the wide context
use the plain 0x120 frame.)

Four natural-source corrections, measured in that frontier:

- Case 16 indexes the payload by dword: `((int *)payload)[(arg0 + 4) / 4]`
  (native `shr ecx, 2` and a scaled index), not a masked byte offset.
- Cases 43/45 are `PopInt(stack, SecondaryIntDestination(self))` and
  `PopFloat(stack, SecondaryFloatDestination(self, 0))`; the native inlines the
  generic pop straight into the destination, with the constant type removing
  one conversion branch.
- Cases 14/13/12 share one jump body: 14 jumps to it when the popped value is
  non-zero, 13 falls through into it when it is zero.
- Case 81 calls `vector.SetPolar(NormalizeAngle(Read(2)), Read(3))`; VC9's
  right-to-left argument evaluation reads argument 3 first, as native does.

The frontier also links the real `SecondaryAngleMath.cpp`,
`SecondaryUnaryCosine.cpp` and the new `SecondaryUnarySine.cpp` (0x405FB0),
so these callees are visible to LTCG instead of being data anchors
(register-normalized 1,759 -> 1,768). In this wide context both trig wrappers
lose their eight-byte-aligned frame (21 bytes versus native 31); the cosine
wrapper is exact only in its own small context. `SecondaryVector2::SetPolar`
(0x45D890) stays external: native uses `fsincos` with the `this` spill of
an inline-assembly body.

Raw alignment went from 942 to 1,309 and register-normalized alignment from
1,673 to 1,759 of 1,834 (7,085 bytes versus 7,093). Remaining: the VM pointer
is in ESI versus native EDI (fixed on 2026-12-27), case 82 and case 87's identical tails are merged
by VC9 but not in native, the integer operations keep a dead store of the
converted left operand, and `SecondaryFloatDestination` receives `self` in EAX
versus native EDX.

## Exact 34-byte interpreter angle adapter (0x40B900)

The complete native wrapper at 0x40B900 takes two stack floats, loads them
into the x87 stack in order, invokes the VC9 `__CIatan2` intrinsic and returns
a float-rounded result with `ret 8`. A natural `atan2(y, x)` expression
stored in a genuine 8-byte-aligned float local makes the pinned VC9 `/GL`
compiler reproduce the full **34-byte / 12-instruction** PDB owner, including
its aligned stack frame. Selected strict cold replay of unit
`secondary-angle-math` matches every byte and its one independently reviewed
REL32 at +0x10 targeting `__CIatan2` (0x486C9A). There is no ASM, forced
padding, or cropped return; the original nominal TU remains unknown.

The true six-slot manager interface and current lifetime proof are recorded in
[SECONDARY_LIFETIME](SECONDARY_LIFETIME.md).

## Corrected complete interpreter owner

The initial6,759-byte interval was code-only. Independent PE decoding covers all
1,783 instructions through45D2C6. A native NOP at45D2C7 precedes61 DWORD dispatch
entries at45D2C8..45D3BB. The89-byte selector at45D3BC..45D414 maps signed opcodes
0..88 to those entries. Eleven CC bytes then separate the next owner45D420.
The complete owned interval is45B860..45D414,7,093 bytes:6,759 code+1 alignment+
244 jump table+89 selectors. Maintained size/span now includes both tables.

Every jump target lies within the reviewed code and every selector is0..60.
All61 Ghidra references previously external to its code-only body originate in
these owned cells and independently agree with raw PE decoding. There are no
foreign interior entries after correcting ownership. The default250-instruction
review output is supplemented by a full2,200-limit export ending at the actual
RET4; no bounded prefix or cropped extent is accepted as a full review.

The source contains normal switches/templates and no table byte payload. Its
current actual-caller candidate owns61 jump cells and all89 selector bytes agree,
but7,013 bytes and5,821 masked diagnostic differences remain. Matching table
counts or selector bytes is not exactness.

## Physical views and call contracts

The16-byte instruction has signed time0/opcode4, unsigned byte extent6,
reference mask8, difficulty byteA, argument countB and unknown DWORDC. Payload
starts10. The stack has4,096 data bytes, top1000 and frame base1004. Earlier
frame-offset names on getters45B5E0/F0 were wrong: they access top, while relative
address45B5C0 uses frame1004. Names and ledger notes are corrected.

VM time/instruction are0/4, stack8, top/frame1008/100C, id1010, owner1014,
unknown1018, difficulty101C and flags1020; size1024. The manager's current VM is4,
embedded main8, program pointer102C and sentinel/list1030; static assertions check
these observed offsets. The program prefix has file count4, subroutine count8,
32 file pointersC..8B and sorted name/body table8C. These are physical views,
not claims of original source spelling or full data ownership.

Five observed manager virtual methods execute a host instruction, read an integer,
return integer address, read a float and return float address. Receiver, stack
arguments and return contracts are typed as ordinary C++ virtual methods. In
particular45D600's negative-reference tail jump is slot4, not the unknown jump
table suggested by Ghidra. Actual polar and math wrapper boundaries remain
external declarations; no placeholder implementations or guessed intrinsic names
are supplied.

The manager's actual sixth slot is its virtual deleting destructor. Its five
real default bodies and ordinary destructor47 are now reconstructed; the former
pure-virtual-only view is superseded. The scalar deleting body remains non-exact
and has ambiguous candidate publics; see the lifetime record.

## Stack, references and frame transfer

Typed pushes reserve a4-byte tag cell and a DWORD value; raw pushes omit the tag.
Native capacity checks and0/-1 statuses are preserved. Missing pop83 writes its
output before decreasing top for the tag, then performs only observed i/f
conversion. It returns-1 without writing output on underflow. Unknown tags keep
their bits. This ordering matters when the output aliases stack state and is
retained in the shared inline implementation and public owner. Natural
non-float-first conversion now reduces83/27 to83/2; a genuine Stack-member probe
does not change the remaining encoding gap. No exact credit is granted.

Reference values>=0 address frame-relative bytes. Integer-1 and float-1 request
a typed pop; other negatives call real manager slots. Raw integer reference
underflow retains-1; integer argument underflow instead retains its argument
index; float argument underflow retains that index's bit pattern. There is no
invented common zero fallback. Destination lookup has no stack-pop special case.

Frame entry copies source f/g versus integer operands and destination f versus
integer cells, resolving masked references in the caller's VM. It writes argument
values above reserved return metadata, preserves the actual saved-frame/time/
instruction layout and performs the native subroutine name lookup. It temporarily
changes manager.current. Success restores its previous value; lookup failure
leaves the new current VM published and clears the caller instruction before-1.
No cleanup guard is added to erase this failure asymmetry.

Begin-frame64 retains signed size and capacity behavior, optional prior-frame
push and unconditional frame publication. End-frame41 optionally restores the
previous frame then restores top. Its two residual bytes are ADD-negative versus
SUB encoding; they are not masked, patched or padded into an exact claim.

## Interpreter and scheduler behavior

Execution checks ordered instruction-time versus VM-time and difficulty masks.
It preserves stop, return, frame-call, relative/conditional branch, auxiliary
thread creation/search/flags/clear and host-default operations. Host result-1
yields0 without advancing time. Other processed instructions advance by their
actual unsigned extent; time increases by delta only at the native exit.

Every arithmetic/comparison/logical operation has its own template-instantiated
operand temporaries. Wrapped integer arithmetic, signed division/remainder,
ordered floating comparisons and raw typed-pop behavior are explicit. No new
divide-by-zero, empty-stack, destination-null or instruction-readiness guards are
introduced. Opcode85 is particularly easy to misread: native `NEG EDX` negates
the DWORD representation of a converted float and pushes it as type f. It is
not FCHS or floating subtraction. Source preserves that integer bit operation.

Geometry and clock operations retain actual argument evaluation/publication
order. The squared-length operation rounds both fetched coordinates to float,
resolves the output pointer, then computes/stores the result; it does not compute
before the pointer callback. Relative-angle inputs and delay preserve native
intermediate handling. The trace operation keeps the actual1024-byte allocation,
string copy/search loop, reference resolution/conversion and free, even though
its called trace entry is RET-only. Integer-to-double trace promotion avoids an
extra float rounding. Original bounds/failure behavior is not replaced.

The scheduler handles embedded main first, snapshots each next node before
execution, and publishes current VM. Main failure returns-1. Auxiliary failure
deletes the actual current VM, unlinks/deletes its node, then continues. Success
restores embedded main. Stop-all scans auxiliary nodes only and snapshots next
before clearing instruction; FindThread includes the sentinel/main node.
Subroutine search126 keeps native signed binary search and unsigned byte string
ordering, returning body+16 or null.

## Compiler evidence, origin scope and cold proof

A grouped-operation baseline emitted3,382 interpreter bytes. Per-operation
instantiation brought a first model to7,125. Recovering the real pop implementation
corrected output/tag alias order and changed code generation; separating the
remaining branch/thread/unary groups restored all61 dispatch entries. Current
real-trace candidate6,993/5,880 remains open, including a64-byte-aligned EBP
frame versus native ESP frame120. A controlled `/Zp4` probe changed none of the diagnostics and was
rejected; canonical `/O2 /Ob1 /GL` remains. No alignment/register/byte injection
was introduced. A later private double-to-float-temporary probe also retains
alignment64, produces6873/5934 against the preceding source and risks a changed
rounding point; it is rejected. Real Stack members for relative address and
SetTop closed their five/one differences without assigning a fake calling convention.

New reviews cover16 newly reviewed source owners and six still-source-open
neighbors: program installation513, manager creation77, polar vector30 and three
math wrappers31/34/31. Six previously reviewed stack/frame owners were rechecked.
Program installation validates SCPT/version1 and merges sorted named subroutines;
its full513-byte source and real virtual contract are now in
[SECONDARY_PROGRAM](SECONDARY_PROGRAM.md); the derived callback is now fully
reconstructed in [SECONDARY_EXTENSION](SECONDARY_EXTENSION.md), while constructors
remain source-open. The new83-byte pop is
bounded by RET and CC neighbors with no interior entry. Custom script roles,
format magic and generic math/stack wrappers do not establish original game,
header or library authorship. All28 origins remain indeterminate.

The canonical `build/match-linked/SecondaryScript` family contains nine complete
public primary-TU contributions/296 bytes. Exhaustive decoding finds no address
fields; every byte agrees. All nine passed replay after the header/inline
changes. Wider trace-declaration dependencies are recorded in
[SECONDARY_EXTENSION](SECONDARY_EXTENSION.md).

## 2026-11-14: RestartSecondaryScript (45DD50)

45DD50 is the uncalled dead copy of `SecondaryManager::Restart(name)`: native
inlines `current->instruction = FindSecondarySubroutine(program, name);
current->time = 0` in `EnterSecondaryScriptFrame` (45B7F0, through
`owner->current`) and twice in `UpdateSecondaryActorState`. Defining
`Restart` inline in `SecondaryScript.hpp` and using it at those sites emits a
28-byte copy from the script TU, but VC9 passes `name` in EAX where native
uses ECX (6/10 instructions aligned), with or without the actor-update uses.
The change was reverted; find what fixes the parameter register first.

## 2026-11-14: stack pop/frame dead copies

`PopSecondaryValue` 45DC80 and `EndSecondaryStackFrame` 45DD20 are exact.
Both are uncalled. The pop is an inline function used by the interpreter's
pop wrappers, so the script TU emits its dead copy. The key detail is native's
`add ecx,-4`: of ten decrement spellings only "test the decremented value,
then decrement the member" produces it,

```cpp
if (stack->top - 4 < 0) return -1;
stack->top -= 4;
```

whereas computing `top - 4` into a local first, `top += -4`, `Add(top, -4)`
or `top + -sizeof(DWORD)` all give `sub ecx,4`. The frame pop uses the same
form (`if (top - 4 >= 0) { top -= 4; ... }`). With the inline pop the
interpreter candidate is 7193/7093 bytes but aligns more instructions
(819, from 774).

`PushSecondaryValue` 45DC30 (called, non-exact) is one instruction off: native
forms the slot address (`add ecx,eax`) before storing the value, VC9 folds it
into `mov [eax+ecx],edx`. `memcpy`, a direct `DWORD` store, a slot pointer
local, reading the value first, `&data[top]` and a `SecondaryValue` union
assignment all give the folded form.

### Exact VM float destination (2026-12-11)

The 45D740 indexed destination now uses the actual operand reference
for its ordered comparison and conversion, then the typed stack base
and combined frame-relative offset. This avoids a copied float local
and restores the native operand reload, EDX VM/ECX index, three return
paths and 38 instructions. Both calls to 4864E0 are independently
bound; the complete 89-byte primary-TU cold comparison has zero
differences. Eight script/stack units and the host real reader pass.
The remaining 43 existing shared-source consumers are pending. Evidence:
.analysis/gpt-web-20261211-resume8/vm-dest-strict.json, vm-dest-cold.log
and dest-trial.log.

### Exact integer and float reference readers (2026-12-11)

The integer reference reader uses the typed stack base before adding
its frame and operand offsets. The float reference reader explicitly
handles the equality-to-minus-one typed pop before its global virtual
lookup. The complete 100/145-byte primary-TU contributions match
all four independently identified fields, including the -1 constant
and truncation calls. The new dynamic probe uses the real fallback
value readers; it is not a claimed original call site. All 14 selected
units in four contexts pass, including 12 existing exact consumers.
Other shared-source consumers still require cold replay.
Evidence: .analysis/gpt-web-20261211-resume9/ref-cold.log and
read-secondary-{int,float}-reference-strict.json.

### Exact integer destination pair (2026-12-11)

The VM and host integer destinations at 45D710/417D90 now use a
const reference to the actual operand, plus the typed frame-relative
address. This restores both native ADD operand encodings without
changing the negative-reference virtual lookup or null-mask path.
The complete 48/61-byte primary-TU cold proofs have no address fields
and zero differences. Fourteen existing scoped exact consumers pass;
other shared-source contexts remain pending. The dynamic two-input
probe is not an original call site. Evidence:
.analysis/gpt-web-20261211-resume10/int-dest-cold.log and
secondary-{int,host-integer}-destination-strict.json.

### Float argument operand and pop lifetime (2026-12-11)

The 45D550 float argument reader retains the actual operand reference
for native in-place zero/minus-one comparisons and later conversion
loads. The typed pop is handled before the global virtual lookup,
with a union initialized to the incoming index bit pattern so
underflow retains the original bits. The cold primary-TU candidate
now aligns all 66 native instruction mnemonics, retaining the native
EAX VM/ECX index convention and all four exits. An extra four-byte
index save remains (179 bytes/67 instructions versus native175/66),
so this is not exact. The real dispatcher retains its previous full
owner metrics and call multiplicities; six already exact host
reader/destination bodies remain identical under their field bindings.
Sixteen small-context and four wide-context exact units pass. Other
shared-source consumers remain pending. Canonical frontier:
read-secondary-float-argument. Evidence:
.analysis/gpt-web-20261211-resume11/argument-cold-disasm.txt,
argument-wide-disasm.txt, float-argument.log and argument-affected-{small,wide}.log.

## Retained manager-level operand adapters

The 40FD60/40FDC0/40FDF0 entries receive the script manager directly,
rather than the enclosing actor. Their common operation suffixes match
the actor counterparts at 417D90/417DF0/417E30, including the actual
integer and float reference destinations 45D600/45D670. The first
adapter shares all 52 subsequent bytes with the actor integer
destination; the indexed adapters preserve the mask and reference
handling with the rebased call/jump fields independently checked.
Actual actor-dispatch calls establish the format-specific relationship.
All six owners have medium-confidence game origin; standalone incoming
references to the manager copies and original TU identity remain open.

The new SecondaryManagerOperandAdapters.cpp uses the existing VM,
stack and manager layouts and actual reference readers. All 55-, 43-
and 51-byte contributions, including both fields, pass scoped cold
strict comparison. Evidence: `.analysis/gpt-web-origin11-20261213/
manager-operands-cold.log` and `operand-adapter-refs.txt`.

### Remaining manager argument adapters (2026-12-14)

The independent retained entries at 0x40FDA0 and 0x40FDB0 select the
current VM from manager +4, then tail-transfer to the float argument
reader (0x45D550) or the float destination reader (0x45D740). The former
preserves the supplied ECX index; the latter selects operand zero in ECX
and passes the VM in EDX. A separate variable-input caller with the real
VM readers retains both private ABIs without register constraints.
Both complete cold primary-TU contributions (8 and 10 bytes) pass with
one REL32 field each. Original nominal class and TU remain indeterminate.
Evidence: `.analysis/gpt-web-20261214/{read-secondary-manager-real-argument,secondary-manager-float-destination}.json`.

## Frame entry and thread start (2026-12-27)

`StartSecondaryThread` (`0x45D7A0`, 147 bytes) is exact. The node is linked by an
inlined insert that takes the list head as a pointer, so native computes
`&threads` once and uses it for every access. `next` and `previous` are cleared in
separate statements, in that order.

`EnterSecondaryScriptFrame` (`0x45B610`) is exact across its full 584-byte
extent. The destination VM is in EAX, the caller VM in EDI, and `skip` is
on the stack. What closed it:

- operands are read through inlined helpers that return either the referenced
  value or the raw one, so the value stays in a register across the branch;
- `caller->owner` and `caller->instruction` are read again at every use, and the
  target type byte is read after the value;
- the payload offset is unsigned, giving `shr edx, 2`;
- the subroutine lookup, instruction and time are stored through
  `owner->current` in an inlined manager helper.

Reuse the zeroed `savedFrame` for the empty stack's first push. Zeroing it
through `memset` alone produces the same `cmp eax, edx` as before; sharing it
with the push gives native `test eax, eax` at `+0x29`. The two zero pushes at
the end still use a separate local. Literal zeros there change six bytes.

The cold `enter-secondary-script-frame-backlog` comparison replays all five
native calls (the two reference readers, `__ftol2_sse`, subroutine lookup,
and trace) with zero differences. All 19 existing exact siblings in the
same cold link, including `StartSecondaryThread`, also pass.
