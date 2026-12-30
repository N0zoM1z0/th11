# Complete animation interpreter and update

`ExecuteAnimationVm` at `0x0044B4B0` is byte exact in the pinned VC9 RTM
`animation-execution-tween-context` unit. The 12,056-byte owner ends at
`0x0044E3C7` and includes its full 104-entry dispatch table. The cold
comparison replays all 415 linked fields with zero byte differences.
[The final strip change](#finish-the-two-strip-loops) closes the operand-order
gap left by the earlier checkpoints.

[RE_HANDOFF.md](RE_HANDOFF.md) lists the current cold links and next work.
The dated sections below report their own checkpoint measurements.

## Shared child translation (2026-12-06)

This checkpoint landed in `68044e6`; all 27 affected exact units passed in
24 contexts. The measurements below describe that checkpoint, not the latest
interpreter build.

Opcodes 88/91, 90/92, 96 and 97 now reach one translation-copy block, as in
native `44BC80`. Opcode 95 keeps its separate copy. Publish the front child's
position before translation, and capture the draw child's parent position as
one vector before storing it. With direct position assignments in both paths,
VC9 merges a lookup and node insertion that are distinct in native. The
snapshot preserves both calls and all 78 float-reader sites.

The cold comparison shrinks the complete candidate from 12,128 to 11,984
bytes. All 415 fields replay in the diagnostic, with 11,288 differing byte
positions versus 11,325 before. Native is still 12,056 bytes, with a different
frame and case layout. See
`.analysis/animation-execution-child-tail-canonical-full-20261206.log` and
`.analysis/animation-execution-child-tail-cold-and-consumers-20261206.log`.

Both quad sites share one slot at `esp+0xC0` in this build versus `esp+0xA8`
native. The five vector and color results share `esp+0x20` versus `esp+0x24`;
the scale pair uses `esp+0xB0` versus `esp+0x88`. The quad shift follows the
frame size, but the tween shifts do not. The strip pairs retain both XYZ
rounding steps. Compare the call and rounding windows in
`.analysis/animation-execution-frame-windows-20261206.txt` and
`.analysis/animation-execution-strip-rounding-20261206.txt`.

An independent renderer lookup caller recovers the 21-byte
`ClearMissingAnimationId` support contribution without changing the
12,128-byte pre-sharing interpreter. This isolates renderer specialization
from the repeated child copies. See
`.analysis/animation-execution-dynamic-lookup-20261206.log`.

## Zero-vector copies (2026-12-06)

Copying the 12-byte zero vector into each tween control with `memcpy`
restores the separate X/Y/Z reads in opcodes 56 and 59. The cold
`animation-execution-tween-context` candidate decodes all 415 address fields
(was 409): 156 `DIR32` and 259 `REL32`, with four reads per zero-vector
component. The 51 external `DIR32` references agree by global and offset or
by literal bits and width; the 259 direct-call destinations agree by symbol
and multiplicity. Field offsets still differ. The candidate owns 12,128 bytes
versus the target's 12,056 and keeps the `0xE4` frame, so strict comparison
rejects its extent. Keeping the copies in
`ZeroControls` avoids another 32 bytes compared with placing them in the
individual opcode bodies. Both 104-entry dispatch tables have 102 distinct
destinations, with the same shared entries for `-1/1` and `0/64`.

This checkpoint preceded the shared child tail. The four factory contributions
and `InsertAnimationRelatedNode` matched in that link. VC9 specialized the
renderer argument and reduced `ClearMissingAnimationId` to 15 bytes; the
independent lookup control above restores the native 21 bytes. See
`.analysis/animation-execution-child-support-comparisons-20261206.log`.

The draft native field list is
`.analysis/animation-execution-native-field-contract-20261206.toml`. It records
all 415 native offsets, including the dispatch base and 104 cells. All 27
affected exact units passed cold replay in 24 contexts. Evidence:
`.analysis/animation-execution-field-identities-20261206.log`,
`.analysis/animation-execution-field-replay-20261206.log` and
`.analysis/animation-execution-zero-copy-cold-and-consumers-20261206.log`.

## Conditional-return checkpoint (2026-11-26)

The update path now calls the same out-of-line quad-mode helper as opcode 98.
Direct Ghidra review confirms both native calls (`0x44CCF9`, `0x44D9BB`) target
`0x452010`. The previous hand-expanded update switch introduced three calls
and a second, 16-byte dispatch table inside the interpreter. Restoring the
helper call removes that table and reduces the complete candidate from
11,976 to 11,832 bytes in that controlled comparison. Passing the four
child factory results through local `AnimationVmId` objects then removes the
scalar copies through `scratch.childId`, leaving an 11,816-byte owner at that
stage. The later strip-coordinate correction restores two float-rounded vector
additions per vertex: position plus offset, then translation. Flattening these
into scalar expressions had removed the first rounding. At the conditional-return
checkpoint, the owner was 12,096 bytes, with 11,680 bytes of code and alignment
before the 416-byte dispatch table. Native has 11,640 bytes before its table.
See the [rounding evidence](KNOWLEDGE_BASE.md#strip-coordinate-sums-require-two-float-rounding-stages-2026-11-26).
Compare code instructions separately from these data tables:
the older whole-extent instruction counts decoded table bytes as instructions.

The focused graph now includes the real `AnimationQuad.cpp`,
`AnimationVmRotation.cpp` and `AnimationVmDraw.cpp` dependencies under `/GL`.
Their visibility grows the quad-mode helper from 100 to the native 108 bytes
and changes its private register interface. In the main frontier it receives
the VM in ECX and output buffer in EAX, opposite native EAX/ECX. The helper's
separate exact context below recovers that interface through the real rotation
TU's math profile. Matching the helper's size alone does not close it.
Changing the helper to VM-first `__stdcall` with these real dependencies did
not recover the native interface and was rejected.

The main graph has 23 TUs and uses the argument TU's canonical `/Ob1` profile.
It also includes the actual rewind and offset timer implementations with
`/Ob1 /GL`. Their ESI-timer/EAX-integer/stack-float inputs replace the older
anchor assumptions. Full support replays match the twenty-byte rewind and
124-byte float destination, including all one/fourteen fields. Evidence:
`.analysis/gpt-6.1-sol-execution-real-timers-cold{,-code,-fields}.log` and
`gpt-6.1-sol-real-timers-{rewind,float-destination}-support.log`.

The code-only diagnostic now aligns 1,445/3,203 native instruction keys,
or 2,579 after the diagnostic EBX/EDI label swap. The candidate has 3,223
instructions, 262/262 calls, 258/259 conditional branches and 142/147 jumps
(candidate/native). `ReadF`'s conditional return restores both opcode 97
readers, giving 78 reads and the complete native direct-call inventory with
matching multiplicities. The complete field inventory is 409 versus native
415; the six-field count difference is accounted for by the global zero-vector
reads. All candidate fields are decoded. The complete interpreter remains
non-exact.

The conditional-return checkpoint (`9130dd3`) passed 24 affected exact
units in 23 contexts. See the
[compiler finding](KNOWLEDGE_BASE.md#a-conditional-return-preserves-both-opcode-97-readers-2026-11-26).

The twelve integer/float relation handlers now branch explicitly to a shared
instruction-advance label or the timed-jump path. Their operand-read order was
then debugged at the helper boundary: the previous `ReadI` loaded the encoded
word before testing its variable bit, whereas the native integer handlers test
the bit first and only load/decode through `ReadAnimationInteger` on the
variable path. Rewriting `ReadI` as a conditional read (rather than a
preloaded temporary and conditional expression) makes opcodes 28, 30, 32, 34,
36 and 38 match all 16 decoded instructions each after only the proven
VM/instruction register-label normalization. The six float handlers also
match their complete 22/23-instruction bodies under that normalization;
opcode 39's shared continuation still has five register-temporary differences.
The twelve handlers' x87 comparison instructions, status-bit tests and
unordered/NaN branches now line up.

A shared termination-label trial produced 12,012 bytes versus the earlier
11,976-byte baseline and did not fix register allocation; it was rejected.
The candidate frame is now `0xE4` rather than native `0xCC`, and its prologue
still assigns the VM pointer to EBX and instruction cursor to EDI, opposite
native EDI/EBX allocation. The complete 104-entry dispatch table and remaining
owner-wide codegen gaps remain open.

### Complete quad-helper exact proof (2026-11-26)

The canonical `build-animation-vm-mode-quad` unit reproduces the complete
108-byte helper at `0x452010`, including 89 code bytes, three alignment bytes
and the four-entry/16-byte jump table. Its pinned cold `/GL` build authenticates
all eight reviewed fields and public primary-TU PE/MAP/PDB ownership with zero
byte differences. Local proof: `.analysis/gpt-6.1-sol-mode-quad-cold.log` and
`.analysis/gpt-6.1-sol-mode-quad-cold-compare.json`. The proof repeats after the
strip rounding correction in
`.analysis/gpt-6.1-sol-mode-quad-post-strip-compare.json` and at promotion in
`gpt-6.1-sol-mode-quad-canonical-checkpoint.json`.

This context changes only the rotation support TU to `/fp:fast`. Removing its
two CRT trig calls restores EAX-VM in that callee and then EAX-VM/ECX-output in
the quad-mode helper. The rotation itself becomes 482 bytes rather than native
571 and still uses separate FCOS/FSIN; its remaining arithmetic and paired
FSINCOS are open. The original frontier profiles stay unchanged. The helper
is accepted after the complete affected shared-input replay; the interpreter
remains non-exact.

### Stack layout and integer-reader limit (2026-11-26)

The pre-strip-rounding stack trace compares these layouts. The native tween
calls share a 12-byte result buffer at `ESP+0x24` for
position, rotation and both color tweens. The scale pair uses a separate
8-byte buffer at `ESP+0x88`. Before the ID-local change the candidate used
`ESP+0x30`, `ESP+0x98` and `ESP+0xA0` for the vector/color result, pair result
and quad array. It now uses `ESP+0x38`, `ESP+0xA0` and `ESP+0xB0`; native uses
`ESP+0xA8` for the quad array. The frame remains `0xD4` versus native `0xCC`.

A read-only trace of the pinned VC9 linker backend explains why deleting
four scalar copies does not simply shrink the frame. The old candidate has
four independent single-use word colors at offsets -4/-8/-12/-16 before the
quad color at -64. The new local IDs have weight 2 and several join existing
word colors. Both candidates still have 26 colors; the quad moves to -48
and the pair result moves from -72 to -64. The change affects grouping across
the whole owner. The remaining frame and return-buffer positions require
more than declaration-order changes. See the VC9 stack-packing note in
[KNOWLEDGE_BASE](KNOWLEDGE_BASE.md#vc9-stack-packing-traced-in-the-actual-linker-backend-2026-11-26).

The final ID-local trace and a normal relink have identical 31,798-byte
`.text` sections. The earlier baseline had 31,814 bytes. Evidence is in
`.analysis/compiler-vc9/execution-stack.baseline.txt`,
`.analysis/compiler-vc9/execution-stack.child-local.txt` and
`.analysis/compiler-vc9/trace-stack-child-local-run.log`.

`ReadAnimationInteger` has zero nonfield differences over all 219 bytes
after masking 21 fields: two local table pointers, twelve local table entries, four
`__ftol2_sse` tails, two RNG-state addresses and the `RandomNext32` call.
Its final 23 bytes are selector data, not code. The linked decoder's bounded
tail-selector treatment now accounts for them, and on 2026-12-14 the complete
owner passed strict replay as `read-animation-integer` in the existing
`AnimationIntegerDestination` context (14 local and 7 external fields, zero
byte differences). `ReadAnimationFloat` (44B080) is measured in the same
context as `read-animation-float-backlog`, with 10 of 540 bytes differing.

Local evidence: `.analysis/gpt-6.1-sol-mode-quad-review.txt`,
`.analysis/gpt-6.1-sol-read-integer-review.txt`,
`.analysis/gpt-6.1-sol-execution-child-direct-id-cold-code.log`,
`.analysis/gpt-6.1-sol-execution-child-direct-id-buffers.log` and
`.analysis/gpt-6.1-sol-execution-geometry-stdcall-code.log`. The compiler
experiments reuse unchanged support objects; the maintained frontier is
separately rebuilt through `build-match-unit.py`.


### Interpreter ABI in exact caller contexts

A cold replay exposed an older failure in the 95-byte
`SignalAndExecuteConfigurationAnimation` context: LTCG passed its VM through
EBX instead of the native stack argument. Recompiling the pre-quad-call source
produced exactly the same nonfield bytes and field positions, so the new quad
call did not cause it. Using the interpreter's selected `/Oy- /Ob2` profile
also did not restore the stack interface.

The existing `animation-execution-isolated-context.cpp` normal-COFF producer
preserves the observed standard stack input while the interpreter remains
`/GL`. Adding it to this caller context restores all 95 bytes after replaying
the same four reviewed fields in a diagnostic link. The canonical context now
includes that producer. Its fresh cold replay passes all 95 bytes and four
fields in `.analysis/gpt-6.1-sol-execution-timer-consumer-replays.log`. This establishes a reproducible public boundary, not the
original source-TU partition.

A later consumer replay also found the 80-byte screen-effect factory missing
its timer-member initialization, after the earlier shared timer view became
POD. The effect-local constructed member restores that factory and preserves
the common view's behavior. Its fresh 80-byte and 1,168-byte owner replays pass;
see [SCREEN_EFFECT_INITIALIZATION](SCREEN_EFFECT_INITIALIZATION.md#effect-local-timer-construction-2026-11-26).
After withdrawing two unreproduced draw claims and accepting the quad helper,
the affected scope is 74 exact units in 41 contexts. The fresh replay after the
strip correction is recorded in
`.analysis/gpt-6.1-sol-strip-rounding-consumer-{replays,resume,remaining}.log`
and `gpt-6.1-sol-strip-rounding-last-four.log`. It rebuilds stale contexts and
carries earlier proofs only after their current receipts verify. The complete
draw failures and bounded controls remain in `ANIMATION_VM_DRAW.md` and
`SECONDARY_PLAYER_CONTROLLER.md`. The final controller completed all 41
contexts: four newly compared units and seventy carried current proofs,
without remaining failures.


Local controls: `.analysis/gpt-6.1-sol-signal-before-quad.log`,
`.analysis/gpt-6.1-sol-signal-interpreter-profile.log` and
`.analysis/gpt-6.1-sol-signal-stack-producer.log`.

The VM event word at `+0x37C` is declared `unsigned short`, matching the
native entry's `movzx` load. The interpreter's saved local event ID is a
separate `short`: native event-label comparison sign-extends that captured
16-bit value with `movsx` before comparing it to the signed script label
operand. Keeping the field and local types distinct reproduces both observed
conversion boundaries; it does not establish the surrounding VM class
identity or whole-owner exactness.

Child-creation opcodes 88, 90, 91, 92 and 95 now retain the full 32-bit script
operand read by `ReadI`; the previous `short` forms were rejected because they
truncate script IDs before the factory call. For opcodes 95, 96 and 97,
`const AnimationVmId &` binds the factory's hidden-result temporary through
`ClearMissingAnimationId`, which may clear the underlying non-const temporary
in place. This keeps the factory and cleanup calls adjacent and avoids copying
the returned ID into a second buffer. Opcode 96 still inserts the child into
the draw-related list before writing its position; opcode 97 does not insert it
and writes the decoded x/y position and translation. Opcode 95 copies the
parent position and translation. The code remains natural C++; no ASM, padding
or placeholder bytes were introduced.

The quad-mode helper is expressed as the natural C++ free function
`void __fastcall BuildModeQuad(AnimationVmView *vm, CameraVector *quad)`.
Its current geometry-supported extent and private registers are described
above; the previous anchor-only 100-byte result is superseded.

`AnimationIntegerDestination` at `0x0044B400` is now a canonical exact
104-byte leaf. Its `animation-integer-destination` unit cold-builds the
complete interpreter LTCG contribution with the pinned VC9 RTM `/GL` profile.
The strict comparison replays all 11 reviewed local DIR32 jump-table
relocations at `+16`, `+64`, `+68`, `+72`, `+76`, `+80`, `+84`,
`+88`, `+92`, `+96` and `+100`; all 104 owned bytes match. The maintained
natural C++ remains in `src/AnimationExecution.cpp`; original source-TU
attribution remains indeterminate. This does not change the non-exact status
of the 12,056-byte `ExecuteAnimationVm` owner.

`AnimationFloatDestination` at `0x0044B380` is now a canonical exact 124-byte
leaf. Its isolated `animation-float-destination` unit cold-builds the complete
public primary-TU PDB contribution with the pinned VC9 `/GL` profile. The strict
comparison replays all 14 reviewed relocation fields at `+3`, `+20`, `+76`,
`+80`, `+84`, `+88`, `+92`, `+96`, `+100`, `+104`, `+108`, `+112`, `+116` and
`+120`, then reports zero differing bytes. The maintained natural C++ remains
in `src/AnimationExecutionArguments.cpp`; the original source-TU attribution
remains unknown. This leaf result does not change the non-exact status of the
12,056-byte `ExecuteAnimationVm` owner.

The builds were limited to the selected VM owner and the integer-destination
leaf plus their direct dependencies:

```bash
scripts/repo-python scripts/build-match-unit.py --check
scripts/repo-python scripts/build-match-unit.py --unit animation-execution-tween-context
scripts/repo-python .analysis/compare-execute-animation-vm-code-only.py build/match-linked/AnimationExecutionTweenContext
scripts/repo-python scripts/build-match-unit.py --unit animation-integer-destination
scripts/repo-python scripts/compare-linked-function.py --unit animation-integer-destination
```

This remains a focused diagnostic frontier, not a full cold replay or an
accepted exact-owner result. Original class identities, source-TU provenance,
complete dispatch-table recovery and canonical ownership remain open.


## Historical status (2026-11-24)

The 2026-11-24 `animation-execution-tween-context` snapshot had 11,972 bytes at
`0x00401870`: 11,556 bytes of code and alignment followed by the 416-byte,
104-entry dispatch table. The native owner has 11,640 executable bytes plus
the same table. The code-only decoder sees 3,183 candidate instructions versus
3,203 native instructions; 1,324 native instruction keys align under the
mnemonic/operand-key comparison without register rewriting. The native/candidate
call counts are 262/261, conditional-branch counts 259/260, and unconditional
jump counts 147/117. Only 4/104 dispatch entries have matching relative handler
offsets. A diagnostic EBX/EDI label swap raises normalized instruction
alignment to 2,384/3,203; this identifies the major register-allocation
inversion, not an exactness result or permission to rename registers in the
comparison. These are diagnostic counts, not an exactness score. The older
3,308/3,319 totals decoded dispatch-table bytes as instructions and are
superseded.

Focused handler counts (native / candidate) are opcode 96: 38 / 47, opcode 97:
35 / 45, opcode 98: 19 / 19, and opcode 100: 124 / 124. Equal instruction
counts do not imply matching instruction streams.

Opcode 100 (the position Bézier-tween initializer) now aligns all 124/124
instructions after the same EBX/EDI register-label normalization. The source
keeps the three float reads in native order, materializes the X result in its
own local, then initializes the target vector from the three locals. That
restores the native x87 spill/reload pair which disappeared when the X read was
embedded directly in the aggregate initializer. This is a per-handler
instruction-key result, not a byte-exact or whole-function result.

Opcode 96 and opcode 97 each retain their own two `ReadAnimationFloat` call
sites rather than tail-merging the decoder calls. Both child handlers hold the
factory result in a local `AnimationVmId` object and pass its value address to
`ClearMissingAnimationId`; this lets VC9 use each local as the hidden result
buffer and keeps the factory/clear calls adjacent, instead of copying the
returned integer through the shared scratch union. The returned child is now
viewed as an `AnimationExecutionView *`, so the child position/translation
fields are accessed directly in natural C++ rather than repeatedly casting
through the VM base view. In opcode 97, this changes the emitted order to load
the first x87 operand, test its variable bit, and only then move the returned
child pointer into ESI, matching the native order at that point. The complete
opcode handler is still non-exact: stack slots, later x87 spills, translation
copy placement, and the enclosing VM/instruction register allocation differ.


Native entry saves EBX/ESI/EDI, loads the stack VM pointer into EDI, and reserves
an aligned `0xCC` frame. An earlier candidate loaded the VM pointer into EBX
and used EDI for the instruction pointer, with a `0xDC` frame. A diagnostic
register-label swap raises normalized instruction alignment to 2,384/3,203;
this identifies the EBX/EDI allocation inversion as a major source of mismatch,
not an exactness result or permission to rename registers in the comparison.

The same linked image owns `StepAnimationFloatPairTween` at candidate
`0x00404D00`, exactly 673 bytes / 221 instructions. After replaying its four
reviewed relocation fields at `+19`, `+70`, `+363` and `+579`, only 2 bytes
differ and all 221/221 instruction keys align. Natural vector operators now
match the mode-8 x87 schedule; the remaining two bytes are the mode-17
Y-component add operand order. The pair leaf remains frontier-only and
non-exact.

`AnimationFloatDestination` lives in `AnimationExecutionArguments.cpp` as
a public natural-C++ leaf. The isolated `animation-float-destination` linked
unit is now a canonical exact checkpoint: its complete 124-byte public
primary-TU PDB contribution replays all 14 reviewed relocation fields with
zero byte differences. The previous broader interpreter LTCG context emitted a 140-byte
PDB contribution under `/Ob0`. The main frontier now uses the canonical leaf's
`/Ob1` support profile and cold-builds the same complete 124-byte body with
ESI-VM/EDI-operand input. Its fourteen-field support replay has zero differences;
see `.analysis/gpt-6.1-sol-argument-profile-leaf-cold-replay.log`. The isolated
primary-TU proof remains the accepted leaf owner. Code generation is
exact, while original TU/authorship attribution remains indeterminate.

`AnimationIntegerDestination` remains internal to the interpreter TU and has
the canonical 104-byte exact proof described above. Its EAX encoded-pointer /
EDX VM / EAX result convention is selected by LTCG. Original TU ownership
remains indeterminate. `BindAnimationSprite` (0x44AB40) is exact since
2026-11-28 (`bind-animation-sprite-member`). The current complete owner is
`SpriteBindingFileView::BindAnimationSprite`, built with the standard
`/O2 /Ob1 /GL` profile beside `AnimationExecution.cpp`. Moving the body from
the VM view to the existing file view preserves all 389 bytes and also
reproduces the complete 230-byte numeric-popup initializer. The former
VM-owned version matched the binder alone but reversed two operand bytes
in that caller. Both the VM-member and stdcall interfaces now forward to the
file member, without changing shared headers. See
[SMOLL_SCORE](SMOLL_SCORE.md) for the paired comparison and affected replay.

`UpdateStageRealInterpreterAnimationOy` is stale: its receipt records an older
`src/AnimationTween.cpp` hash (`b527a00b...`) than the current source. Do not
quote its 11,552-byte interpreter as a current full-Stage result; rebuild that
frontier before using its measurements. The current focused context is built by:

```bash
scripts/repo-python scripts/build-match-unit.py --unit animation-execution-tween-context
scripts/repo-python .analysis/compare-execute-animation-vm-20261122.py build/match-linked/AnimationExecutionTweenContext
scripts/repo-python scripts/build-match-unit.py --unit animation-integer-destination
scripts/repo-python scripts/compare-linked-function.py --unit animation-integer-destination
```

The rejected 2026-11-23 component-expression experiment is preserved as
`.analysis/AnimationTween.mode8-components-20261123.cpp`. It built a 677-byte
pair owner with 219 normalized byte differences and 219/221 instruction keys
aligned, worse than the committed 673/33 baseline; maintained source is restored
to HEAD `1cc8b50`.

The size and alignment counts in this section and the older snapshots below
are historical. Use the latest checkpoint at the top and verify its linked
receipt before quoting current measurements.

## Complete owner and ABI

Fresh direct mapped-text-attested Ghidra review/disassembly and independent full
PE decoding/control-flow/reference/neighbor checks establish:

| Component | Bytes |
| --- | ---: |
| Reachable code:3202 instructions | 11637 |
| Internal loop alignment | 3 |
| Primary104-cell table | 416 |
| Full owner44B4B0..44E3C7 | 12056 |

The automatic11640-byte span ended before the table at44E228. All104 apparent
foreign DATA references are owned cells, covering signed opcodes-1..102. There
is no foreign interior entry. Eight CC bytes separate the owner from the missed
following entry44E3D0; later44E430/44E460 are also separate code, not more data.
Those neighboring bodies are not assigned source by this work.

Native entry takes the stack VM pointer, aligns ESP to8 and reserves frameCC.
It returns EAX0/1 through three RET4 points. The decompiler's phantom register/
float inputs and eight-byte return are not APIs. The post-update callback at428
is a fastcall VM callback; the sprite transform42C receives VM/input integer in
ECX/EDX and returns an integer. The source retains conventional interfaces rather
than forcing the target's private register allocation.

## Complete maintained operations

The primary color is a packed DWORD at374, with alpha377; the alternate color
occupies378..37B. The older AnimationVmView.spriteIndex name at374 is a legacy
label. The new physical view records color explicitly without changing the
shared header and invalidating unrelated exact contexts.

The instruction header is signed16 opcode, unsigned16 byte size, signed16 frame
and unsigned16 variable mask. Its payload begins at8; argument flags select
literal values versus the reviewed variable decoders. Headers/payloads retain
unchecked sizes and accesses, and frame comparison is signed.

| Instructions | Operations |
| --- | --- |
| -1/1/2 | Clear active bit where observed, null instruction, restore time scale and return1 |
| 0/64 | Normal encoded-size advancement;64 is also the event label opcode |
| 3/102 | Set active, decode/optionally randomize sprite, apply optional sprite transform, bind sprite and publish sprite frame |
| 4/5 | Raw byte-offset/time jump; decrement destination then conditionally jump |
| 6..27 | Integer/float assignment, in-place arithmetic and separate-operand arithmetic; integer wrap and signed division/remainder retained |
| 28..39 | Six integer/float relation pairs and their raw jump/time operands |
| 40/41 | Integer random modulus with the observed zero guard; float random scaling |
| 42..47 | Existing unary math boundaries, acos, atan and normalized addition with zero |
| 48..54 | Position target selected by bit100, rotation, scale, color/alpha and rotation/scale velocity |
| 55..60 | Alpha, position, RGB, rotation and scale tween configuration, retaining argument order and raw mode bytes |
| 61/62 | Flip flags and multiply the corresponding scale by double-1 |
| 63/69/81 | Event pause, active-bit clear variant, and saved timer/instruction return |
| 65..68/72..74 | Raw packed flag fields, fan-mode initialization and byte layer selection |
| 70/71/75 | UV velocity and actual RewindSecondaryTimer call |
| 76..80 | Alternate RGB/alpha and their tweens, plus alternate-color selection bit |
| 82..87/89 | Packed mode bits, translation transfer and unchecked strip allocations |
| 88/90..92/95..97 | All seven child-creation paths, ordered lookup/insertion and position/translation publication |
| 93/94 | UV velocity scalar tweens |
| 98/99 | Quad-derived UV setup and its continuous-update bit |
| 100 | Full position Hermite controls, mode8, selected initial position and reversed target XYZ argument reads |
| 101 | Second strip mode and allocation |

Events search from scriptStart for a matching64 label, remembering a wildcard-1
label until the terminator. The chosen label saves all five timer words and the
instruction pointer, sets its timestamp, then continues at the following record.
A missing label or ordinary pause offsets time by-1 before post-update work.
There is no invented bound or missing-label early return.

Post-update work preserves angular/scale velocity, one-step UV wrapping, runtime
translation delta, optional quad-to-UV refresh, all nine tween applications,
closed ring mode9 and open arc mode13, then the optional callback and inline
clock. The ring emits count-1 pairs into its allocated buffer and copies the first
pair to close the strip. The arc emits count pairs with denominator count-1. There
are four actual polar-point calls across the two loop bodies; unchecked counts,
allocation results and required child pointers retain the target's behavior.

Time-scale override bit29 saves the global scale and temporarily publishes1.
Normal timer completion and script termination restore it. A nonzero post-update
callback returns1 directly without restoring it. This observed path is retained;
no RAII cleanup is added to change it.

Float comparisons are checked against x87 condition masks, rather than copied
from decompiler Boolean expressions. In particular the floating greater-than
jump is ordered; an initial negated-less-or-equal spelling admits unordered and
was corrected before the maintained comparison. Integer payloads/remainders
remain integer words despite misleading float temporaries in the decompiler.

## Real direct dependencies

`AnimationUnaryMathC` at `0x0042B6D0` is the opcode-44 tangent wrapper. Its
31-byte body loads the float argument from the stack, calls the pinned VC9
`__CItan` entry at `0x004869B0`, rounds the x87 result through an aligned
float local, reloads the rounded value and returns with `RET 4`. The Ghidra
signature reports `__fastcall`; as expected for a floating-point parameter on
this x86 ABI, the value is still stack-passed and callee-cleaned. Natural C++
`tan(double)` with an aligned float local emits the complete 31-byte owner and
the single `__CItan` REL32 at offset `+13`. Three native callers are reviewed;
there are no external interior references. The canonical
`animation-unary-tangent` linked comparison accepts all 31 bytes.

`AnimationExecutionPolarPoint::Set` at `0x0044EF80` is now maintained as
natural C++ in `AnimationExecutionPolarPoint.cpp`. The complete 30-byte target
body is a single `FSINCOS`, two radius multiplies, two stores and `RET 8`; four
calls originate in the ring/arc strip loops, with no external interior entry.
The natural C++ implementation uses double-precision `cos` and `sin`, with a
volatile output-pointer spill so the public `__thiscall` receiver remains in
ECX across both CRT calls. A local frame-pointer-omission pragma keeps the
normal-COFF body at 45 bytes in both isolated and full Stage Update contexts;
all four interpreter call sites use the native ECX receiver plus two stack
float arguments. This replaces the earlier LTCG-private EAX/ESI receiver
variants. The target's single `FSINCOS` still makes its body 30 bytes, so the
helper remains non-exact; no assembly or padding is used.

The 2026-11-22 full Stage Update diagnostic (historical; its linked receipt is
now stale after `AnimationTween.cpp` changed) recorded an 11,520-byte natural
C++ `ExecuteAnimationVm` owner against the 12,056-byte native body. Its
disassembly had 3,351 instructions, 964 aligned native instruction forms, 262
calls and 376 conditional branches. These are archived measurements, not a
current full-Stage result or an exact replay.

AnimationExecutionArguments.cpp provides the four variable decoders/destinations
and UV conversion. Their full reviewed extents include all tables/selectors:

| Address / source role | Full extent |
| --- | ---: |
| 44B080 float read | 540=447 code+1 alignment+92 table |
| 44B2A0 integer read | 219=145 code+3 alignment+48 table+23 selectors |
| 44B380 float destination | 124=76 code+48 table |
| 44B400 integer destination | 104=62 code+2 alignment+40 table |
| 44B470 UV conversion | 52 |

References10000..10022 expose four integers, four floats, two more integers,
three RNG float forms, XYZ position, six runtime floats and raw RNG output.
Destination helpers preserve the original pointer on unsupported references.
Scene RNG4C2EF8 and existing text RNG4C2F00 are distinct; the VM flag selects them
where the actual code does. The random-sprite instruction uses text RNG and has
no zero-modulus guard. The ordinary integer-random instruction has its real
zero guard. These behaviors are not generalized into a new random API policy.

AnimationExecutionSupport.cpp supplies the actual vector timer reset, related
node insertion and RGB/alpha/scale setup bodies. Alternate-alpha setup leaves
its controls untouched, unlike the primary-alpha setup. Scale setup receives
the whole VM, not a falsely declared tween pointer. It now also implements the
actual range-RNG dependency40B9F0..40BA21/50, whose only target caller is44D550.
The complete 138-byte scale setup at0x423120 now has an independent exact
unit. Its source argument order is VM, initial pair, target pair, duration and
mode; the interpreter case passes its current scale before the new target.
See [ANIMATION_SCALE_TWEEN](ANIMATION_SCALE_TWEEN.md) for the complete owner,
private register mapping, field and affected cold scope.

Range RNG consumes the state in ESI and one stack float, returning ST0/RET4.
Natural conventional C++ parameters and real /GL bodies recover that private
placement without register annotations. The unsigned-to-float conversion uses
the target's float2^32 correction, followed by double2^-32 scaling, a float unit
round, multiplication by maximum and a second float round. Combining the last
two arithmetic stages changes rounding: raw16777217/maximum3 gives3C400000 with
the target's two rounds versus3C400001 with one. The complete dependency's50
bytes and three reviewed call/literal fields replay with zero diagnostic
differences; its support-TU ownership supplies no independent exact acceptance.

The linked family uses the maintained tween, angle, random, sprite, fan, ID
creation and rendering bodies. The front-draw factory at `456020` has a
canonical 112-byte exact proof (`create-front-secondary-draw-animation-vm-id`).
The polar helper at `44EF80` has maintained source but remains non-exact.

## Earlier full-graph comparison

This historical `/GL` contribution had 12,296 bytes, frame `0xE0` and stack
VM input, but lacked native eight-byte stack alignment and used EBP for VM versus
EDI. All104 table cells and407 independently reviewed address/table fields
replay;11741 bytes differ over the complete owner, including length differences.
The source has3278 reachable instructions/11878 code bytes+2 alignment+416 table.
Native/source calls are262/260: integer RNG4/3 and float destination15/14 remain.
Lookup5/5, related insertion3/3, malloc2/2 and float read78/78 now agree physically.
These counts grant neither semantic nor exact credit.

The historical `IntVectorValueOwners` family retained 47 support sources,
the real HUD/factory callers and `/GL`. Replacing the range-RNG declaration
with its actual support body removes a passed state-pointer stack word: ESI
carries that pointer and only maximum occupies the outgoing stack slot. A
bounded static ABI check follows scene/text and literal/decoded maximum paths;
all four place ESI/one word as the target does. At that range checkpoint,
compared with the12300-byte baseline, the interpreter loses8 bytes/3 instructions
and its complete rebased diagnostic differences fall11742 to11727. Main frame/alignment, pair
buffer placement and the two call-site merges remain open.

A float-writing helper for17/27/45/46 is byte-identical to the baseline after
all407 fields replay. Explicit zero assignments in both integer-RNG40 arms
restore the fourth RNG site but worsen the full owner to12312/11787/408 fields;
that variant is not retained. Direct Ghidra confirms assignment7 has its own
destination call while17/27/45/46 share another. The target's8-byte alignment
does not coincide with any eight-byte ESP/EBP memory operand in the full body;
that absence does not identify the original local types or justify invented
double locals. Both rejected source spellings are recorded to avoid repetition.

The former12884-byte contribution spilled a ReadF literal to a temporary before
loading it again on the direct path. Returning directly from each helper branch
removes that unnecessary round trip:12272 bytes before the RNG correction,
versus12884. A bounded inspection found55 old EBX-payload load/store/reload
triples and none after the change; that pattern count does not account for every
removed instruction. Separating the four child cases alone costs112 bytes and
is rejected. Keeping them separate in reviewed native entry order restores the
single signed opcode dispatch, the three factory/allocation site counts above,
and the12272-byte size. The handlers now live together in
AnimationExecutionInstructions.inc; related fallthrough labels remain atomic.

Instruction41 also required a semantic correction. Native44D523 selects scene
state4C2EF8 when VM flag40000000 is set, while44D543 selects text state4C2F00
otherwise. The old source decoded in both arms but always passed text state.
Separate complete arms preserve selection before decoding and recover the
missing physical float read. That correction added48 bytes, giving the preceding
12320-byte checkpoint.
A targeted static argument replay checks both flag values with literal and
variable payloads, including zero/one ReadAnimationFloat call, against both
native and source. The old candidate fails the scene-state case. This bounded
check does not validate the rest of the interpreter's arguments.

The ring9 count also needs a rounded float denominator. At44DCF4 the target
decrements the integer count, then FILD/FSTP float at44DCF9/44DD03 rounds it before
both divisions. The earlier source divided directly by the integer. Under
round-to-nearest, count16777217 with V numerator1 gives old337FFFFF versus target
33800000, one float ULP apart. The explicit float denominator restores the native
10-instruction x87 ring setup; the arc13 setup retains its matching12 instructions.
Those checks rename stack slots and the VM register and grant no exact credit.
The correction alone gives12336 bytes,16 more than the prior checkpoint.

EmitStripPair now advances its local caller pointer after each vertex. This
recovers two1C cursor advances per loop (native EBX; source ring EBX/arc ESI)
and keeps color in a register across the two polar calls, removing the extra
second-vertex pointer
and per-iteration color reload. That checkpoint fell44 bytes to12292,28 below
its preceding version; the subsequent pair-value ABI adds8 bytes. Both loops still emit their complete pair counts and the
ring retains its two closing copies. Nested vector sums alone retain frameE0
and12336 bytes; no stack reduction follows from just shortening those lifetimes.

A primary-only /Oy- probe gives11688/frameF0 with VM EBX, no8-byte alignment and
264 calls (float destinations18/native15; RNG3/native4). It does not explain the
native frame/alignment/VM register and is not adopted. The maintained profile
remains /O2 /Ob1 /GL. The native pair tween's hidden result is now recovered:
44DBE5 supplies EBX=ESP+88 before44DBEC and copies through returned EAX; current
natural C++ likewise passes EBX and returns the pointer in EAX, with EDI tween.
Its result buffer is still ESP+B0. The earlier POD pair returned bits through
EAX/EDX. The maintained two-component value constructor writes the actual X/Y
components; nominal class/constructor identity and original TU remain hypotheses.
See ANIMATION_TWEEN_DISPATCH.md for the complete673-byte callee and six returns.

At HEAD `1cc8b50`, the source pair callee is673/frame28 versus native673/frame28.
After the four reviewed relocation fields replay, 33 bytes differ and 215/221
instruction keys align. Six paths each fill both buffer words and return the
buffer pointer. Named final pair values restore the observed temporary-to-result
DWORD copies; four independent float coefficients recover the frame. The
target/source7/17/8/ordinary paths have23/35/93/38 versus23/35/92/38 instructions
and2/4/19/7 float-round stores. The remaining strict-order differences are in
mode17 component addition and mode8 x87 scheduling; no floating exception/status
or full-function semantic proof is claimed. The first Hermite coefficient still
squares t-1 before multiplying by t+t+1, as directly reviewed in all four
interpolation bodies.
Thirteen already accepted exact units affected by AnimationTween.hpp/cpp share
one cold context and all strictly replay with zero differences. No new exact
unit, source mapping or original-type credit follows from this ABI correction.
Those pair-header replays are historical. The range-body/header change affects
only initialize-secondary-hud-screen-effect; one new canonical cold replay
retains its complete1168 bytes/all54 fields/zero differences. Totals remain234
exact functions/27,546 bytes; the interpreter and range dependency gain no exact
credit. The range mapping adds one reviewed boundary and one source mapping.
The subsequent Hermite/pair-value change affects only AnimationTween.cpp. Its
fourteen existing exact units receive two new canonical cold-family replays;
all remain zero. At that Hermite/pair checkpoint the full interpreter stays
byte-identical after407 fields replay.
See ANIMATION_TWEEN_DISPATCH.md for all four whole-body diagnostics and rejected
copy-constructor, aggregate-result, cached-duration and operand-order probes.

The subsequent integer XYZ constructor/independent-coefficient change recovers
the callee768/frame40/339 complete differences. Its two actual color consumers
44DB94/44DC50 now read three BYTEs directly from the result stack temporary,
in Z/Y/X order, matching native access width/location and publication order.
Previously they loaded DWORDs through returned EAX. EAX tween/EBX output/EAX
result-pointer contract is unchanged; caller buffer28/native24 and byte-register
allocation differ. The full interpreter grows12292 to12296, differences11727
to11741 after407 fields, including changed ring/arc x87 add order and alignment
code. This target-backed value model improves specific callee/caller evidence
without establishing whole-owner equality or original class/TU. The same fourteen
affected exact units cold-replay in two families, all zero differences.

All104 dispatch entries have equal static per-op call/instruction-loop/post-
update/return skeletons:416 distinct paths on each side. Constant opcode choices
are propagated through the source's grouped factory choices; other predicates,
operand identities, aliasing and dynamic loop reentry remain unproved. This
check localizes physical call merging but is not a runtime or semantic proof.

A direct predecrement spelling for instruction5 is byte-identical to the
wrapped subtraction helper: it still uses a long-livedEDI=-1 and memory ADD
versus native DEC. Repeating that spelling probe does not resolve the gap.

At the previous complete-source checkpoint, the real dependency family gave
HUD4652/frameC/4101 differences and all27 calls. Dialogue was6948 bytes with
native frame140 and5357 full
replay differences versus earlier frame13C/5694; all454 fields,252 calls and46
static per-op traces remain. This is a compiler observation under a fuller
context, not proof of original TU ownership or whole-function equality.

Next gaps are the full interpreter frame/alignment, VM register, pair-tween
result-buffer home, temporary/vector lifetimes and the remaining call-site
differences. Float destinations for17/27/45/46 share a native tail; the source
now uses one natural C++ result local and common destination writeback for
exactly those four opcodes, leaving assignment7 on its separate path. This
restores the native15 AnimationFloatDestination calls (the earlier source had
18). Child creation also uses two separate shared C++ tails: opcodes88/91 and
90/92. Each pair shares its native ClearMissingAnimationId and
InsertAnimationRelatedNode calls. Integer random40 now assigns its zero result
inside each RNG branch, which restores the native fourth RandomNext32 call.
Preserve complete extents and /GL; no volatile, fake returns,
private-register declarations, padding or cropped extents are used.

## 2026-11-22 shared float-result and child-creation tails

The four float-result handlers converge on one C++ writeback label after their
original operand reads and calculations. Child creation now has two distinct
shared tails: opcode88 and91 share the draw-child publication path, while
opcode90 and92 share the front-child publication path. Each pair keeps its own
function-scope result word so LTCG does not incorrectly fold the two distinct
native tails together. The two shared paths restore the native helper call
counts without deleting any opcode handler or changing its payload.

The full stage-update graph was rebuilt with the AnimationExecution.cpp
support translation unit explicitly using VC9 /Oy- /Ob2; the isolated
interpreter unit uses the same profile for comparison. Both receipts are
current and verified.

| Context | PDB-owned interpreter | Instructions | Aligned target keys |
| --- | ---: | ---: | ---: |
| Full stage-update graph | 11,504 B | 3,173 | 765/3,308 |
| Isolated interpreter | 10,672 B | 3,144 | 641/3,308 |
| Native | 12,056 B | 3,308 | 3,308 |

The full graph's call-site census now has15/15 float-destination calls,
78/78 float reads,76/76 integer reads,13/13 integer destinations,4/4 VM-ID
creations,4/4 timer setups,6/6 AddAngles calls,5/5 ClearMissingAnimationId
calls and3/3 InsertAnimationRelatedNode calls. The remaining named delta is
RandomNext32 3/4 (candidate/native). Direct call instructions total258/259 and
branch mnemonics375/406. These are static code-shape diagnostics, not semantic
or exactness proof.

The full-graph owner is now552 bytes shorter than native and aligns22 more
instruction keys than the preceding shared-float-only checkpoint. Its frame
is0xE0, it does not emit the native stack-alignment instruction, and the VM
pointer remains in EBX rather than EDI. The isolated candidate emits the
native eight-byte stack-alignment instruction, but its frame is0xDC rather
than0xCC and it also keeps the VM pointer in EBX. The different prologues show
that whole-graph LTCG context changes frame/register decisions. Neither
candidate has the native complete extent, and neither receives exact credit.
No bytes are padded to close the size gap.

## 2026-11-22 split random-integer zero results

Opcode 40 chooses the scene or text RNG from the VM flag and returns zero for
a zero maximum. Declaring the result uninitialised and assigning `0` in each
branch's `else`, instead of initialising it once before the branch, stops
VC9 from folding the two RNG paths into one call. This restores the native
fourth RandomNext32 call site.

Measured with `.analysis/compare-execute-animation-vm-20261122.py`, which
aligns mnemonic-plus-operand keys over the full 12,056-byte extent after
replacing every hexadecimal immediate. Its counts are not comparable with the
key totals in earlier tables, so both columns below come from the same
script and the same build settings:

| Context | HEAD 5a688d6 | Split zero results |
| --- | ---: | ---: |
| Full graph size | 11,504 B | 11,520 B |
| Full graph aligned keys | 949/3,308 | 964/3,308 |
| Full graph `call` mnemonics (candidate/native) | 261/262 | 262/262 |
| Isolated size | 10,672 B | 10,672 B |
| Isolated aligned keys | 1,171/3,308 | 1,173/3,308 |

The full graph's call count now equals native. The frame (0xE0 full, 0xDC
isolated, native 0xCC), the missing stack alignment in the full graph and the
EBX-held VM pointer are unchanged.

## Earlier full stage-update interpreter graph baseline

The following figures are the earlier /Oy- baseline checkpoint, before the
random conversion leaves below were restored as real C++ functions. They are
kept as a comparison point rather than current build metrics.

The `update-stage-real-interpreter-graph` frontier links `ExecuteAnimationVm`
with `UpdateStage`. The baseline below used
`AnimationExecution.cpp`, `AnimationExecutionArguments.cpp`,
`AnimationTween.cpp`, and the real VM drawing, fan, projected-quad, mesh,
renderer and secondary-animation support sources. Remaining external helper
edges are still anchored to reviewed target addresses. No private-register
assembly adapter, target-byte stub or padding is used.

| Function | Native extent | Linked natural C++ candidate | Diagnostic alignment |
| --- | ---: | ---: | ---: |
| ExecuteAnimationVm | 12,056 B | 11,620 B | 704/3,308 instruction keys |
| ReadAnimationFloat | 540 B | 544 B | 55/169 instruction keys |
| ReadAnimationInteger | 219 B | 219 B | 42/63 instruction keys |
| RandomNext32 | 153 B | 153 B | 37/39 instruction keys; two import-thunk address differences |
| ResetStageMesh | 325 B | 325 B | 100/104 instruction keys |

This baseline had 264 calls versus 262 native. It reserved `0xE0` bytes
without the native eight-byte stack alignment and kept the VM in EBX instead
of EDI. Its scalar sums avoided two 12-byte temporaries, but that expression
shape lost the first float rounding and was superseded by the two vector
sums described above.

The 153-byte `RandomNext32` candidate uses the real generic `RandomStateView *`
caller in the interpreter's argument readers. Its dedicated canonical
`random-next32` unit remains the independent cold-replayed exact proof; the
broad graph's two remaining instruction-key differences are only the linked
addresses of `EnterCriticalSection` and `LeaveCriticalSection`.
Rebuild the expanded context selectively with:

```bash
scripts/repo-python scripts/build-match-unit.py --unit update-stage-real-interpreter-graph
```


## Historical isolated interpreter comparison

The `animation-execution-isolated` diagnostic compiled `AnimationExecution.cpp`
as the primary LTCG translation unit and called it from a separate normal-COFF
C++ probe. Missing dependencies are diagnostic linker data anchors, not code
stubs. This keeps the public stack-argument ABI at the call boundary while
allowing a one-minute source/codegen experiment without rebuilding the full
stage-update support graph. The image is not runnable and carries no exact
credit.

| Isolated profile | Candidate | Aligned instruction keys |
| --- | ---: | ---: |
| /Oy- /Ob1 | 10,744 B / 3,115 instructions | 588/3,308 |
| /Oy- /Ob2 | 10,744 B / 3,199 instructions | 589/3,308 |
| /Oy /Ob1 | 10,744 B / 3,199 instructions | 589/3,308 |

The /Oy variant emits the native eight-byte stack-alignment instruction,
but still reserves 0xD4 bytes rather than 0xCC and keeps the VM pointer in EBX
rather than EDI; the instruction cursor is in ESI rather than EBX. The /Ob2
variant does not materially change the body. These results show that the
alignment sequence is sensitive to frame-pointer policy, but changing those
flags alone does not recover the native register assignment or frame layout.
The larger full stage-update graph remains the primary diagnostic for
callee/inlining and call-context effects.

The isolated unit remains available for compiler experiments, but its old
residual is no longer in `config/frontiers.toml`. For the current interpreter
comparison, use `scripts/repo-python scripts/compare-linked-function.py --unit
animation-execution-tween-context` with its verified artifact family.


## Full stage-graph interpreter and random leaves

The bounded update-stage-real-interpreter-animation-oy frontier now includes
AnimationExecutionSupport.cpp as a real support translation unit. Three
previously unresolved random-conversion dependencies are implemented in
natural C++ and linked as real functions, not as diagnostic aliases:

| Function | Native extent | Candidate extent | Aligned instruction keys |
| --- | ---: | ---: | ---: |
| AnimationRandomUnit | 36 B / 12 ins | 36 B / 12 ins | 12/12 |
| AnimationRandomSignedUnit | 42 B / 13 ins | 42 B / 13 ins | 13/13 |
| AnimationRandomSignedRange | 56 B / 16 ins | 56 B / 16 ins | 16/16 |

Their instruction sequences match after normalizing relocated call and data
addresses. The signed conversion retains the native 2^-31 scale and -1
subtraction order; the unsigned conversion retains 2^-32. The signed-range
owner performs the final maximum multiplication after converting the random
integer. All three call the real RandomNext32 implementation.

AnimationRandomSignedRange is now independently linked and accepted as the
complete 56-byte owner at4070A0. Its caller is ReadAnimationFloat case10010 at
44B18F, which chooses scene/text RNG from the VM flag and supplies PI. The
isolated context compiles the real ReadAnimationFloat caller together with
RandomNext32 and the signed-range helper; this reproduces the target private
ESI state/one stack-float ABI without register annotations. The four reviewed
fields (one REL32 call and three x87 literal references) replay with zero byte
differences across the complete PDB-owned extent. The original 4070A0..4070D7
body ends in RET4; eight CC bytes precede the separate 4070E0 function. This
proves the source/codegen match, not original TU or class ownership.

All three random-conversion leaves now have independent canonical linked-PE
units and complete public primary-TU PDB extents:

| Function | Target extent | Replayed relocation fields | Result |
| --- | ---: | ---: | --- |
| AnimationRandomUnit | 36 B | 3 | 0 differences |
| AnimationRandomSignedUnit | 42 B | 4 | 0 differences |
| AnimationRandomSignedRange | 56 B | 4 | 0 differences |

The unit and signed-unit boundaries are reviewed at 0x458DA0..0x458DC3 and
0x458DD0..0x458DF9. Raw reference scans identify their direct callers and find
no interior control-flow or absolute-pointer references. The signed-range
boundary is reviewed at 0x4070A0..0x4070D7, with its sole direct caller at
0x44B18F and no interior references.

The non-runnable caller-context probe enters through ReadAnimationFloat rather
than calling these helpers directly. This lets LTCG infer the private ESI
random-state input and, for signed-range, the one stack float/RET4 ABI. A
synthetic direct signed-range caller instead produced a 64-byte ordinary
stack-argument function and was rejected. The probes grant no runtime
execution or original-TU authorship claim; exactness comes from the complete
56/42/36-byte linked-owner replays and all reviewed relocation fields.

The argument-reader leaf also improved:

| Function | Native extent | Candidate in that snapshot | Aligned instruction keys |
| --- | ---: | ---: | ---: |
| ReadAnimationFloat | 540 B / 132 code ins | 540 B / 132 code ins | 128/132 |
| ReadAnimationInteger | 219 B / 33 code ins | 219 B / 33 code ins | 32/33 |
| AnimationFloatDestination | 124 B / 22 code ins | 124 B / 22 code ins | 21/22 |
| AnimationIntegerDestination | 104 B / 17 code ins | 104 B / 17 code ins | 16/17 |

The 21/22 `AnimationFloatDestination` key count above is the older instruction-key diagnostic (it treats the absolute jump-table base as an unmatched key). The strict linked comparison now replays all 14 relocation fields and all 124 owned bytes with zero differences; `config/matches.csv` records the canonical exact result.

ReadAnimationFloat now has the native entry sequence
fld [esp+4], push esi, fld st(0), mov esi,eax. Its 23-entry jump table has the
same relative case offsets as the target, including the non-monotonic random
case order 10011, 10012, then 10010. The code region is 448 bytes / 132
instructions on both sides, followed by the 92-byte jump table. The three
random paths now share the native float spill/reload return shape and call the
real signed-range, unit and signed-unit C++ helpers. The remaining four
code-only differences are localized to the signed-range path: the candidate
selects the random-state address before loading the 3.1415927f argument, while
the target loads that constant first. This is a diagnostic match, not an exact
leaf claim.

At the earlier baseline, before the event-scan source spelling experiment, the
complete interpreter owner was 12,084 B with 1,050/3,308 target instruction
keys aligned. The argument-reader code regions are now measured without
disassembling their jump tables as instructions: the integer reader is
32/33, the float destination is 21/22, and the integer destination is 16/17.
For each of these three leaves, the only unmatched code key is the absolute
jump-table base; all case bodies and default returns align after relocation
normalization. Their full function extents and trailing data remain intact.

A historical event-scan comparison-order trial produced a 12,372-byte
full interpreter owner, with 1,114/3,308 whole-extent instruction
keys aligned (the full owner disassembly contains 3,475 candidate keys). The
candidate has 262 call mnemonics, equal to the target, and 384 branch mnemonics
versus 406. This improves the diagnostic key alignment over the earlier
12,084-byte baseline, but also grows the owner by 288 bytes; it is a compiler
experiment, not an unconditional size improvement or an exactness claim. The
event scan still reloads the event field during the loop and uses different
registers from the native sequence.

That full-graph candidate used an EBP frame, reserved `0xE0` bytes without
aligning ESP and kept the VM in EBX. Do not use those frame measurements for
the current narrow frontier.

### Two-float tween result lifetime

An earlier trial named the scale result `AnimationFloatPair scaleResult`
before assigning `self->scale`. The current source assigns the return value
directly; VC9 still uses the ordinary hidden result buffer.

The 2026-11-22 full Stage-linked snapshot showed the StepAnimationFloatPairTween
call using the native private register roles: EDI addresses scaleTween, EBX
carries the hidden result buffer, and EAX returns its address; the caller then
copies the two float members and sets the scale flag. The native call at
0x44DBEC uses the same EDI/EBX/EAX roles. That old candidate call was at
0x41B25D in an 11,552-byte ExecuteAnimationVm contribution, but its receipt is
now stale after AnimationTween.cpp changed. Treat this as historical ABI
evidence, not a current call-site address or full-owner match.

### Earlier tween-context diagnostic

The dedicated `animation-execution-tween-context` frontier compiles the
interpreter together with the maintained `AnimationTween.cpp`, `StageTween.cpp`
and `StageEasing.cpp` sources. The tween TU is built with frame-pointer omission
(`/Oy`) while the interpreter retains its own profile. This is a real linked
C++ dependency context, not an opaque helper declaration.

PDB contribution ownership independently identifies the complete
`StepAnimationFloatPairTween` body at candidate `0x00404760`, exactly 673 bytes
and 221 instructions, matching the native extent `0x0044E910..0x0044EBB0`.
Its four relocation fields are the timer call at `+19`, time-scale address at
`+70`, double literal at `+363`, and factor call at `+579`. At HEAD `1cc8b50`,
replaying those fields leaves 33 differing bytes; 215/221 instruction keys
align. The remaining differences include the mode-17 component-add order and
mode-8 x87 operand scheduling. This leaf is still non-exact.

In that snapshot the complete PDB-owned interpreter was 11,636 bytes
with 3,423 candidate instructions, 1,139/3,308 native instruction keys aligned,
258/262 calls and 375/406 conditional branches. Its prologue aligns ESP to
eight bytes and reserves `0xD4`, but keeps the VM argument in ESI; native uses
EDI and a `0xCC` frame. These measurements make the dependency context
reproducible and expose the next boss-level gap; they do not grant exactness or
runtime credit. Build it with:

    scripts/repo-python scripts/build-match-unit.py --unit animation-execution-tween-context

The linked image is still a diagnostic graph with unrelated dependency anchors;
it is not runnable and earns no exactness credit. No ASM, byte stubs, padding,
or clipped extents are used. The targeted incremental link reuses the other
52 support objects and recompiles only the affected translation unit.

Build the bounded frontier with:

    scripts/repo-python scripts/build-match-unit.py --unit update-stage-real-interpreter-animation-oy

## Flag opcodes are bit fields (2026-11-28, not applied)

Every native setter of the VM flags at +0x404 (opcodes 66, 67, 72, 73, 74, 80,
82, 85, 86, 87, 89 and the first half of 65) and of +0x408 (opcode 99) uses
VC9's bit-field store: `shl; xor reg,[mem]; and; xor [mem],reg`, and for bit 31
`shl 31; and 0x7fffffff; or`. The current masked `ReplaceBits` spelling gives
the load/compute/store form instead. The second half of opcode 65 (bits 20-21)
is the register form in native and should keep the masked spelling.

Measured in `animation-execution-tween-context`:

| Variant | Code bytes | Native-shape bodies | Normalized LCS |
| --- | ---: | ---: | ---: |
| HEAD masked setters | 11,680 | 53/102 | 2,890 |
| Local bit-field struct, `reinterpret_cast` reference to `vm->flags` | 11,588 | 65/102 | 2,789 |
| Whole-VM view struct with bit fields at +0x404/+0x408 | 11,588 | 65/102 | 2,789 |
| `AnimationVmFlags::bits` union member in `AnimationVm.hpp`, +0x408 by view | 11,588 | 65/102 | 2,953 |
| Same, +0x408 as an anonymous-union member | 11,588 | 65/102 | 2,812 |

The case bodies are right in every variant. Whole-owner alignment depends on
x87 `fld/fadd` operand order in the post-loop update section, which flips
between variants even though that code is textually unchanged (see the x87
scheduling note in KNOWLEDGE_BASE.md). Only the header member variant keeps
native order there. The source is still the HEAD masked form, because the
header member variant changes `AnimationVm.hpp`. That header is a transitive
receipt input of 295 exact units in 160 contexts, so applying it needs that
whole replay. The patch is in `.analysis/claude-animation-flag-bitfields-member.patch`.
The `.cpp`/`.inc`-only variants need 24 units / 23 contexts.

Native also writes `otherPosition` before `translation` in the
`animation_child_front` tail (opcodes 90 and 92). With the header member
variant, reordering the source to match shrinks the owner to 11,904 bytes but
lowers alignment to 2,932, because the front and draw tails merge
differently. In native, the 96, 97 and 91 tails jump into one shared
translation-copy block; ours keeps separate copies.

Tools: `.analysis/claude-case-bodies.py BUILD SYMBOL ADDR CODE_SIZE` compares
each case body's size and mnemonic shape (`--show I,J` prints bodies side by
side; indices are jump-table indices, i.e. opcode + 1);
`.analysis/claude-region-lcs.py` gives per-body alignment for two builds;
`.analysis/claude-mnem-lcs.py` gives the whole-owner operand-normalized
alignment.

## VC9 C2 allocator evidence (2026-12-04)

The `ExecuteAnimationVm` investigation now uses the same style of compiler-internal evidence that proved useful in TH075, TH09, and TH10: debugger-attached inspection of the actual pinned linker backend, rather than inferring register allocation from disassembly alone. The TH11 backend's relevant routines include `ChoosePhysReg`, `StackPacking`, `StkColorCmp`, and `StkStackAlloc`.

The focused `ChoosePhysReg` trace captured 233 choices for `ExecuteAnimationVm`. The current candidate assigns `_vmInput` (priority 5473) to EBX and `_instruction` (priority 3534) to EDI. The constraint trace shows the VM live range being admitted to EBX before the later instruction range is split to EDI. Native code requires the opposite ownership: EDI for the VM view and EBX for the instruction cursor. The native prologue reserves 0xCC bytes; the candidate reserves 0xE4.

The debugger trace completed its focused allocator capture but the debug-link process later raised SIGABRT and left no valid debug PE. Treat the 233 allocator decisions as provisional state evidence only. The ordinary linked PE confirms the candidate's 0xE4 frame and reversed register ownership; no debug/normal text-equality claim is made.

Native inspection of the child-ID path shows that `AnimationVmId` is returned through a hidden result buffer held in ESI. `CreateAnimationVmId` at `0x00456020` and the cleanup helper at `0x00456520` operate on that same buffer. The candidate retains the same seven factory calls and five cleanup call sites, with the same two shared cleanup tails, so this ABI/call-topology is already substantially aligned.

Directly spelling the function parameter as `register AnimationExecutionView *self` did not alter the prologue or register ownership. Removing `register` from the local `self` was byte-identical. These are negative controls, not candidate fixes. The next source experiments should target the lifetime/split order of the VM and instruction live ranges, and each must be evaluated with the C2 trace before being retained.

## Follow-up allocator experiments (2026-12-04)

Additional controlled changes to the single `ExecuteAnimationVm` owner have been rejected: binding four `AnimationVmId` factory returns to const references is byte-identical; the corresponding `childId` stack elements are hidden-result buffers, not redundant copies. Cursor-first declaration, a const current-instruction alias, a raw 16-bit-word cursor, a distinct derived view type, `__restrict`, and `/Ob1` do not produce the native register ownership. A do/while rewrite changes the body but retains the 0xE4 frame and reversed registers. Removing the cursor local yields a short-lived ECX temporary rather than the native EBX cursor.

C2 disassembly identifies the ordering stage more precisely: `Color` calls `OrderGlobregs`; `OrderGlobregs` applies `CmdSetConstraints` and inserts candidates with `InsertInList`; `InsertInList` sorts by the symbol field at `+0x0c` (with `+0x44` as a tie-breaker). The current `_vmInput` value is 5473 and `_instruction` is 3534, which explains why the VM pointer claims EBX before the cursor receives EDI. The next experiments should target the source-level live ranges and spill-cost inputs that feed this field.

The earlier four-child-ID-stack-slot explanation is withdrawn: a by-value-to-const-reference experiment generated exactly the same linked bytes. The frame-size discrepancy remains unresolved.

## Compiler profile and allocator crossover (2026-12-04)

A controlled compile/link matrix on the single `ExecuteAnimationVm` primary TU
separates the register-allocation crossover from the remaining codegen gap.
The native owner is 11,640 bytes of code plus its 416-byte dispatch table
(12,056 bytes total). The maintained `/O2 /Oy- /Ob2 /GL` candidate is
11,568 bytes of code plus the same 416-byte table: 3,198 decoded code
instructions versus 3,203 native, exactly 262 calls versus 262, 142
unconditional jumps versus 147, and 258 conditional branches versus 259.
Its frame is `0xE4` rather than `0xCC`; its VM parameter is assigned EBX and
its instruction cursor EDI. The code-size difference is 72 bytes, not a
large missing body.

`/Os` is a useful allocator control, not a viable candidate. It changes the
VM parameter to EDI and the instruction cursor to EBX, matching the native
register ownership, but shrinks the code to 9,856 bytes (2,840 instructions,
252 calls) and grows the frame to `0xFC`. The focused C2 `ChoosePhysReg`
trace records `_instruction` priority 3,381 assigned EBX and `_vmInput`
priority 2,031 assigned EDI. The ordinary `/O2` trace instead records
`_vmInput` 5,473 assigned EBX and `_instruction` 3,534 assigned EDI. This
shows that the optimization mode changes the actual spill-cost/priority
inputs and allocation order; it is not a register-name or declaration-order
effect. A function-local `#pragma optimize("s", on)` produces the same
`0xFC`/10,272-byte contribution shape as `/Os`, so the pragma does not give
a hybrid allocation.

Additional flag controls: `/G5`, `/GB`, and `/Ob3` retain the `/O2` 11,568-byte
code, 3,198-instruction body, `0xE4` frame, and EBX/EDI assignment. `/Ob0`
and `/Og-` radically change the body and are rejected. `/Oi-` cannot link
under the current freestanding support graph because it introduces unresolved
CRT math/memory calls. The normal-COFF control has a `0xC8` frame but keeps
the reversed EBX VM assignment and emits only 11,144 code bytes (3,403
instructions) before its dispatch table; its 11,560-byte PDB contribution
includes that 416-byte table. It is therefore not an 80-byte near-match: the
code is 496 bytes short.

The `__restrict` parameter control changes the two symbol priorities to
5,576 and 3,562 but still assigns VM to EBX and cursor to EDI. A direct
`self` parameter has the same 5,473/3,534 priorities as `vmInput`. The next
useful experiment is to identify which source-level liveness/spill-cost
operations establish the `tagSYM +0x0c` values before `OrderGlobregs` sorts
them; further parameter renaming, declaration reordering, and global
optimization-mode switches are now ruled out.

## C2 spill-priority accumulation and symbol identity (2026-12-04)

A hardware watchpoint on the C2 `tagSYM +0x0c` field reached the actual
priority-update loop in `Spillcosts`. At `0x51063470` and `0x510634b4`,
the compiler loads the symbol's `+0x18` accumulator, multiplies it by the
current block weight in EDX, and adds the product to `+0x0c`. The alternate
path subtracts a weighted amount. The update is conditional on the symbol's
live-state flags and block state; this is a weighted spill-priority
calculation, not a name/declaration-order heuristic.

The first `SpillOrDefer` observation for symbol index 479 had `+0x0c = 144`.
A later watchpoint caught a weighted update at `0x510634b4`. However, C2
reuses/clones `tagSYM` objects: the object carrying index 479 at that stage
is not yet proven to be the exact object passed to `ChoosePhysReg`. A
separate `GoptGenSym` object with the same index also has a different
address and an initially empty name. Therefore symbol index alone is not
a sufficient identity key. The `ChoosePhysReg` trace records the final
named objects and their priorities (`_vmInput` 5,473 and `_instruction`
3,534 under `/O2`; `_vmInput` 2,031 and `_instruction` 3,381 under `/Os`).

Next investigation: follow the final named `tagSYM` object by pointer
identity through the C2 symbol-cloning/rewrite path into the weighted
`Spillcosts` lists. Do not attribute the observed 144 or subsequent
watchpoint values to the final register candidate until that identity
chain is proven.

## 2026-12-04: Full `Color` / `Spillcosts` trace for `ExecuteAnimationVm`

A target-function-filtered debugger run now follows the complete `Color` call
for `ExecuteAnimationVm`, not just the final `ChoosePhysReg` snapshot. The
watched `tagSYM` objects were verified by pointer identity at the later
`ChoosePhysReg` candidates: `_vmInput` is the same object at `0x02e805e0`
(symbol 472), and `_instruction` is the same object at `0x02e807d8`
(symbol 479). `Color` returns with the same final priorities reported by
`ChoosePhysReg`, so the watchpoint history is not a stale-object sample.

The `/O2 /GL` `Color` pass invokes `Spillcosts` 20 times: three calls with
register class 1 and 17 calls with class 0. `/Os /GL` invokes it 23 times:
three class-1 calls and 20 class-0 calls. Both profiles use the same two
call sites; the repeated class-0 calls are the looped site. This is a
measured pass-count difference, not an inference from generated code size.

The `/O2` trace recorded 1,485 hardware-watchpoint stops, of which 1,467
changed one of the two priority fields. The observed deltas partition as
follows:

| Symbol | Weighted adds at `0x510634b4` | Subtractions at `0x510634c4/0x510634c9` | Adds at `0x5106347b` | Other reset/copy deltas | Final |
|---|---:|---:|---:|---:|---:|
| `_vmInput` | 349 writes, +6,842 | 417 writes, -1,397 | 5 writes, +96 | -68 | 5,473 |
| `_instruction` | 539 writes, +4,218 | 148 writes, -608 | 5 writes, +68 | -144 | 3,534 |

The arithmetic reconciles exactly: `6842 - 1397 + 96 - 68 = 5473`, and
`4218 - 608 + 68 - 144 = 3534`. The key is weighted cost, not raw hit count:
`_instruction` receives more positive-add operations (539 versus 349), but
`_vmInput` receives a much larger accumulated weighted addition (+6,842
versus +4,218). That is why the `/O2` ordering still favors `_vmInput` by
1,939 points.

The relevant C2 positive-cost sequence is `mov ecx,[eax+0x18]; imul
ecx,edx; add [eax+0x0c],ecx`. The subtraction path uses either the local
block weight (`[ebp-0x18]`) for `PogoFlag == 2`, or `edx` otherwise. The
two symbol objects then reach `ChoosePhysReg` unchanged at priorities 5,473
and 3,534: `_vmInput` is assigned EBX and `_instruction` EDI.

The `/Os` control still flips the assignments, with `_vmInput` 2,031 in EDI
and `_instruction` 3,381 in EBX, but it emits only 9,856 code bytes and a
`0xFC` frame versus `/O2`'s 11,568 code bytes and `0xE4` frame. Do not
promote `/Os`. The useful next source experiment is to change the weighted
use/liveness pattern inside this one function while retaining `/O2` codegen;
parameter renaming and declaration reordering are already ruled out.

## 2026-12-04: maintained-unit rebuild and compiler-trace provenance correction

The maintained `animation-execution-tween-context` unit was rebuilt with
`scripts/build-match-unit.py --unit animation-execution-tween-context`.
Its current `ExecuteAnimationVm` contribution has a `0xE4` frame, 11,568
code bytes before the 416-byte dispatch table, and 3,198 decoded code
instructions (262 calls, 142 unconditional jumps, 258 conditional branches).
The native owner has a `0xCC` frame, 11,640 code bytes plus the same
416-byte table, and 3,203 instructions (262 calls, 147 unconditional jumps,
259 conditional branches). The maintained unit is still not exact.

Important provenance correction: the detailed C2 `Spillcosts` watchpoint,
20-call pass sequence, 5,473/3,534 priorities, and high-cost basic-block
aggregation previously recorded in `.analysis/compiler-vc9` were produced
by linking `build/probe-ltcg/AnimationExecutionCurrentInstructionAlias/
source.ltcg.obj`, not the maintained unit's
`build/match-linked/AnimationExecutionTweenContext/source.ltcg.obj`.
Those figures are probe-specific until reproduced against the maintained
source object. The aggregate code shape is close, but the object files have
different hashes; equal frame/instruction/call counts do not prove byte or
compiler-state identity.

The current-source trace runner
`.analysis/compiler-vc9/trace-animation-current-source-watch.py` now links
the maintained unit object with the unit's existing support objects. Use its
trace as the authority for the next source decision. Re-run the pass-by-pass
and block-liveness investigations against that same object before changing
the C++ source. In particular, do not carry the probe's 20-call priority
sequence or its 784/672 block contributions over to the maintained source
without matching current-source evidence.

The working source currently retains `register` on both `self` and
`instruction`; the worktree is clean at this checkpoint. A prior observation
about an uncommitted `register` removal was not established in the current
checkout and must not be treated as a verified source experiment.

Pointer equality across C2 stages is not, by itself, proof that a `tagSYM`
object has retained the same lifetime. Track `SymAlloc`/`SymFree` and symbol
table membership together before making object-identity claims. The
high-cost probe blocks have not yet been mapped to their live/gen/kill
sets; inspect the `tagBLOCK` bitvectors and tuple operand chains on the
maintained source trace before attributing the costs to particular C++
statements.

## 2026-12-04 maintained-source spillcost correction and loop-scoped cursor

A fresh build of the maintained `animation-execution-tween-context` unit was
used as the source of truth for the C2 traces. This corrects the earlier
probe-only `Color` / `Spillcosts` summary above: the old 20-call,
`_vmInput` 5,473 / `_instruction` 3,534 trace came from
`AnimationExecutionCurrentInstructionAlias/source.ltcg.obj`, not the
maintained `source.ltcg.obj`. The maintained candidate is 11,984 bytes
including the 416-byte dispatch table, with a 0xE4 frame, 11,568 code
bytes, 3,198 instructions, 262 calls, 142 unconditional jumps, and 258
conditional branches. The native owner is 12,056 bytes, with a 0xCC
frame, 11,640 code bytes, 3,203 instructions, 262 calls, 147
unconditional jumps, and 259 conditional branches.

The maintained-object debugger trace reaches `Color` for
`ExecuteAnimationVm` and calls `Spillcosts` 20 times: three class-1 calls
and 17 class-0 calls. The earlier two-call report was a truncated watch
trace, not the complete allocator pass. The final priority is 3,534 for
`_vmInput` and zero for `_instruction`; only `_vmInput` reaches the final
`ChoosePhysReg` pass. The linked prologue still places the VM pointer in
EBX and the instruction cursor in EDI.

The hardware-watchpoint history explains why the instruction symbol is
discarded. Across 1,426 stops there are 1,408 priority transitions:

| Symbol | `Spillcosts` weighted adds (`0x510634B4`) | weighted subtracts (`0x510634C9`) | `0x5106347B` adds | other / cleanup | final |
|---|---:|---:|---:|---:|---:|
| `_vmInput` | 539 writes, +4,218 | 148 writes, -608 | 5 writes, +68 | -144 | 3,534 |
| `_instruction` | 2 writes, +8 | 707 writes, -2,621 | 1 write, +2 | -61 plus +2,672 cleanup/reset | 0 |

The instruction cursor is not merely missing from the final chooser: its
priority is repeatedly reduced by 707 weighted subtract operations, while
the VM pointer receives hundreds of positive weighted updates. The
cleanup/reset writes are kept separate from actual weighted benefit.

The call-scoped watchpoint reduction accounts for all 1,408 writes across
the 20 calls. Call 2 (class 1) performs 43 `_vmInput` and six
`_instruction` priority writes but has zero net effect on either symbol.
Call 6 (class 0) is the dominant pass: `_vmInput` changes by +3,534,
while `_instruction` has 695 weighted subtracts (-2,600), one weighted
add (+2), and a +2,598 cleanup/reset write, for zero net change in that
call. The remaining nonzero instruction deltas are -15 in call 8, -61
in call 16, and +76 in call 18; they cancel exactly. The other calls
produce no net priority change. This separates the hot block-cost pass
from the later cleanup and reset paths.

A natural source-shape experiment moved `AnimationInstruction *instruction`
inside the interpreter loop, made the loop condition read
`self->instruction->frame`, and moved `animation_event` outside the loop
so event entry does not jump into the local's scope. Direct instruction
updates remain field writes, and `animation_next` / `animation_jump`
continue to update `self->instruction`. This reduced the owner to 11,600
bytes (11,184 code bytes; 3,195 instructions; 0xE4 frame) and, crucially,
made both symbols reach `ChoosePhysReg`: `_vmInput` priority 20 and
`_instruction` priority 16. The emitted prologue still uses EBX for the
VM pointer and EDI for the cursor, so this is a useful allocator control,
not an exact candidate.

Adding only `StageTimerView &vmTime = self->time` to that loop-scoped
variant flips the priorities: `_instruction` 20 and `_vmInput` 13, and
both symbols still reach `ChoosePhysReg`. The linked owner is 11,672
bytes with a 0xEC frame and 11,256 code bytes, but its prologue still
places the VM pointer in EBX and the cursor in EDI. The `ChoosePhysReg` result is an index into C2's 96-byte `tagPHYSREG`
descriptor table, not an x86 register number. `TupMakePhysReg` computes
`0x5124E568 + index * 96` and stores that descriptor pointer in the
generated tuple at offsets `+0x18` and `+0x1C`. Thus the selected indices
(`0x20` / `0x07` in the time-only probe) still need to be followed through
tuple lowering before they can be mapped to the final EBX / EDI machine
registers.

The corresponding `vmFlags`-only alias removes `_instruction` from the
final chooser; combining `vmTime` and `vmFlags` also leaves only
`_vmInput` as a candidate. Do not carry the flags alias forward. The
time-only alias is the promising branch for further register-table and
allocator investigation.

All of these experiments were isolated linked-unit builds and focused
C2 debugger runs. No full cold replay was run, and no assembly or padding
was introduced.

## 2026-12-04: semantics-preserving `for` cursor scope

Correction to the earlier loop-scoped probe notes: the saved 11,600-byte
and 11,672-byte variants moved `animation_event` outside the loop but
jumped directly to `animation_update` after handling an event. The
original loop re-evaluates its frame condition after the event handler,
so those probe variants are not semantically equivalent and must not be
promoted or used as allocator evidence for the maintained implementation.

The live source now expresses the original loop backedge explicitly:

```cpp
animation_loop:
for (instruction = self->instruction;
     instruction->frame <= self->time.current;
     instruction = self->instruction)
{
    // existing opcode dispatch and next/jump labels
}
animation_event:
    // existing event selection and saved-state handling
    self->instruction = Next(label);
    goto animation_loop;
```

The `for` initializer and increment reproduce the original comma-expression
assignment at the `while` condition and after each `continue`. The explicit
`goto animation_loop` preserves the event path's original loop-condition
recheck. This is a natural C++ control-flow transformation, not an assembly
or padding workaround.

The maintained `animation-execution-tween-context` unit was rebuilt and its
receipt verified. Current `ExecuteAnimationVm` contribution is 11,520 bytes
(11,104 code bytes plus the 416-byte dispatch table), with a `0xE4` frame
and 3,174 decoded code instructions (261 calls, 143 unconditional jumps,
259 conditional branches). Native is 12,056 bytes (11,640 code bytes plus
the same table), `0xCC` frame, and 3,203 instructions (262 calls, 147
unconditional jumps, 259 conditional branches). This is a meaningful
compiler-shape change but is not exact: the contribution is 536 bytes
smaller and the frame is 0x18 bytes larger.

A fresh C2 trace against the rebuilt maintained object shows two
`Spillcosts` calls in `Color`, both class 1, and two final
`ChoosePhysReg` candidates:

| Symbol ID | Final priority | Selected descriptor | Available candidates |
|---|---:|---|---|
| 472 (`_vmInput`) | 10 | `GF1` (index `0x20`) | `GF1`–`GF7`, all cost 0 |
| 479 (`_instruction`) | 112 | `EAX` (index `0x01`) | `EAX`, `ECX`, `EDX`, `ESI`, all cost 0 |

The descriptor fields were read from the actual `tagPHYSREG` entries after
`ChoosePhysReg`, not inferred from the selected indices. The emitted
prologue still uses EBX for the VM base and EDI for the instruction cursor;
the global `ChoosePhysReg` selection is therefore not yet a proven mapping
to those final machine-register assignments. The menu-page0F local
`RegAssign`/`TupMakePhysReg` breakpoints did not fire for this function, so
do not claim that lowering path is understood yet.

Next: trace the target function's actual post-`Color` lowering path for
these two descriptor pointers, then test `vmTime`/`vmFlags` aliases only on
this semantics-preserving `for` form. Keep the earlier event-to-update
probes as invalid codegen controls.

## 2026-12-04 maintained-source chooser correction

A fresh GDB trace of the maintained `AnimationExecutionTweenContext` unit reached the actual `ChoosePhysReg` selection epilogue at C2 offset `0x36c41` (not the function-entry breakpoint at `0x369a0`). The entry breakpoint is too early to read `[ebp-4]` as a chosen register: that local is assigned during the candidate loop. Any chosen-index interpretation taken at entry is therefore not evidence.

At the internal selection point, the two target symbols were:

- symbol 479 (`_instruction`): priority 224 at selection, class 0, chosen index 1;
- symbol 472 (`_vmInput`): priority 56 at selection, class 0, chosen index 1.

Both wrote the same `tagPHYSREG` descriptor pointer to `tagSYM+0x10`. The class-0 candidate list read from the compiler is `[1, 2, 3, 7, 8, 4, 6]`; the compiler's `RegName` table maps 1 to EAX, 2 to ECX, 3 to EDX, 7 to ESI, 8 to EDI, 4 to EBX, and 6 to EBP. The selected descriptor has `+0x1c == 1` and `+0x20 == 32`. The latter field is not the `RegName` index; its semantic role remains unclassified. The previous table distinguishing `_vmInput` as GF1 and `_instruction` as EAX is not supported by this selection trace and is superseded pending a trace through the descriptor consumer.

The `10` / `112` priorities in the earlier `current-source-watch` log are values observed at `Color` return, not the values read at the internal `ChoosePhysReg` selection point. They must not be presented as the same phase measurement. The two `Spillcosts` calls were observed with class 1, while the `ChoosePhysReg` calls for these symbols used class 0; those are distinct call arguments/stages.

Static disassembly located `TupMakePhysRegTmpReg` consumers worth tracing next: `LoParameters` calls it at `0x5121487f` with EAX set to 1 and ECX to `0x10`; a `LoMapToMachine` branch calls it at `0x51218c46` with EAX set to 3. These are call-site facts only, not yet proof that either call lowers the two target symbols. `LoFinalLower` separately uses `LoMakePushReg` / `LoMakePopReg` with register index 4 (EBX), which is local save/restore work and must not be confused with the global-symbol assignment.

The first post-`RegSimpleAssignBody` lowering trace armed `Lower`, `LoLowerTuple`, and `LoMapToMachine` too late to observe earlier lowering. Its lack of hits is not evidence that those stages are absent. The next trace must arm `Lower` / `LoParameters` from the beginning, capture `TupMakePhysRegTmpReg`, and correlate the tuple/symbol identity before changing the C++ source. No source or ASM/padding changes are claimed by this analysis note; no full cold replay was run.

## 2026-12-04 maintained-source `LoFinalLower` and prologue correlation

A focused GDB run against the maintained `AnimationExecutionTweenContext/source.ltcg.obj` now reaches the actual `LoFinalLower` opcode handler. The pinned C2 `LoFinalLower` dispatch table maps opcode `0x318` to the handler at `0x511FE872`; that handler calls `TupMakePhysReg` while rewriting the tuple's destination. The target `ExecuteAnimationVm` reaches this handler six times.

A separate chooser trace against the same maintained source object confirms pointer identity: the symbol-table objects for `_instruction` (ID 479, `0x029BF5F8`) and `_vmInput` (ID 472, `0x029BF400`) are exactly the first arguments observed at the internal `ChoosePhysReg` selection point. Both are class 0, and both select descriptor index 1. Their selection priorities are 224 (`_instruction`) and 56 (`_vmInput`). The class-0 candidate list is `[1, 2, 3, 7, 8, 4, 6]`; `RegName[1]` is `eax`.

The `0x318` handler's tuple operands include the runtime descriptor pointer `0x77ABE5C8`, whose `tagPHYSREG` register ID is 1 (`EAX`). This proves that the EAX descriptor reaches the final-lowering IR. It does **not** prove that EAX is the final register holding either C++ local: the maintained linked executable's actual `ExecuteAnimationVm` prologue at `0x004018A0` still loads the VM parameter into EBX and the instruction cursor into EDI. Native TH11 at `0x0044B4B0` does the reverse: parameter into EDI and cursor into EBX. The candidate frame is `0xE4`; native is `0xCC`.

This resolves the earlier descriptor question but exposes a separate allocator boundary: the `ChoosePhysReg` / `0x318` descriptor path is not, by itself, the source of the final parameter/cursor register ownership. Continue through the post-`LoFinalLower` register assignment and prologue generation before attributing EBX/EDI to those descriptors. In particular, inspect `RegSimpleAssignBody`, `RegBuildGlobalConflict`, `RegBuildConflict`, and the machine-dependent EBX availability decision; do not infer final register ownership from the intermediate `tagPHYSREG` alone.

The current checkout's source declarations are `AnimationExecutionView *self` (not declared `register`) and `register AnimationInstruction *instruction`. The earlier handoff statement that both locals were declared `register` described an older checkpoint, not this checkout. The semantics-preserving `for` loop remains in place; no ASM, padding, or source change is claimed by this trace.

## 2026-12-04 global-register / postspill assignment boundary

A second maintained-source GDB trace followed `dop2_GlobalRegAlloc` through `MdmFixEbxIntrinsics`, `Color`, and the later `RegSimpleAssignBody` path. `MdmWillUseEbxConservative` returned zero on all four observed calls for `ExecuteAnimationVm`. Therefore the current EBX/EDI mismatch is not explained by the conservative-EBX branch in `MdmFixEbxIntrinsics`; do not add a source workaround based on that theory.

The postspill disassembly establishes the next boundary precisely:

- `RegSimpleAssignBody` initializes its postspill maps, calls `RegBuildGlobalConflict` for the target function (the `NoColoring` global is zero), and then walks the lowered tuple chain.
- Its ordinary `RegAssignSrcs` / `RegAssignDsts` paths operate on local register-map entries and contain a `< 0x5c` symbol-index bound. The target `_vmInput` / `_instruction` symbols are IDs 472 / 479 and have symbol kind/flags word `0x0102`, so they do not enter the ordinary local-symbol assignment path.
- A target-filtered run of `RegAssign` and `RegAssigned` observed no calls for IDs 472 or 479. The four `RegAssigned` calls in the unfiltered maintained-source trace belonged to unrelated symbols 4394, 2006, 5046, and 5145. The earlier count of 953 is the ordinary assignment attempt count, not 953 assignments of either target symbol.
- The same target's `ChoosePhysReg` / `LoFinalLower` evidence remains: both global symbols select the EAX `tagPHYSREG` descriptor, and opcode `0x318` materializes that descriptor in final-lowering IR. The emitted prologue still loads the parameter into EBX and the cursor into EDI.

This places the remaining discrepancy after global-register selection and outside the ordinary local `RegAssign` path. Next trace the global-register lifetime/color rewrite (`Globregs`, `Color`, `InsertNewGlobregs`, and the post-`LoFinalLower` tuple chain) into `MdmGenProlog` / `MdmGenEpilog`. In particular, record the target symbol's `tagSYM+0x10` descriptor and the function's callee-save / register masks at the prologue boundary. Do not equate `RegName[1] == eax` with the final C++ variable home until that path is proven.

Controlled source-shape checks against the semantics-preserving event/loop form also narrowed the source side:

- Adding `register` to `self` alone did not change the generated prologue or `ExecuteAnimationVm` contribution.
- Removing `register` from `instruction` alone did not change the generated prologue or contribution.
- Moving the cursor declaration into the `for` initializer while preserving the event path's loop-condition recheck compiled successfully but produced the same 11,520-byte contribution, `0xE4` frame, and code hash (`14ee9c2a…`) as the `register self` / function-scope cursor control.
- A `StageTimerView &vmTime` alias used throughout the function changed the contribution by +36 bytes and introduced an ESI pointer to `self->time`, but retained EBX for the VM parameter and EDI for the cursor. A condition-only alias did not change the prologue.

These are diagnostic controls, not source promotions. The maintained source remains the committed semantics-preserving loop form. No assembly/padding or full cold replay was used.

## 2026-12-04: fresh maintained-owner rebuild and current `Color` priority trace

The maintained owner object and its receipt were stale relative to the checked-out
`src/AnimationExecution.cpp`: the receipt's owner source hash was `3e55...`, while
the current source hash was `38680a6646aa89aba226d948b5179cd66d552a720de4abe221ef292501635859`.
All 22 support-source hashes still matched. Only the owner translation unit was
recompiled with the unit's pinned `/TP /O2 /Oy- /Ob2 /Gy /MT /Isrc /EHsc /GL`
profile; the existing support objects were reused, the selected unit was relinked,
and `linked_receipt.verify_receipt` passed. No full cold replay was run.

Fresh owner object SHA-256:
`aaa92adac19b962c93eaae551ea781d7f01760f297873443894685306174c5e9`.
Fresh linked receipt SHA-256:
`127d4f626e4f615f21a573d264260e672b871c5bcf699281974b6c01f32f8835`.
The normal linked PE is valid. Its `ExecuteAnimationVm` prologue still loads the
VM parameter into EBX and the instruction cursor into EDI. Native loads the VM
parameter into EDI and the cursor into EBX. The fresh candidate remains 11,520
bytes total (11,104 code + 416 dispatch), frame `0xE4`, 3,174 instructions,
261 calls, 143 unconditional jumps and 259 conditional branches. Native is
12,056 bytes total (11,640 code + 416 dispatch), frame `0xCC`, 3,203
instructions, 262 calls, 147 unconditional jumps and 259 conditional branches.

The fresh `trace-registers.py` / `trace-animation-current-source-spillcosts-v2.py`
runs complete the target-filtered C2 capture (235 `ChoosePhysReg` decisions).
The final named candidates are now pointer-correlated in the same fresh object:

| Symbol | C2 symbol ID | Candidate object | Priority | Chosen descriptor | Available set |
|---|---:|---|---:|---|---|
| `_vmInput` | 461 | `0x029bf0e8` | 9,163 | EBX (index 4) | EBX only |
| `_instruction` | 445 | `0x029bec68` | 7,076 | EDI (index 8) | EDI only |

The nested symbol pointers passed to the chooser are `0x02bfa18c` and
`0x02bfa24c`, respectively. The chooser's `+0x20` candidate bitsets are already
singletons at selection time; it is not choosing EBX/EDI from an unconstrained
full integer-register list. This confirms the fresh normal-PE prologue and the
C2 assignment agree.

The fresh `Color` pass invokes `Spillcosts` 21 times: three class-1 calls and
18 class-0 calls. Hardware watchpoints on the exact two candidate objects
captured 1,432 priority writes. The arithmetic reconciles exactly:

| Update path | `_vmInput` | `_instruction` |
|---|---:|---:|
| Weighted adds at C2 `0x510634b4` | +11,850 | +8,112 |
| Weighted subtracts at C2 `0x510634c4/0x510634c9` | -2,715 | -1,164 |
| Other updates at C2 `0x5106347b` | +94 | +192 |
| Other writes (outside the three main update PCs) | -66 | -64 |
| Final `tagSYM +0x0c` | **9,163** | **7,076** |

The positive path multiplies the symbol's `+0x18` accumulated use count by
`edx` and adds it to `+0x0c`; `edx` is the current block's aggregate weighted
reference count. The negative path subtracts that weighted count (or the
unscaled block weight when the PGO mode flag is 2). `Spillcosts` stores the
current block weight at `[ebp-0x18]` and iterates the function's block list via
`[ebp-0x10]`. The current priority gap is 2,087 in favour of `_vmInput`.

This fresh trace supersedes the stale-owner EAX results and the old symbol IDs
472/479 recorded in the later `current-source-choose`, `current-source-lowering`,
and `LoFinalLower` notes. Those traces used the old owner object and must not
be used to explain the current maintained prologue. The 21-call,
1,432-write values above are the current-owner authority.

Next: capture `[ebp-0x10]` (the current `tagBLOCK`), `[ebp-0x18]` (its computed
weight), the block's PGO counters and first tuple at each priority update. Map
the high-weight blocks back to their tuple/source ranges, then make one
semantics-preserving source experiment aimed at the 2,087 priority gap. Do not
switch optimization modes or alter register names as a substitute for this
block-level analysis.

## 2026-12-04: current-source parameter allocation and prologue path

A focused C2 trace on the freshly rebuilt maintained owner confirms that
`MscProcessParams` visits `ExecuteAnimationVm`, but `MdmAlloRegParams` is never
called for this function. `LoParameters` is called with `EAX == 0x10`, and
`MdmGenProlog` / `MdmGenFrameInit` subsequently process the same `tagFUNC`.
`MdmGenProlog` returns frame size `0xE4`, matching the fresh linked image.
`MdmWillUseEbxConservative` is entered three times for the target and returns
zero each time. Thus neither flexible ABI parameter allocation nor the
conservative EBX-reservation path explains the current EBX/EDI ownership.

The VM parameter's EBX assignment is produced by the global-register
`Color`/`ChoosePhysReg` path already traced above. Continue investigating the
singleton candidate masks and the weighted priorities; do not spend more time
trying to change `MdmAlloRegParams` for this `__stdcall` function.

## 2026-12-04: current-source global-register candidate masks and CFG evidence

A second fresh C2 run against the maintained `AnimationExecutionTweenContext`
owner re-read the candidate bitvectors at the actual `ChoosePhysReg` selection
point. This corrects the stale ID 472/479 traces: the current owner uses
symbol 461 (`_vmInput`) and symbol 445 (`_instruction`). Their
`tagSYM+0x20` sparse bitvectors are already singleton at selection:
`_vmInput` has `[4]` (EBX), `_instruction` has `[8]` (EDI). The chooser selects
those same indices, at priorities 9,163 and 7,076 respectively. The
`tagSYM+0x10` field is still zero at this point; do not interpret it as the
selected descriptor. The choice is represented by the selected index and the
candidate bitvector in this trace.

The current-source `tagBLOCK` probe also read the sparse bitvectors at
`+0x48` and `+0x50` for the largest priority-delta blocks. In blocks
`0x03229608` and `0x0322A308`, both sets contain symbol 461 and omit symbol
445. In block `0x02D54808`, `+0x48` contains 461 only while `+0x50` contains
both 461 and 445. The roles/direction of these two block sets have not yet
been proved from the C2 consumers, so these are recorded as raw set-membership
facts, not labelled live-in/live-out facts.

The source-level alias `State(vmInput)` is explicitly an identity helper
(`return vm;`), and `AnimationExecutionView` is a typedef of
`AnimationVmView`. Thus the maintained C++ spelling
`AnimationExecutionView *self = State(vmInput)` does not introduce a distinct
runtime object; C2 coalesces the parameter and its alias into the global
symbol `_vmInput`. A direct-parameter spelling experiment is now warranted,
but must be measured against the same owner object and chooser trace before
promotion.

## 2026-12-04: direct parameter spelling experiment rejected

Tested the natural C++ spelling `int __stdcall ExecuteAnimationVm(
AnimationExecutionView *self)` and removed the identity alias
`AnimationExecutionView *self = State(vmInput)`. Rebuilt only the
`animation-execution-tween-context` owner unit and traced the fresh C2 link.
The candidate prologue remained `mov ebx, [ebp+8]` and the frame remained
`0xE4`; the target still uses `mov edi, [ebp+8]` and frame `0xCC`. Neither
`MdmAlloRegParams` nor `LoParameters` ran for the target, and
`MdmGenProlog` still returned `0xE4`. Therefore the source spelling change is
not a register-allocation lever and was reverted; the maintained source and
owner object have been rebuilt back to the baseline state.

The experiment also changed which `tagSYM` ID 445 represented (its chooser
mask became `[31..38]`, the `GF0..GF7` class), so old symbol-ID assumptions
must not be carried across source-shape experiments. Always rediscover the
symbols from the fresh owner before interpreting chooser records.

## 2026-12-05 — C2 global liveness and cursor-scope checkpoint

The active scope remains `ExecuteAnimationVm`; no second function is opened.

### Source/build checkpoint

- Retained the function-scope `AnimationInstruction *instruction` with the explicit `animation_loop` / `for` backedge. The loop-scope declaration experiment reduced the linked contribution to 11,520 bytes and was not retained.
- The retained function-scope-for unit build verifies its linked receipt and produces a 12,008-byte function contribution with 413 decoded address fields. The native prologue is still `EBX = vm`, `EDI = instruction`; the target requires the opposite assignment and a smaller frame (`0xCC` versus the candidate's `0xE4`). This is progress, not exactness.
- Swapping the declarations to `self` then `instruction` produced the same 12,008-byte / 413-field contribution. That ordering experiment was reverted; the committed declaration order is unchanged.
- The while-only control experiment built a 11,960-byte / 413-field contribution. Its one-pass probe did not produce a final `ChoosePhysReg` hit, so it is not treated as register-allocation proof.

### C2 evidence

- On the retained function-scope-for object, the focused `ChoosePhysReg` trace records `_vmInput` (symbol 461) at priority `42`, descriptor index `1`; `_instruction` (symbol 445) is not selected at that decision point and its observed priority is `-42`. The linked machine code still maps VM to `EBX` and the instruction cursor to `EDI`. Descriptor index is not itself an x86 register number.
- The focused `Spillcosts` trace records 20 calls and 34 priority-write events. The larger block contributions include `_vmInput`: `+64` (block `0x0326a338`), `-56` (`0x02d27668`), `+34` (`0x02d63518`); `_instruction`: `+64` (`0x0326b038`), `-72` (`0x0335fad8`), `+70` (`0x031d85f4`), `+66` (`0x032b3d48`). These are compiler observations, not source-line proofs.
- Static C2 disassembly resolves the backward-propagated block sets: `tagBLOCK+0x48` is live-in, computed as `use(+0x30) ∪ (live-out(+0x4c) − def(+0x34))`; `tagBLOCK+0x4c` is live-out, the union of successor `+0x48` sets. `Spillcosts` compares the previous block's `+0x4c` with the current block's `+0x48` and uses `+0x50` as an early candidate-block filter. `+0x50` is initialized from `+0x48`; its full later meaning remains provisional.
- `Spillcosts` updates symbol priority at C2 RVA `0x3347b`, `0x334b4`, `0x334c4`, and `0x334c9`; the watchpoints are taken immediately after those writes. `ChoosePhysReg` entry is RVA `0x369a0`, with the final decision site at RVA `0x36c41`.

### Next experiment

Trace `RegSimpleAssignBody` and the `TupMakePhysReg`/physical-register descriptor lowering for this same function. Determine how the chosen C2 descriptor and local-register assignment become the observed `EBX`/`EDI` pair before changing another source expression. Keep builds scoped to `animation-execution-tween-context`; do not run a full cold replay.

## 2026-12-05 — packed flags and child result lifetimes

The retained source checkpoints are `c0629cf` and `ba81e38`. Local packed
bit-field views recover the native flag-store instruction patterns without
changing the shared VM header. The child factories now initialize case-local
ID objects directly, rather than assigning through a shared ID. Separate
ordinary child and float result locals replace the scratch union, and the
draw-child path copies the captured parent position. This preserves the
native five lookup calls, three related-node insertion calls, and 78 float
operand reads.

The current focused build has a verified 11,920-byte contribution, a
0xDC stack frame, and 261 calls. Native requires 12,056 bytes, a 0xCC frame,
and 262 calls. The switch-region mnemonic comparison improved from 51 to
63 of 102 regions, and normalized regional LCS from 2306 to 2341. Neither
metric establishes exactness. The strict comparator still rejects the
contribution extent. Both canonical exact owners from this translation
unit (build-animation-vm-mode-quad and animation-integer-destination)
pass their strict comparisons; this is not a full downstream replay.

All decoded direct callees resolve. The remaining direct-call discrepancy
is the common comparison-jump tail's SetStageTimer: native has four calls,
the candidate three, because LTCG inlines the fourth. Moving the common
tail into the switch, with either the existing gotos or natural breaks,
did not change the measured extent, frame, region metrics or call count.
Neither probe was retained.

A fresh read-only C2 StackPacking trace on source object SHA-256
e0c6f60b55b97cf0e6598cdeff238a1da6be06a871603c6060fd1bca91cc1fbf
captured 25 colors and completed the focused packing pass. The two quad
arrays share the 48-byte color at -48; the 12-byte control1/control2
elements remain at -96/-112. The final allocations reach -220.
The debugger link itself did not produce a valid MZ image, so its
debug/normal byte-equivalence check did not pass. Use these observations
only as compiler diagnostics, not as an exact-replay receipt.

For future chooser tracing, distinguish entry from the final decision
instruction: at entry the callee has not established EBP, so reading
[EBP+8] there reads the caller's frame. Decode the incoming stack arguments
at entry or the established frame at RVA 0x36c41. Conflict-set membership
alone is not evidence that a symbol was the selected register candidate.

The remaining work is the same ExecuteAnimationVm: recover the fourth
timer call through the natural source/compilation context, reduce the
stack frame by 16 bytes, and resolve the swapped VM/cursor registers.


### Follow-up controls and native event publication

The `05963f6` source captures `Next(label)` before setting the active flag.
At native 44B656 and candidate 403AE4 (in the controlled probe), this
restores the same MOVZX/ADD/OR/MOV sequence. The cold owner retains 11,920
bytes, frame 0xDC, and 261 calls. Its contribution SHA-256 is
`cdd0aef45abfe25929fc7c91e44cb3d7e9edf3cc1424c0bb798ed5dd1b4a0f1c`.
Both exact primary owners in AnimationExecution.cpp passed the selected
cold replay. The event-scan rewrite reduced the regional LCS and was
rejected.

The TH10 exact interpreter's natural positive-comparison and inline child
attachment forms were tested as controls, not copied into TH11. The
positive-comparison probe gave 52/102 identical mnemonic-region shapes
versus 63/102 in the retained version. Inline attachment gave 65/102
but reduced normalized regional LCS from 2341 to 2328. Neither repaired
the frame or register ownership. Evidence:
`.analysis/gpt-web-execution-reference-dec05/results.log`.

The missing timer call is an actual inline expansion, not a merged call:
native 44B990 calls SetStageTimer; the maintained comparison tail instead
contains its timer initialization and conversion body. The declaration-side
noinline and moved-tail controls made no improvement. An isolated
StageTween TU-local timer helper plus the existing ordinary StageTimerSet.cpp
definition restores all four timer calls (262 total, 11,872-byte interpreter,
0xDC frame). Keeping both original global definitions fails LNK2005 in
either link order. This narrows the issue to compiler visibility and the
timer definition model; the maintained graph is unchanged.
Evidence: `.analysis/gpt-web-execution-timer-context-dec05/results.log`.

### 2026-12-11: exact secondary alpha tween initialization

The 44F000 secondary-alpha setter initializes duration, mode, initial
and target in that order before resetting its timer. The ordinary
field initialization restores EAX VM, ECX duration, DL mode and the
two stack byte arguments in the independent dynamic caller. The
complete 118-byte primary-TU cold proof replays the sole time-scale
field with zero differences. The same run covered three random-helper
units. Evidence: `.analysis/gpt-web-20261211-resume17/alpha2-fields.log`,
`alpha2-strict.json` and `alpha2-cold.log`.

### 2026-12-11: exact primary alpha tween initialization

The 44F400 setter initializes duration and both zero controls before
mode/initial/target. VC9 restores all native field stores and the
EAX VM/ECX duration, three stack-byte, RET12 boundary in the real
interpreter context. The complete 132-byte primary-TU cold proof
replays the sole time-scale field with zero differences. Seven existing
exact units (including the independent alpha2 setter, vector reset,
related-node insertion and four random helpers) pass. The wider
alpha2 caller in that graph produces 120 bytes with mode on the stack;
the independent proof still matches with mode in DL. Evidence:
`.analysis/gpt-web-20261211-resume17/alpha-primary-fields.log`,
`alpha-primary-strict.json` and `alpha-primary-affected.log`.

### 2026-12-11: grouped integer color tween vectors

Both color setters use a shared zero control vector and expand both
packed RGB inputs to complete integer vectors before publication. In
the real interpreter primary-TU context their extents grow from200
bytes/41 instructions to the native216/47, with RET8 and the native
one-field offset. Operand-sensitive instruction keys improve13 to31
of47. Strict comparison still reports95/99 differing byte positions:
the color pointer registers and load/store scheduling remain open.
The two canonical frontiers are set-animation-color-tween and
set-animation-color2-tween. The primary alpha setter stays exact;
seven other scoped exact units also pass. The cold dispatcher stays at
16,548 bytes with unchanged reader counts. Evidence:
`.analysis/gpt-web-20261211-resume17/color{,-refine}.log`,
`set-animation-color{,2}-tween-strict.json`, `color-affected.log` and
`color-boss-metrics.txt`.

### 2026-12-11: RGB channel expansion order

Construct the two BGR integer vectors with explicit RGB-order channel
assignments, as observed in the target. Both color setters retain
216-byte extent and 47 instructions; operand-sensitive alignment rises
from31 to33 of47. Complete one-field cold comparisons improve from
95/99 to75/77 differing positions (primary/secondary). Swapping both
color parameters at the real interpreter callers, forcing volatile
reads, and interleaving control stores did not improve this version.
The same scoped alpha and dependency replay passed. Evidence:
`.analysis/gpt-web-20261211-resume18/color-{rgb,order,controls}.log`,
`set-animation-color{,2}-tween-strict.json` and `color-affected.log`.

### 2026-12-13: real scene-registry execution back edge

The full interpreter tween/renderer diagnostic now includes the maintained
`SceneVmRegistryView::Execute` member at native `405D60` as a normal-COFF
support. This replaces the synthetic data anchor reached by the scene file
binder's call at `44AE3B` with an actual executable wrapper to the original
interpreter role (`44B4B0`). The scoped cold primary interpreter retains its
11,952-byte PDB contribution, 415 decoded address fields, and 259 direct
relative-transfer fields, unchanged from the immediately preceding cold
build. The support binder retains 191 bytes and five fields; its offset 156
relative call now resolves to the real wrapper. The wrapper itself is a
nine-byte tail jump, not the native 21-byte aligned call/return owner.
This is a real dependency-graph improvement, not a byte-exact claim for the
12,056-byte interpreter. Existing exact unit recipes are unchanged.
Evidence: `.analysis/gpt-web-20261213u/execution-{baseline,real-member}-{build,metrics}.log`.

### Three exact adjacent VM array owners (2026-12-13)

The separate owners following the interpreter's table and alignment are now
maintained in `src/AnimationVmArray.cpp`:

| Entry | Operation | Complete bytes | Reviewed fields |
| --- | --- | ---: | ---: |
| `44E3D0` | Signal an array of VMs with loaded sprite documents | 84 | 1 |
| `44E430` | Execute VMs whose signed script ID is nonnegative | 46 | 1 |
| `44E460` | Reset and bind consecutive scripts, then copy the marker | 77 | 2 |

For the event walk, an inline integer-result document predicate preserves
VC9's boolean materialization. A sprite-slot cursor with the actual VM
stride recovers the native +3AC pointer and -30h event offset. Traversing
whole VM pointers instead places the cursor at the event field. The execute
loop calls the maintained interpreter, compiled in normal COFF in this
independent caller context: LTCG visibility of its aligned frame propagated
an unwanted aligned frame into the caller. The established interpreter's
primary /GL recipes are unchanged. The initializer's file-first source
signature gives the native ECX VM, EDX file, EAX first script and stack
count, with genuine reset and bind callees. Original source names and TU
partition remain unknown.

All three complete public primary-TU /GL owners pass the same scoped cold
replay with exhaustive fields and zero byte differences. Explicit Ghidra
spans confirm separate CC boundaries, no observed incoming entry references
and no foreign interior references. Evidence: `.analysis/gpt-web-20261213v/`,
`vm-array-44E{3D0,430,460}-review.txt`, `vm-array-cold.log` and the three
`*-animation-vm-array-strict.json` reports. No existing exact recipe consumes
the new source or probe.

### Retained direct random-angle conversion (2026-12-14)

The separate 42-byte owner at 458E00 consumes one RandomNext32 draw. Unlike
the signed-unit helper, it divides the unsigned draw by 683565248.0 (the
native float-rounded divisor widened to double) and subtracts float-rounded
pi, then rounds the result to float. Both double constants were read from
the original image; the source does not substitute multiplication by a
reciprocal. An independent random-state call keeps the real RandomNext32
receiver dynamic in the isolated LTCG family. The complete owner passes
strict comparison with all four address fields. Original nominal class
and TU are unknown.
Evidence: `.analysis/gpt-web-20261214b/random-angle-strict.json`.

### Retained identity-matrix initialization (2026-12-14)

The independent 52-byte entry at 401F30 writes all sixteen D3DMATRIX
cells: twelve off-diagonal zeroes followed by four diagonal ones, in
descending offset order within each group. The existing VM reset uses
the same natural chained assignments. A dynamic matrix caller in an
isolated VC9 RTM /GL family preserves the private EAX receiver and the
two x87 constant loads. Complete strict replay has no address fields
and zero differences. The original nominal owner remains open.
Evidence: `.analysis/gpt-web-20261214d/matrix-strict.json`.

### Retained animation tree suspend/resume operations (2026-12-14)

The two independent entries at 456560 and 4565B0 resolve a VM ID using the
real renderer lookup, then exchange the flag-2 visibility state with the
0x20000 execution-inhibit state. The marker at +18 gates traversal of the
related nodes at +14. The root updates both bits in one store; descendants
use two ordered stores, clearing then setting for suspend, setting then
clearing for resume. This distinction matters to the observed load/store
sequence and is preserved by natural C++. The complete 78-byte and 92-byte
owners replay exactly, with the actual renderer and lookup fields. The
six-byte loop alignment in the second owner is compiler-generated, not
inserted by source. Original class and TU identity remain indeterminate.
Evidence: `.analysis/gpt-web-20261214d/*retained-animation-tree-strict.json`.

### Retained VM translation assignment (2026-12-14)

The independent 40E9F0 entry copies the three float words into the existing
AnimationVmView::translation at +3E8. The natural structure assignment
retains the private EAX source and ECX destination, matching all 27 bytes
without address fields. Evidence:
`.analysis/gpt-web-20261214f/translation-strict.json`.

### Retained reset-and-bind sprite entry (2026-12-14)

The independent 402100 entry resets the VM, publishes its file pointer and
binds the requested sprite. The real binding support TU uses /Ob2, allowing
its ordinary free-function facade to inline to the actual sprite-binding
member. Both reviewed calls and all 31 bytes match with the native EAX VM,
EDI document and stacked sprite index. Original nominal ownership is open.
Evidence: `.analysis/gpt-web-20261214l/sprite-reset-strict.json`.

### Retained tween and node initialization entries (2026-12-14)

The five independent 8-byte entries at 401F70 through 401FB0 clear
duration at +44, +34, +44, +24 and +24. They correspond to the
physical tween layouts already used by ResetAnimationVm; the
identical vector and scalar variants do not distinguish their original
nominal owners. The 401FC0 entry initializes an animation list node
with its owner, then clears next and previous. Separate assignments
recover the native link order, unlike the chained-assignment trial.
All six independently rooted linked contributions match without
address fields. Evidence: `.analysis/gpt-web-20261214o/vm-init-cold.log`.

### Complete exact animation float argument reader (2026-12-14)

ReadAnimationFloat at 44B080 now has two ordinary signed-range call branches,
one for each RNG state, rather than selecting a pointer before a single call.
VC9 merges the common PI argument setup before selecting the state, restoring
the original four-instruction scheduling difference. The full 540-byte owner
(448 code bytes and 92 switch-table bytes) passes strict replay of all 45
fields, including the table base and each of its 23 case destinations. Both
existing exact owners in the same primary context (integer destination and
integer reader) also passed that cold replay, which was limited to this
context. Evidence: `.analysis/gpt-web-20261214ad/animation-float-strict.json`
and `animation-float-final-cold.log`.

### Spell-stage stack alignment changes the interpreter's private call ABI

In the dispatcher link, adding `SecondarySpellStageState.cpp` changes
`ExecuteAnimationVm` from 11,956 to 11,984 bytes. The controlling input is
`UpdateSecondarySpellStageState`'s aligned `movement[2]` local: removing only
`__declspec(align(8))` restores the baseline body after masking address fields.
Deleting both calls to `ExecuteAnimationVm` from the spell updater does not
restore it. Neither does detaching the updater's symbol or changing the object
order. Adding the registry/script-switch, projectile ticks, renderer dispatch,
or configuration-menu animation alone leaves the baseline interpreter intact.

The difference is already visible at `MscProcessParams`: with the aligned
updater, both existing child factories change symbol `+0xB4` from `0x9` to
`0xB`, and `BindAnimationScript` changes from `0xFB` to `0x8B`. In assembly,
the factories take the hidden result in EDI instead of native ESI, and the
binder takes the script on the stack instead of native EBX. The interpreter
keeps its same parameter metadata (`0x1`) and its frame and global register
choices. The early and final double-alignment decisions for the interpreter,
mode quad and binder also agree across the two graphs. The debugger links
reproduce the complete linked interpreter and binder bytes; the changed
factory ABI is not a consequence of a different final alignment flag on
those owners. A hardware watchpoint locates the factory's descriptor write:
`MdmAllowFlexParams` first sets `0x1` at RVA `0x1FEE98`; `MdmFlexParams` then
passes the selected register to `MdmAllocateFlexParam`, which ORs in the
encoding at `0x1FFA81`. At the allocation call site the physical register
is already ESI (7) in the baseline and EDI (8) with the aligned updater.
Trace the factory's physical-register selection upstream of that call next.

Two other differences are now separated from that effect:

- The clean primary link in this experiment had 11,952 bytes and failed the
  strict 12,056-byte extent check. Both cold contexts already emitted all four
  `SetStageTimer` calls. The older missing-timer-call result does not apply
  to these graphs. Replacing the inline timer definition with the separate
  definition and a TU-local tween helper is byte-neutral in the wide link
  after field masking.
- Native does spill its EBX cursor at `[esp+0x18]` before dispatch. Its VM is
  in EDI and its frame is `0xCC`; both wide candidates instead use EBX for
  the VM, EDI for the cursor, and a `0xDC` frame. The read-only C2 stack traces
  show the same 25 colors and assigned offsets in both links, including the
  seven separate child-result homes and the shared 48-byte quad home. Adding
  the two real draw factories passes each hidden result in ESI and removes
  the extra address setup in cases 90 and 92, but does not fix the frame or
  the prologue.

Evidence is under `.analysis/gpt-6.2-sol-boss190/`: `resume/anm-execution-`
logs for the cold build, caller controls, object order and child homes, plus
`c2-anm-abi-{wide,spell}.trace`, `c2-anm-abi-writer-{wide,spell}.trace`,
`c2-anm-align-*.trace`, and `c2-anm-stack-{wide,render}.trace`. The 415 decoded fields in each candidate
are diagnostic, not a strict field replay against the native owner.

### Curve controls can shrink the frame, but native does not share their storage

In opcode 100, grouping the two curve controls in a `CameraVector[2]` or a
named pair reduces the wide interpreter's frame from `0xDC` to native `0xCC`.
C2 merges the 24-byte aggregate with the two 48-byte quad arrays: stack
packing drops from 25 to 23 colors and its final offset changes from −216 to
−200. The debugger reproduces all 11,984 bytes of the array control. Selecting
`position` or `otherPosition` by reference as well yields 11,968 bytes and
shortens the arm from 496 to 482 bytes without changing that frame. Native
is still 12,056 bytes with a 466-byte arm and the opposite VM/cursor registers.

The frame-size match is incidental. Native places the first control at
`[esp+0x68]`, the saved time scale at `+0x74`, the second control at `+0x78`,
and both quad arrays at `+0xA8`. The wide baseline uses `+0x88`, `+0x84`,
`+0x78`, and `+0xB8`, respectively. Grouping the vectors instead puts the
controls at `+0x84` and `+0x90`, sharing their storage with the quad at `+0x84`.
Keep the separate vector lifetimes and investigate why C2 places the first
one *above* rather than *below* the saved scale. Moving the declarations
before or after the scale, or reversing their declaration order within the
case, leaves the entire normalized baseline unchanged. The scalar first
control grows the frame to `0xE4` and the arm to 502 bytes.

Evidence: `resume/anm-execution-case100-*.{log,txt}` and
`c2-anm-stack-{wide,controls,combined}.trace` in the same directory.

### Separate the opcode 17 literal store from the shared variable lookup

Opcode 17 retains the address of operand zero through `__CIfmod`. Its literal
path stores directly and advances the cursor; only its variable path joins
opcodes 27, 45 and 46 at `0x44D6E5`, after their common destination test. The
wide baseline sends both paths through that test and emits 74 bytes where
native emits 114. Capturing the operand and sharing just the variable lookup
recovers a 109-byte arm and keeps all 415 decoded fields in the complete
11,988-byte candidate. Giving the arm its own lookup adds an extra call instead.
The shared-lookup candidate is private: it still has the wrong register/stack
homes and does not match the full native extent. Relinking the observed VC9
`__ftol2_sse`, `__CIfmod`, `__CIacos` and `__CIatan` archive bodies instead
of the diagnostic anchors leaves the full interpreter and destination
helper unchanged after field normalization. That rules out those bindings
as the source of the 109-byte layout in this graph. See
`resume/anm-real-crt-full-owner-audit.log` and
`resume/anm-execution-native-float-destinations.txt`.

The current wide C2 trace identifies the VM and cursor by following each
`ChoosePhysReg` candidate back to its original named symbol. At RVA `0x36C41`,
the high-priority VM candidate scores **5,591** and chooses EBX; the cursor
scores **3,526** and chooses EDI. Splitting the opcode 17 paths changes neither
score. The curve-control pair with its smaller frame scores 5,487 / 3,532,
while the aligned spell updater changes the scores to 6,091 / 3,454 without
changing the frame. All four debugger links reproduce the complete interpreter.
The local frame and destination fixes do not reverse the allocation; follow
weighted live ranges across the VM-update/dispatch boundary next.

Adding the real rotated quad or replacing the split drawing TUs with
`AnimationVmRendererOwner.cpp` leaves the wide interpreter's masked body
unchanged, even when the two calls use the renderer's mode-quad entry. Swapping
in the cold primary compiler profile changes the body but not the register
allocation. Native orders all selector groups as in the wide candidate except
the `-1`/`1` and `2` cleanup group, which it puts before `86`; native also puts
the unlabelled pause block after `75`. Moving C++ labels next to those arms
leaves both positions unchanged. See `resume/anm-execution-real-quad-graphs.log`,
`resume/anm-execution-tail-layout.txt`, `resume/anm-execution-pause-end-layout.log`
and `c2-anm-register-{wide,spell,controls,fmod}.trace`.

### The strip loops raise the VM's register priority

The two largest individual VM contributions in `Spillcosts` are **+784** and
**+672**. Both blocks contain two `AnimationExecutionPolarPoint::Set` calls
followed by `AddAngles`, identifying the mode 9 and 13 strip loops. A hardware
watchpoint on the two final `tagSYM` candidates records 1,451 VM writes and
691 cursor writes at the four weighted update sites; their net adjustments
there are +2,503 and +3,670. Other updates also feed the final scores, so those
sums are not the full cost calculation.

A guarded positive countdown in both loops lowers the VM score from 5,591 to
5,367. Advancing the cursor immediately after each polar call instead of after
world-position publication raises it to 6,039. Neither changes the instruction
score (3,526) or its register. The actual polar-point body is byte-neutral
for the interpreter when supplied as normal COFF; adding normal-COFF angle
math changes the interpreter's extent but leaves both scores unchanged. The
native loop retains color in ESI and the vertex in EBX; the wide candidate
spills color and uses ESI for the vertex. Investigate those three simultaneous
lifetimes rather than treating the curve-control frame as the cause.

Evidence: `c2-anm-weight-wide.trace`, `c2-anm-register-{advance,countdown,normal-angle}.trace`,
and `resume/anm-execution-strip-{live-windows.txt,lifetime-controls.log,polar-graphs.log}`.

### A guarded countdown restores both strip backedges and keeps color in a register

In the ordinary `for (left > 0)` form, VC9 keeps the count in EDI and spills
color. Guarding entry with `left > 0` and using `do … while (--left)` gives
both loops the native `sub [esp+0x10], 1` / `jnz` backedge. It frees EDI for
color throughout the loop. The roles still rotate relative to native: the
candidate uses EBX/ESI/EDI for VM/vertex/color, where native uses EDI/EBX/ESI.
Advancing the vertex before world-position publication is a separate change;
combining it with the countdown adds two instructions per loop and worsens
operand scheduling, so the draft keeps the original publication order.

Both cold primary loops now have the native **450 bytes and 113 instructions**
from entry through backedge (previously 456 bytes and 116 instructions in the
wide link). The two polar calls, angle call, numeric constants and backedge
pair by role in both loops. After renaming the three GPR roles and ignoring
absolute frame offsets, the cold loops align 101/113 and 91/113 instruction
roles against native, up from the wide baseline's 90/113 and 80/113. The
remaining mismatches in that comparison are x87 operand reversals, including
V-offset addition and the two world sums. Mode 13 reverses some operands
relative to mode 9, which is not expressed by the current shared helper.

The guarded countdown is maintained in `src/AnimationExecutionUpdate.inc`.
The interpreter is 11,928 bytes in the cold primary context and 11,936 in the
wide probe; each decodes 415 address fields, but the strict interpreter
comparison still rejects the extent. The cold dispatcher retains its full
16,556-byte body after replaying all 770 fields: same digest and 158 strict
differences. The warm spell initializer and actor updater also retain their
normalized bodies and field roles.

All 42 affected exact units passed. The run in `$HOME/th11-animation-strip-cold`
passed 39 directly. Three readers in the same context initially failed symbol
lookup because the archive path changes VC9's anonymous-namespace suffix.
Rebinding only those comparison names in the archive gave zero differences
for all three, and a cold build at the canonical checkout path independently
passed with the committed names. No receipt was edited. See the private
`resume/anm-strip-countdown-` logs for the archived and canonical comparisons.

### Named world vectors restore the native frame without merging the curve controls

With the guarded countdown, replacing the nested value-returning `Sum` calls
in `EmitStripPair` with two named component-wise `CameraVector` sums per vertex
keeps the two float rounding points. It restores the `0xCC` frame without
folding the curve controls into the quad arrays. The C2 stack packer still has
25 colors. Three of the four 12-byte colors that contained nested `Sum` results
relax from eight- to four-byte alignment; their changed placement moves its
final offset from −220 to −204. Replacing only the first vertex's sums relaxes
one color but saves no space; replacing only the second relaxes two and gives
a `0xD4` frame. The debugger reproduces all three complete links.

The two quad arrays now share the native `[esp+0xA8]` home, and opcode 100's
first control starts at native `+0x68`. The second control and saved scale
are still reversed around `+0x74`: the candidate uses `+0x74` and `+0x80`,
where native uses `+0x78` and `+0x74`. `StkColorCmp` compares the color class
and integer weight/size ratio, returning equality for all three of these
750-ratio locals. The countdown changed their order even though their ratios
stayed fixed: the register-held colors were removed from two other stack
colors. Follow this packing interaction rather than introducing a struct that
pins the three offsets.

Replaying VC9's middle-pivot partition and aligned allocation reproduces all
25 slots in four saved traces. In `explicit-pair`, substituting the wide
ratio for color 3 (`1333` → `2000`) puts the saved scale between the controls,
but in the wrong order: `control2, savedScale, control1` in increasing ESP
offsets. Exchanging the two equal-key control records and relaxing the
remaining 8-aligned vector color to 4 predicts frame `0xCC` and all three
native homes (`+0x68/+0x74/+0x78`). These are simulations of compiler records;
no source variant has produced the combination yet.

Color 3 holds opcode 78's initial RGB. In the wide graph it also holds the
strip vertex pointer: the newer color 4 already contains a conflicting
strip-color spill. In `explicit-pair` the spill is absent, so color 4 takes
the pointer instead. Trace these two RGB colors when changing strip lifetimes.
See `resume/anm-clock-sort-{wide,explicit-pair}.log`.

Both explicit-sum variants still have two 450-byte strip bodies. The one with
mode-specific arithmetic orders reaches 91/113 matching roles in mode 9 and
94/113 in mode 13, compared with 101/113 and 91/113 for the countdown alone.
Swapping U/V operands in the shared helper or marking its VM pointer
`__restrict` does not change the countdown's normalized body. Both named-sum
variants keep the same C2 VM/cursor priorities as the countdown (5,367/3,526),
so their frame improvement does not explain the register swap.

The same frame carries over to the primary `/Oy- /Ob2` graph. Its two quad
calls use EAX for the VM and ECX for the `+0xA8` quad, as native does; the
108-byte quad helper matches prospectively after replaying its eight fields.
Adding the real VM-array functions to the wide graph is byte-neutral after
field masking, both as a separate TU and merged into the interpreter TU.
Merging the adjacent binder and tween bodies as well leaves that same
11,912-byte interpreter. The frame changes remain private; only the
countdown was replayed across its affected contexts. Evidence: `resume/anm-execution-strip-explicit-`
logs, `resume/anm-strip-explicit-frame-home-audit.txt`,
`resume/anm-strip-primary-quad-bindings.txt`, `resume/anm-execution-strip-neighbor-tu.log`,
and `c2-anm-stack-explicit-*.trace`.

### Outlining both strip loops crosses the register-allocation threshold

Keeping both `EmitStripPair` calls inline with the guarded countdown gives
VM/cursor priorities of **5,367 / 3,526**, so C2 assigns EBX/EDI. Making the
same vertex emitter out of line in both render modes changes the priorities
to **3,715 / 4,252** and restores the native EDI/EBX ownership, but the
result still omits the cursor spill at `[esp+0x18]`. Outlining the entire world update also flips the
pair; outlining just the position sums, or the vertex body in only one mode,
does not. Writing both vertex bodies directly in the loops instead of using
a force-inlined helper does not flip the pair either.

Both graphs start `OrderGlobregs` with a 4,252-cost cursor. Pointer identity
links it to the same named cursor at `ChoosePhysReg`: in the outlined graph
that object receives EBX unchanged, whereas the inlined graph selects a
later 3,526-cost object with the same source origin. `CmdSetConstraints`
reduces the early cursor mask from EBX/EBP to EBX in both graphs and empties
the early VM object's ESI mask. `InsertInList` then offers a new VM candidate
for EBX at **5,367** in the guarded link, ahead of the cursor's 4,252. In
the outlined link the competing VM candidate costs only **4,123**, so the
original cursor takes EBX and the replacement VM candidate uses EDI. The
guarded link's later 3,526 cursor and the outlined link's 3,715 VM are
consequences of that split, not the costs that decide who gets EBX.

The out-of-line controls are not source candidates: native contains both
vertex bodies inside `ExecuteAnimationVm`. They isolate the vertex loops'
pressure with the rest of the graph fixed. The float destination helper keeps
its ESI VM / EDI operand ABI in both controls, so the swapped caller now
reloads the VM from `[ebp+8]` for that call, as native does. The 11,128-byte
control still lays out the opcode 2 cleanup and pause blocks late; those
placements are separate from register ownership. Passing the actual
transform, UV and scale subobjects to the inline emitter changes some x87
operand orders but leaves the register ownership and both 450-byte loop
extents unchanged. Evidence: `resume/anm-execution-strip-allocator-ablation.log`,
`resume/anm-execution-strip-register-defer.log`, `resume/anm-strip-subobject-roles.log`,
and `c2-anm-register-{guarded,outline-vertex}.trace`.

### Fan vertex traversal restores EBX cursor ownership with both strips inline

The native `InitializeFanAnimationVm` (`0x4520F0`) receives its VM in EBX.
The maintained initializer instead receives EDI. Use a running vertex
pointer from the center through the 31 edge vertices, while keeping radii
and radial deltas indexed. This TH10-inspired spelling changes the actual
TH11 VC9 fan input to EBX, with no interpreter source change. Splitting the
center U/V stores is byte-neutral; advancing the vertex before offsetting it
or advancing separate radius/delta pointers does not recover the EBX input.
The traversal-only initializer is 804 bytes in this wide link and 805 in
the standalone fan context. The [exact 805-byte initializer](ANIMATION_FAN.md#exact-initializer-restores-the-interpreters-native-cursor-allocation)
closes the remaining callee differences without changing the normalized
wide interpreter.

The cold primary/wide interpreter bodies are **11,948 / 11,960 bytes**.
With that fan callee, the wide interpreter keeps both inline
450-byte strips and uses EDI for the VM, EBX for the cursor, and saves EBX
at `[esp+0x18]`. Its former cursor home was EDI at `[esp+0x14]`.
At `CmdSetConstraints` the 4,252-cost cursor now arrives with only ESI
eligible and exits with an empty mask. A later 5,157-cost VM candidate gets
EDI; a 3,528-cost cursor candidate gets EBX. A debugger link reproduces the
full body byte-for-byte. This is a different path to the native allocation
than outlining both strips: the cursor has to be reloaded across the real
fan call.

The 15 reloaded cursor sites coincide with 15 of the 16 native opcode
regions. The missing one is opcode 41: VC9 duplicates `AnimationRandomRange`
for the two RNGs and jumps into another arm's float-destination tail. Native
joins the RNG inputs first and keeps its own destination, store and advance.
The total of 415 decoded address fields hides those changed call roles.
Mode 9 recovers native VM/vertex/color (EDI/EBX/ESI); mode 13 still assigns
vertex/color to ESI/EBX. Composing named world sums gives 11,944 bytes, but
its frame is `0xD4`, not the `0xCC` obtained with the old register allocation.
Recheck stack colors and the RNG join in the new graph, not in the outlined
control.

Private evidence: `resume/anm-fan-entry-review.txt`,
`resume/anm-fan-link-{th10-profile,compose}.log`,
`resume/anm-fan-cursor-spill-audit.txt`, `resume/anm-fan-case41-reload.txt`, and
`c2-anm-register-fan-th10-vertex.trace`.

### Keep opcode 41's destination and advance in the same arm

With the final fan callee, an explicit variable-destination check and
cursor advance recover the fourth call and the last `[esp+0x18]` reload
site. A full-word RNG flag test and a named `float` limit in each branch
bring the arm to **138 bytes**, the native extent. The complete probe is
**12,040 bytes** with 415 decoded fields. Its x87 spills still occur after
the branch join rather than inside each branch as native does, and the arm
ends with EDX, not ECX, advancing the cursor. A temporary for the encoded
float instead spills too early. Keep the arm private until those schedules
are resolved. See `resume/anm-fan-rng-join{,-local}.log`.

Seeding the maximum with the instruction's literal and overwriting it
only on a variable read recovers the branch-local stores. Its 146-byte
arm puts **all seven address fields eight bytes later** than native. It
spills and reloads the initial literal, which the native branch carries on
the x87 stack. The 138-byte draft instead merges the stores after selection.
The two C2 debugger links reproduce both complete bodies; the branch-local
versus joined spill is visible after `X87MapGFxToSTx`. A named bit copy,
aggregate request, or reuse of the maximum for the result did not recover
both the field offsets and the store order. See
`resume/anm-op41-rounding.log`, `resume/anm-op41-rounding-aggregate.log`,
and `c2-anm-layout-41-{current,default}.trace`.

Adding the named strip sums, opcode 17's literal-store split, and the
reference-based opcode 100 initial selection reaches the full **12,056-byte**
extent. None of the 104 table cells has the native destination offset;
cleanup and pause are still late, and the frame is `0xD4`. The size match
is a layout diagnostic, not a candidate for an exact manifest. See
`resume/anm-fan-combine-{frontiers,region-deltas}.log`.

### The opcode 41 text branch needs the same float home as the scene branch

TH10 reads the upper bound separately in the two RNG branches. In TH11's
VC9 link, a named bound in the scene arm and a `const float &` bound in the
text arm preserve both branch-local roundings and let C2 share the real
`AnimationRandomRange` call. Advancing through the interpreter's existing
common edge restores ECX for the cursor update. With both bounds by value,
C2 instead schedules the text RNG address four bytes too late; binding both
bounds by reference collapses the arm to 130 bytes.

The asymmetric form reproduces the **138-byte** arm except for two operand
bytes, after replaying six symbol fields and the reviewed back edge. At
`+0x43` and `+0x4C`, text rounds through `[esp+0x14]` instead of the scene
arm's `[esp+0x10]`, which native uses in both arms. This residual survives
both maintained link graphs and the composed primary link. Reusing the
output as the text bound instead loses the two branch-local roundings.
The common advance also changes layout outside opcode 41: the wide composed
owner shrinks from 12,060 to 12,020 bytes and loses one matching selector.
Keep the probe private; compare the interfering float lifetimes and the
changed successor order before adopting it.

The second `FgDoLateFlowOpts` merges the remaining range calls in both
probes. Afterward the text `fld` still precedes the RNG address load. By the
end of scheduling, the reference probe has swapped the two. In the value
probe a branch target separates them, so they stay in that order. The float
home and the scheduling boundary are separate problems.

Evidence: `resume/anm-op41-{arm-replay,clock-text-test,clock-float-homes,primary-transfer,late-flow}.log`
and `c2-anm-range-late-41-text-{reference,fork}.trace`.

The text spill is not forced by overlap with the result. In the asymmetric
probe, `colorElemental` tries color 8 first for `_$S1` (the text bound) and
accepts it without an interfering member. It never tries the result's
color 6. A name-only probe identifies opcode 56's Z read as the value that
creates color 8. Giving that read and the other tween targets vector storage
does not remove the two wrong operands. A private `RandomStateView::Range`
method also leaves the interpreter unchanged after field normalization; its
whole 50-byte callee replays all three original fields. Neither change
explains the original text rounding slot. See
`resume/anm-op41-{color-membership,color-creator,vector-target-replay,member-rng-leaf-replay}.log`
and `c2-anm-stack-range-vector-rename-chooser.trace`.

### The flow-graph walk separates pause placement from source order

Moving the pause and the first rotation update together after opcode 75
makes the pause call adjacent to the rewind in the tuple stream before
`FgWeightFlowGraph`. `FgDFOReorderLoopRecog` puts it back after the switch;
the final 12,056-byte body is identical after masking fields. In both
controls `GrInitDFOWalk` first reaches the pause through the event path, not
through opcode 75. Splitting the `2` selector from the `-1`/`1` fallthrough
also leaves the body unchanged. Moving the entire cleanup arm to the
TH10 source position moves it ahead of pause but still after the switch.
In the composed baseline and the pause relocation control, DFS reaches the
cleanup return through the switch's 84th outgoing arc. Follow that successor
order before trying another
label move. The debugger links reproduced the complete interpreter bodies
byte-for-byte. See `resume/anm-layout-{debug,dfo-parents,selector-topology}.log`
and `c2-anm-layout-{composed,update-first}.trace`.

Put the shared conditional-jump tail at the end of opcode 39 and place the
cleanup cases first as in TH10. Together these changes restore the three
cleanup selectors (`-1`, `1`, `2`) and the shared `return 1` epilogue to
native offsets, reaching **20/104** matching selectors. After replaying the
scale DIR32, the 41-byte cleanup differs only at `+0x503`: it restores the
scale from `[esp+0x6C]`, not `[esp+0x74]`. The initial null check and the late
callback both enter the recovered epilogue in the probe and in the target.

The pause and first rotation update now occupy the next `0x62` bytes,
displacing opcode 86. Moving pause next to opcode 75 in source, or spelling
the two stop calls separately as in TH10, leaves the entire linked probe
unchanged. DFS still discovers pause through the event handler. The
12,028-byte draft retains opcode 41's two operand differences.
See `resume/anm-layout-op41-{shared-jump,cleanup-replay,cleanup-pause,cleanup-dfo,arm-replay}.log`
and the direct Ghidra references in `resume/anm-cleanup-pause-incoming.txt`.
The maintained primary and constructed-return links already reproduce the
complete 59-byte setter, 20-byte rewind and 96-byte offset timer callees
with all six fields replayed. The pause call itself uses the native ESI
timer and stack float in both graphs. Its two incoming branches still
select the flag-setting block and the shared call separately. Focus on
layout and rotation liveness, not on another timer signature.
See `resume/anm-native-pause-timer-graph.log`.

Moving the event handler outside the switch loop, even with a frame recheck
on re-entry, loses the recovered selector layout. Moving its label after
opcode 75 inside the switch leaves the linked body unchanged. See
`resume/anm-layout-event-loops.log` and `resume/anm-vector-and-switch-contexts.log`.

The newer `op56-clock-late-initial` graph pins down the next pass as well.
Replaying the linked successor lists matches both complete C2 DFS orders
(847 and 816 blocks). The first reverse postorder puts pause at block 40,
before rewind at 344. `LgRemoveBreakBlocks1` detaches the pause chain and
the cleanup chain as separate exits, then inserts both after the loop's
conditional-jump timer latch. Moving the pause source next to rewind
changes compiler block addresses, not those decisions or the linked code.
The debugger relinks reproduce the complete interpreter in both controls.

Publishing `Next(instruction)` and continuing directly in the arms through
opcode 75 changes the latch rather than the pause label. It moves the
pause call from `+0x539` to `+0xDF3` (native `+0xDF9`) and preserves the
matching curve and UV windows. It also drags cleanup from `+0x500` to
`+0xDBA`, losing native selector order. Naming the shared `return 1` does
not separate those chains. See `resume/anm-dfo-model.log` and
`resume/anm-layout-{clock-native-break-moves,rewind-latch-trace,pre-rewind-audit}.log`.

### Dispatch entries can move pause without moving cleanup

Moving only the opcode 69 entry after rewind, with a jump back to its hide
and event handler, gives native rewind and pause offsets but displaces the
entire event scan. Moving the opcode 81 restore and opcode 28–39 comparison
entries just after that entry restores the early scan and cleanup offsets
while keeping pause after rewind. Moving the complete restore/comparison
bodies instead of just their entries generates the same 12,052 bytes and
415 field records. This isolates switch traversal from the physical position
of the handler source.

Use `phase-exit-late-stop-compare-group` as the private layout seed. Selector
classes retain native order, and 26 of 104 offsets match. The complete
69-byte rewind and pause window matches after four fields and the cursor
edge are replayed. It starts five bytes early because preceding arms differ
in length. Opcode 56 retains nine register differences, and 100/93/94 keep
their zero-difference windows. The following X angular update still loads
the velocity before the clock instead of the reverse.

In that graph the first offset drift is opcode 91: its body is 87 rather
than 96 bytes because the Z store is shared with opcode 92 and its exit is
a short jump. Both integer stores are present at epilogue entry. A C2
hardware watchpoint catches `FgTryTailMerge` unlinking the opcode 91 store
at `+0x4A95C` during `dop2_FinalFlowOpts`: both copies had already been
assigned EDX. The debugger link reproduces the full owner byte for byte.
See `resume/anm-layout-late-stop-{byte-control,composed-audit,selector-deltas}.log`
and `resume/anm-child-z-write.log`.

The private `child-publish-front-word-live-ordered` graph copies the draw
position as a vector and the front position through three individual word
snapshots. The front Z store uses EAX, so it no longer absorbs the draw
store. Opcode 91 strictly matches all 96 bytes after four call fields and
its translation-copy edge. Opcode 92 retains 14 differences across all
144 bytes: ten in the front factory argument schedule and four register
operands in X/Y publication. The graph reaches 51 native selector offsets
and preserves the curve and UV arm matches. It also matches all 139 bytes
from rewind through the first angular update after six fields and three
edges, including the global-before-velocity multiplication. This last
change comes from whole-owner codegen; the angular update source is
unchanged. See `resume/anm-child-front-word-live.log` and
`resume/anm-child-front-ordered-audit.log`.

### Opcode 92 keeps only the layer register difference

A conversion to `const int &layer` **after** the script read makes C2 push
layer and script before reading the file, as native does. Here the source
field is unsigned, so the reference binds a converted temporary; a true
unsigned reference emits different code and can let the position tails
merge again. Copying X/Y together with an eight-byte `memcpy` and Z as a
separate word recovers all six position load/store instructions. Opcode 91
still matches all 96 bytes; opcode 92 has two differences (`+0x11`, `+0x13`)
after four fields and its cursor edge. Both encode the same choice of ECX
rather than EDX for the layer load and push. The inline factory and
lookup wrappers reproduce that choice byte for byte.

The debugger reproduces the full 12,052-byte owner. `RewriteAsGlobregs`
turns the layer output into a global-register candidate; `ChoosePhysReg`
sees ECX, EDX and ESI eligible and picks ECX, and `RewriteAsReal` writes
that descriptor into the operand. The layer is not reassigned by the
late copy scheduler. See `resume/anm-front-native-{position-followup,compose,local-assign,inline-args}.log`
and the `ARG_CHOOSE` row in the associated `argwatch` trace.

The later `fan-render-copy-reset-uv` graph has the same ten outgoing
argument differences in 90/92/95/96/97. All seven child arms retain their
full extents and 26 real call fields. The signed layer reference after
the script read cuts 90 and 96 to the same two ECX/EDX bytes, keeps 88/91
exact, and does not restore the other three schedules in the combined
probe. A named file value makes no further improvement. See
`resume/anm-fan-render-child-windows.log` and `resume/anm-child-layer-compose-audit.log`.

Both aggregate-axis math links retain the four complete 112-byte factory
bodies and the 23-byte node insertion body, with all 44 declared fields
and ten direct VM calls. The remaining binding difference is the ID
lookup chain: the same links contain the specialized 15-byte clear and
86-byte lookup instead of 21 and 79 bytes. Linking the real
`FindRetainedAnimationPosition` restores both native bodies and replays
all 27 bytes of the caller. The complete 12,056-byte VM, 415 field roles
and all 104 selectors are unchanged after replay, including the seven
child arms. This fixes lookup specialization, not the outgoing layer
schedule. See `resume/anm-retained-renderer-lookup-{callees,full-owner,windows}.log`.

Keep this as a separate control. The `front-native-xy-memcpy-strip-operands-strip-word-guard-refs`
probe retains the reviewed integer/random/curve/UV windows and has 30/62
strip differences, but matches only the 69-byte rewind/pause prefix: the
scale field in the X angular product moves six bytes later. None of the
local X multiplication rewrites restore the 139-byte window alongside the
front copy. See `resume/anm-front-native-{reference-strict-windows,pause-compose,order-regions}.log`.

### Preserve the random callback and integer-store joins

Opcode 102 evaluates the random offset, adds the first operand to that
same local, and passes it to the transform without a separate callback
snapshot. The private `random-sprite-accumulate-offset` graph matches all
220 bytes, nine fields and the cursor exit. No instruction or field role
outside opcode 102 changes in the composed graph. In the maintained
primary and wide, however, the same change reshapes outside code and leaves
five spill-operand differences in the arm. Keep this source private.
See `resume/anm-random-sprite-{whole,maintained}-audit.log`.

Opcode 6's literal branch goes directly to opcode 40's integer publication,
while its resolved branch retains its own destination call. Giving the
shared write a value assigned directly by each RNG branch keeps the native
per-branch remainder moves and the common zero value. A separate RNG result
copied into the shared local sinks the moves into the join and shrinks opcode
40 to 132 bytes. `integer-publish-literal-join-direct-value` matches all 62
and 134 bytes of 6/40 and retains the 91, 102, rewind/update, curve and UV
matches. See `resume/anm-integer-{publication-rng-roles,direct-value-audit}.log`.

The TH10 two-bit axis flag word also gives both complete 49-byte scale-flip
arms in that graph. The composed `flip-axis-axis-word-post-integer` reaches
87 matching selector offsets and keeps the integer and child-copy matches.
It does not replace the smaller-diff seed: the post-update region changes
substantially and the X angular product reverses again. Keep it as a layout
control. The existing `AnimationExecutionFlagBits` fields also give both
49-byte matches in the newer native-render control; introducing a second
bitfield type is unnecessary. Both forms disturb the ring seam and arc
entry in that graph. See `resume/anm-integer-flip-composition{,-audit}.log`
and `resume/anm-post-ring-flip-audit.log`.

The primary transfer keeps the early cleanup and 20 selectors in 12,008
bytes. It replays the complete 108-byte mode-quad helper and all eight
fields, unlike the 124-byte wide helper. Pause still sits before opcode 86.
Use this graph for the two quad callers without expecting the helper's ABI
to fix pause placement. Its `0xCC` counterpart also keeps 20 selectors in
both links (12,004 primary / 12,020 wide). It leaves the cursor at `+0x14`
and has five opcode 41 operand differences instead of two. See
`resume/anm-op41-cleanup-primary{,-quad-replay}.log` and
`resume/anm-layout-cc-{cleanup,arm-replay}.log`.

Repeating the cleanup and shared-jump moves on the maintained opcode 59
primary graph does not recover those 20 selectors. Cleanup alone leaves case
2 at `+0x229A`; moving the jump into case 39 as well brings it to `+0x501`
(native `+0x500`). The first timer call is three bytes late because the
saved-scale store at `+0x36` uses `[esp+0x90]`, requiring a 32-bit displacement.
The cursor and event instructions have the native lengths. Bring the save
below `+0x80` before comparing the selector offsets again; the pause call
still precedes opcode 86. See `resume/anm-tween59-layout-controls.log`
and `resume/anm-layout-maintained-prefix.txt`.

### Assign the two opcode 56 control vectors directly

Two direct assignments from `g_AnimationExecutionZero` recover opcode 56's
315-byte extent, up from 300. Passing the tween by reference to
`ZeroControls` gives VC9 a reason to form ESI while it is still writing the
controls; the original writes those fields through EDI. The direct form
also puts the position-selector test before the duration store. After
replaying the eleven symbol fields and the cursor back edge, the first
`0x6F` bytes agree. The remaining 37 bytes belong to selection registers,
receiver placement, and the float homes. Binding the tween after the mode
store cuts that window to 19 differences. In the older primary graph, the
eight changed x87 instructions are not all regressions: opcode 13 improves
from six differences to two, and the complete mode-13 strip goes from 103
to 95. Opcode 9 goes from two to six because its load and add swap operands.
Keep the late receiver private until opcode 9 is repaired on the maintained
graph. See `resume/anm-op56-late-{arithmetic-replay,strip-field-delta}.log`.

In the maintained primary and wide link graphs the direct form changes no
instruction or field role outside opcode 56 after accounting for the arm's
15-byte growth and the resulting one-byte alignment change. All 104
selectors still name the same blocks. The primary quad replays all 108
bytes and eight fields unchanged; the wide dispatcher keeps its same 156
strict differences and full replayed digest across 770 fields. See
`resume/anm-op56-{window-replay,transfer-delta,transfer-dispatch-quad}.log`.
The cold primary link grows from 11,948 to 11,964 bytes and reproduces
that arm comparison and the unchanged external instruction and field roles.
All 42 affected exact units passed: 39 in `$HOME/th11-animation-tween56-cold`
and the three path-sensitive reader symbols in a canonical-path rebuild.
Both interpreter frontiers still fail the exact extent check. See
`resume/anm-tween56-{cold,cold-primary-roles,canonical-namespace}.log`.

### Trace the color tween pointers from opcodes 57 and 78 into the setters

Both native arms are 169 bytes. The blue literal reaches EAX before the
variable-mask branch; both paths then save the result at `[esp+0x10]`.
Green takes a diamond with separate stores to `[esp+0x14]`. The maintained
primary link has this same shape in both arms, but differs at 13 register
or stack operands after replaying five call fields and the cursor edge.
The constructed-return graph swaps the two read shapes in opcode 78 and
uses two diamonds in opcode 57, adding nine bytes. Before pushes, the
native `(initial, target)` offsets are `(+0x64, +0x5C)` in opcode 57 and
`(+0x20, +0x60)` in opcode 78.

After duration and mode are pushed, ECX points to the target triple and
EDX to the initial triple. The two 216-byte native setters read target
through ECX and publish it at VM `+0xE8` / `+0x1E8`; they read initial
through EDX and publish it at `+0xDC` / `+0x1DC`. The maintained link has
**ECX initial / EDX target** on both sides of each call despite the
source's target-first parameter list. TH10's initial-first declarations,
four-byte color union and member receiver do not change that private ABI
in TH11's VC9 link. They leave the 13 caller differences intact. Expanding
the initial channels first reduces the setters from 75/77 differences to
69/71 after their time-scale fields replay, without improving the caller.
Keep the changes private. See `resume/anm-color-api-replayed-baseline.txt`
and `resume/anm-color-tween-{api-graph,real-member,transfer-delta}.log`.

The full native setter spans confirm that neither RGB pointer is read until
both control vectors have been cleared. The linked setter instead reads
`target.red` before even storing the duration. Replacing the packed pointer
arguments with references or byte spans preserves both complete setter bodies
and the 68-byte VM diagnostic. Explicitly interleaving the six component
stores also preserves the caller, but worsens the setters. The gap is in
lowering the setters' color snapshots, not the callers' stack-slot spelling
alone. See `.analysis/anm-resume/color-tween-setters-reviewed.txt` and
`color-tween-{operand-spans,copy-lifetimes}.log` in the same directory.

### Name the strip base to preserve both loops when restoring opcode 59

Assign the rotation tween's two zero controls directly, as in opcode 56.
In the maintained primary graph, this grows the arm from 269 to the
native **279 bytes**, with all eleven field offsets and the cursor edge
replaying. The remaining ten byte differences are all stack operands:
X/Y round through `+0x14/+0x10` instead of `+0x10/+0x14`, and the packed
rotation target starts at `+0x20` instead of `+0x24`. The latter is also
the open result home in the constructed-return graph.

The assignment-only version trades ten repaired bytes in mode 13 for ten
new differences in mode 9, after replaying each complete 450-byte strip
with its seven fields. C2's first position-sum operand changes from the
`position.x` descriptor `0x12208` to `otherPosition.x` (`0x1E208`) before
`FactCanonSort`; the first translated-Y sum also arrives reversed. The
same tuple nodes retain those inputs through `LoLowerTuple`.
`X87StkRaiseAndMapSrcsToST0X` reverses the stack operands the same way in
both builds. It is not the source of the divergence. See the byte-identical
read-only relinks in `resume/anm-op59-{strip-factor-keys,x87}.log` and the
corresponding `c2-anm-op59-*` traces.

Name the first pair's position sum before adding its translation. Together
with the direct control assignments, this keeps the native **279-byte**
arm and its ten stack-operand differences without changing any instruction
or field role outside the arm after branch displacement and alignment
adjustments. It holds in both the maintained primary and wide graphs; all
104 selector roles and 415 field roles remain. The primary quad replays
all 108 bytes and eight fields unchanged. The wide actor dispatcher keeps
its full 16,556-byte replay digest across 770 fields. A TH10-style vector
constructor with all three reads as arguments is also neutral outside
opcode 59, but the named-base form preserves explicit Z/Y/X read order.
All 42 affected exact units passed: 39 in `$HOME/th11-animation-tween59-cold`
and three path-sensitive readers rebuilt in the canonical checkout. The cold
primary reproduces the 279-byte arm, the eleven fields, and the ten remaining
stack-operand differences. Neither interpreter frontier is exact. See
`resume/anm-tween59-{cold,cold-primary-window,canonical-namespace}.log` and
`resume/anm-op59-{final-read-delta,supported-owners,full-switch-strip-replay}.log`.

### The native frame and cursor spill can coexist in the primary graph

Give the two three-component tween functions constructed result types with
ordinary base-value copies. Keep their actual definitions and the interpreter
caller in the same link. Neither result type alone shrinks the frame, but
together they give **`0xCC` with the cursor still in `[esp+0x18]`**. All 16
reloads use the native slot. The 12,004-byte primary draft keeps the recovered
cleanup and 20 selectors, all 415 decoded fields, and the full 108-byte
mode-quad comparison. Opcode 41 still has its two text-rounding differences.

The debugger reproduced the complete before and after bodies. Both allocate
25 stack colors. The three stage-vector and two integer-color result buffers
lower the shared twelve-byte color's alignment from eight to four. It moves
from `-184` to `-176` in C2's stack layout, and final packing drops eight
bytes. This reproduces the earlier [return-type alignment finding](KNOWLEDGE_BASE.md#tween-result-types-account-for-the-remaining-frame-alignment-2026-11-26)
in the graph that already has the native VM/cursor registers and cleanup.

The remaining mismatch is not only in the caller. Component-wise converting
constructors grow the stage helper to 887 bytes. A base-value copy keeps
883 bytes and all four fields; reversing its second mode-17 addition leaves
only `+0x155` and `+0x158` different in the complete helper. The interpreter
is unchanged by that reversal. Do not replace the exact stage helper with
the new signature until both bodies and their callers are ready.

Keeping the constructed color result instead of slicing it to
`AnimationIntVector` recovers the native byte loads and store registers.
Putting the normal position first recovers `JNE` and the order of the two
interleaved position copies. The combined draft sends all five results to
`+0x20`; native uses `+0x24`. Sharing the clock restore moves the saved scale
from `+0x64` to `+0x7C` (native `+0x74`) without moving those results or the
cursor. Pause placement is unchanged.

When comparing strip homes, subtract the eight outgoing `AddAngles` argument
bytes from the operands before its call. In both native strips the frame
homes are countdown `+0x10`, `v` `+0x18`, angle `+0x20`, angle step `+0x3C`,
and V step `+0x4C`. The constructed-return probe instead shares the cursor
home with the angle, and uses `+0x10` for `v` and `+0x14` for the countdown.
Typing the color result moves all five vector outputs together; it also moves
the opcode 78 target triple and the angle step from `+0x20` to `+0x30`.
The native opcode 78 **initial** triple occupies `+0x20`, not its target.
See `resume/anm-{strip-frame-slots-verified,result-input-color-packing}.txt`.

Evidence: `resume/anm-constructed-return-{graph,color-audit,copy-callee-replay,windows}.log`,
`resume/anm-stage-constructed-mode17.log` and
`resume/anm-result-caller-{byte-loads,clock-homes}.log`.

### Rotation and velocity operand order is already fixed before lowering

Swapping the written products in the post-update code leaves the linked
12,028-byte interpreter unchanged after field normalization. At
`FactCanonSort`, the X and Z velocity field keys are `0x28025`, ahead of
the global scale's `0x2041D`; Y is `0x20025` and sorts behind it. Native uses
the opposite load/multiply order for all three. Binding both actual vectors
(`rotation` and `angularVelocity`) restores the native X/Y/Z order by
changing the field keys to `0x20025`, `0x24025`, and `0x20025`. Binding
only velocity does not fix them. The debugger reproduces all three full
bodies; this is the same factor-key mechanism seen in actor opcode `0x128`.

The vector references also change the later update layout: the 12,024-byte
probe keeps 20 selector offsets but matches fewer instruction shapes in
the update tail. In the maintained opcode 59 graph, using those references
only as inputs and writing directly to `self->rotation` preserves the native
Y/Z flag-before-result stores. The three angle updates then have native
instruction shapes, but the change reschedules the return-vector copy and
both strips. With the scale-X store order also corrected, mode 9 climbs from
51 to 92 differing bytes and mode 13 from 103 to 107, after replaying the
seven fields per loop. Keep the rotation change out of the maintained graph.
See `resume/anm-update-{factor-key-audit,velocity-views,products-global-delta,products-selective}.log`.

### Put the X scale update before the refresh bits

TH10's scale-first order makes VC9 emit the TH11 X multiply before setting
bits `0xC`. The full 32-byte block at `0x44D8BC` then has zero differences
after replaying the scale DIR32 and checking the skip edge, down from 12.
Across the complete primary and wide interpreter bodies, only those two
instructions change order: both sizes, all 104 selector roles, and all 415
field roles are retained. The 16,556-byte dispatcher and its 770 fields are
unchanged in the wide link. The cold primary and three sampled cold support
graphs reproduce the two-instruction change. All 42 affected exact units
passed, including three path-sensitive readers rebuilt in the canonical
checkout. Both interpreter frontiers still fail the native extent check.
See `resume/anm-scale-x-{cold,cold-window,cold-primary-delta,cold-wide-delta,canonical-namespace}.log`.

### Reset the UV tween controls in publication order

Opcodes 93 and 94 clear control 1 before control 2. A chained assignment
cleared them in reverse order; writing the two real stores separately fixes
both destinations. The cold primary and the wide joystick context retain
the complete 115- and 119-byte arms. After replaying the three call fields
per arm and checking both cursor edges, each arm has two differences left:
it saves and reloads the target at `+0x14` instead of native `+0x10`.
Three representative cold wide links and the cold primary preserve all
instruction and field roles outside these arms; their dispatcher bodies
also stay unchanged. See `resume/anm-uv-schedule-cold-{window,primary-delta,wide-audit}.log`.

### Mode 13 needs two count reads across the angle call

In native mode 13, one read of the vertex count precedes `NormalizeAngle`
and the other follows color selection. With the LTCG angle leaf in the wide
link, VC9 treats the call as not modifying the count and collapses those
reads. Linking the already exact normal-COFF angle functions restores both.
Scoping the guarded loop counter recovers the initial EBX count and ESI flags;
reading the vertex pointer before the denominator also restores the `0xCC`
frame and the `+0x10` countdown home. That 12,056-byte wide probe (12,040 in
the primary graph) still swaps mode 13 vertex/color registers and shifts the
cursor spill to `+0x14`. A split compile confirms that only `NormalizeAngle`
needs the normal-COFF boundary to recover the frame; LTCG `AddAngles` is
sufficient. Sharing the angle pair or UV pair between the two loops returns
the cursor to `+0x18` but grows the frame back to `0xD4`. Sharing just `v`
leaves the frame and cursor slots unchanged. See
`resume/anm-split-angle-profiles.log`, `resume/anm-strip-{normal-angle-prefix,lifetime-liveness}.txt`
and `c2-anm-stack-fan-normal-angle.trace`.

In that graph, naming the opcode 100 tween and taking its initial-position
selector before publishing the controls recovers **17 native selector offsets**.
The first two timer calls shift back to `+0x8B` and `+0xD3`; the saved scale,
event register and cursor slot are still wrong. The saved scale moves from
`+0x80` to `+0x70` (native `+0x74`) and the frame grows back to `0xD4`.
Neither variant is ready to replace the maintained source. See
`resume/anm-fan-{curve-home,event-local,primary-compose}.log`
and `resume/anm-fan-curve-prefix-recovery.txt`.

Both real draw factory bodies restore ESI result passing in opcodes 90/92.
The primary graph and the wide graph with those bodies assign the same
seven result homes, but only opcode 91 keeps its native home in the `0xCC`
control. Holding the layer as a reference rather than a copied integer
moves the file load after the first two pushes in opcodes 96 and 90, as
native does. It does not fix their result homes, and opcode 97 still loads
the file before pushing the script. The selector and home changes must be
checked together. See `resume/anm-fan-real-factory-homes.txt` and
`resume/anm-fan-child-operands.log`.

### Separate clock restores move the saved scale ahead of both controls

Writing the restore in each timer exit, instead of leaving C2 to duplicate
it, changes the saved scale's stack-color weight from **3 to 4**. Its ratio
rises from 750 to 1,000, so it sorts before both curve controls. The `0xCC`
probe moves the save from `+0x80` to `+0x68` and recovers 17 selector offsets,
but spills the cursor at `+0x14`. Sharing just the angle step or just the UV
step between the strips recovers `+0x18` and one more selector offset, but
grows the frame to `0xD4` and moves the saved scale to `+0x6C`. Sharing
just the angle does not do that. Native places the saved scale **between**
the controls at `+0x74`. The debugger reproduced both full bodies; see
`resume/anm-clock-scope{,-single-local,-c2}.log` and
`c2-anm-stack-clock-{split,shared}.trace`.

The target accesses in `+0x68..+0x83` belong to the control vectors and
saved scale, apart from color-tween addresses computed after two pushes.
Swapping the declarations, using an inline output reader, and publishing
one control component by component leave the two control homes unchanged.
A value-returning reader moves the first control and the saved scale by
four bytes, but still puts the scale ahead of both controls. See
`resume/anm-control-color-order.log`.

### The float-arm layout and the native frame are separate constraints

Combining opcode 17's literal-store/shared-variable split with opcode 41's
RNG join produces a 12,052-byte primary body with the native selector-class
order (20 of 104 offsets match). It has 415 linked fields, including 259
REL32s. Only 81 of 102 arm intervals have the native instruction shape;
matching selector-class order does not put the unlabeled pause block back
between opcode 75 and the first update. The same two arms on the maintained
layout happen to produce 12,056 bytes, but still order the selector classes
wrong. Opcode 41 retains two wrong stack operands after replaying its six
fields and cursor edge. See `resume/anm-float-arm-composition{,-windows}.log`.

The debugger reproduced the complete 12,052-byte body both with and without
constructed tween return types. Changing just the return types leaves four
8-aligned vector colors. Writing out the strip sums removes three; the
last one shares a slot with the update result buffers and disappears only
when the explicit sums and constructed returns are combined. That probe
uses the native `0xCC` frame and cursor `+0x18`, but still saves scale at
`+0x68`. Its opcode 100 is the native 466 bytes, yet three reader call fields
are displaced by three bytes. Splitting either control into scalar locals
removes a vector color at the cost of new spill homes and a shorter arm.
The first constructed stage tween regressed four mode-17 operand bytes.
`AdvanceTweenVelocity(target, velocity)` with `velocity.x + target.x` but
`target.y + velocity.y` and `target.z + velocity.z` fixes all four. Passing
`velocity` first with the same component expressions does not. The
constructed-return stage snapshot passes all nine pinned cold StageTween
units (two contexts), including the complete 883-byte body and its four
fields. Replacing just that object in `composed-exact-stage` also replays all
883 bytes and leaves the complete 12,036-byte interpreter unchanged after
checking linked field roles. This removes the stage-body conflict from the
native-frame probe; unrelated caller contexts still use the existing API.
See `resume/anm-stage-{target-first,constructed-cold}.log` and
`resume/anm-composed-{exact-stage-warm,explicit-frame-trace,explicit-return-window}.log`.

### The first expression pass reverses the arithmetic operands

Both the maintained and named-receiver graphs enter VC9's initial expression
pass with the same source order: opcode 9 has the rounded reader value first,
and opcode 13 has the destination first. Between `OptFuncExpr` entry (return
RVA `0x124923`) and the call to `GlobalOptimize` (`0x124983`), the maintained
graph reverses opcode 13, while the named-receiver graph reverses opcode 9.
Hardware watchpoints locate both reversals at the first `FactCanonSort`
write (`0x42B06`). In the named-receiver add it moves the destination key
`0x2E025` ahead of the reader key `0x2C1DD`; in the maintained multiply it
moves the reader key `0x2C6BD` ahead of the destination key `0x2C025`. The
post-global factoring pass preserves those orders. The initial entry keys
are still zero, but the local IDs already differ. See
`c2-anm-dst-{initial,initial-watch,global,entry}-*.trace`, each reproduced
against the complete 11,976-byte linked owner.

Binding the opcode 9 read to a const reference restores that arm's two-byte
delta, but makes opcode 13 and both strips worse. Naming the position reference
inside opcode 56 keeps its 19 differing bytes and restores opcode 9, but changes 24
instruction records outside opcode 56, including the translation Y-add and
both strips. Neither probe belongs in the maintained source. Use the initial
expression pass to distinguish future source variants before chasing x87
scheduling. See `resume/anm-destination-pipeline-keys.log` and
`resume/anm-tween56-position-ref-whole.log`.

The RGB setter experiment confirms the ABI can also move in a support-only
relink. Paired scalar control resets cause the initial flex-parameter scan to
put duration in a register and the target pointer on the stack. Both 216-byte
setters grow to 218 bytes and both RGB caller arms grow from 169 to 171, although
the whole interpreter stays 11,976 bytes. The vector constructor variants keep
the maintained parameter allocation; taking early channel snapshots does not
recover the native register order. See `resume/anm-color-{support-only,param-trace,early-channel}.log`.

### The native clock position needs both the right weight and a tie break

In the byte-reproduced `0xCC` graph, the color sorter puts the clock at
`+0x68`, control 2 at `+0x6C`, and control 1 at `+0x78`. Replaying the
compiler's sort with the clock weight reduced from 4 to 3 puts it at the
native `+0x74`, but leaves the controls exchanged. Changing just one of
three RGB color weights from 4 to 5 in that lower-clock-weight model fixes
the tie and keeps the cursor at `+0x18` and quad at `+0xA8`. This identifies
which lifetimes to inspect; it is not a compiled solution. See
`resume/anm-clock-exact-stage-tie-model.log`.

Sorting alone cannot fix the strips. The current partition joins each `v`
with the math result and each angle with the cursor; native keeps those
pairs apart. A backward color scan, rejecting conflicts in either direction,
reproduces all measured memberships in five compiler traces. When the model
processes strip `v` and angle before the scalar math results, and processes
opcode 78's target before its initial color, `v` shares with the cursor and
angle shares with the initial RGB. With the lower clock weight this predicts
the native cursor, `v`, angle, both RGB78 slots, tween result, clock, curve
controls, and quad. The two step slots and world-vector slots still differ.
Sharing the two actual strip locals at function scope moves `v` into the
cursor color. The two angles also share one color, but it is opcode 78's
**target** RGB in the compiled graph, not the initial RGB as in the model.
Moving distinct declarations up without sharing them emits the old partition.
See `resume/anm-position48-{strip-compose,color-trace,rgb-color-trace}.log`.

Opcode 48 gives a second constraint on that model. Native publishes its
normal position from `+0x9C` and its alternate position from `+0x40`, the
second strip world vector's slot. The candidate keeps those memberships
but uses `+0x84` and `+0x2C`. Its 301-byte arm omits a separate X rounding
store and reload in each branch of the native 317-byte arm. In the model,
reducing both position colors from seven uses to six and processing both
RGB targets before both snapshots recovers 26 of 28 checked stack homes;
the clock and first curve control still need to exchange positions. Naming
X in both branches, or passing all three reads to a TH10-style constructor,
produces the native 317-byte shape with six readers and both cursor edges.
The named-X graph moves the normal vector to `+0x9C` and reduces both
position color weights from seven to six, as confirmed in C2. Fourteen
stack-operand bytes still differ across the arm. In the maintained primary
and wide graphs the same source change moves more than 120 outside-arm
records, so keep it in the private composition for now.
See `resume/anm-position48-{value-probe,whole-delta,maintained-delta}.log`.

### Shared strip state and one restore recover the curve and UV arms

Combining named X in opcode 48, shared strip `v` and angle, and a single
clock restore puts the clock at `+0x74` and the controls at `+0x68` and
`+0x78` in a real-tween diagnostic link. The shared restore changes the
clock color from four uses to three. The candidate `clock-rgb-target-first-shared-2`
still shares angle with opcode 78's target; introducing its target object
before filling it is byte-identical in the split-restore control.

Opcode 100 now matches all 466 bytes after replaying its eleven calls and
the cursor edge. Both UV arms also reach zero differences across their
115/119 bytes and three calls each: the target spill is now at `+0x10`.
The debugger reproduces the 12,052-byte interpreter byte for byte. The
constructed stage callee still matches all 883 bytes with its four fields
replayed. The whole interpreter remains open: opcode 17 still lacks its
five-byte outgoing trampoline, and pause still displaces part of the update
region. See `resume/anm-position48-clock-native-{trace,windows,audit}.log`.

In that graph, naming only opcode 56's initial-vector reference before the
position choice moves the receiver `lea` to the native side of the branch.
The 315-byte arm goes from 27 to nine differences after eleven fields and
its cursor edge. All nine are the same register permutation in the two
load paths and their shared write; no record or selector outside opcode 56
changes. Opcodes 100, 93 and 94 keep their matching windows. Binding the
whole tween instead shortens opcode 56 to 306 bytes, and copying through
integer components changes six distant records. The reference also helps
in both maintained graphs (37 to 19), but those graphs still exchange eight
x87 instructions outside the arm. Keep `op56-clock-late-initial` private
until those effects are resolved. See `resume/anm-op56-{clock-compose-audit,late-initial-maintained}.log`.

Check the actual update call targets before interpreting that experiment.
Copying just the two constructed result headers next to the interpreter
left nested includes using the old declarations. The diagnostic linker
then anchored the old tween symbols instead of binding real bodies. A
no-source-change rebuild in that setup already moved the cursor from EBX
to EDI. Rebuilding in the full header overlay eliminates both anchors and
reproduces the complete interpreter's instruction, field, and edge roles.
Use the overlay for clock and strip experiments. See
`resume/anm-update-arm-uv-{composed-controls,real-results}.log`.

### The composed strip loops already have the native stack homes

In `integer-publish-literal-join-direct-value`, both strip backedges close
450-byte loops. All corresponding stack operands agree with native,
including `[esp+0x10]` for the countdown. After replaying seven fields and
checking the backedge in each loop, modes 9 and 13 differ by 57 and 81
bytes. The mode 9 gap is x87 load/add ordering. Mode 13 additionally keeps
vertex/color in ESI/EBX instead of EBX/ESI.

Returning the advanced pointer from the inline emitter rather than updating
a reference drops the counts to 51/66. The 28 changed linked bytes are all
inside the two loops; the 415 field roles and all selector offsets stay put.
Moving the arc vertex load before the angle step and scoping the countdown
after its guard also recovers native entry scheduling. In
`strip-operands-strip-word-guard`, using one selected word for flags and
then color brings the counts to 51/61. Naming the three position subobjects
further trades them to 36/67. Both guarded probes preserve opcodes
6/40/91/93/94/100/102 and the 139-byte rewind/pause/X update window. They
retain the same 12,052-byte extent and 44/104 native selector offsets.

A byte-identical debugger link of `strip-operands-strip-word-guard` shows
C2 choosing the two vertex candidates at costs 346 and 313, before the
51-cost color candidates. Sharing only the source declarations does not
reverse that order. Inspect the arc vertex candidate's constraints when it
is first ranked rather than trying to coerce the color register at the store.
See `resume/anm-strip-{composed-lifetimes,native-word-register-cost,composed-outside-audit,word-strict-windows}.log`
and `c2-anm-register-extra-strip-operands-strip-word-guard.trace`.

An independent, local opcode 17 remainder restores the `+0x10` publication
spill, but only at the cost of merging the tail into opcode 7. The
`fmodf` variable-join probe reaches 12,056 bytes without fixing that spill
or the trampoline and worsens whole-owner shape differences from 169 to
189. Do not select it on total size. See
`resume/anm-op17-{real-next-shapes,fmodf-full-size-audit}.log`.

Sharing the accumulator with opcode 41 recovers both modulo input homes
and the final `+0x10` publication, but moves the first rounded remainder
to `+0x14`. The two byte-identical debugger replays show why swapping homes
is not enough: the shared 15-weight result and strip `v` move color 6 from
weight 120 to 131, ahead of the unchanged 125-weight color 7. The opcode 17
arm is still 109 bytes and lacks its trampoline. The swap also disturbs the
strict 40/91/93/94/100/102 windows, so keep the original partition as the
baseline. See
`resume/anm-op17-{shared-random-result,shared-random-regcolor,shared-random-affected-windows}.log`.

The stack-packing tuples identify the first rounded value as an anonymous
weight-2 element in presort color 7 in both links. The later publication
writes the named result in color 6. They do not conflict; the packer scans
existing colors in reverse creation order and takes 7 for the temporary.
Moving color 6 ahead in the final slot sort therefore changes which store
is wrong, not their relative ownership. See
`resume/anm-op17-{modulo-stack-tuple-trace,modulo-pack-choice,result-color-conflicts}.log`.

### Separate the encoded operand from the result of the atan lookup

The `op46-output-folded-literal-first` probe moves three bytes from opcode
46 (96 to the native 93) to opcode 17 (109 to 112, native 114). Giving the
variable lookup its own encoded-pointer local leaves the store in 46
using EAX and lets 17 keep a local move-and-jump after its literal exit.
The two exits are in native order, but the literal store still uses ESI
without the two-byte move to EAX. The variable move sets EAX instead of
EDI and jumps before 46's argument moves. Opcode 46 still has six byte
differences after all three call fields and the cursor edge: two spill
operands and the order of the two argument moves.

This preserves the 139-byte rewind/pause/X update and the 6/40/91/93/94/100/102
windows, but changes 27 outside-arm instruction records. Use it as an edge
control, not the main seed. Joining the literal stores in source collapses
17 to 79 bytes; spelling the calls separately over-merges 46 into another
arm. See `resume/anm-op17-112-byte-{literal-first.txt,whole-audit.log}` and
`resume/anm-op46-{previous-probe-scan,output-common-publish,output-merge-competitor}.log`.

### Position tween loads tie before physical register selection

Opcode 56's nine remaining differences are the three snapshot registers in
both load paths and the shared publication. The debugger reproduces the
full owner with explicit word copies in XYZ or ZXY source order. C2 gives
all three candidates priority 28 and assigns EAX, ECX and EDX in candidate
order. Loading Z first therefore fixes all three stores and each field's
register, but emits the loads in ZXY order; native emits XYZ in both paths.
Declaration order alone does not change candidate order. The already
matching curve arm uses XYZ registers and is not a candidate for the same
rotation. Keep the late initial receiver and investigate candidate rank
before scheduling rather than permuting the source loads. See
`resume/anm-op56-{initial-copy,load-order,initial-word-trace,initial-register-trace}.log`.

### Keep the constructed values through tween publication

The native update tests the position flag as a dword and lays out the
normal-position branch first. It also reads the three low bytes of each
integer-color result from the hidden stack buffer, not from dwords loaded
through the returned pointer. The private `update-publish-typed-normal`
composition keeps the constructed color values instead of slicing them into
`AnimationIntVector`. Binding a const reference to the result also works
with the constructed callee. It does not restore the native loads with the
maintained POD return type.

The nine contiguous tween-publication spans at `0x44DB14..0x44DCCF` now
match all **444 bytes** after ten call fields. The complete owner is 12,056
bytes with all 24 post-dispatch calls and render checks at native offsets.
The 139-byte rewind/pause/X update and the 6/40/91/93/94/100/102 windows
still match. The alternate `update-publish-typed-normal-math` also retains
both math-edge arms and reduces shape differences to 106, but accumulates
nine extra bytes between `NormalizeAngle` and the first arc polar call.
Keep the native-extent version as the offset control. See
`resume/anm-update-native-publish-{composed-audit,compositions,math-windows,late-offsets}.log`.

In the preceding 768-byte update window, only the Y scale load/flag order,
the Y translation operands, and the quad argument preparation differ after
14 fields. Putting the VM first in the C++ `BuildModeQuad` signature moves
the output `lea` before the VM `mov` at both primary call sites. LTCG keeps
the native EAX/ECX argument roles and all 108 helper bytes after eight
fields; the sampled wide caller's instruction records are unchanged.
`pre-tween-quad-receiver-first` leaves 20 differences in the 768-byte window.
See `resume/anm-pre-tween-{schedule-audit,quad-owner-audit}.log` and
`resume/anm-quad-receiver-first-maintained-audit.log`.

### Loading the event once recovers both scan register roles

The 203-byte opcode 63 scanner in `pre-tween-quad-receiver-first` differs
by 29 bytes after replaying the timer call and all three exits. It tests
AX, copies that event to DX, and uses ECX for the fallback label. Native
loads the event directly into CX and keeps the fallback in EDX. The
register swap continues into the timer save and timer call.

In cached `event-fan-always-both-clock-native` and
`event-handler-snapshot-event`, both incoming paths read the 16-bit event
once before testing it. All 203 bytes now replay, including the missing
label and no-event exits. The arm also matches in both newer quad and
math graphs. There the pause stays put and the 444-byte tween publication
still matches, but the X product reverses, shortening the 139-byte
matching rewind/pause/X-update window to 69 bytes. Changing the multiply
order in source doesn't change the emitted product. Opcode 81's 62-byte
restore still has 12 register-byte differences after restoring the timer
and cursor through separate snapshots. See
`resume/anm-event-composed-schedule-audit.log` and
`resume/anm-restore-timer-snapshot-audit.log`.

### In the 12,056-byte probe, six arm sizes cancel

The offset control is one byte long in each of 61/62, two long in 67, two
short in 84, five short in 17, and three long in 46. This accounts for the
native total size despite only 44 native selector offsets. The 67/84 pair
trades accumulator encodings: the fan comparison uses EDX rather than
EAX, and the ring allocation uses EAX rather than EDX. The analogous arc
allocation (101) replays all 87 bytes, two calls and the cursor edge.

The field survey pairs all 259 direct calls by selector class in both the
offset and math controls. Each maps to one of 42 linked destinations with
no target splits or merges. The unlabeled absolute operands resolve as
addends of the animation zero vector or runtime displacement; the remaining
local fields describe the dispatch table. Most call pairs are still name
leads, not reviewed bindings. Use
`resume/anm-quad-{schedule-selector-residual,owner-field-role-survey}.log` and
`resume/anm-strip-mode-selector-cache.log` to separate width drift from call
and selector roles. Snapshotting the ring's literal count gives 84 the
right size, but C2 merges its input path differently: 84 still differs in
32 bytes and 101 loses two bytes. Keep the direct reader for 101.

The older `switch-order-numeric-jump39` link replays **both** allocation
arms (84 and 101), 87 bytes each with two call fields and a cursor edge.
The two source bodies are identical to the current offset control's,
but they are separated in the numeric source and in that linked owner.
This is a layout control, not a reason to restore numeric order: that
owner is 12,040 bytes with no native selector offsets. Moving 101 just
before 84 in the joined-update graph gives 84 the full 87-byte match
but makes 101 two bytes short. Moving 101 farther away did not fix 84.

In the numeric control, resetting the three position-offset components
in X/Y/Z order also matches all 73 bytes of 83, without breaking 84 or
101. In the joined-update graph the same reset fixes the two store-order
bytes in 83 but not its copy registers, and reverses the later Y
translation add. The numeric layout supplies the register roles; the
source assignment order supplies the reset order.

None of the cached 62-byte opcode 81 restores beat the 12 register-byte
residual. See `resume/anm-arm-cache-leads.log`,
`resume/anm-selector-cache-strict.log`, and `resume/anm-selector-layout-windows.log`.

### The timer restore inherits C2's rotating scratch-register order

In both render controls, `Lower` expands the two 20-byte timer copies into
five dword pairs each. The saved cursor at VM `+0x394` is a separate load,
not a sixth copy word. The assignments for opcode 81 all take the rotating
scratch-list path in `RegAssign` (`c2.dll+0xF7EAD`). No scratch register is
occupied when the first restore word is assigned, but the list starts at
EDX, then wraps to EAX and ECX. Native starts one slot earlier, at ECX, and
assigns all six loads in the same rotation. This points to the preceding
allocation history rather than to how the timer assignment is spelled.

Two assignments advance the list between the timer save and restore:
loading the cursor to save (`+0x3A8`) and sign-extending the event frame
for `SetStageTimer`. In the joined-update control these choose EDX/ECX;
in the control with all 203 scanner bytes matched, they choose ECX/EDX,
so the restore starts at EAX instead of EDX. The post-call advance to the
next instruction does not advance this list in either graph. Moving
81 next to the save in source, naming the saved cursor, reading the
frame early, and naming the live timer reference all failed to give 81
its native starting slot. See `c2-anm-event-copy-*-between.trace` and
`resume/anm-regorder-compose-{joined,event}.log`.

TH10's publication order fixes this: write `Next(label)` to the VM before
setting visibility. VC9 still emits the native visibility store before the
cursor store, but now rotating `RegAssign` allocates EAX to the post-call
`movzx` of the instruction length. The restore consequently starts at ECX.
`event-restore-publish-th10-order-phase-exit` replays both the 203-byte
opcode 63 and the 62-byte opcode 81, with all 104 selector offsets and
415 field roles unchanged against its 12,068-byte control. The 12 restored
register bytes in 81 are accompanied by 21 changed bytes elsewhere in the
owner. Using a visibility bitfield restores the whole 1,212-byte update and
still matches 81, but leaves ten differences in 63. See
`resume/anm-regorder-{publication-audit,private-owner-delta}.log`.

Applying the single-read scanner and word publication together to the
by-value render graph (`event-restore-publish-th10-order-phase-once-render`)
matches 63, 81, the 139-byte rewind/pause/X window and all 1,333 bytes
through the ring setup. It grows back to 12,068 bytes: seam +4, arc
setup +5, and alignment +3. It also keeps the full 48 and 59 matches.
Writing the advanced label back to the local before setting the visibility
bit keeps the 12,056-byte render layout and exact 81, with only two
cursor-register operands wrong in 63, but loses the joined update. The same
single-read/TH10-order pair on the maintained primary/wide graphs does not
fix 81. See `resume/anm-regorder-phase-once-render.log`,
`resume/anm-regorder-joined1333-audit.log`, `resume/anm-regorder-render-bit-audit.log`,
and `resume/anm-regorder-maintained-combined-window.log`.

### The ring seam's four bytes come from the second factor sort

Both ring-seam additions enter the first expression pass as `v + vOffset`.
Both controls have `vOffset` first at global-optimizer entry. In the next
`FactCanonSort`, the 12,068-byte graph gives `vOffset` key `0x24025` and `v`
key `0x21E1E`, so the field stays first. The 12,056-byte render control
instead gives `vOffset` key `0x20025` and `v` key `0x21A3E`, so the sort
puts `v` first. A trace through `Lower` and `processEgFADD` confirms the
operand roles before x87 stack mapping. In the larger graph VC9 first
loads the field, then duplicates the running coordinate and exchanges
stack entries; in the render control it can duplicate `v` before the
first vertex copy and use the field as an `fadd` memory operand. This is
where the 66-byte seam becomes the native 62-byte seam. The field's
`OPBASED` carries the same member offset in both graphs, but its VM base
local has ID `0x17F5` in the larger graph and `0x17F4` in the render control.
`OptNodeComplexity` includes the base in the field key. For this symbol
kind, its ordinal contributes the low byte of `id << 6`, shifted left
another eight bits by the based operand. That accounts for `0x4000`.

`HshBuildTable` creates both locals through `SymMakeHashVar` for the
same address expression, VM parameter plus `0x58`. In the larger graph
an earlier 16-bit equality-to-zero assertion on the event local appears
as an extra entry at `0x15B8`. The hash-entry lists differ elsewhere too,
but the three entries immediately before the V-offset address match in
order and are still shifted by one. This explains why spelling changes
at the seam need not change its sort key. Restoring the entry's field test
and using the field predicate at opcode 63 recovers the 62-byte seam in one
12,052-byte graph, but the event arms shrink to 195/56 bytes and the joined
update no longer follows the same exits. Keep it as a control. See
`resume/anm-seam-{hash-table-delta,entry-owner-audit}.log` and the
byte-reproduced `c2-anm-seam-origin-*-hash-neighbors.trace` and
`c2-anm-seam-origin-*-event-assertion-fixed.trace`.

The arc's extra jump and three-byte fill align its loop to owner offset
`+0x2B30`. Binding the two seam sources by reference grows the seam by
another two bytes, but arc entry still lands at `+0x2B30`; the fill
shrinks by two. Folding the preceding V-wrap stores into one moves the
unaligned loop past that boundary and drops the jump and fill completely.
That control still matches both event arms, but lengthens the previous
update and uses `+0x14` for both countdowns instead of native `+0x10`.
Fix the seam's factor order before treating loop alignment as an independent
source problem. See `resume/anm-seam-{global-audit,upstream-audit,align-offsets}.log`.

### The stop-hide bitfield joins both event arms with the native render layout

Writing opcode 69's visibility bit as `FlagBits(self).bit00 = 0` keeps
its seven native bytes, but moves the hash local for VM `+0x58` from
`0x17F5` to `0x17F8`. This restores the seam's native factor order without
reverting the single-read event scanner or TH10-style cursor publication.
Changing the pause or resume bit alone does not do this.

`event-restore-event-flags-hide-bit-event-published` is 12,056 bytes. It
matches 63/81 and the complete ring setup, seam, arc setup and callback/timer
spans at native offsets. It also matches 48/59 and all 313 bytes of the
49/53/54 rotation and scale readers. The strip loops retain 57/47 differing
bytes. The earlier joined update now has 41 differences, and rewind/pause/X
replays only its first 69 bytes. Keep the 12,068-byte graph as the comparison
for that earlier update. The hide-bit change does not fix the maintained
primary or wide event arms. See `resume/anm-event-{flags-published-audit,hide-bit-composition,hide-bit-owner-delta,hide-update-readers}.log`
and the byte-reproduced `c2-anm-seam-origin-*-hash-table.trace` runs.

### A named render-mode receiver fixes the fan reload

Binding the opcode 67 write and test to the same `AnimationExecutionFlagBits`
reference keeps ECX for the script word but moves the flags reload from local
scratch assignment to `Globregs`/`Color`, which chooses EAX. That saves two
bytes in the mask and compare. A byte-reproduced C2 trace sees the reload
become a global candidate at `RewriteAsGlobregs` and receive EAX at
`RewriteAsReal`; the unnamed control receives EDX in `RegAssignDsts`.

The private fan-receiver graph matches all 248 bytes of 67/84/101 in the
same link and retains 63/81. The same windows replay with the real pinned
`malloc.obj` in place of its diagnostic anchor, and the actual linked
fan initializer replays all 805 bytes and 46 fields in both links. At
`HshBuildTable` the bitfield test adds a right shift by 22 before masking
with 15; the word test only masks with `0x3C00000`. Both eventually emit
mask-and-compare, but the extra hash entry moves the V-offset local from
`0x17F8` to `0x17F9` and loses native seam alignment. Keep the stop-hide
graph for that comparison. See `resume/anm-hide-fan-{composed-audit,real-crt-audit,support-owner}.log`,
`resume/anm-fan-receiver-hash-delta.log`, and `c2-anm-fan-check-*-watch.trace`.

The maintained warm primary also matches 67/84/101. In the wide context
67 has the native mask and compare but reloads its cursor from `[ebp-0x10]`
instead of `[esp+0x18]`, making the arm one byte shorter. Clearing opcode
83's three translation components in X/Y/Z order then matches all 73
bytes in both contexts. The primary UV and rotation-tween residuals and
both X-scale matches are unchanged. See `resume/anm-fan-reset-maintained-audit.log`
and `resume/anm-fan-reset-wide-short-arm.log`.

### The fan check can use its flag receiver without shifting the seam

Keep the named receiver in 67, but test the masked flags word rather than
extracting `bits22`. A word view of the receiver, a four-byte copy, and
binding `self->flags` before writing the bitfield all reproduce 67/84/101
without the 12-byte render growth. Each 12,056-byte graph retains both
63/81 arms, the ring setup, seam, arc setup and callback/timer tail at
native offsets, and all 415 field roles. A mask followed by a shift still
produces the long layout. See `resume/anm-fan-word-layout-audit.log`.

The separate X/Y/Z clears in 83 compose with the word test, as do the
native 93/94 arms. In `fan-render-copy-reset-uv`, an explicit UV array
view leaves 59/40 strip differences, all accounted for by eight/six
reversed additions. The native-sized graph still has 49 differences in
the 1,212-byte update. The complementary `fan-render-word-reset-stop-mask`
matches the 139-byte pause/X window, the same event/fan/reset/UV arms,
and all but the eight bytes of the reversed Y-translation add in the
update. Both UV-wrap products already match. The owner is still 12,068
bytes. The residual starts at owner `+0x24D2`: native loads the runtime delta
before adding `vm+0x3EC`; this link does the reverse. Reverting only the
opcode 83 clear order recovers all 1,212 update bytes with 24 fields and 35
branch roles, but swaps the X/Z store operands in 83. Reverting only the fan
receiver leaves the update unchanged. The reverse chain and paired clears
recover 83 but put the Y add back in the wrong order. See `resume/anm-stop-mask-update-eight-bytes.log` and
`resume/anm-translation-join-reset-order-audit.log`.

In a byte-identical C2 replay of `fan-render-copy-reset-uv`, the four
vertex U adds already reach `Lower` in the emitted order: `uOffset` first
in the ring, UV first in the arc. `FactCanonSort` moves the second ring
add toward native (`uOffset` key `0x28025` over UV `0x20025`) and the
first arc add away from native (UV `0x2A225` over `uOffset` `0x28025`).
The other two preserve their input order. Compare how the shared UV
receiver is represented at the two inlining sites before tuning x87
mapping. See `c2-anm-strip-u-watch-fan-render-copy-reset-uv.trace`.

Passing one UV array address to both strip calls improves the complete
loops to **34/32** bytes in `strip-u-receiver-shared-uv`. The whole-owner
comparison changes 59 non-address bytes, all inside the loops. All 415
field roles, 104 selectors and the native-sized render setup survive. In
the byte-reproduced compiler trace, both inlining sites now give the first
UV operand the same `0x28125` key, narrowly above `uOffset`'s `0x28025`.
Both second U adds match. A shared array reference produces the same body;
sharing position or translation receivers does not improve it. The
maintained primary gets worse (53/97 to 82/107), so keep the change in the
12,056-byte graph. The direct sprite binder also composes there with no
other owner change. See `resume/anm-strip-u-receiver-audit.log`,
`resume/anm-strip-shared-uv-owner-delta.log` and
`c2-anm-strip-u-watch-strip-u-receiver-shared-uv.trace`.

### Four arm sizes account for all selector drift in the shared-UV graph

In `strip-u-receiver-shared-uv`, 61 and 62 are one byte long each;
17 is five bytes short and 46 is three bytes long. These are the only
extent differences between adjacent selector entries. The cumulative
`+2` displaces 52 entries and `−3` displaces seven, even though the
owner and table end are both at native offsets. The existing axis
bitfield view reproduces both 49-byte arms and raises the native
selector count from 44 to 89. It also lengthens the render seam and
arc entry, to 12,068 bytes overall. Separate one-bit flip fields give
58-byte arms and do not resolve this trade. See
`resume/anm-selector-drift-interval-audit.log` and
`resume/anm-axis-render-composition-audit.log`.

A local copy of `AnimationVmFlags` with a named reference to its word
reproduces the same two arms without the bitfield version's extra render
code. `axis-independent-aggregate-masked-reference` is 12,056 bytes
with 89 native selector entries. The full ring setup, seam, arc setup
and timer tail replay two bytes early, and two table-alignment bytes
make up the extent. Its loops have 53/43 operand-byte differences;
keep the 34/32 control for strip work. The same source reproduces both
49-byte flips in the maintained primary and wide warm links while
retaining their exact fan/reset and X-scale windows.

The byte-reproduced register trace explains the one-byte difference:
C2 writes ECX/EDX through `RegAssignDsts` in the original word expression;
the axis bitfield form passes through `SubsumePseudos` and
`RewriteAsReal` and ends with EAX in both arms. Its V-offset hash local
is `0x17FE`, compared with `0x17F8` before the change. The referenced
word form allocates `0x17FC`: the low two ordinal bits again contribute
zero to the based sort key, unlike the `0x8000` contribution of `0x17FE`.
See `resume/anm-axis-aggregate-bits-audit.log`, the `c2-anm-axis-flip-watch-*`
traces, and the `c2-anm-seam-origin-*-axis-delta.trace` hash tables.

In the axis-corrected graph, the separated modulo and atan outputs
still let C2 merge 46 into 41, losing one call field. Giving 41 a local
encoded receiver restores the third field and the 93-byte 46 with six
remaining differences. It leaves 17 at 112 bytes and grows 41 to 142
bytes. All 124 bytes and 14 fields of the real float-destination helper
replay in the unmodified caller controls, with its native ESI/EDI ABI and
15 actual VM call sites. The argument order in 46 is a caller schedule
problem. See `resume/anm-axis-math-compose-audit.log` and
`resume/anm-float-destination-caller-binding.log`.

The atan output block has three native incoming jumps. Opcodes 27 and
45 enter at `46+0x29`, before the destination test; 17 enters at `46+0x38`,
after loading its encoded operand into EDI. Both 27 and 45 replay in full
in the aggregate-axis graph and the local-RNG-receiver math control. The
folded result moves both entries into 41 and makes the 45 jump three bytes
longer. Moving the atan operand earlier likewise fails to retain the
native shared entries. None of 1,403 readable cached dispatch graphs has
a 114-byte 17. Compare 27 and 45 together with 17/41/46 in codegen probes,
not just whether 46 has three calls. See
`resume/anm-axis-math-shared-entries.log` and `resume/anm-op17-native-size-cache.log`.

The closest cached sizes recover different parts of 17. The 111-byte
`op46-output-literal-publication-separate` uses the native `mov eax,esi`
and `fstp [eax]` on the literal path, but emits a far conditional jump
instead of a local trampoline. The 116-byte `op46-quad-literal-result`
keeps both initial roundings at `+0x10` and a local trampoline, but
carries the reloaded float over the test and spills it again on the
variable path. That path jumps into 41. Combine the distinction between
encoded and selected output pointers with a dedicated literal store;
aim to keep the variable call in 46. See `resume/anm-op17-near-length-classes.log`.

Use opcode 29 as a frame-allocation check when changing the math tail.
It retains its 68-byte extent, both float-reader calls and the jump to
shared condition handling in the aggregate-axis graph, but stores the
left/right operands at `+0x14/+0x18` rather than native `+0x18/+0x14`.
The best cached two-byte lead puts the left operand at `+0x0C`, not
`+0x18`. Among 947 cached links with a 68-byte 29 and near-native 17/46
extents, none has the native pair of homes in 29. See
`resume/anm-case29-role-audit.log` and `resume/anm-math-stack-home-coupling.log`.

Separating the source stores in `math-natural-suffix-separate-mod-output`
preserves the 27/45 entrances into 46. The latter is 93 bytes with
only four differing bytes: the setup loads the VM into ESI before moving
the encoded operand to EDI, the reverse of native. Opcode 41 stays at 138
bytes with its four spill differences. But 17 now contains its own
variable lookup and grows to 144 bytes. Keep this as a stack-home and
argument-order control, not as the layout seed. See
`resume/anm-math-natural-suffix-{audit,entries}.log`.

### The compare and RNG arms now replay together

`compose-shared-right` reproduces all 68 bytes of opcode 29 and all 138
bytes of opcode 41, after replaying the two and six symbol fields and
checking their edges to the shared condition and cursor blocks. In 29,
put the second read in the existing float-result temporary; its stack
home becomes `+0x14` and the first operand moves to native `+0x18`. In
41, pass each read directly to its `AnimationRandomRange` call. VC9
still shares the actual range call, but the two input roundings and the
output now all use `+0x10`.

Changing only 41 makes VC9 fold opcode 7's store into 41 and lose one
`AnimationFloatDestination` call. Writing opcode 7 as a single assignment
(`*FloatDestination(self, instruction) = ReadF(self, instruction, 1)`) keeps
its reader-first order and separate lookup. The combined graph retains
all 415 decoded fields, all 15 destination call sites, the 12,056-byte
extent and the previous selector offsets. Relative to the axis baseline,
the two arms each fix four operand bytes. The same-size render/update
region also changes 76 non-address bytes, so preserve the previous render
control. The maintained graph still misses two bytes in 29 after this
source change, and importing 41/7 changes unrelated update code there.

`transfer-compose-axis-math-local-rng-receiver-aggregate-axis` combines
29 and 41 with a 112-byte 17 and a 93-byte 46. Both 27 and 45 replay into
46, but the 17 trampoline still passes its encoded operand in EAX, not
EDI. Opcode 46 also puts its output at `+0x14` and loads ESI before setting
EDI. Use this graph to fix the two setup instructions without folding the
lookup into 41. The complete-owner field survey pairs 415 fields and
replays provisional bindings, but the owner still differs.

The pinned VC9 controls were rebuilt from source after the cache retirement.
See `.analysis/anm-resume/{rebuild,op29-op41-replay,transfer-audit,owner-field-survey}.log`;
the preserved trial inputs are under `.analysis/anm-resume/trials/`.

### VC9 folds the modulo and trigonometric exits into the RNG arm late

The TH10-style whole assignment, using the TH11 readers and resolver,
produces a 114-byte opcode 17 in `th10-math-whole-expressions`. After
replaying all three calls, the first `0x50` bytes match, including both
roundings to `+0x10`. Both outgoing moves also use the native registers
(EAX for the literal store, EDI for the variable call), but the branch is
inverted and the variable edge enters opcode 41 instead of 46. The owner
is 12,020 bytes with 414 fields. Giving RNG separate literal and resolved
stores does not recover the native split: 27 acquires the common suffix
and 17 expands to 146 bytes. Use the 114-byte arm as a control for the
operand lifetime, not as the new owner baseline.

Debugger relinks reproduced the full owner bytes in both controls. In
the whole-expression link, 18 real destination call tuples survive
`dop2_CodegenFinish`. The final `FgDoLateFlowOpts` reduces them to 14 and
encoding retains those 14. `FgMdInstrsMatch` returns equal for the three
27/45/46 pairs with 41 inside `FgDoCommonTailMerge`, and for the 17/41 pair
inside `FgTryTailMerge`. The explicitly shared 112/93-byte graph has 15
calls before and after this pass. The real lookup body also matches all
124 bytes when reconstructed as a member, without changing the call
schedule; this is a caller-flow problem, not a missing lookup ABI.

Use `.analysis/anm-resume/{th10-math-audit,trace-late-math-pairs,member-abi}.log`
and `c2-anm-late-math-*.trace` under `.analysis/gpt-6.2-sol-boss190/`.

### A UV snapshot improves both strips without reopening the math arms

In the 112/93-byte math-exit graph above, taking the first sprite U
coordinate by value before adding `uOffset` improves the complete ring and
arc loops from 40/38 differing bytes to 28/23. A float reference to the
same coordinate leaves both bodies unchanged. Naming `translation.y` as a
reference while composing the first world vector trades arc X and Y operand
order and reduces the arc to 20 differences. In `vertex-world-y-ref`, all
remaining loop differences are reversed x87 add operands: five pairs in
mode 9, three in mode 13. Both loops are still 450 bytes with seven verified
fields each. The ring setup, seam, arc setup and callback/timer tail still
match two bytes early. Neither the math windows nor any of the 415 decoded
field roles or 104 selector positions changes from the math-exit control.

Extracting a helper for the vertex metadata instead grows the loops. The
maintained primary does not take the paired strip improvement when the U
snapshot is transferred by itself. Keep the composed graph as the next render
control. See `.analysis/anm-resume/{strip-provenance-replay,vertex-audit,strip-transfer-audit}.log`.

### Both modulo exits and the complete atan arm now match in place

Separate the address selection from publication in opcode 17. Read both
operands into the `fmodf` expression, select the literal address in the
false reference case, and publish once through the selected destination.
With opcode 46's own rounded result and separate RNG input selection,
VC9 emits the literal store first and the `mov edi, esi` trampoline last.
The latter enters `46+0x38` in place. Opcodes 27 and 45 enter `46+0x29`;
all four windows (114/74/43/93 bytes) match after replaying their calls and
outbound edges. Separate literal and variable stores instead duplicate
the lookup and make 17 144 bytes.

`math-close-29-left-reference` preserves those four windows and restores
all **104 selector offsets**, the 12,056-byte extent, and all 415 decoded
fields. The complete-owner diagnostic has 278 differing code bytes and no
table differences. The ring setup, seam, arc setup and timer tail still
match in place; the strip loops retain 31/44 differences. The first 768
update bytes have 83 differences, but the final 444 bytes of tween
publication still match.
Keep `seam-role-vm-render-view` for the 1,333-byte matching update.

Opcode 41 has the native 138-byte extent and six fields, but the text RNG
receiver is set four bytes early and its result lands at `+0x14` instead
of `+0x10`. Reusing the earlier independently matching RNG source makes 41
103 bytes by folding it into 46 again. An additional four spill-operand
bytes remain in 29. See `.analysis/anm-resume/{modulo-late-audit,math-close-audit,closed-math-owner-survey,closed-math-render,closed-math-update-audit}.log`.

### The maintained VM now uses the native math-exit shapes

The maintained source incorporates the direct assignment, modulo and
inverse-trig forms for 7/17/27/45/46. The cold primary grows from 11,976
to 12,012 bytes and reproduces the warm donor's entire owner, including
all 415 field roles and 104 selector positions. Opcode 17 now has the
native 114-byte extent and branch roles, but still has eight spill-operand
differences; opcode 46 has six. No RNG or constructed-tween source was
included.

All 42 affected exact units passed: 39 in `$HOME/th11-math-exits-cold`
and the three anonymous-namespace interpreter leaves in a canonical-path
replay. See `.analysis/anm-resume/math-cold{,-owner-delta,-canonical-namespace}.log`.

### Child argument lifetimes cut the remaining owner differences to 142

`child-subset-96-only` combines the signed layer snapshots in 92 and 96
with an eight-byte XY copy and separate Z copy for the front child. Each
of those two arms keeps its complete extent and now differs only in the
layer load and push register. Applying the same argument form to 90 also
makes 90 closer, but regresses 92's schedule. The XY copy without the 92
layer snapshot lets C2 merge other child paths, including shortening 92.

The candidate retains the matching 17/27/45/46 windows, all 104 native
selector offsets, 415 fields and the 12,056-byte extent. The XYZ reset in
83 now matches, as do 93/94. The 1,212-byte update has only the eight
reversed X-translation operand bytes left. Both strip loops improve to
20/27, and the ring setup, seam, arc setup and timer tail still match in
place. The full-owner diagnostic leaves 142 code-byte differences with
zero table differences. The native-sized 41 and its four-byte text RNG
scheduling shift are unchanged; rebuilding the actual 50-byte range
helper as a member or with the scalar parameter first changes only the
symbol binding in the explicitly selected RNG graph.

See `.analysis/anm-resume/{child-subset-audit,child-closed-owner-survey,child-closed-update-audit,child-closed-render,rng-output-receiver}.log`.

### The shared sample home fixes 29 and the formal VM receiver fixes the update

Putting only the RNG output into the interpreter's existing float scratch
slot also gives opcode 29 its native comparison spill operands. Opcode 29
now matches all 68 bytes after its two calls and branch edges are replayed.
`rng-scratch-output-only` keeps the 138-byte RNG arm and all 104 selector
offsets, and leaves 138 differing owner code bytes. Using the scratch slot
only for the RNG input also fixes 29, but folds 41's destination lookup into
46 and shortens 41 to 111 bytes.

Use `vm->translation.x` rather than the derived `self` view for just the
X add. A reference to the X field in `self` makes the same local change;
reversing the source operands or copying them to locals does not. The
entire 1,212-byte update now matches at its native offset, including 24
fields and 35 branch roles. Keep `last-x-formal-vm-member` as the matching
update control: its strip bodies regress to 34/38, leaving 155 differing
owner code bytes. The outer update source can change x87 scheduling even
inside the expanded strip helper.

See `.analysis/anm-resume/{rng-scratch-audit,rng-scratch-owner-survey,last-x-audit,last-x-render,last-x-owner-survey}.log`.

### Direct displacement members compose the exact update with tighter strips

In `strip-combine-first-base-other-y`, read the translated X of the first
vertex and all three translation components of the second vertex through
`self` rather than the local translation reference. Reading the first
vertex's Y displacement through `self->otherPosition.y` removes another
reversed add. These changes keep the entire 1,212-byte update, the ring
setup, seam, arc setup and callback/timer tail at zero differences. The
complete 450-byte loops are down to 11 and 17 operand-byte differences;
each still has seven verified fields and the native backedge. The owner
has 115 code-byte differences, 415 fields and all 104 selectors in place.
The remaining strip differences are five reversed `fld`/`fadd` pairs.

In `child-97-strip-last-second-translate-z-ref`, a signed layer temporary
in 97 also makes C2 match all 129 bytes of the neighboring opcode 95. The
three calls and cursor edge replay, and 97 itself retains nine operand
bytes. A reference to Z in the second strip translation keeps the 11/17
strip results and the exact timer tail; the layer change alone had
regressed both. This owner is **100 code bytes** away, with all 104 selectors
and 415 fields. See `.analysis/anm-resume/child-97-{strip-owner-survey,best-factory,best-update,best-render}.log`.

### Branch-local range calls leave four RNG spill operands

In `rng-lifetime-branch-input-scratch`, call the range helper in each RNG
branch. Read the scene bound into the interpreter's shared scalar and the
text bound into a local. VC9 merges the range calls but preserves the two
roundings and the independent destination lookup. In the full 138-byte
arm, all six fields and branch edges replay; only the scene bound and
the output spill at `+0x14` rather than `+0x10` (four operand bytes). When
the shared scalar takes the text bound instead, the two input differences
follow it to the text branch. Giving both bounds the same lifetime folds
the rounding; using a separate result local can fold the destination into
46. Moving the scratch declaration or making the comparison operands
local does not fix the RNG spill.

The first such owner has **93 differing code bytes**. Composing the same
arms with `strip-view-second-via-vm` brings `rng-strip-view-second-via-vm`
to **89**: all 415 fields are at native offsets, all 104 selectors match,
and the update, render setup and exit windows still replay. The strips
retain 13/17 differing bytes. Keep the 11/17 strip graph as a separate
control. See `.analysis/anm-resume/{rng-lifetime-audit,rng-spill-audit,rng-strip-compose-owner,rng-strip-best-update,rng-strip-best-render}.log`.

See `.analysis/anm-resume/{strip-combine-owner-survey,strip-combine-render,strip-combine-update-audit,rng-round-build,rng-slot-build}.log`.

### The maintained RNG arm reaches its native 138 bytes

Opcode 41 now makes the two range calls in their respective branches and
writes through its own destination lookup. VC9 shares the range call late
without combining the two bound roundings. The maintained cold VM grows
from 12,012 to 12,056 bytes. Its full owner reproduces the warm donor with
all 415 field roles and 104 selector positions. The 138-byte arm differs
from native only at `+0x43` and `+0x4C`: the text bound uses `ESP+0x14`
where native uses `ESP+0x10`. The scene bound and result homes match.

In a byte-identical compiler trace, opcode 56's Z temporary creates the
text bound's stack color. The text bound accepts that color before trying
the result color even though it has no conflicts with the latter. Giving
56 a vector home changes that arm but does not fix the text spill. Sharing
the text scratch with comparison operands instead folds 41 to 130 or 103
bytes. The maintained two-byte result does not transfer to the diagnostic
owner, which still has four differing bytes in 41.

All 42 affected exact units passed: 39 in `$HOME/th11-rng-branch-cold`
and three in the canonical checkout. The VM build completed; the frontier's
empty linkage list cannot accept its 415 decoded fields. See
`.analysis/anm-resume/{rng-cold,rng-cold-canonical,rng-cold-primary-full,rng-canonical-z-chooser-relink}.log`.

### Writing out the ring loop leaves one reversed strip addition

In `pair-compose-ring-first-base-other-x-direct`, the ring loop spells out
the two vertex writes and binds its first U coordinate by reference. The
arc still calls the inline pair emitter; there, reading the first translated
X through the local `translation` view gives the native operand order.
The complete 450-byte arc then matches after replaying seven fields and
its backedge. In the ring, reading the first X displacement directly from
`self->otherPosition.x` leaves just the reversed Z displacement add at
`+0x164/+0x168` (nine bytes). Changing the order of that addition or naming
its base Z alone does not fix it.

The 1,212-byte update, all four render setup and exit windows, and the
recovered math arms still match. The complete diagnostic has **68 differing
code bytes**, with all 415 field offsets and all 104 selectors in place.
Writing out both loops leaves 29 strip differences; the one-loop form keeps
the better arc schedule. Byte-identical C2 relinks locate the reversal in
post-global `FactCanonSort`: the field has key `0x28025` in both modes, but
the base-Z temporary has `0x2321E` in the ring and `0x2815F` in the arc.
The arc sorts that temporary first; the ring does not. Changing the written
operand order does not address these keys. See
`.analysis/anm-resume/{pair-compose-owner,pair-compose-update,pair-compose-math,three-pairs-composed-render,ring-z-factor-relink}.log`.

### The aligned selector table survives both tween return models

Holding the VM source fixed, the current stage tween body with a constructed
result reproduces the 68-byte residual. Reverting just the stage result to
`CameraVector` keeps the 12,056-byte extent, all 104 native selector positions,
and all 415 field offsets, but changes the three vector copy schedules and
stack homes throughout the VM (506 differing bytes). Keeping the stage
result constructed and reverting just the color result to `AnimationIntVector`
shortens the post-switch update by four bytes; the selector positions still
match. The caller then reads all three 32-bit channels through EAX rather than
loading the low bytes directly from the hidden stack result. This isolates the
caller materialization problem from the stage tween's arithmetic. See
`.analysis/anm-resume/return-context-owner.log`.

### Opcode 13's operand order depends on the child arms

Taking the script result by reference in all three child arms (90, 95 and
97, with signed layer references in 90 and 95) restores the complete 74-byte
multiply arm without editing it. Taking one or two of those arms does not
restore the multiply. The three-arm version preserves the 104 selector
positions, but increases the full-owner residual from 68 to 119 bytes, so
retain it separately. See
`.analysis/anm-resume/multiply-donor-{op13,survey,child-survey}.log`.

Two byte-identical debugger relinks locate the split in the initial
`FactCanonSort`. Both lists start with the destination. In the 68-byte
control, destination `0x1C008` stays before scale `0x1BFA0`. In the child
control, scale `0x1D480` sorts ahead of destination `0x1A008`. The later
global pass keeps those orders. Direct Ghidra shows the native exit loads
`[EAX]` and multiplies by `[ESP+0x10]`; only the child control emits that
order. Local compound assignment, reference/value locals and inline
helpers leave the same five differing bytes. Target the scale or decoded
address lifetime that supplies the sort key, not the written order of the
product. See `.analysis/anm-resume/multiply13-factor-{initial,trace}-r2.log`
and `multiply13-local-shapes.log`.

### The alternate position copy can fix 56's register assignment

In `snapshot-branch-copy-zxy`, a normal vector copy on the position path
and a Z/X/Y word copy on the alternate path give both paths the native
ECX/EDX/EAX axis assignment. The first path and the three shared stores
now match; the six remaining bytes are the alternate path's Z/X/Y load
order, rather than native X/Y/Z. The 315-byte arm retains its eleven
fields and cursor edge. This form increases the whole owner's differences
from 68 to 89 by changing the render schedule, so keep it separate.

The first debugger pass found opcode 100 rather than 56. In 56, the
normal branch holds `self->position` in a temporary base and loads offsets
0/4/8, so a direct displacement search misses those reads. Watching the
three load outputs after that base is formed confirms the mechanism: all
three allocation priorities stay 28, but the Z/X/Y alternate copy changes
the assignment order from X/Y/Z to Z/X/Y. The first branch still loads
X/Y/Z at that point. Both instrumented relinks reproduce their full bodies.
See `.analysis/anm-resume/{snapshot-branch-audit,snapshot-tuple-list,snapshot-tuple-watch}.log`.

### A file receiver does not fix the child argument schedule

Using actual `AnimationFileView` methods for 88/95/96/97 or for 90/92
retains the VM's non-field bytes and selector offsets. The changed calls
bind to the new members, and all three complete 112-byte bodies still
match after replaying eleven fields each. VC9 gives the receiver the same
private stack argument as the free factory. No source migration is needed:
this does not recover the later file load or the layer register in 90/92
(`.analysis/anm-resume/child-member-audit.log`).

In the 68-byte control, byte-identical relinks trace the actual layer and
file loads just before each factory call. Opcodes 92/96/97 select ECX for
layer in global allocation, with zero cost for both ECX and EDX. Exact 95
reaches local allocation for both loads and gets the native EDX layer and
EAX file. Taking 90's script by reference makes its file load local in EAX
and fixes its push order, but its layer becomes a global ECX value and 92
regresses. Local argument aggregates and additional script/layer reference
combinations did not compose these two schedules. See
`.analysis/anm-resume/child-factory-{90,92,95,96,97}-trace.log` and
`child-homes-owner.log`.

### The VM now calls the sprite binder directly

Opcodes 3 and 102 call `SpriteBindingFileView::BindAnimationSprite` without
the five-byte VM wrapper, matching native call sites `0x44BCFF` and
`0x44BDDB`. Both already pass VM in EAX, sprite in ECX and file in EDX.
In the 11,976-byte cold primary, only REL32 fields `+0x81F` and `+0x8FD`
change; all other bytes and field roles, including the 104 table entries,
are unchanged. The binder continues to match all 389 bytes after replaying
its one constant field. In the diagnostic render controls, both arms still
replay all 325 bytes and 12 fields.

All 91 affected exact units passed: 88 in `$HOME/th11-binder-link-cold` with
the committed script reader, and the three path-salted interpreter leaves
in the canonical checkout. See `.analysis/anm-resume/binder-cold*.log` and
`resume/anm-direct-binder-full-owner-delta.log`.

The same two controls also retain the constructed stage tween's 883-byte
body with all four fields and three real VM call sites. The complete argument
readers account for 167 of the 185 name-only call leads in the first survey;
those 167 differ only by the anonymous namespace's source-path salt. See
`resume/anm-vm-binder-tail-binding.log`, `resume/anm-render-support-callee-replay.log`,
and `resume/anm-render-owner-callee-verification.log`.

### The native 1,333-byte update composes with the math windows and render exits

`seam-role-vm-render-view` keeps the 12,056-byte extent, 415 decoded
fields and 97 native selector offsets. At `0x44D814..0x44DD48`, the
1,212-byte update and 121-byte ring setup match in place after replaying
25 fields and 39 branch roles. The 62-byte ring seam, 142-byte arc setup
and 143-byte callback/timer tail also match at native offsets. The
112/95-byte 17/46 control keeps all 15 destination calls and the matching
27/29/41/45 windows; 93/94 still match. Opcode 83 has two reversed X/Z
clear operands and the strip bodies keep 47/49 operand-byte differences.
Keep the 28/20 strip control for those two bodies.

Using the word clear in 69 restores all three pre-tween products without
changing the update expressions. The chained reset in 83 also restores
the Y translation operands; separating or reversing the clears fixes 83
but reverses that later addition again. At the ring seam, reading both V
offsets through the original VM receiver recovers the two vertex-copy
schedules and removes the following arc-entry jump and alignment. Naming
only the shared source vertex buffer gives the right sizes but not the
seam instructions or the final clock add.

The complete-owner diagnostic now leaves 842 differing code bytes and
seven selector bytes after provisional field replay, down from 3,555/15
in `bind-direct-math-strip`. These are diagnostic bindings, not an exact
claim. See `.analysis/anm-resume/{seam-roles-update,seam-roles-audit,seam-composed-owner-survey}.log`.

### A common strip input fixes the arc's registers, at an entry cost

Loading the vertex buffer once before either strip setup gives both loops
native EBX vertex / ESI color. So does choosing the color once for both
modes. The restricted shared-vertex variant leaves 57 differences in the
450-byte arc loop (down from 76), but raises the ring from 51 to 69 and
adds 12 bytes to the owner. Changing only the inline iteration helper to
advance a vertex reference retains the 12,056-byte extent and reduces the
arc to 66 differences, without changing its register roles. Both versions
keep the 139-byte rewind/pause/X update and the 444-byte tween publication.

In byte-identical C2 traces the separate ring and arc vertex candidates
rank at 346 and 313 before their color candidates (51). Sharing one
vertex load creates a single candidate at 631, and both color lifetimes
move to ESI. Hoisting only the color without adding a mode guard keeps
51 differences in the ring and drops the arc to 56, but shortens the
owner by 20 bytes. Hoisting only the vertex leaves 58/52 and disturbs
opcode 91 and the six curve-vector operands in 100. The inline iteration
reference variant keeps those two arms exact. See
`resume/anm-quad-strip-iteration-{registers,audit}.log`,
`resume/anm-quad-register-global.log` and `resume/anm-quad-strip-open-audit.log`.

### Naming the opcode 56 source position joins 1,212 update bytes

The TH10-style scale write followed by the refresh bit gives the private
12,056-byte graph native `fld clock; or refresh; fmul velocity`, without a
rounded temporary. The preceding 768-byte update now differs only in the
eight operand bytes of the Y translation add. In the maintained primary
and sampled wide graphs the same edit still loads velocity first, and
moves the refresh bit after the multiply. Keep it private.

Giving the runtime translation delta a typed member doesn't recover the
Y add. In a byte-identical C2 replay of that variant, the first factor
sort puts the VM member ahead of the global delta at `0x42B06`. In the
pointer-view variant, that pass leaves the delta first. After global
propagation turns it into an absolute load at `0x110CF2`, the next factor
sort puts the VM member (`0x2C025`) ahead of the delta (`0x2055D`). The
swapped tuple is already in that order at `Lower`, before x87 stack mapping.

Naming only the ordinary source position in opcode 56 restores the Y
add in `pre-tween-position56-read-ref-strip-scale-y`. It leaves the nine
opcode 56 differences unchanged. The joined update at
`0x44D814..0x44DCCF` now matches all **1,212 bytes**, with 24 fields and 35
branch roles at native owner offsets. The 139-byte rewind/pause window
and 6/40/91/93/94/100/101/102 also survive. The complete owner is still
12 bytes long: the strip setup and finalization change, and the two
450-byte loop gaps grow from 51/66 to 61/76. Naming both position choices
loses the translation fix, as does composing the single-read event lane.
See `resume/anm-quad-update-1212{,-neighbors}.log`,
`resume/anm-quad-position-translation-audit.log` and
`resume/anm-translation-{factor-watch,global-watch,backend}.log`.

The explicit comparison at the post-global sort confirms the key change:
the 56 reference makes the destination key `0x20025`, below the absolute
delta's `0x2055D`. The single-read event graph raises it to `0x24025` and
reverses the pair. In that graph, naming the entire translation receiver
before reading any component restores the X and Y adds (49→33 update
bytes), with all 203 event bytes still matching. Naming only Y, or naming
the angular operands, does not change the result. See
`resume/anm-1212-strip-operands.log` and `resume/anm-event1212-address-audit.log`.

### Opcode 41 can take ownership of opcode 46's exit

The earlier folded-result source for 17/46 still produces a 112-byte 17
in the quad graph. But 46 shrinks to 46 bytes because both variable
paths now enter the RNG arm's publication tail in 41. The whole owner
loses one REL32. Giving 41 distinct literal and resolved stores through
an encoded reference restores the third call field and the 93-byte 46
with six residual bytes. That variant grows 41 to 142 bytes rather than
138, so keep it as an edge ownership control.
See `resume/anm-quad-op46-tail-target.log` and
`resume/anm-quad-op41-math-audit.log`.

### Moving the ring vertex read changes the arc register assignment

In the direct 1,212-byte-update graph, read the ring vertex buffer before
calculating its angle step, as in TH10. This alone changes the *other*
loop to the native EBX vertex / ESI color, without a shared load or a new
mode test. The two 450-byte loops go from 67/86 differences to 61/66.
Naming the position and displacement views in the inline emitter trades
that to 67/59 and also restores the **143-byte callback/timer tail** (six
fields and four edges). A named seam texture coordinate restores the
same tail without changing the assignments in it. The standing 1,212-byte
update and 139-byte rewind/pause window survive both changes. C2 retains
two separate vertex candidates: the arc still ranks at 313 but now
selects EBX with an 800 penalty on the ESI alternative. This is not the
631-weight shared-vertex allocation.

Declare the ring countdown inside the positive-count guard. The compiler
then tests and branches before the countdown spill. In
`render-finish-ring-guard-before-spill-refs1212` the 121-byte ring setup
matches in place, extending the update to **1,333 consecutive bytes** at
`0x44D814..0x44DD48` (25 fields, 39 branch roles across the two windows).
Both maintained warm links make the same three-instruction reorder with
no other owner differences; their stack homes are still not native.

The owner is still 12 bytes long. The ring seam grows by four because
the first V addition needs a different x87 stack sequence, the arc entry
adds five around its loop preheader, and the table begins after three
more alignment bytes. The earlier offset control matches the entire
62-byte seam and 143-byte timer tail at native offsets. Reversing either
sum in source or spelling the arc guard as a jump to the real render exit
does not eliminate the gap. The maintained primary does not benefit from
the earlier vertex read: its strips go from 51/103 to 61/103. See
`resume/anm-1212-strip-operands-followup.log`,
`resume/anm-1212-render-tail-strict.log`, and
`resume/anm-render-finish-1212-audit.log` and
`resume/anm-1212-ring-preheader-audit.log`.

In the later stop-hide control, the two native-sized loops have no
remaining register, stack-home or instruction-order differences other than
reversed `fld`/`fadd` operand pairs: nine per loop account for all 57/47
bytes. The exact 1,333-byte update control has ten and eleven such pairs
(67/63 bytes). Both agree on the instruction count, all seven fields per
loop, and the backedges. The target orders the first translated X differently
in modes 9 and 13, even though both copies use the same member and stack
home. That makes the two inlining sites a useful test for vector expression
lowering, rather than a reason to add different arithmetic to the two modes.
See `resume/anm-strip-add-orders.log` and `resume/anm-event-render-strip-remaining.log`.

Of 37 readable cached variants in this strip family, only
`strip-operands-uv-reference` matches three of the four U adds, including
both arc adds. Naming the UV array changes more than U in that older graph:
full loop comparison leaves 49/67 bytes and the loops are not at native
offsets. Try the named array in the stop-hide graph before drawing an
owner-wide conclusion. See `resume/anm-strip-u-cache-audit.log`.

A real saved-timer snapshot in opcode 81 makes the whole owner 12,056
bytes again. In `event-restore-restore-by-value-1333`, ring setup, seam,
arc setup and callback/timer all match at native offsets, with the two
loops at 63/49 differences. Opcode 81 itself still has the same 12
register-byte differences. The earlier 1,212 update bytes now have 41
operand differences and the 139-byte window drops to 69. Keep this as a
native render-layout control, not a replacement for the 1,333-byte control.
See `resume/anm-1333-restore-audit.log`.

Both render controls also replay the complete **317-byte opcode 48**
position arm and **279-byte opcode 59** rotation-tween arm. Opcode 48
binds six real reader calls and both cursor exits. Opcode 59 binds five
real calls, six zero-vector addends through the declared diagnostic
anchor, and its cursor exit. The maintained guard build still has a
301-byte 48 and ten differing bytes in 59. Keep these two windows in
any composition that changes stack or register allocation. See
`resume/anm-position-rotation-arm-windows.log`.

The same two links retain the complete native bodies of `ReadAnimationFloat`,
`ReadAnimationInteger`, `AnimationIntegerDestination`, and `BuildModeQuad`
under their existing linkage manifests: 971 bytes and 85 fields in all.
The VM's 78, 76, 13, and two call sites respectively bind to those real
bodies, including the three path-sensitive anonymous symbols. The older
numeric switch control also keeps all three readers. This separates an
argument-reader codegen change from an interpreter-only layout change.
See `resume/anm-private-callee-owner-replay.log`.

## Maintained source now carries the 68-byte composition (2026-12-23)

`StepStageVectorTween` and `StepAnimationIntVectorTween` return result classes
(see [KNOWLEDGE_BASE](KNOWLEDGE_BASE.md#tween-returns-are-distinct-classes-built-from-the-arithmetic-value-2026-12-23)),
so the earlier composed diagnostic no longer needs substitute headers. Its
three source files are now `src/AnimationExecution*.{cpp,inc}`. The tween
context measures 12,056/12,056 with 68 differing bytes (previously 9,912):

| Area | Bytes |
| --- | --- |
| Ring emission, last Z add | 9 |
| Opcodes 90/97/92/96 | 10/9/2/2 |
| Opcode 56 register operands | 9 |
| Opcodes 57, 78, 47 | 6 each |
| Opcode 13 x87 operands | 5 |
| Opcode 41 stack operands | 4 |

The notes above on each of these still apply.

## Four bytes left (2026-12-27)

The maintained source now measures 12,056/12,056 with 4 differing bytes in the
tween context. The private 68-byte table above is closed.

What closed the other areas:

- Child-VM opcodes 88/96/97/95/91/90/92 are written out in full and leave
  through `goto animation_next`. The scratch register rotates EAX, ECX, EDX
  across arms, so a shared helper or a `break` in one arm moves all later ones.
- Both strip modes are ordinary `for` loops that write two vertices. The
  position is `vertex += position + otherPosition + translation` through vector
  operators that return constructed values.
- Opcode 41 is one conditional expression. Opcodes 14 and 16 use `/=` and `%=`.
- Texture scrolling is plain `+=`, `-= 1.0f`, `+= 1.0f`; opcodes 84 and 101
  assign the four-bit mode field.
- Opcode 47 reloads `instruction` before `vm` once the ring reads
  `integerVariables[0] - 1` twice, for the loop count and for the denominator.
  The compiler merges the two reads, so only the allocator sees the change.

Open: `28EA`, `28F2`, `2B78`, `2B80`, the X addition of the first vertex in
modes 9 and 13. Declaring `angle` separately in each mode fixes these four bytes
but moves the translation additions at `29DF` and `2BA9`. A private variant with
free vector operators, a named radius and references to `position` and
`otherPosition` in each vertex block leaves only `28EA` and `28F2`. The operand
order rule is in
[KNOWLEDGE_BASE](KNOWLEDGE_BASE.md#how-c2-orders-operands-and-reloads).

About 2,600 strip variants were linked without an exact one. A second two-byte
form leaves the other pair, `2B78` and `2B80`: `operator+` with a named `result`,
`operator+=` returning by value, a named radius and a reference to `position` only
in each vertex block. So each pair can be fixed alone. Its sweep
(`.analysis/s26/rnd5.py`) stopped after 197 of about 2,000 configurations and is
worth finishing. Rewriting the earlier `translation` update with vector references
does not help and breaks `24D3`.

## Finish the two strip loops

With a named sum result, a by-value compound-add result, and a named radius,
use a local position reference for both ring vertices and the first arc
vertex. Read `self->position` directly for the second arc vertex. Using the
reference for all four vertices already fixes the ring but leaves the first
arc vertex's X addition reversed. Changing the second arc vertex's source
form fixes that earlier addition without changing the arithmetic.

The cold comparison covers the whole public PDB contribution, not just the
loops. The 415 fields are 259 direct calls, 51 external data or literal
references, and the dispatch base and all 104 cells. The full native Ghidra
export confirms the call sites and targets; the table destinations and every
byte agree after replay. The nine exact direct callers that link this source
and the four other exact owners in the translation unit also pass cold replay.
