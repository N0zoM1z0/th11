# Large interpreter: operand storage, evaluation order and dispatch layout

**Current cold comparison:** `RunSecondaryScriptWithPolar` has 43 positioned
and 39 masked differences across 7,093 bytes. The time-word copy and explicit
host receiver preserve all 193 field roles and 61 jump cells. The footer
trace call remains four bytes late, so the full owner is not exact.

The function is the complete 7,093-byte `RunSecondaryScript` owner at `0x45B860`.
At the first checkpoint:
the maintained source recovered the native fixed120 stack allocation in the
actual-caller context, all89 selector bytes and the physical order of all60
explicit opcode arms. The complete candidate is7,013 bytes/5,821 masked diagnostic
differences. It remains non-exact; no bytes are newly credited for this owner.

## Full owner and actual caller

Fresh direct local mapped-text-attested Ghidra review confirms the sole incoming
call45D443 from UpdateSecondaryScripts. Existing full1783-instruction/code/table
review remains authoritative:6,759 code bytes, one alignment byte,61 dispatch
cells/244 bytes and89 selectors. No dispatch data or trailing bytes are cropped.

The older independent-helper probe directly invoked both Run and its updater.
That diagnostic context gave the maintained old source6,993/5,880 with dynamic
64-byte stack alignment. Routing Run through its only observed caller instead
makes the same old source6,945/5,920 with a fixed128 allocation. Thus64 alignment
is context-dependent; a real double argument does not by itself require it.
A small static compiler isolation with an unresolved ordinary variadic boundary
also passes a QWORD without dynamic alignment. No runtime harness is involved.

The new probes/secondary-interpreter-context.cpp keeps the real independent
helper inputs but reaches Run through UpdateSecondaryScripts. It uses the same
VC9 /TP /O2 /Ob1 /Gy /MT /Isrc /EHsc /GL profile, primary SecondaryScript.cpp and
entry SecondaryInterpreterProbe@32. Original TU ownership remains unknown.
The established helper probe and every /GL owner are retained unchanged.

## Source changes grounded in the full function

The earlier caller/trace checkpoint established the following layout baseline.

Native case30 trace is the final opcode arm, after the geometry operations.
The native layout also groups thread/frame operations, integer arithmetic,
floating arithmetic, integer comparisons, floating comparisons and logical/math
operations in a different order from the previous C++ switch. Reordering the
existing case blocks recovers the native physical order for all60 explicit arms.
A source audit verifies every opcode body is unchanged; selectors remain all89
bytes equal and the dispatch still owns61 cells.

The native trace first selects output format, then reads an integer or real value.
The source now follows that structure through a typed inline helper. Each format
keeps its own reference resolution: the two native format paths each have an int
and float reference call. Seven trace calls, malloc/strchr/free, the integer
conversion and the actual QWORD floating argument remain. No debug behavior is
ablated, no integer argument substitutes for a double, and no fixed format or
fabricated calling convention is introduced.

With both changes in the actual-caller context, that complete cold candidate is
7,033 bytes and naturally uses sub esp,120 without an EBP frame or dynamic stack
alignment. Both RET4 paths match. The original independent-helper context
happened to emit7,093 bytes but still aligned64; that numerical size coincidence
is not an exact match and is not used as acceptance evidence.

## Operand storage and angle evaluation

Fresh direct Ghidra owner review and independent full-code decoding distinguish
arithmetic operand storage from predicate/bitwise result storage. Native integer
arithmetic50/52/54/56/58 updates the left operand and passes that object's address
to PushSecondaryValue. The old inline helper passed every result by value through
PushInt, introducing a separate temporary. The maintained arithmetic now updates
left with the same wrapped add/subtract/multiply and signed divide/remainder.

Integer predicates and bitwise75/76/77 retain a distinct result object and pass
its address directly. Logical73/74 now each have one physical push and use result
slot18, as observed natively. Arithmetic50 no longer joins the integer-comparison
push tail, and52/58 no longer share a push. The native integer-comparison and
floating-comparison shared tails are both retained. All32 native and31 candidate
push sites are accounted for by opcode traversal; no unmapped push is hidden.
Unary84 now negates and publishes the popped object itself, though its remaining
branch layout and stack slot are still wrong.

Native87 snapshots endX/endY as doubles, rounds and pushes the X difference, then
reads the Y argument. The old separate x/y locals read both arguments before
either call argument was pushed. A natural nested angle-call expression recovers
the observed X-push-before-Y-read order in pinned VC9. The final float is still
rounded before destination lookup. Direct destination assignment was rejected:
it splits the shared tail but moves that lookup before the math call.

Only direct switch bodies84/87 and the integer-operation inline helper change.
The complete cold result is7,013/5,821 versus previous7,033/5,779. The full masked
diagnostic is worse, not an overall byte-match improvement; adoption rests on the
reviewed operand addresses, evaluation order and per-opcode call topology. Fixed
120 allocation, both RET4 paths,60-arm physical order,61 dispatch cells, all89
selector bytes and the full trace/reference call contract remain intact.

## Remaining concrete codegen differences

The native main VM lives in EDI and instruction/cursor work uses ESI; the current
candidate exchanges those roles and delays the EDI save. Typed stack-pop arithmetic
and stores still differ. There are130 native direct call sites versus128 candidate
sites, and one virtual host callback each. The full per-target audit differs only
at PushSecondaryValue32 versus31 and SecondaryFloatDestination6 versus5.

The two missing physical calls are now localized: native84 has separate
float-converted and raw integer negate/push paths, while the candidate merges
them; native82/87 each publish through a float destination, while the candidate
shares that tail. Logical73/74 each have one push in both images. Native endY
uses double slot20 versus candidate18; unary84 uses58 versus candidate3C.
The next work is these branch/lifetime differences and register allocation
inside this complete owner, not a new leaf-function search.

The next context investigation finds the real actor host at412E30 owns16,556
bytes and directly contributes83 integer/107 float argument-reader calls.
Its complete tables, branch reachability, vtable adapter and EH frame are now
reviewed; it has no maintained source in the current diagnostic. See
[HOST_DISPATCH](SECONDARY_HOST_DISPATCH.md). This motivates reconstructing its
full source, not assuming its presence would automatically close Run's gaps.

Moving trace alone to the end gives6,985/5,787 in the old helper context. A separate
/GL trace TU produces the same result and does not remove alignment. Native-order
source before typed trace gives6,889/5,925 in the actual-caller context with128
allocation. Changing advance to int, splitting the top local or using signed top
arithmetic leaves7,033/5,779 unchanged. None of those extra variants is adopted.

Further private ordinary-C++ hypotheses are also not adopted: explicit integer
case expansion, live argument-pointer reads, a float-result reference helper,
a return-value pop wrapper, a union operand and visible math support do not close
the remaining paths. Making Run an ordinary VM member leaves the main result
unchanged; making argument accessors members gives7,077/5,767 but changes the
frame to128 and still keeps the wrong VM register. Neither establishes original
class ownership. Removing the explicit reference-index mask gives7,041/5,843
and does not solve allocation; the maintained well-defined wrapping is retained.

## Recover the two missing result calls before tuning stack slots

The current wide `RunSecondaryScript` baseline is 7,085 bytes against 7,093
native, with 191 linked fields. All 89 selector bytes agree, but only 22
opcode entry offsets agree. A warm relink of the committed reader reproduced
the entire baseline body byte for byte from the cold scalar-tween snapshot.
The later 13-difference dispatcher cold context preserves all 7,085 bytes
after field normalization and all 191 field roles.

* In opcode 84, separating the converted-float result from the raw integer
  result and rereading the stack top restores both push sites and the native
  107-byte width. Three linked calls and two common-loop exits can be replayed;
  38 bytes still differ, including the choice of result slot and scheduling
  in the raw path. Overlapping the result storage with a union does not remove
  those differences.
* Opcode 87 can recover the native 111-byte width and its own destination call
  without losing the X-push-before-Y-read order. Changing the publication in
  **82** to a copy of the rounded float keeps C2 from folding the two tails.
  In 87, replay of its six calls and one loop exit leaves just seven bytes:
  five VM-register operands and the two uses of the end-Y spill (`0x18`
  instead of `0x20`). Copying in 87 itself uses an integer store instead of
  the native x87 store. Widening the result in 82 is another way to split the
  tails; a local result union in 87 instead introduces a long spill and reload.
* A stack pointer cached across switch arms moves the VM to EDI, but C2
  changes the private entry from EAX to a stack argument. The first general
  register pick changes from ESI to EBP in byte-identical debugger relinks.
  A case-local stack alias leaves the baseline unchanged. Recover EDI while
  retaining native `mov edi, eax`; the register name alone is not the fix.

The native-width probes compose, but their complete owner is 7,121 bytes
with only 22 native entry offsets. The source and ledger stay unchanged.
Local logs and scripts are under `.analysis/script-run-dec20/`, including
`result-window-replay-composed.log` and `vm-color.log`.

## Most remaining width shifts come from operand storage

The arithmetic arms distinguish two uses of a popped operand. Float arithmetic
51/53/55/57 writes back to the left operand before pushing it. For integer
54/56/58, the converted second operand reaches the arithmetic in EAX without
being stored into its stack home first. Returning that value while retaining
its raw operand object for the final push restores all three native widths.
In 78, publishing the original value directly instead of passing it through
`PushInt` restores the native 44-byte width.

In the combined probe, opcode 84's separate converted result retains the
native `0x120` frame and moves the right operand of 59 over the disp8 limit,
restoring 12 bytes there. This brings 40 of the 89 opcode entries
to their native offsets (counting entries that share code). The 7,109-byte
owner has 193 linked fields. Only 68 and 30 have non-native physical widths:
68's left operand is at `0x80` instead of `0x7C`, adding 12 bytes across four
operands, and the trace arm is four bytes long. An overlapping result in 84
fixes 68's length but shrinks the frame to `0x118` and makes 59 short instead.

The stack-packing trace compares byte-identical debugger relinks of the
separate and overlapping 84 results. The separate result does not create
another color: both layouts have 67. Instead, removing the seven-use `_slot`
changes the order of the 4- and 8-byte colors and the gaps between them. Most
arithmetic homes move four bytes to the other side of their native slots.
This accounts for the 59/68 width trade; rewriting those comparisons in
isolation did not fix it.

In `next-composite-home-trace-both`, sharing a numeric operand between trace
and 87 moves 87's end-Y spill to the native `0x20`. After six linked fields and
one loop exit are replayed, only the five VM-register operands differ in the
111-byte arm. The full 7,109-byte candidate still has the two width gaps and
the EAX-to-ESI entry. The diagnostic checks the order and targets of all 130
calls and all 63 local fields; a matching arm does not repair the full owner.
The owner and the independent reader are unchanged in maintained source.

## The VM register choice is already fixed before scheduling

Resolved on 2026-12-27: the cause was the private convention of
`EnterSecondaryScriptFrame`, not this function. The trace below is the earlier state.

In a byte-identical debugger relink of `next-composite-home-trace-both`,
follow the `self->time` load and the first instruction-difficulty read back
through C2's operand nodes. The global VM color is selected at priority 463
and gets ESI. ESI and EDI both have cost `-1` at that decision; the later
instruction color (priority 94) gets EDI. Native makes the opposite assignment
while still receiving the VM in EAX. Rearranging the two register saves is not
enough: the allocation is already wrong before final scheduling.

Declaring `typeOffset` outside the trace arm, initializing it at switch entry,
or carrying it in a one-field struct leaves the `+4` trace and `+12` comparison
widths. Direct scalar expansion of 68 also leaves both gaps. A named comparison
result gains one byte in the full positioned difference count (3,128 to 3,127),
with the same shifted arm offsets; an array or aggregate moves size between
six otherwise width-matching arithmetic arms. These controls favor changing a
real operand lifetime or interference rather than reshaping declarations.
Logs: `.analysis/script-run-dec20/entry-register-origins.log`,
`type-offset-and-gt-controls.log`, and `type-offset-and-gt-owner.log`.

## Share the time and geometry scratch with trace

The native time adjustment (83) and squared-distance arm (86) both use the
`+0x20` home already seen in the trace and angle arms. In 83 this is the double
previous time, spilled before pushing the read-helper argument (so its store
addresses `+0x24`). In 86 it is the first float coordinate; the two double
squares use `+0x10` and `+0x18`. Direct Ghidra span reviews confirm these uses.

Expanding all six floating comparison arms and spelling the reversed but
equivalent relations restores the native widths of 68 and trace in one link.
The same relation changes in the template do not. This gives a 7,093-byte
owner, but shifts three arms: 83 and 86 grow six bytes each, while 52 shrinks
by twelve. Sharing the actual time and coordinate homes with the existing
trace/angle scratch restores all three of those widths. In the resulting
7,081-byte link, **59 is the only arm with a different width**: its right
operand is at `+0x7C` instead of `+0x80`, shortening four displacements.

The 7,081-byte link retains all 89 selector bytes, the order and targets of
all 130 direct calls, and all 63 local fields. It is a better layout control,
not a closer positioned byte match: only 29 selector entry offsets agree.
The byte-identical C2 relink still packs 67 colors, but the trace type offset
has its own four-byte color and the frame shrinks to `0x118`. Its home is
`+0x28` instead of native `+0x30`; all four shared numeric uses get native
`+0x20`. The next shape needs to grow the frame and recover 59 without
moving the 68 right/left operands both onto the same side of the disp8 limit.
The byte-identical stack trace identifies three neighboring equal-weight colors:
68 right (`+0x78`), 59 right (`+0x7C`), and 68 left (`+0x80`). Native uses
`+0x84`, `+0x80`, and `+0x7C` for those roles respectively. Growing the frame
alone will not recover the layout. Sharing a second numeric scratch between the
83 conversion input and 87's X endpoint gives 58 native selector offsets, but
trades the width gap for multiple shifted arithmetic windows.
Evidence: `.analysis/script-run-dec20/relation-{shared-owner,native-spill-homes,stack-colors}.log`,
`relation-second-native-scratch.log`, and `relation-59-68-slot-order.txt`.

## Changed-source proof and limits

Recursive current linked/COFF contracts select27 prior exact units depending on
SecondaryScript.cpp. All pass cold with current source/header/support/tool/producer
and PE/MAP/PDB receipts:1,027 bytes/22 exhaustively replayed fields, full complete
public primary-TU ownership and zero byte differences. Maintained source/header/
support hashes remain frozen through those builds and the separate actual-caller
cold diagnostic. No unrelated unit or full cohort is replayed.

The reviewed complete owner includes all tables, direct targets/multiplicities,
callbacks and returns. Per-opcode CFG analysis distinguishes native sharing
from extra candidate sharing. Original types and TU ownership remain open.

## Arm shapes confirmed by block-length comparison (2026-12-22)

The candidate's switch blocks are already in native order, so comparing each
block's length with the target isolates source differences one arm at a time.
Four shapes came out of that:

- float arithmetic (`51/53/55/57`) writes the result into the left operand and
  pushes it, like the integer arithmetic;
- opcode `78` pushes a separate copy of the value taken before the decrement;
- opcode `87` stores the angle result without a named local, which also stops
  VC9 from tail-merging it with opcode `82`;
- the trace arm reads each referenced operand through a by-value inline helper,
  so the value stays in a register across the conditional read.

Opcode `81` calls its own polar copy at `0x45D890`
(`SecondaryScriptPolar.cpp`, exact). Remaining length differences are the
popped integer's register in `54/56/58` (two bytes each) and `84` (the native
arm duplicates the negate-and-push tail because the converted value never
returns to memory), plus stack-slot width in `30` and `59`. The VM still lives
in ESI where native uses EDI; loop-head spellings do not change that.

## Frame and popped-integer forms (2026-12-24)

Three source forms bring `RunSecondaryScript` to the native length:

- `54/56/58/84` take the converted value from a helper that returns it and
  leaves the raw word in the operand object, which then carries the result.
  VC9 drops the dead store of the converted value, as native does.
- The polar result of `81` is a three-component vector with only `x` and `y`
  written. The unused member restores the `0x120` frame.
- The trace arm reads its type byte as
  `instruction[length + typeOffset + 0x14]`, which adds the two indices before
  the instruction base.

The residue is stack-slot order, a few store/`lea` orders, the prologue push
order and the point where the trace arm rematerializes its `0` and `1`.
Operand declaration order, the negate spelling and the trace loop's
declarations do not move it.

## Only stack reads are left (2026-12-27)

The VM is now in EDI and the prologue matches. Our old
`EnterSecondaryScriptFrame` took a parameter in EDI, so its call site needed
`mov edi, esi` and kept the VM out of that register. With the native convention
(EAX, EDI and one stack word) the count fell from 534 to 208.

The remaining differences are:

- the index order of reads through `stack.data + top`, such as native
  `[esi+eax]` against our `[eax+esi]`. Which side is wrong changes from arm to
  arm, as expected when operand order depends on temporary ids;
- opcodes `54/56/58/84`, which pop through `PopIntValue`: native keeps `top` in
  ECX and the value in EAX, ours uses EAX for `top`, and `54/56/58` also permute
  the slots `+0x4C/+0x50/+0x54`.

The four arms share one helper.

## Keep the popped value across the type read

In `PopIntValue`, copy the integer interpretation of the popped word to
`result` before moving the stack top past the type word. Convert to an integer
only if the type is `f`. This keeps the word in EAX and the stack top in ECX,
and makes the non-float branch skip the reload used by the underflow path.
Moving the snapshot after the second decrement adds instructions instead.

The cold interpreter stays at 7,093 bytes and goes from 208 to 134
field-masked differing bytes. The rewrite removes 81 differences and adds
seven base/index swaps elsewhere. All 130 external fields and 63 local
fields are unchanged from the previous candidate, and `UpdateSecondaryScripts`
passes its own cold exact comparison.

Opcode `84` now matches once its three calls are paired. In `54/56/58` the
pop and arithmetic register roles match, but their operand homes are still
cyclically permuted: native `0x50/0x54/0x4C`, candidate `0x54/0x4C/0x50`.
Start with those homes before changing the common stack addressing. The
neighboring float-negate arm and the trace tail's zero/one setup at `+0x19F0`
also still differ; at the trace tail, field masking hides part of the call
schedule difference.

## Integer argument reader

`ReadSecondaryIntArgument` (`0x45D4B0`) has a complete 146-byte contribution.
Strict replay binds the sole call (`__ftol2_sse`, REL32 at `+0x6A`). The two
remaining bytes are `+0x52..+0x53`: the second stack decrement emits
`sub esi,4` instead of `add esi,-4`. Offset rewrites did not improve it;
walking the stack record with a pointer lengthened the body, and assigning
the top inside the address expression kept 146 bytes but left four
differences. Keep the current source rather than repeating those forms.
Evidence: `.analysis/interpreter-last/int-reader-configured-strict.json` and
`int-reader-{value-and-tag-offsets,record-pointer,guard-and-word-publication}.log`
in the same directory.

Deriving both offsets from the original top produces `lea esi,[ecx-8]`
for the tag offset. The reader keeps its extent and lone linked field, but
now has three differences instead of two. Direct signed addition by `-4`
and forming the tag pointer relative to the stack data both retain `sub esi,4`.
Evidence: `.analysis/interpreter-last/{int-reader-initial-top-goal,int-reader-decrement-op-goal}.log`.

## Track stack homes separately from the trace tail

The current frame is `0x120`, like native. The trace type offset occupies
`+0x2C` instead of native `+0x30`; opcode `85`'s converted word uses the
opposite swap. Opcode `50` uses `+0x34` instead of `+0x44`. Moving the three
multiply/divide operand objects into the dispatcher or their individual cases
made the owner four bytes longer without fixing the homes. Scalar, union and
reference forms tied the 134-byte baseline; folding into one left operand
moved differences between arithmetic and branch arms rather than removing them.

Advancing all three numeric trace cursors together in `TraceArgument` leaves
7,093 bytes and 132 masked differences in a warm link. It fixes two unrelated
stack-address operands at `+0x117B` and `+0x11BA`, but neither the trace counter
home nor the zero/one rematerialization at `+0x19F0`. Keep this as a private
allocation lead rather than cold-replaying the shared script TU for two bytes.
Deriving one counter from the others or returning early from the trace loop
made the complete comparison worse. See
`.analysis/interpreter-last/{arithmetic-pop-storage,arithmetic-operand-lifetimes,trace-cursor-mutation,trace-derived-counter,trace-terminal-edges}.log`.

Expanding integer add (`50`) in its own case ties the 132-byte warm result,
but does not move the left operand from `+0x34`. It fixes five base/index
encodings in other opcodes and reverses three others. Combining that source
form with the trace cursor advance still gives 132 differences rather than
130. Giving `51/55` separate scopes, expanding any one of `54/56/58`, or
changing the trace's offset types did not improve the full comparison. The
stack homes remain the next problem, not the spelling of the add itself.
See `.analysis/interpreter-last/{sum-and-product-operand-homes,scoped-mul-div-operands,trace-cursor-index-types}.log`.

Putting all three trace counters in one cursor moves opcode `85`'s operand
from `+0x30` to its native `+0x2C`. It does so by moving the trace counters
to separate spill slots: the frame grows from `0x120` to `0x128` and the
trace arm grows from 506 to 528 bytes. Wrapping only the type offset in a
one-word object keeps the 506-byte arm but leaves both homes unchanged.
Having the negate write through the address passed to `PushSecondaryValue`
also ties the baseline. Keep the scalar trace counters and look for the
home swap without adding spill slots.

Evidence: `.analysis/interpreter-last/{negated-result-and-cursor-arms,trace-type-offset-object-homes,negate-store-and-push}.log`.

### The arithmetic colors have equal weight

A read-only C2 relink reproduces the complete ordinary interpreter byte for
byte. Opcodes `54/56/58` each have their own four-byte left-operand color,
all at weight 5. Reordering the helper definitions leaves their offsets
unchanged. Rotating the case selectors to `56/58/54` rotates both the code
bodies and their slots: the left operands then have the native homes, but
all three dispatch destinations move. Adding labels between the selectors
and the bodies does not separate those effects. Packing the three typed operands
in declaration order or native slot order adds four bytes. Separate caller
locals also grow by four; the helper boundary does not preserve the current
frame layout. See `.analysis/interpreter-last/typed-wide-integer-operands.log`.

The trace type offset and opcode `85` each have a four-byte color, at
weights 7 and 6 respectively. They are distinct colors, so their swap
requires a different live range or weight, not a split of a shared slot.
Returning the next type offset from the typed printer leaves them in place.
Evidence: `.analysis/interpreter-last/{c2-stack-colors,c2-stack-colors-run.log,arithmetic-operation-order-left-homes.log,arithmetic-selector-order.log,trace-offset-return.log}`.

Putting the negate word and trace type offset in one two-field dispatcher
record does put them at native `+0x2C` and `+0x30`. Initializing the offset
before the other counters also restores the trace's setup order. The 7,093-byte
control retains all 89 selectors, but wider displacements in other pops move
six dispatch destinations and leave 1,402 masked differences. Opcode 85 still
reloads the raw word instead of bypassing the converted/underflow reload.
Keep the two-home result as a diagnostic; recovering it with independent
colors would avoid disturbing the other arithmetic arms.
Evidence: `.analysis/interpreter-last/{packed-trace-pair-homes.log,trace-pair-initialization-order.log,float-negate-reload-edge.log}`.

## Let the trace loop carry the search result

In a warm VC9 RTM link, carry the last `%` search result into the loop test as
`percent && cursor`. This restores the zero/one setup before the final trace
call and puts the `free` call at its native offset. The scratch pointer still
loads before the trace call rather than after it, and the default virtual call
changes registers. The complete 7,093-byte comparison drops from 142 to 136
positioned differences after replay of 130 external and 63 local fields; the
trace tail itself drops from 23 to 14. The arithmetic homes are unchanged.

Testing `cursor` first in the same loop grows the owner by eight bytes.
Returning the scratch buffer to the caller for `free` does not improve on
`percent && cursor`; moving both final calls to the caller is worse. Keep the
132-masked-difference form private until it can be combined with a larger
improvement. Applying it by itself would require cold replay of 82 exact
consumers in 44 contexts.

Combining the completion edge with the typed reader's cursor advance keeps
all 89 selectors and 61 table targets at their native offsets, with 130
masked differences. A separate scope for integer add (`50`) instead of the
reader advance also gives 130; combining all three doesn't help. Both
130-byte residuals become 134 after replaying the 193 field roles, down from
142 in the current cold link. The default virtual call still exchanges EAX
and EDX; using a named receiver or testing the return through a switch does
not recover it.

Expanding divide and remainder in their cases leaves the arithmetic arm
widths and the three extended left-operand homes unchanged. The four extra bytes are elsewhere:
both trace type reads switch from a two-byte `ADD` to a three-byte `LEA`,
and alignment before the dispatch table adds two more bytes. Changing the
trace type index spelling does not undo that register choice. This rules out
an extra arithmetic spill as the cause of the 7,097-byte control.

For the jump conditions in opcodes 13 and 14, forming a displacement from
the VM base still leaves the raw-word SIB operands swapped. Converting the
word in the caller's result cell preserves the 7,093-byte extent and the
134-difference replay; a separate raw-word local grows the contribution by
four bytes. Applying the displacement change to the shared pop instead
raises the residual to 143. Keep the in-place conversion when testing these
loads; see `.analysis/interpreter-last/branch-word-in-place-positioned.log`.

An explicit copy loop indexed by the source cursor produces the same trace
copy as `strcpy`, including the swapped base/index at `+0x1864`. Using an
integer address displacement moves the initial subtraction before the input
cursor assignment and leaves 138 positioned differences. Keeping the raw
allocation separate from the byte view still gives 134, including 14 at the
trace tail. Testing the host callback status after the switch also leaves
the default virtual-call registers exchanged. Keep `strcpy` and the direct
virtual call. A destructor scoped only to the footer, whether it holds the
pointer by value, by reference, or as a reference to the first byte, also
leaves 134 positioned differences and all 14 at the trace tail.
See `.analysis/interpreter-last/{trace-copy-loop-fields,trace-copy-address-fields,dispatch-status-at-advance,trace-release-after-output-fields}.log`.

### Moving the right pop does not move the left operands

Using the verified `update-secondary-scripts` support objects reproduces
7,093 bytes and 134 positioned differences for the private control. Popping
the right word in the caller for `56`/`58` or all of `54`/`56`/`58` keeps each
arm's extent and left stack home. The full owner grows by four bytes: two
in the trace arm and two in final alignment. The result-lvalue form has the
same layout. Evidence:
`.analysis/interpreter-last/{arithmetic-right-call-boundary,arithmetic-right-call-boundary-homes}.log`.

In the 134-byte comparison, `85` accounts for 20 differing bytes and trace
for 21. Retaining the current type offset across a trace call ties the
control; computing the next offset early grows the owner to 7,105 bytes
without swapping either home. Passing opcode `78`'s old-value address into
the decrement helper leaves its eight differing bytes intact and adds four
elsewhere. Keep these edits private. Evidence:
`.analysis/interpreter-last/{right-boundary-control-residual-by-opcode,trace-offset-snapshot-fields,trace-offset-snapshot-homes,post-decrement-call-argument-fields}.log`.

### An inline dispatch wrapper changes arithmetic, not dispatch

Wrapping the default virtual call in an inline function returning `int`
leaves the call's swapped EAX/EDX roles intact, whether the wrapper takes the
manager by pointer or reference or takes the VM. The full 7,093-byte warm
comparison improves from 134 to 132 positioned differences after 193 field
roles are replayed. The gain is elsewhere: three arithmetic operand bytes
match and one previously matching SIB changes. A wrapper returning `bool`
ties the control. Jumping straight to the shared success advance emits the
same body after field replay; duplicating the advance explicitly shrinks the
owner by four bytes. Keep the direct virtual call in tracked source.
Evidence: `.analysis/interpreter-last/{dispatch-inline-aligned-fields,dispatch-inline-return-boundary-side,dispatch-inline-replayed-deltas,dispatch-success-advance-edge-fields}.log`.

The frontier manifest now records all 193 native fields: 130 direct calls,
the two dispatch bases, and 61 jump-table entries. In both complete warm
controls every table destination matches. The second trace call is emitted
at `+0x19F9` instead of `+0x19F5`, so the native field layout still fails
strict comparison. Replaying that one call at its candidate site reproduces
134 and 132 positioned differences without moving any table destination.
See `.analysis/interpreter-last/{reviewed-native-fields,reviewed-native-strict-tail}.log`.

In opcode 78, keeping the original word's address as an inline helper result
still puts its `LEA` after decrement and store, in EAX. Across the full owner,
using that helper or either spelling of unsigned decrement adds two to six
positioned differences to the 132-byte control. The local eight-byte residual
is unchanged. See `.analysis/interpreter-last/{op78-resume-side,decrement-address-and-result-fields}.log`.

Passing the plain text as a trace argument introduces a format-string address
field absent from the native body. The escaped-percent control retains all
193 fields and the correct extent, but moves the tail one byte later without
fixing the completion load. Keep the existing calls; see
`.analysis/interpreter-last/{trace-text-argument-role-counts,trace-text-escaped-percent-tail}.log`.

Keep the default host call in ordinary virtual-call syntax. Calling through
`&SecondaryManager::ExecuteInstruction` makes VC9 emit a direct call to a
virtual-dispatch thunk instead of the native inline vtable load, even though
the total extent is still 7,093 bytes. Writing the multiply, divide, and
remainder results straight into their popped words ties the 132-position
warm control after all 193 fields; it does not fix the left-operand homes.
See `.analysis/interpreter-last/{default-member-indirect-window,arithmetic-typed-operand-epochs}.log`.

Moving the empty trace body to a separate `/GL` translation unit or marking
it `noalias` each leaves the 132 positioned differences and the 14-byte
trace-tail residual unchanged. Putting it in a normal COFF object instead
produces 7,089 bytes: VC9 swaps the zero and one registers at entry and
changes the rest of the dispatcher. Keep the trace visible to LTCG.
The int reader also grows or shrinks away from 146 bytes when it uses the
real stack setter or getter instead of the direct stack accesses. Neither
boundary explains the remaining subtraction encoding. Evidence:
`.analysis/interpreter-last/{trace-translation-unit-boundary,int-reader-stack-accessors}.log`.

A fresh warm link with the verified `update-secondary-scripts` support and
the real polar object reproduces 142 positioned differences for maintained
source and 132 for the inline-dispatch control, after all 193 field roles
are replayed. Typing the trace allocation as `char[1024]` or a struct holding
that array does not move the second call from `+0x19F9`; explicitly clearing
the cursor on the final scan ties it too. The native call is at `+0x19F5`.
Changing the buffer's type is not the missing scheduling constraint.
Evidence: `.analysis/interpreter-last/{trace-buffer-layout.log,goal-trace-buffer-positioned.log}`.

The cold `RunSecondaryScriptWithPolar` link retains the real polar callee
and drops nine lower-level rendering supports. Its 45-support graph
reproduces the full 7,093-byte body and 134 masked differences. All 193
field roles replay with 142 positioned differences; the trace and free
operands remain at `+0x19F1` and `+0x19FB`, five bytes early. The exact
`UpdateSecondaryScripts` owner keeps its separate cold graph. Actor-dispatcher
support gives 767 masked differences, and the actor-state and debug contexts
give 855, without improving the extent. Grouping the float operands into a
pair changes unrelated homes and worsens the comparison.
Evidence: `.analysis/interpreter-last/{real-polar-graph-scope-cold-goal30,verified-script-and-actor-contexts-goal25,float-operand-pair-homes-goal30}.log`.

In the same verified-donor graph, passing the footer trace function by
pointer or reference to an inline wrapper leaves the 132-position residual
and the late call unchanged. A static function alias grows the body by four
bytes. Keep the direct trace call. Evidence:
`.analysis/interpreter-last/trace-footer-callable-scope-goal8-fields.log`.

Returning the raw word separately on opcode 85's non-conversion edge does
not restore the native join. In the current interpreter graph, the inlined
helper forms grow the body to 7,109–7,269 bytes despite leaving the opcode's
int-to-float conversion intact. Keep the existing pop and the 7,093-byte
control. Evidence: `.analysis/interpreter-last/float-negate-conversion-join-goal14.log`.

In the cold real-polar graph, reusing one running offset for the value and
its tag shrinks the interpreter to 6,965 bytes. It does not preserve native
pop layout. Copying the four-byte value with `memcpy` in the generic pop
instead grows it to 7,097 bytes. Copying just the wide integer operand keeps
7,093 bytes but adds differences. Preserve the two published top updates and
the direct value loads. Evidence:
`.analysis/interpreter-last/cell-read-and-tag-publication-goal34.log`.

### Separate predicate operands from arithmetic

The predicate and bitwise arms can pop into two references without changing
the right-before-left read order. Passing the left output first matches 39
previously differing bytes and changes 16 previously matching bytes, mostly
stack-address encodings. The complete warm contribution remains 7,093 bytes
with all 193 roles paired, improving from 142 to 119 positioned differences.
Passing the right output first gives 137; capturing the VM stack before the
loop shrinks the body to 7,029 bytes and changes the entry convention.

Combining the left-first helper with the trace cursor and inline host call
leaves 113 positioned differences, with the footer trace field four bytes
late (`+0x19FA` versus `+0x19F6`). Both forms also match the 142-byte
`UpdateSecondaryScripts` caller after replaying its three fields in its
own warm link.

Evidence: `.analysis/interpreter-last/{current-dialogue-and-predicate-operands-goal48.log,predicate-left-output-positioned-delta-goal48.log,predicate-caller-warm-goal48.log}`.

### Keep the unconverted negation word live

Opcode 85 calls the same inline publisher from two source paths. The
no-conversion path passes the raw word; conversion and underflow read the
result cell. VC9 merges the publisher, keeping the raw word in EDX when
no reload is needed. This matches the complete 86-byte arm in place and
also restores all 44 bytes of the unchanged opcode 78. Across the owner,
69 previously differing bytes match and nine matching bytes change, taking
the 113-difference control down to 53.

All 61 jump cells still agree. The remaining differences are chiefly the
stack-address encodings, 16 bytes in the trace arm and three in the host
call. Splitting the remaining relational pops explicitly makes the owner
36 bytes longer; wrapping the float operands does not improve the result.

The configured cold link reproduces 53 positioned differences, down from
142. The new frontier records the deliberate tradeoff: 114 positions recover,
while 22 SIB encodings and three virtual-call bytes that previously matched
now use equivalent register assignments. The masked comparison goes from
134 to 49; four additional newly marked offsets reflect the moved call field,
not additional non-field instruction changes. Scoped cold replay passed all
82 affected exact units across 44 build contexts, including the 142-byte
`UpdateSecondaryScripts` and the 27-byte `ResetSecondaryHostVector`. In the
rebuilt reset helper's family the actor dispatcher still differs only at its
original six bytes. Replay log:
`.analysis/interpreter-last/negate-consumers-goal50.log`.

Evidence: `.analysis/interpreter-last/{negate-canonical-roles-goal50.log,negate-canonical-arms-goal50.log,negate-canonical-tradeoff-goal50.log,negate-caller-warm-goal49.log,negation-actor-caller-control-goal50.log}`.

The null-cursor branch skips the candidate's early reload because EAX still
holds the allocation from `malloc`. The target reloads it after the footer
call on both paths. A buffer member for the footer or a shared
cleanup label leaves the candidate unchanged. Separate byte-cursor pops
for the integer relations shorten the owner by 16 bytes without isolating
the address encodings. In the companion dialogue core link, swapping only
the interpreter object leaves dialogue and HUD at 2,686 and 23 positioned
differences respectively.
Evidence: `.analysis/interpreter-last/trace-{null-edge,compare-addresses}-goal51.log`
and `.analysis/dialogue-next/current-interpreter-dialogue-consumer-goal51.log`.

Binding the virtual-call receiver and result in the default arm recovers
five SIB bytes elsewhere and loses two, for 50 positioned differences
at the same extent and field count. It does not fix the virtual call itself.
Moving the literal notification after the trace scan restores the reload
after the footer and the native virtual-call registers, but grows the
contribution to 7,097 bytes. A flag set only on a failed scan keeps 7,093
bytes and the native virtual call; it moves the footer and free fields
five bytes early because zero/one are reloaded after `free`. Returning
the buffer to the opcode for release preserves that scheduling. Keep the
receiver and trace controls separate. Evidence:
`.analysis/interpreter-last/{explicit-owner-residual,host-receiver-and-trace-epoch,trace-literal-owner-boundary}-goal55.log`.

Combining the failed-scan flag with the explicit host receiver keeps all
7,093 bytes and 193 field roles, and fixes the host-call registers. It has
48 masked but 56 positioned differences: the trace and free fields are
both five bytes early. Changing which cursor is tested first does not move
the cleanup. Giving the generic pop a named offset makes VC9 emit `SUB; JS`
in place of `ADD; CMP; JL` and shortens the complete interpreter by 112
bytes. The word-read helper alone preserves the extent but adds 21 SIB
mismatches without fixing any. Evidence:
`.analysis/interpreter-last/{trace-postscan-exit-order-goal58-fields,popped-signed-offset-epochs-goal58,popped-word-residual-tradeoff-goal58}.log`.

Using `strcpy`'s destination result for the trace buffer does not move the
footer call. Returning that result from a helper that also reports the
literal grows the owner to 7,113 bytes. Reading raw pop words as signed
words, unsigned words, or union members leaves the same stack-address
encodings. The 53-position control remains unchanged. Evidence:
`.analysis/interpreter-last/{trace-copy-return-lifetime-goal68,stack-word-storage-width-goal68}.log`.

The null-format branch at `+0x182D` skips the EBX/EBP reset in both images
and lands on the common trace call. The original then reloads the allocation
for both paths. The saved link carries EAX from `malloc` on the null path
and reloads it before the trace call only on the scan path. This accounts
for the moved branch target and trace field without moving `free` or the
common instruction advance. Keep the scan condition and investigate the
allocation lifetime at the join. Evidence:
`.analysis/interpreter-last/native-and-configured-footer-edges-goal72.log`.

The interpreter emitted as a support object in `RunSecondaryDialogueCore`
also spans 7,093 bytes, but its opcode 87 resolves the destination at
`+0x17C4`, before the remaining two float reads. The native and dedicated
polar links resolve it at `+0x17FF`, after `SecondaryAngleMath`. The support
body still reloads the trace buffer before the footer call. Keep the dedicated
polar link for interpreter comparisons. Replacing only its two changed
support objects from the verified `UpdateSecondaryScripts` link reproduces
7,093 bytes, all 193 field roles, and 53 positioned differences without
recompiling the interpreter. Evidence:
`.analysis/interpreter-last/{angle-and-footer-in-dialogue-support-goal74,trace-in-passed-clear-links-goal74,relink-polar-after-shared-clear-goal78}.log`.

Copying only the raw time word in opcode 10 lowers the warm comparison
from 53 to 46 positioned differences (49 to 42 masked), at 7,093 bytes and
193 fields. It leaves the time load's own SIB and the trace footer unchanged,
but recovers nine stack-address encodings elsewhere and introduces two.
Copying the instruction pointer this way as well raises the residual to 55.
Keep the time-only form as a control; `PopSecondaryValue` still matches
its complete 83 bytes in that link. Evidence:
`.analysis/interpreter-last/{restore-time-copy-goal78,restore-time-copy-delta-goal78,restore-frame-copy-goal78}.log`.

Combining the time copy with the explicit host receiver recovers three more
SIB bytes without regressing any: **43 positioned / 39 masked** at the same
extent, with the trace field still four bytes late. The warm actor and
dialogue caller links retain their previous full-owner comparisons, and
the cold polar link reproduces the same residual. The rebuilt updater link
also emits the same 7,093 diagnostic bytes after field replay, including all
89 selector bytes and 61 jump destinations. It uses the real angle routine
but still anchors `SetPolar`; the dedicated polar link has both real bodies.
The dialogue family's earlier opcode 87 destination read therefore is not
explained by anchoring `SetPolar` alone. The scoped cold replay passed all
85 exact units in 47 contexts, including `UpdateSecondaryScripts` and
`ResetSecondaryHostVector`. The reduced actor dispatcher still has its six
original differences. Evidence:
`.analysis/interpreter-last/{time-owner-cold-goal80,time-owner-cold-mask-goal80,time-owner-residual-goal80,cold-updater-polar-contrast-goal99,time-owner-affected-goal80}.log`.
Copying both integer predicate operands recovers 14 of 18 remaining SIB
bytes in opcodes 59–67 at their native arm positions, but it also lets VC9
use a longer `LEA` instead of `ADD` in each trace type lookup. The trace grows
by two bytes: the last return ends at `+0x1A69` instead of `+0x1A67`.
The four-byte table alignment then adds three bytes instead of one, making
the complete owner 7,097 bytes. Splitting the type index or moving the
trace counters does not recover the extent.
Keep the 43-position control for whole-owner comparisons. Evidence:
`.analysis/interpreter-last/{time-copy-and-owner-goal79,time-owner-residual-arms-goal79,relink-time-owner-consumers-goal79,compare-copy-arm-widths-goal79,compare-copy-pair-layout-goal79,compare-copy-pair-trace-hunks-goal79,predicate-copy-trace-and-table-budget-goal95}.log`.

Limiting the pair copy to equality, signed order, strict order, or the
first four predicates still grows the trace by two bytes. All four links
recover the same 12 predicate SIB positions (including positions in arms
that did not change) and move the final table by four bytes. The allocator
change is owner-wide, not confined to the selected arm. Grouping the trace
cursors in a struct grows the full body farther, to 7,105 bytes. A named
stack-data view in opcode 43 leaves all 7,093 diagnostic bytes unchanged
after replaying the 193 fields. Evidence:
`.analysis/interpreter-last/{predicate-copy-group-alignment-goal123,trace-cursor-object-goal123,integer-store-data-view-byte-audit-goal123}.log`.

The opcode-10 instruction word does not respond like the adjacent time
word. Copying it through a pointer or integer local leaves the SIB at
`+0xA1` unchanged and adds differences elsewhere. Replacing trace `strcpy`
with an unsigned byte loop leaves the copy's SIB unchanged as well. It
recovers the opcode-54 tag byte at `+0x527` but reverses five earlier
recoveries. Changing only the multiply tag's lvalue also regresses the
whole owner. Keep the typed instruction pop and `strcpy`; the cold
comparison stays at 43 positioned differences. Evidence:
`.analysis/interpreter-last/{return-instruction-byte-audit-goal140,trace-copy-role-sites-goal141,multiply-left-tag-goal142.fields}.log`.

With the current cold movement object substituted into the polar link,
all 193 fields still pair and the interpreter retains its 7,093-byte,
43-difference shape. Advancing the trace type cursor at its read in the
predicate-copy control grows the owner to 7,109 bytes; taking a separate
old-cursor value grows it to 7,113. Keep the increment after the typed
trace argument. Evidence:
`.analysis/interpreter-last/{current-movement-trace-roles-goal205,trace-predicate-offset-lifetime-goal205}.log`.

Binding the combined type index by reference restores the two trace
`ADD` encodings in the predicate-pair control and its 7,093-byte extent.
It also changes the loop-entry instruction receiver from ESI to ECX.
The dispatch test starts three bytes earlier, moving 120 field sites and
58 local destinations by three bytes. Naming the instruction, difficulty,
or trace input does not restore the entry. Keep the 43-difference body;
the index reference is a control for the trace width, not the dispatch
layout. Evidence:
`.analysis/interpreter-last/{trace-type-input-lvalues-goal228,trace-type-input-window-audit-goal228}.log`.

Other evidence: attested Ghidra windows `.analysis/interpreter-last/{native-tail-window,native-trace-shape}.txt` and warm comparisons
`{trace-and-dispatch-fields,expanded-arithmetic-arm-width,trace-type-index-expression}.log`
in the same directory.
