# Complete secondary actor instruction dispatcher

The native owner at `0x412E30` spans 16,556 bytes, including 15,780 code
bytes and its dispatch data. Its boundary, tables, control flow and call
sites are reviewed. `src/SecondaryActorInstructions.cpp` implements the
state-member dispatcher, with all 154 handled values in
`src/SecondaryActorInstructionCases.inc`. The separate manager adapter is
in `src/SecondaryActorManagerAdapter.cpp`.

**Current state (2026-12-27):** non-exact, 16,556/16,556 candidate/native bytes
with 6 differing at `2D09..2D0E`
(`execute-secondary-actor-instruction-frontier` in
[frontiers.toml](../config/frontiers.toml)). Start at
[One instruction left](#2026-12-27-later-one-instruction-left); the other
sections record earlier experiments and their results at the time.

The current cold [dispatcher context](#keep-the-dispatch-abi-in-a-smaller-link)
uses 99 support objects and retains the exact vector-reset helper.

## Use local and world references for the unflagged beam position

`StoreBeamPosition` only feeds `1AD/1B2`. Use the indexed local X and Y for
its relative branch, and add the existing `local` and `world` references
in the absolute branch. The promoted X snapshot had forced the X load
above the elevation test. The new shape preserves both position copies
and the relative Z overwrite, and matches the entire 510-byte interval.
Passing the actor fields directly to `AddPacketPosition` instead of the
references changes register allocation and shifts unrelated selectors.

Direct Ghidra review of `0x416241..0x41643E` places the elevation compare at
`0x41627D`. Its linked double operand therefore moves from `+0x3455` to
native `+0x344F`, still bound to `0x4984F0`. The full dispatcher retains
all 195 native selector positions and 770 fields, with 75 strict
residual bytes instead of 89. No byte outside `1AD/1B2` changes after
replay, and the wide spell initializer retains its 1,808-byte, 101-field
body. The complete cold replay reproduces the warm bytes and also keeps the
27-byte `ResetSecondaryHostVector` exact. Private evidence:
`.analysis/dispatch-child/beam-1ad-75-native.txt`, `beam-packet-isolated.log`,
and `beam-75-wide-cold.log`.

The slot-install residual is in the caller. In the same cold dispatcher
image, the complete factory, slot release, missing-ID lookup, and event
signal bodies all match after their 17 linked fields are replayed. The
integer argument reader also has its native EDX/stack entry and 146-byte
extent; its only mismatch after the `__ftol2_sse` field is the second
pop decrement (`sub esi, 4` versus `add esi, -4`). Neither result requires
changing the helpers' calling conventions. See `slot-75-helper-replay.log`
and `slot-75-integer-reader.log` in the same evidence directory.

Passing the file-table value directly in `112` can restore all 201 bytes
of `133` at its native entry, even with `113`'s two operand differences
unchanged. The decisive control passes `files[Selection(self).file]` and
the inline script-number sum. This keeps all 195 selector positions;
replaying the moved master and zero-vector fields leaves 76 strict bytes
across the full owner, instead of the maintained 75. It trades the `133`
differences for a different argument schedule in `112` and new differences
in `128`, so it stays private. See `slot-112-native-layout-133.log`. In the
related one-byte-short table control, a byte-identical debugger relink
shows the indexed file load choosing ECX, the factory result choosing EDX,
and the first velocity copy choosing EAX; the event operand need not change.

A private indexed member that reads the actor's active file, combined with
passing the typed ID in `113`, restores both `113` and `133` at their native
entries and the native ECX factory-result publication in `112`. The motion
receiver itself can stay unchanged. In this body `191` reads world X too
early and loses five bytes; the two unflagged packet arms exchange six
bytes when C2 keeps the wrong local X on the x87 stack. Direct world X
recovers the `191` width and 193 selector positions, but neither packet
repair composes with that change. See `slot-112-indexed-member-composition.log`
and `indexed-event-packets-composed.log`.

In the separate all-selector table control, `FactCanonSort` explains why
`128`'s Y and Z adds change. The late index leaves the base symbols of the
position X/Y/Z operands at `0x420`, `0x1E70`, and `0x1E77`. Their keys
become `0x20025`, `0x20025`, and `0x2C025`. That puts Y behind its delta
and Z ahead of its delta before lowering, the reverse of native. The
debugger relinks reproduce both complete 16,556-byte bodies. Reordering
operands in C++ did not fix the base-symbol allocation; see
`native-133-motion-factor-trace.log` and `native-133-motion-base-symbols.log`.

## Both open arms have a matching source form (2026-12-23)

The two residual arms each have a natural form that emits the native
instructions. Neither is applied, because each changes global allocation
elsewhere in the owner.

- `114`: store the factory result straight into the actor,
  `self->animationIds[0] = CreateSecondaryEmitterAnimationVmId(...).value;`,
  then `self->flags &= ~0x10000u;`, `self->direction = 0;` and the two
  `Selection(self)` saves. Dropping the `id`, `flags`, `script` and `file`
  locals gives the native EDX, EAX, ECX assignment. It renumbers later
  symbols, which swaps the operand order of a few commutative `fadd` pairs.
- `156`: compute `encoded` before the loop counter is initialized
  (`encoded = ...; i = 0; length = ...;`). The pointer is then formed from
  EDI and the length is reloaded from the stack, as in native. The extra
  register use raises the priority of `instruction`, which takes EDI from
  `words` in the `100/109` spawn arm. Two instruction reloads disappear, the
  `instruction` stack color drops behind the 8-aligned vector color and the
  frame shrinks from `0x310` to `0x308`.

Making the final `switch` in `156` read `opcode.selector` removes one use of
`instruction`, restores the spawn arm and the `0x310` frame, and leaves only
that switch and the operand-order pairs wrong. So the decisive margin is one
reference. Declaration order, a function-level loop counter, payload locals
and spellings of the spawn payload index do not move it. A candidate source
form must either add a `words` reference or remove an `instruction` reference
without changing other code. `probe-variant.py --listing` shows the stack
colors by local name.

### The `156` form changes priority, not reference count (2026-12-24)

Computing `encoded` before `i = 0` leaves the number of `instruction`
references unchanged. It frees EDI at that point, which raises the value of
giving `instruction` that register. To keep the native `0x310` frame, one
reference has to go elsewhere without changing code. Re-reading
`self->owner->current->instruction` at each of the 61 single references
restores the frame only in the first spawn arm, the `12c` fallthrough test,
`14e`, `155`, the `156` name pointer and the `1AD/1B2` test, and each of those
changes its own instructions. A payload pointer or an inline decode helper
for `156` also changes code. Probes take about 12 seconds each, so whole-arm
sweeps like this are cheap.

## Read the saved script before the file in `114`

Snapshot the saved script before the file index after the factory returns.
This restores the native read order, though VC9 still rotates the three
result registers differently. The whole cold owner goes from 75 to 74 strict
differences: two operand bytes recover and one new register operand differs,
all within `114`. All 195 selector positions, 770 fields, and 27 affected
exact units pass their checks. See `slot-74-cold-family.log` and
`slot-74-affected.log` under `.analysis/dispatch-child/`.

## Separate the fixed-script launch from packet position scheduling

In `10D`, put the wrapped unsigned `scriptBase + 5` expression directly
in the factory call. VC9 now loads the master into ECX, the script into
EDX and the indexed file through EAX, in native order. Calling the inline
`AddInteger` helper or naming the wrapped result before the call keeps the
old register assignment. The direct expression alone gives `19C` a common
local-X load above its elevation branch, making that arm six bytes short;
`1AD` gains the same six bytes by duplicating its X load. The whole size
therefore stays 16,556 even though six selector positions change.

In the first native-layout control, promoting relative offset X restores
the packet widths, but `19C` loads the wrong operand first for relative X/Y
and absolute X. Direct indexed offset Y gives C2 a separate field producer
and fixes relative Y without moving the remaining additions. Reading indexed
local X in the absolute sum fixes that load order but makes `1AD` six bytes
long again. Passing the indexed local record to `1AD`'s absolute sum restores
its shared X load. Finally, promote **local** X in `19C`'s relative sum;
that puts the local coordinate on the x87 stack first and folds the offset
into `fadd`.

The 67-difference cold control matches all of `10D`, `133`, `19C/1AF` and
`1AD/1B2`. Compared with the 79-difference control, only the 12 operand
bytes in `19C` change. See `slot-67-strict-cold.log` and
`slot-79-packet-factor-lowering.log` under `.analysis/dispatch-child/`.

## Keep the early file load and fused script number in `112`

Read the indexed file into a value before the factory call, but leave the
wrapped script sum inline. This recovers the early file load, the fused
`lea eax,[edx+eax+5]`, and the ECX result publication across the entire
119-byte `112`. Without the separate file value, the inline sum instead
moves the file load late and changes the `11D`/`121` widths. With it, the
first `133` sum initially reverses and shortens by four bytes. Pass the typed
VM ID in `113` and use the offset-position reference in `133`; both arms then
match at their original entries. Pass local then offset to the world sum in
`118/11A` to restore all three x87 load orders in this link.

The maintained cold owner has **34 strict differences** over 16,556
bytes, all 195 native selector positions and 770 fields. `10D` (102 bytes),
`112` (119), `113` (49), `133` (201), `118/11A` (181), `19C/1AF` (471), and
`1AD/1B2` (510) all match. The remaining differences are in `114` (6),
`128/129` (13), the shared `156` spell-init arm (7), and `1AC/1B1` (8).
All 27 affected exact units pass, including the reset, and the wide spell
initializer is unchanged.

See `.analysis/dispatch-child/slot-34-strict-cold.log`,
`slot-67-launch-eager-112-role.log`, and `slot-34-position-trades.log`.

## Share the planar axis update without losing the unflagged beam load

Pass the X and Y updates in `128/129` through an in-place axis helper. The
helper initially leaves `128`'s bytes unchanged but repairs the absolute X
add in `1AC/1B1`, so the complete 462-byte line packet matches after all
11 fields replay. The debugger relinks reproduce both 16,556-byte bodies;
only the eight operand bytes in `1AC` change on strict comparison.

Bind the old position to a promoted reference in that helper. Both axes
now load position first and add the existing float delta spills. This
first makes `1AD` six bytes longer: it reloads local X on both branches
instead of carrying one load across the elevation test. Passing the actor's
world field directly to the absolute beam sum restores the shared read,
without changing `1AC`. The entire 119-byte `128/129` arm now matches with
its four fields, and every normalized byte outside it agrees with the
26-difference control.

The maintained cold owner has **13 strict differences**, all 195 native
selector positions, and 770 reviewed fields. The remaining bytes are the
six post-factory register operands in `114` and seven instruction-address
operands in the shared `156` arm. A byte-identical debugger link shows that
C2 globally colors the `114` result first, then saved script, then file:
EAX, ECX, EDX instead of EDX, EAX, ECX. A longer or differently ordered
packet arm is not needed to investigate that choice. The vector reset and
wide spell initializer are unchanged. All 27 affected exact units passed:
the reset in the primary context and 26 units in the 22 remaining contexts.

Both accesses in `156` reach the same virtual instruction base before
register allocation. In the 221-byte candidate its local range and the
length result both get EAX, allowing `mov eax,[eax+0x1c]`. Moving the length
load before the caption address keeps that same base live across the load;
C2 gives the length EDX instead. The caption address then stays in EAX and
needs a register copy on the positive-length path. This explains why the
length-first arm grows to 222 bytes even though its C2 tuple order is closer
to native. The next useful source shape must separate the two base lifetimes,
not just reorder the length load and LEA.

Evidence in `.analysis/dispatch-child/`: `slot-13-strict-cold.log`,
`slot-26-line-world-x-trace.log`, `slot-13-first-publication-trace.log`,
and `slot-13-spell-name-colors.log` (byte-identical debugger relinks).

## Full extent and entry contract

The complete interval is412E30..416EDB; four CC bytes separate the next owner
at416EE0. Its parts are:

| Part | Bytes | Observation |
| --- | ---: | --- |
| Code interval |15,780 |15,776 reachable bytes plus four internal alignment bytes |
| Primary jump table |540 |135 distinct targets, including the common default return |
| Primary selector |195 |Signed opcodes100..1C2;154 handled values,41 default values |
| Table alignment |1 |Between selector and nested tables |
| Two nested jump tables |40 |Five DWORD cells each; each has four unique code targets |

Direct Ghidra's full4,001-instruction export agrees byte-for-byte with independent
PE decoding at every exported instruction. Linear decoding also accounts for the
one-byte alignment gap at415B5F and three-byte gap at41645D, giving4,003 instructions.
CFG traversal reaches every other instruction. All immediate branch destinations
and all145 jump-table cells resolve to decoded instruction starts in this owner.
The145 references that Ghidra reports as entering its code interior originate
exactly in these owned tables; there is no foreign interior reference.

The actor-manager virtual slot at494074 points to the11-byte412E20 adapter.
It adds103C to ECX and tail-transfers to412E30, agreeing with the existing physical
manager/state view. The dispatcher reads state.owner at1614, owner.current at4
and current.instruction at4, then dispatches the signed opcode. Ordinary paths
clear EAX at416BAE. Blocking153/154 paths explicitly set EAX=-1 and jump to416BB0,
bypassing that clear. Both reach the same single RET without stack arguments;
the -1 result pauses RunSecondaryScript's instruction advancement. The earlier
zero-only return description was incorrect. Ghidra's inferred
fastcall/void prototype is not the ABI evidence. Ordinary member declarations are
the maintained source representation; original class identity remains unknown.

The native prologue aligns the stack to eight bytes, allocates310, registers an
exception frame with handler48AA9E and installs security-cookie checks. These are
target observations. Source lifetimes, EH/funclet ownership, original TU partition
and linked acceptance remain open; no constructor or forced frame is invented.

## Interpreter and real-owner context

The native owner has465 direct call sites to64 targets, two indirect callbacks
and one RET. Its calls include the direct VM readers, the host-state adapters at
`0x417D80`/`0x417DD0`/`0x417DF0`/`0x417E30`, and `SecondaryFloatDestination`.
The current canonical context includes the complete host source plus the real
`SecondaryScript.cpp`, argument adapters, actor factory/lifetime/animation/update
and pair-access translation units under `/GL`. This restores the actual host-to-
factory-to-state-update-to-script-update-to-virtual-host cycle in the diagnostic
link; it does not establish the game's original TU partition or close the native
product.

The effect reset, emitter and polar TUs restore `149`'s EAX origin and ESI
record inputs. Linking the existing marker scanner with `/GL` lets VC9 drop
its unused ECX argument in `1B9`, while EDX still carries the marker. The
scanner's 113-byte body and both absolute fields agree independently; its
normal-COFF exact unit is unchanged. The combined context also restores the
registers in `14B` and `14C`. All four case windows agree across 279 bytes
after pairing their 16 calls, data fields and branches
(`.analysis/gpt-6.2-sol-dispatch/context27-cold-field-review.txt`).

The four removed bytes are offset by two bytes of decoder-loop alignment and
two bytes of end-of-code alignment. Staging the encoded pointer and byte-key
state before reading the length in `156/15C/165/166/167` then moves the length
spill after the key and step initialization, as in native. Comparing the
complete cold contributions before and after this source change finds 11
changed bytes, all in that setup, and no change to the 770 extracted fields
(`spell28-applied-delta.log`). The decoder window is still 220 bytes versus
221 native: it reads the length through EDI instead of reloading the saved
instruction, and the indexed byte load, alignment and counter-load order
still differ. A `memcpy` length read recovers the setup too but changes other
packet windows.

The effect reset is still 60 bytes versus 58 native: its drop call takes
kind in EAX and origin in ECX, while native retains the origin in EDI and
takes kind in ECX. Both pass the effect record on the stack to the emitter.

The first 510-byte match in size for the unflagged beam packet (`1AD/1B2`)
used one promoted local X input across the elevation test. VC9 kept X on
the x87 stack and removed the second six-byte load while preserving the
branch-local position copies and the relative Z overwrite. Pairing its
14 calls, five branches and threshold left
one misplaced X load (case `+0x36` instead of `+0x44`) and two differing Y
operand bytes. Named boolean staging materializes the predicate and adds
instructions; using the same X lifetime in the other packet arms changes
their extents. The selected source is local to the unflagged beam.

`1C0` now begins at native `+0x360f` and reaches its loop through the
five-byte alignment jump and LEA. Its entire 75-byte window agrees after
pairing four calls and four branches, including the alignment jump. No loop
source changed. The return moves to `+0x3da3`, allowing the primary table
at `+0x3da4` with no final padding. The cold delta accounts for every byte
outside the two changed windows, including the 776 table bytes and their
updated destinations. For the cold comparisons, see
`dispatch31-{packet-cold-reviewed.txt,cold-delta.log}` in
`.analysis/gpt-6.2-sol-dispatch/`.

The complete candidate has 305 `DIR32` and 465 `REL32` fields. A target
operand and table scan finds the same counts, but 126 candidate field offsets
have no same-type target operand, and 30 of the 145 local table cells point
to displaced destinations. A one-byte entry shift accounts for 110 of those
126 offsets; it starts after `190` and persists until the blocking and spell
arms recover the layout at `14D`. Focus on `190`'s stride-to-address lowering
before trying to declare that portion of the linkage manifest. See
`dispatch31-field-layout-cold.log` and `dispatch31-field-post-shift.txt`.

Ordered per-case comparison pairs the 465 direct calls to 64 targets without
splits or merges, and checks both indirect call encodings. An independent
ordered scan of the 160 absolute code operands finds 45 literals with matching
bits and width, 103 uses of existing bindings, four local targets and eight
uses needing manual binding. This avoids the false zero-vector addend mismatch
caused by pairing loads by destination register. See `dispatch31-call-roles.txt`
and `dispatch31-absolute-roles.txt`.

Direct Ghidra references identify the bases used by `1BC` and `1BD` at
`0x4A3D98` and `0x4A3DA0`. The PE words pair slot zero with null in both
and slot one with the arc-damage and arc-collision callbacks, respectively.
Linking the real damage table replaces `1BC`'s anchor without changing the
dispatcher's literal instructions, control edges or field roles. Its sampled
arc body is 348 bytes in this link; the wide compiler reverses the two Z-add
operands relative to the independently exact unit. Four affected exact units
passed in three contexts. See `dispatch32-cold-arc-{comparison,affected}.log`
and `dispatch32-arc-table-xrefs.txt`.

The second table is now bound to `SampleSecondaryHostArcCollision`, with
its actual `int __fastcall` return contract at `hook1638`. The updater
ignores that return, as the native caller does. The original PE table words
at 0x4A3D98 are null, 0x417EF0, null, 0x418050. The callback table, dispatcher
and updater each compile with pinned VC9 /GL. Both arc owners pass cold
strict comparison. The wide dispatcher cold link was terminated before completion. A separate
incremental link recompiles the dispatcher, updater, table and missing stage
seek object while reusing the interrupted build's other support objects.
The complete dispatcher remains 16,556 bytes with the same 2,540 masked
residual byte offsets. Both callback table fields resolve to their real
`SecondaryHostCallbacks.cpp` storage and the second slot of each table
resolves to the corresponding maintained sampler. A typed `Record(self,
index)` memset in `190` does produce the two-input LEA, but shifts its
registers and later cases: 16,572 bytes and 6,087 residual differences.
The original source spelling is retained. The incremental link is not a cold
receipt; the wide cold comparison and broader shared-header consumer replay
remain open. Logs: `.analysis/gpt-web-20261214r/dispatch-incremental.log`
and `dispatch-case190-typed-memset.log`.

Two targeted compiler hypotheses preceding this review are rejected. Replacing
the union-based integer pop wrapper with a typed int-pointer implementation leaves
the full Run result7,013/5,821, frame120 and both missing call sites unchanged.
Using memcpy bit transport instead gives7,381/6,120 and frame1B0, still with a
merged unary84 push and shared82/87 destination. Neither changes public source.
No broad behavior harness or runtime comparison was run.

## 2026-12-15: record reset and beam layout

In the layout candidate, opcode `164` uses a distinct manager reload for the
destination read. With that source form, `190` can clear the typed indexed
record while continuing to use the byte-relative base for the default stores. VC9 now multiplies in EAX
and forms the base with `LEA ESI,[EAX+EBX]`; the full 159-byte reset and the
adjacent `164`, `19B`, and `191` windows agree after pairing their fields and
branches. Typed clearing by itself copied the stride to ECX and expanded
`191`. TH10's typed slot reset suggested the spelling, but TH11's own offsets,
fields and default stores were checked against the original PE.

The new allocation initially expanded `19D/1B0` by six bytes because VC9
loaded local X separately in both projection arms. Reusing the beam position
helper keeps one X load across the comparison, restores the 554-byte case, and
retains `1C0`'s alignment and full 75-byte loop. Both beam cases still load X
earlier than native. The decoder's entry is restored, but its saved instruction
reload and inner load order still differ.

In a cold source snapshot using the committed `SecondaryScript.cpp`, the full
16,556-byte owner has 502 masked differences (previously 2,540). The selector
and both nested tables agree; the only displaced table destination is `154`,
one byte early after the blocking HUD test. The target and candidate each have
465 REL32 and 305 DIR32 fields, with 754 positions and types paired. Strict
comparison still rejects the incomplete manifest. The separate cold build with
the experimental float reader instead passes its index on the stack and uses
`RET 4`; that changes the dispatcher to 16,252 bytes. Keep the register-reader
context when testing dispatcher codegen.

Evidence in `.analysis/gpt-6.2-sol-boss190/`: `clean-cold-compare.log`,
`clean-cold-fields.log`, `clean-cold-strict.log`, `series-c.log`, `series-d.log`.

## 2026-12-15: slot call and complete dispatcher field replay

The source order `(manager, slot, frameLimit, script)` keeps the native
EAX slot, EDX manager, ECX script and stacked limit. It changes VC9's
scratch choices around `14E` and restores the previously displaced `154`
entry. The 30-byte slot setter remains exact, and the caller's full `14E`
window agrees. Named double data binds the 25 motion sentinel and angle
reads; it retains the native float-derived values.

The cold 16,556-byte dispatcher keeps all 195 selector destinations and
replays all 770 linked fields, leaving 462 byte differences (417 masked).
The 25 exact dispatcher consumers in 21 contexts and the three narrow
slot units passed scoped cold replay. See `slot-name-last-cold-oracle.json`,
`slot-name-last-cold-affected.log`, and `slot-name-last-cold-slot-contexts.log`
in `.analysis/gpt-6.2-sol-boss190/`.

## Motion source inside the large owner

The four `SecondaryActorInstruction*.inc` fragments and the
`probes/secondary-host-*-context.cpp` files named in this and the next few
sections no longer exist. Their cases now live in
`src/SecondaryActorInstructionCases.inc`.

`src/SecondaryActorInstructionMotion.inc` implements all28 values118..133,
covering16 physical primary targets and a4,517-byte union of entry intervals.
This fragment is included inside the complete state-member switch in
`src/SecondaryActorInstructions.cpp`; compiling it alone is only a diagnostic
probe, not a replacement for that complete owner.

The natural C++ retains local/offset position changes, vector and pair tweens,
mirrored/shortest-path angles, polar/elliptic centers and radii, bounded random
direction, tracked-actor position copying and the complete motion merge/reset.
It preserves argument-read order, mode7/8, flags snapshots across math calls,
mutable vector/pair control presets and the individual timer-duration stores.
Physical motion/tween/bounds offsets are asserted in the new helper header.

Key source details required instruction-level checks:

- Native12A/12B sets Cartesian velocity, recomposes and updates the actor, then
  falls into12C/12E. The subsequent selection rereads the captured instruction's
  opcode; both original12A/12B values therefore select the offset motion in that
  second operation. Both argument0/1 reads and the following six reads remain.
- Sentinel gates use ordered value>-999999. The FNSTSW/test/branch sequences
  reject unordered inputs. A decompiler expression using a <= fallback can be
  wrong for NaN; the source uses the reviewed ordered predicate. Mirrored-angle
  and shortest-path stages retain native float roundings and the double
  constants holding float approximations of pi, half-pi and two-pi.
- Random-direction bound branches4149EB/414A0E/414A93 include unordered inputs;
  they are negated ordered greater-than tests, not ordered <= tests. The player
  comparison and upper-Y reflection remain ordered. The inner shortest-path
  branch likewise uses greater-than/else rather than a <= substitution.

`probes/secondary-host-motion-context.cpp` is an earlier isolated compile-only
probe for this fragment. Its4,368-byte contribution and89-call trace comparison
remain useful historical evidence for the28 motion opcodes, including the
12A/12B fallthrough. It is not the current complete-member build or an exact
comparison lane. The maintained fragments now cover all154 handled values and
are compiled through the actual state member in the canonical owner context.

## Creation and animation source inside the same owner

`src/SecondaryActorInstructionAnimation.inc` adds all22 values100..115. Their22
primary entry intervals cover2,603 bytes; together with motion the maintained
fragments cover50 of154 handled values and38 of134 nondefault physical targets.
These are source-coverage observations, not complete-function mappings or exact
byte credit. Control/effect source below extends this coverage further.

The new physical packet is80 bytes: position, four integer fields, flags and a
48-byte parameter block. Its variable string payload uses wrapped(length+4)/4
with signed division, followed by late raw-value/reference readers. The original
instruction supplies the string/data pointers; those readers consult the current
VM reference mask. The source keeps world-X before the first reader, world-Y
after it, parameter copying after the integer readers, and the guarded109/10A/
10B/10C/10F entries falling into their unguarded counterparts.

Projected100 selects renderer camera0 before D3DXVec3Project and subtracts the
actual double224/16 biases. The camera starts at renderer+204; its view,
projection and viewport are represented within that single physical object,
not independent globals. The static argument audit verifies native addresses
4A5900/4C34D0/4C3510/4C3550 and the corresponding candidate object/addend roles.
The3D10E scene offsets also read the same camera storage after their readers.

Animation replacement retains release/clear/create/lookup order, repeated
argument reads and AnimationVmId value-object/hidden-result transport. In103,
argument1 is read for the gate, again for creation and again for the primary
slot's saved script. In106 it is captured before release and reused. Native
10D/112/114 passes the complete32-bit default script field; the decompiler's
short casts would introduce an unsupported narrowing. Only113's event argument
is narrowed to its observed16-bit payload.

The source also keeps primary hit dimensions from VM50*40 and4C*3C, bit2 clearing
through456650, default-script/direction/cache stores, direct/offset positioned
factories and111's two separate coordinate-mode reads. Its temporary ID is looked
up locally; no unobserved actor-ID publication or null guard is added. Angle
publication111/115 and spawn-parameter tails use the observed shared temporaries
and joins; there is no partial native host or default-success implementation.

Cold VC9 /GL compilation through `probes/secondary-host-animation-context.cpp`
produces a complete2,804-byte compile-only probe, including88 bytes of dispatch
data. Every opcode's normalized CFG call/index trace set agrees with the target,
including both coordinate-mode reads and all repeated reader calls. Instruction
dataflow, not physical predecessor guesses, resolves the shared angle index1/2.

Physical call placement is still non-exact: native89 sites versus candidate88.
ReadSecondaryHostIntegerValue is11/10, ClearMissingAnimationId6/5 and
ClearSecondaryHostAnimationFlag2 is2/3. All other per-target totals agree. The
initial straightforward fragment had94 sites with the same logical trace sets;
real shared packet/angle temporaries recover most of the native joins. These
remaining differences are retained for the complete owner/real callee context;
no padding, forced ABI or diagnostic slice is used to close them.

## Evidence and status

The reviewed owner includes sparse alignment, every table/selector, reachable
instruction, branch and call site. Compiler experiments above remain separate
from complete-owner acceptance.

## Control and effects inside the same owner

`src/SecondaryActorInstructionControl.inc` implements all53 values140..174,
covering49 primary targets/2,663 entry-interval bytes. Combined source covers
103/154 handled values and87/134 nondefault primary targets at this stage.
The records group completes opcode coverage; all four fragments are included in
the complete state-member source mapping described below.

The fragment retains extent/bounds stores, ten animation-ID updates, effect
parameter indexing and mirrored ID remapping, counter/HUD gauges, actor slots,
timer resets, screen effects, clearing, spell transitions and selection/difficulty
operations. State argument adapters417D80/417DD0 remain distinct boundaries from
direct VM readers;417D90/417DE0 resolve operand0 destinations through state.owner.
The physical selection object is at4A56E0 and the signed selector at4A5744;
these addresses alone do not establish their original names or game-level role.

Important target/compiler findings:

-153/154 may return -1 as described above. All other implemented control values
  return0. The caller's pause result must survive the adapter and common epilogue.
-14E reads2,1,0, writes the selected owner's life threshold, then conditionally
  calls417AD0 with that slot, instruction+20 and the saved frame limit. The helper
  writes frameLimit/lifeScript/frameScript.155 only publishes instruction+18 as
  the frame script.173 passes an integer group to the global actor clearer;
  Ghidra's inferred unused this pointer is not added to that contract.
-156/15C/165/166/167 share a decoder: signed length at instruction+1C, bytes+20,
  unsigned-byte key77/step7, then key+=step and step+=10 each iteration. There is
  no added terminator or length clamp. After argument0, the captured instruction's
  opcode is reread for wrapped difficulty offsets. Argument2 is still evaluated
  and discarded before argument1;40C650 receives name/id/value. Counter scaling
  and the shared14D frame reset follow. The enclosing stack-array capacity is
  unproved: the compile-only context accepts a workspace pointer rather than
  inventing a local capacity, allocation or native host ABI.
-15B snapshots the integer counter after the float reader and before the last
  integer reader; x87 FIDIV keeps that integer divisor.15A squares the reader's
  ST0 value without an added float rounding.15F uses double1024 and1/2048 and
  rounds its result before destination lookup.162 wraps the product and divides
  signed by2048 with truncation toward zero.170 rounds each selected integer to
  float before subtracting VM time. These stages have separate instruction checks.
-15D/15E and160/161 preserve the real shared low/middle reader tails, the signed
  thresholds512/600/200/-200/-400 and destination-before-reader order.163/164
  retain both five-cell difficulty tables, including3/4 sharing and the unsigned
  range guard. The direct164 float reader precedes the VM destination lookup.

Cold pinned VC9 /GL compilation of `probes/secondary-host-control-context.cpp`
produces3,248 bytes, including212 primary-table and40 nested-table bytes. It
preserves49 primary targets and100 physical direct call sites, with each callee's
count equal to the corresponding native control paths. All53 acyclic call/index
skeleton sets agree. Cycle reentry is omitted from these skeletons; ten-ID loop
counts/strides and decoder byte arithmetic are checked separately. Return sets
and24 targeted target/compiler details also pass static checks. This does not
prove every predicate, full semantic equivalence or complete-owner byte equality.
There is no runtime harness or added leaf implementation/exact credit.

## Records, parameter packets and the remaining cases

`src/SecondaryActorInstructionRecords.inc` implements all51 values190..1C2,
covering47 primary targets/5,830 entry-interval bytes. The previous handoff's
suggested134..13F/175..18F work range was incorrect: those values use the default
entry. Independent selector replay proves that the four fragments now contain
every154 handled value exactly once and all134 nondefault primary targets.
The entry intervals total15,613 bytes;129 prologue and38 epilogue bytes account
for the remainder of the15,780-byte native code interval. This is coverage
accounting for the full member source, not a separate cropped comparison lane.

The new physical views assert complete214-byte records, eighteen24-byte pattern
entries,1E4-byte basic packets and204-byte advanced packets. Record-copy19B uses
133 DWORDs, while the four inherited-pattern cases copy108 DWORDs. The advanced
reset helper410880 clears204 bytes and initializes its2C float to8. The source
preserves variable indices, short narrowing, callback tables, radius-clear
arguments, object lookup/virtual clear/relookup, target position updates and the
score snapshot across both score callees.1C0 rereads its object ID argument after
each virtual clear and zeroes the old object's6C ID before that reread.

Target details that must survive later codegen work:

- Record positions select local+offset only for ordered offset.z greater than
  double0.89999997615814209. Otherwise they use local+world, including unordered
  values. The offset case publishes Z=0; the native also computes a temporary Z
  sum before overwriting it.1B7 uses a different predicate: offset.x>=-990 including
  unordered values sets its Z marker to1. Its x87 parity branch is not an ordinary
  ordered >= comparison. Both predicates have separate instruction checks.
-19C/1AF and19D/1B0 normalize their angle through458ED0;1AC/1B1 and1AD/1B2 do not.
  Basic packets put the two record values at1DC/1E0. Advanced19D puts them at40/44,
  while1AD puts them at44/48. This real one-word shift is retained.1AD resolves its
  destination before rereading the captured instruction's opcode for1B2; the
  other inheritance gates use the entry opcode snapshot.19D's flag4 branch
  reads argument0 as an ID override instead of looking up a destination.
-195/1A6/1A7 and1A9/1AA preserve the actual shared pair-reader tails. Three-bin
  selection uses512/-512, while five-bin selection uses600/200/-200/-600; these
  are different from the earlier scalar selection's -400 boundary.1A8 retains
  double1024 and1/2048;1AB wraps two signed products and truncates division before
  narrowing.1B3/1B4 reread difficulty after publishing the first value.
-1AE snapshots both tracked coordinates as doubles, publishes each rounded float
  delta as a real argument, then computes the angle before destination lookup.
  The 1B8 source uses the existing StageScriptMesh(17,17,0) constructor, guarded
  allocation and the real destroy boundary; no fabricated constructor or EH path
  is added.

Cold /GL `probes/secondary-host-records-context.cpp` produces5,568 bytes, including
204 dispatch-table bytes. Both target and candidate have186 direct/2 indirect
physical call sites, equal per-callee counts and all51 acyclic call/index skeleton
sets.29 static record/copy/FP/arithmetic/EH checks pass. This isolated probe is
historical; the records fragment is now part of the complete state-member source.

Direct attested Ghidra review and independent PE decoding identify the host's
FuncInfo at49FE58: magic19930522, one unwind entry at49FE50 and no try blocks.
That entry transitions to-1 through48AA90, which deletes the saved allocation
using45FD49. Handler48AA9E checks cookies and passes49FE58 to484DAB. This establishes
the mesh new-expression's cleanup role; it does not establish original source
lifetimes, specialized EH ownership or exact acceptance.

## Earlier combined-switch diagnostics

The fragment/probe sizes above and in this section describe earlier frozen
contexts. Current source owns its decoder storage and is measured through the
real member entries below; do not treat old probe hashes as current receipts.

`probes/secondary-host-switch-context.cpp` compiles all four fragments together.
Its three diagnostic inputs are state, captured instruction and decoder workspace;
they are explicitly not the native host's ABI. The cold /GL contribution is15,776
bytes:15,000 code-interval bytes plus the same135-cell table,195 selectors, one
alignment byte and two five-cell tables. All195 handled/default selector groups,
all per-opcode acyclic call/index skeletons, projection argument roles and0/-1
return sets agree. Native464/candidate460 direct body calls and2/2 indirect calls
remain: raw integer-value reader11/10, actor creator3/2 and ID lookup6/4. The native
GS epilogue adds one more direct call to its complete465-call count.

The combined candidate has a2D4 local allocation and no native EH registration;
the target allocates310 and registers48AA9E. Decoder stack storage/capacity is
still unproved and remains an explicit workspace input. There is no invented
buffer size, padding or forced EH frame. The complete original host body and
specialized EH/cold byte acceptance remain open despite complete opcode coverage.

A second cold context includes the real StageMesh.cpp owner with /GL retained.
The switch becomes15,772 bytes and still has the same call/index skeleton sets;
EH registration is still absent. Its only constructor caller supplies17/17/0,
so LTCG specializes the constructor to213 bytes with constants and no stack
arguments. Native has six constructor call sites in five callers and a generic
389-byte constructor. This measured specialization is not evidence for a new
native constructor ABI. More real context is needed; do not encode those private
register choices in declarations or manufacture throwing helpers.

## Complete member source and recovered stack lifetimes

The following compiler-size and call-count snapshots are intermediate history.
Use the final canonical checkpoint at the end of this document for current values.

The manager's ordinary virtual ExecuteInstruction returns state.ExecuteInstruction.
The state member captures owner.current.instruction itself, then executes the full
154-value switch and the real0/-1 returns. Neither entry accepts a synthetic
instruction or workspace argument. A nonvirtual member declaration adds no state
storage or vtable slot. The two complete bodies now have source mappings; original
class names and TU ownership remain separate unknowns.

The decoder uses a case-local128-byte source array as an explicit capacity
hypothesis. The target has132 bytes between its observed decoder start and GS
cookie. Cold VC9 /GL generates that same distance for the128-byte array, without
added bounds, terminator, padding or a forced frame. This establishes a compatible
physical layout, not proof of the original array type or declared bound.

Initial ordinary-member compilation has a368 allocation because the shared
80-byte spawn packet still has function-wide source lifetime. The target reuses
its294 slot for spawning and decoded names. Giving the spawn cases their real
shared lexical scope naturally reduces the allocation to310 and reproduces:

- Packet base8C, shared spawn/name base294 and post-push GS cookie318.
- Eight-byte stack alignment, dual cookie setup and EH registration at320.
- Manager/state/instruction in ECX/EBX/ESI/EDI at the entry's observed stages.
- A one-state/no-try FuncInfo and an allocation-delete cleanup for the mesh new.
- The complete11-byte manager adapter, using the ordinary member call.

This corrects the earlier inference that missing throwing/factory context must
explain the absent EH in the synthetic switch probes. The ordinary member
enclosure with real local lifetimes restores EH under the existing /EHsc /GL
profile; no throwing helper, forced exception frame or compiler-profile change
is needed. It does not establish why every earlier probe lost EH.

The scoped member diagnostic is15,552 bytes, including the complete776-byte
dispatch-data tail. It preserves all195 selector groups, all acyclic call/index
skeletons, projection roles and0/-1 results. Native464/candidate459 body calls
remain: float reader107/106, raw-int-value reader11/10, actor creator3/2 and ID
lookup6/4; indirect sites are2/2. Both full bodies also have the GS check.
Whole-owner raw comparison remains nonzero; this is not a cropped exact lane.

Differences in that scoped context include opcode/cache register selection, the
decoder's spilled byte keys and length reload, FP scheduling/temporary stores,
call sharing and the EH cleanup's saved allocation offset: candidate EBP-310
versus native EBP-2F4. Entry-interval deltas are diagnostic attribution only;
The earlier 12D/12F 790-versus663-byte interval predates the final pointer
staging and real pair-access TU; it is superseded by the current comparison below.
Original array capacity and specialized EH ownership remain unproved.

The public owner context keeps the actual manager-to-state member call visible.
The canonical adapter family includes the real SecondaryScript.cpp /GL
implementation so the host and its VM readers can be reviewed together.

The first canonical family kept SecondaryScript.cpp as real /GL support.
The complete host becomes15,696 bytes/320 allocation, with packets9C, scratch2A4
and cookie328. The132-byte name-to-cookie distance remains. All195 selector
groups, call/index skeletons, projection roles and return sets still agree, but
body calls are native464/candidate460: float reader107/106, raw-int-value11/10,
actor creator3/2 and vector-timer reset2/1. ID lookup6/6 is recovered. The real
reader context also recovers the native CL decoder key and cached length, so the
earlier byte-key spills/length reload are not current gaps.

In that earlier context, optimized reader entries explained an ABI difference: the
candidate integer index is in EDI versus native stack; its float index is in EDX
versus native ECX. The static audit derives these from each complete PDB-bounded
callee, rather than changing declarations to encode private registers. That
cleanup used EBP-31C versus native EBP-2F4. The7077-byte RunSecondaryScript
support contribution still uses VM ESI/frame134, not native EDI/frame120; this is
context evidence, not primary-TU acceptance or proof of interpreter improvement.

Only the complete11-byte manager adapter is accepted as exact: cold canonical
build, public primary-TU PDB owner agreement, exhaustive sole REL32 replay to the
separately reviewed state dispatcher and zero full-byte differences. This adds11
exact bytes, not16,556; the host's EH/static ownership and full byte proof stay
open. Canonical unit: secondary-actor-instruction-adapter, with artifacts in
`build/match-linked/SecondaryActorInstructions/`.

The dispatcher and its adapter retain reviewed boundaries and indeterminate
origins. Adding the real state-member declaration changes SecondaryActorState.hpp;
recursive canonical contracts select61 existing exact units in22 compilation
families for cold replay; all61 pass4,197 bytes. Other source/tool/Oracle
implementations are unchanged.
The previous37-input freeze differs only at this header; current proof uses the
new129-input whole-owner source freeze and affected-unit results. No full cohort or broad
runtime suite is required for this declaration and owner work.

## Real argument bodies in the complete host context

The figures in this section are intermediate checkpoints, superseded by the
current full-context measurements at the end of this document.

At the argument-body checkpoint, the canonical family added SecondaryHostArguments.cpp as real /GL support,
without changing the public stdcall declarations or removing /GL. Direct Ghidra
and independent PE review cover all six complete adapters:417D80/16,417D90/61,
417DD0/14,417DE0/16,417DF0/49 and417E30/57. Their213 bytes/71 instructions have
no foreign interior references; tails and neighboring CC gaps are reviewed.
These are source dependencies of the large owner, not new exact acceptance units.

The supplied-value adapters test the current instruction mask but resolve the
supplied value, not a reread of the instruction payload. The float adapter stores
and reloads through its float32 parameter slot. Integer destination lookup treats
all negative references, including-1, as a virtual GlobalIntPointer request on the
current VM's owner; it does not pop. Float destination delegates with index0.

Native int-argument and both reference-pop paths overwrite their incoming
parameter slots. Natural C++ reuse of those parameters reproduces that storage;
integer argument underflow preserves the incoming index, reference underflow the
incoming sentinel. Float argument retains its separate union initialized to the
index bits. The reference-mask expression uses the variable shift directly:
pinned VC9/x86 emits the native hardware-masked CL shift without an extra AND31.
This is pinned x86 codegen evidence, not a portable shift-range guarantee.

With those dependencies and storage contracts, that complete host measured
15,840 bytes/frame310. Packet8C, shared spawn/name294, cookie318 and EH registration
320 recover in the canonical real-VM context. Integer argument index is now on
the stack and float argument/destination index in ECX, matching native. The
16-byte host integer adapter still swaps state/index ECX/EAX versus native
EAX/ECX. Cleanup remains EBP-310 versus native EBP-2F4. Raw int argument144/native146,
int reference98/100 and float argument179/175 still have instruction differences;
equal helper extents do not grant exact credit. Run support is7057/ESI/frame134,
not a public primary-TU acceptance unit or a closed7093-byte interpreter.

All195 selector groups, acyclic call/index skeletons, projection roles and0/-1
returns still agree. Physical body direct sites are464 native/456 candidate:
float argument107/106, integer argument83/82, supplied integer11/9, actor creator3/2,
object creator4/3 and missing-animation clear6/4. Both have two indirect sites and
one separate GS call. This audit does not prove loop counts, predicates or full
byte equality. Opcode/cache registers, FP/control scheduling and physical call
sharing remain work on the full owner. The original decoder capacity is unknown.

The complete11-byte manager adapter passed cold one-REL32 zero-difference
comparison. Recursive source contracts selected28 affected existing exact units
in five families; all1,038 bytes passed. Helpers and the large host gained no
exact credit.

Creation-context review also confirms4111C0 receives the script name: the saved
master pointer at4108FE is a local, while41090E reads the incoming script argument.
The default Ghidra creator body still reports545 code bytes; its already reviewed
public621-byte boundary includes3 alignment bytes,20 table bytes and53 selectors.
Use that complete ownership for all creation diagnostics and future acceptance.

## Complete creation source and six-vector staging

SecondaryActorCreation.cpp now implements the complete621-byte4108F0 factory,
using the already reviewed physical spawn argument layout. It retains2678-byte
allocation and ordinary manager construction, local position and payload copies,
difficulty byte, masked flags, lazy timer initialization with current/fraction2
and previous1, the full4230-byte state-update call, effect remapping, sparse
animation-script selection and both intrusive-list publication paths. The master
pointer is captured before allocation and reused after state update. The native
allocation-failure path is not given an invented guard. Full selector replay
checks all53 bytes and five table cells, including0/49,5/50,10/51 and15/52.

The canonical host family now also supplies the existing real actor lifetime,
animation and state-update implementations under /GL. This closes the observed
host -> creation -> state update -> script update/interpreter -> virtual host
call cycle inside the diagnostic link. The current cold factory is 613 bytes
versus 621 native, with the native EBX request, stacked script name and two
`RET 4` exits. The five jump cells and 53 selector bytes already have native
roles. The nonempty path reuses ESI for the next link and lacks the native
five-byte `MOV ESI,1`; other register and scheduling gaps remain
(`.analysis/gpt-6.2-sol-dispatch/factory25-tail-size-proof.txt`).

The native factory has four other call sites in three owners. The larger
`40D600` and `420390` owners have source in a separate mixed compiler context.
The `418460` [bullet callback](SECONDARY_HOST_BULLET_EFFECTS.md#actor-spawning-bullet-callback)
is now independently exact; linking it through its real table restores its EBX
factory request. The factory itself is still non-exact.

## Earlier host checkpoint (start of 2026-11-14)

Superseded by the sections below: the spawn, rank-select, record-speed,
record-position and pair-tween rewrites reduced the total interval error from
1,831 to 1,102 bytes. The current measurements are in
[RE_HANDOFF](RE_HANDOFF.md).


The `0x12D`/`0x12F` source now selects the motion record and three independent
pair-tween pointers before reading its six real arguments. It stages the three
initial/target pairs before reading duration and mode, then resets all three
pair timers. The source no longer derives all three tween addresses from one
shared `pairIndex`; that form let VC9 fold the native independent selections.

The canonical `/GL` support list now includes `src/SecondaryPairAccess.cpp`.
This matters for the native 52-byte `ResetSecondaryPairTimer` leaf at
`0x419520`: its pair pointer is passed in EAX, not on the stack. With the real
leaf definition visible to LTCG, all three `0x12D`/`0x12F` and both
`0x121`/`0x123` call sites use that no-push EAX form.
The timer leaf is independently strict-exact as part of the eight pair-access
leaves; see [pair math](SECONDARY_PAIR_MATH.md).

Cold build at this November checkpoint (historical `SecondaryActorInstructions` context):

| Measure | Native | Candidate |
| --- | ---: | ---: |
| Full owner extent / PDB contribution | 16,556 B | 16,048 B |
| Executable code before dispatch data | 15,780 B | 15,272 B |
| Stack allocation | `0x310` | `0x328` |
| Direct calls | 465 | 459 |
| Indirect callbacks | 2 | 2 |

The candidate PDB contribution includes the same776-byte dispatch-data tail;
its code interval is508 bytes shorter than native. All154 handled selector values
are present in the member source. The separate11-byte manager adapter remains
strict-exact; a fresh selected cold replay after adding pair-access support
passed its sole REL32 field with zero byte differences. The complete host is
not exact.

The largest entry-interval differences in that build were:

| Opcode group | Native | Candidate | Delta |
| --- | ---: | ---: | ---: |
| `0x105` | 82 B | 196 B | +114 B |
| `0x1A7` | 136 B | 216 B | +80 B |
| `0x1AA` | 118 B | 171 B | +53 B |
| `0x101` | 133 B | 185 B | +52 B |
| `0x15E`, `0x161` (each) | 121 B | 170 B | +49 B |
| `0x12D` / `0x12F` | 790 B | 812 B | +22 B |
| `0x100` | 392 B | 268 B | -124 B |
| `0x104` | 222 B | 100 B | -122 B |
| `0x191` | 244 B | 183 B | -61 B |
| `0x195` | 74 B | 15 B | -59 B |

The `0x12D`/`0x12F` interval is212/216 decoded instructions with13 calls;
`0x121`/`0x123` is127/138 instructions with9 calls. These interval sizes are
triage data, not semantic or exactness measures. Prioritize the large positive
deltas and compare full instruction/field behavior before changing source.
The code-size shrink in `0x100`/`0x104` also needs explanation rather than being
assumed to be an improvement.

At this checkpoint, the host differed in opcode/register preservation, x87
sentinel predicates, spawn/name scratch reuse, FP scheduling and pair-field
stores. The candidate frame was `0x328` versus native `0x310`. The separate
`RunSecondaryScript` build was 6,989/7,093 bytes, with the native `0x120` frame
but VM in ESI instead of EDI.

For the next pass, keep the complete member and real `/GL` support context. Do
not use the deleted scratch aggregates, invent an ABI, force volatile accesses,
add padding, or compare a cropped owner. Build/replay only the affected canonical
unit; the complete host still has no exact acceptance.

## 2026-11-14: spawn-case tails

The per-opcode "entry interval" deltas above are partly layout artifacts:
cases that share a tail by `goto` move the tail's bytes into whichever block
VC9 lays it after. Native 0x104 (222 bytes) holds the mirrored spawn tail and
0x105 (82 bytes) jumps into it; 0x100 (392) and 0x101 (133) each keep their own
tail. Writing the four spawn cases without `goto`, each with its complete tail,
gives 0x100/0x101/0x104/0x105 = 379/92/222/200 and the owner 16160 bytes (from
16048; native 16556), with 1016 masked-aligned instructions (from 977). A
backward `goto` from 0x105 into a label after 0x104 is laid out after 0x105
again (375/131/100/196, 1002 aligned) and was not kept. Still open: making
VC9 merge 0x105's tail into 0x104 while keeping 0x101's own.

Rank-selected value opcodes 0x15D/0x15E (float) and 0x160/0x161 (integer)
are plain if/else chains, not `goto`s into shared blocks. 0x15D is
`>= 512 -> arg2, >= -512 -> arg0, else arg0` (the two identical branches merge
and leave a dead `cmp eax,-512` in native); 0x15E is
`>= 600 -> 4, >= 200 -> 3, >= -200 -> 2, >= -400 -> 1, else 0`, and VC9
cross-jumps its arg2/arg0 blocks into 0x15D's. All four now match their native
intervals (70/121 bytes); the owner aligns 1041 instructions.

The record speed setters follow the same rule. 0x195 is the plain
`speed = Real(1); speed2 = Real(2)` block (72/74 bytes), and 0x1A6/0x1A7 are
plain rank chains (`>=512 -> 5, >=-512 -> 3, else 1` and
`>=600 -> 9, >=200 -> 7, >=-200 -> 5, >=-600 -> 3, else 1`) that VC9
tail-merges into 0x195's store (120/112, 144/136). Total interval error over
all opcodes fell from 1627 to 1381 bytes. The same rewrite of the count
setters 0x1A9/0x1AA fixed 0x1A9 (166/165) but VC9 did not cross-jump 0x1AA
into it (183/118), so the earlier `goto` form is kept there for now.

Record positions are assigned inside each branch (`StoreRecordPosition`):
native has two complete store sequences, one adding the record offset (then
zeroing z) and one adding the world position. Computing a value and storing
it once merged them. With per-branch stores the five users move toward native
(0x191 217/244, 0x1AD/0x1B2 493/510); total interval error 1271 bytes, owner
16340/16556.

Spawn arguments are indexed, not addressed through a pointer: native keeps the
instruction in EDI and reads `payload[words + k]` (`[edi+esi*4+10h]`) after
computing `words = (payload[0] + 4) / 4` once. Building a `values` pointer
moved the instruction to the stack and blocked VC9's cross-jump of 0x105 into
0x104. With `SpawnPayload(instruction)[words + k]` the spawn cases are
384/93/226/86 against native 392/133/222/82, total interval error 1163 bytes,
owner 16244 bytes, 1053 aligned instructions.

Tried and reverted: selecting the 0x119/0x11B motion and tween targets with
two separate `if` statements reproduces native's second opcode compare but
spills `opcode` to the stack for the whole function (total error 1342).

0x121/0x123 select three pointers (motion, angular pair tween, radial pair
tween) with three opcode tests in native. Writing three pointer ternaries
instead of one ternary plus a pair index brings both to 475/509 bytes (total
interval error 1102). VC9 still threads the three identical tests into one
branch here, while native keeps all three compares; the cause is open.


## 2026-12-09: shared record-speed paths

The `0x195`, `0x1a6` and `0x1a7` record-speed setters now use the existing
function-scope `record` and `secondIndex` locals to express the native shared
paths. `0x195` supplies the common `Real(1)`/second-index-2 path; `0x1a6`
selects `Real(5)`/6 or `Real(3)`/4 and reuses the `Real(1)` path for its low
branch; `0x1a7` selects `Real(9)`/10 or `Real(7)`/8 and branches back into the
`0x1a6` paths for lower ranges. All branches converge on one second-value
reader. This is ordinary C++ control flow using the real record pointer and
argument index, not an assembly shim or padding.

In the corrected 40-support-TU split-adapter diagnostic build, this changes
the `ReadSecondaryFloatArgument` call count from 110 to 107, matching native
107. The complete dispatcher has 3,973 instructions, 465 direct plus two
indirect calls, a `0x310` frame, and 15,608 code bytes plus the 776-byte dispatch
table (16,384 PDB contribution). Native code is 15,780 bytes, so this
diagnostic is still 172 bytes short and is not accepted as exact. An earlier
15,472-byte result is withdrawn: that intermediate source omitted case bodies
`0x196`, `0x1b3` and `0x1b4`. All 157 case labels are now present, with the
same multiset as the parent source. The canonical selected wide-context unit
was also rebuilt and remains non-exact (15,416 code bytes / 3,955 instructions /
460 direct plus two indirect calls); its current receipt and measurement are
under `build/match-linked/ExecuteSecondaryActorInstructionFrontier/` and
`.analysis/gpt-web-host-canonical-frontier-metrics-20261209.txt`.

The remaining diagnostic call deltas are `ReadSecondaryHostIntegerValue`
15 versus native 11 (the two spawn-tail joins) and
`ReadSecondaryIntArgument` 82 versus native 83. The candidate's `0x1b4` body
jumps backward into a shared third-reader block, so the interval-local count
of that case is not the whole global call count; the one-call global deficit
is not yet localized. Continue with the spawn-tail joins and the remaining
stack-home differences.


## 2026-12-09: spawn-tail layout experiments

The native spawn control flow has two distinct backward joins: `0x101` joins
only the final `0x100` reader/spawn tail (its own first two integer reads remain
separate), while `0x105` joins the `0x104` mirrored reader tail. Several natural
C++ variants have been built in the same 40-support-TU diagnostic context:

| Variant | Code bytes | Instructions | Direct calls | Notes |
| --- | ---: | ---: | ---: | --- |
| Explicit shared tails | 15,352 | 3,911 | 461 | Over-shares the normal spawn pair; two direct calls short |
| Split tail-value local | 15,432 | 3,937 | 459 | Keeps the arg3/4 reads distinct, but the shared arg5 tail is laid out after `0x101`; six direct calls short |
| Duplicate tail-value locals | 15,560 | 3,964 | 464 | One direct call short; the normal tail still lays out after `0x101` |
| Normal-tail stubs | 15,500 | 3,951 | 465 | Correct total call count, but the `0x101`/`0x105` callsite layout is still wrong |
| Record-speed-tail baseline | 15,608 | 3,973 | 465 | Best current combined source candidate; 172 bytes short of native code |

All rows retain the `0x310` frame and 776-byte dispatch-data tail. They are
source-only experiments, not accepted replay results. The 40-support diagnostic
has 180 unresolved link anchors; its call count must not be confused with the
canonical wide-context replay. The canonical replay remains 15,416 code bytes,
3,955 instructions and 460 direct calls, with a 16,192-byte owner contribution.

A pointer alias for the spawn payload, a branch-local x/y temporary, an offset
struct, and a nested-scope tail label did not improve the combined record-speed
candidate. The normal-tail-stub and duplicate-tail variants also demonstrate
why total call counts alone are insufficient: the candidate can execute the
same number of reads on each path while placing the shared block after the
later case, opposite to the native backward join. Continue seeking a natural
C++ block/scope arrangement that anchors the common tail before the later case;
do not keep any variant solely because it reduces code size.

## 2026-12-09: opcode lifetime, entry allocation and selected wide replay

The active source keeps the dispatch value as a `short signedOpcode` while
retaining the raw `unsigned short opcode` local for the three native tests in
`0x1af`, `0x1b0` and `0x1b1`. The 18 other case-selection expressions in the
`0x118` through `0x125` and `0x12a` through `0x12f` groups now reread
`instruction->opcode`. This is a source-level lifetime change, not a register
annotation: the native repeatedly reads the instruction field for these
independent selections instead of extending one local's live range.

A same-context wide build was made before and after this change using only
`execute-secondary-actor-instruction-frontier` (no full cohort replay):

| Measure | Parent source | Current source | Native |
| --- | ---: | ---: | ---: |
| PDB owner contribution | 16,172 B | 16,192 B | 16,556 B |
| Executable code | 15,396 B | 15,416 B | 15,780 B |
| Dispatch data | 776 B | 776 B | 776 B |
| Instructions | 3,955 | 3,958 | 4,003 |
| Direct calls | 464 | 464 | 465 |
| Indirect calls | 2 | 2 | 2 |
| Stack frame | `0x310` | `0x310` | `0x310` |

The new entry sequence is EBX=self, ESI=owner, EDI=instruction, EAX=
zero-extended opcode, and ECX=signed dispatch index. The raw opcode spill now
uses `ESP+0x18`, as in native. The instruction spill remains at `ESP+0x34`
instead of native `ESP+0x20`, and the native `ESP+0x1c` self home is absent.
The selected complete-owner replay rejects the current build because the PDB
contribution is still 364 bytes short. Matching the frame, table and call
counts is not proof of exactness.

A separate 40-support-TU diagnostic build isolates the manager adapter as a
normal COFF support object and gives the dispatcher 15,624 code bytes, 3,979
instructions, 469 direct plus two indirect calls, and the same `0x310` frame.
This is a controlled source experiment, not the canonical wide-context result
or an accepted replay.

The spawn tails remain the largest call-count issue in that diagnostic:
native has 11 `ReadSecondaryHostIntegerValue` calls and three
`CreateSecondaryHostActor` calls; the non-shared candidate has 15 and four.
The extra calls come from `0x101` and `0x105`, which should jump backward into
the tails owned by `0x100` and `0x104`. An explicit shared-label C++ probe
placed both tails after the later cases instead, losing four reader calls
and one actor-creation call. It is rejected. Next, find a natural source shape
that preserves the backward tail joins without disturbing the current opcode
lifetime improvement.

## 2026-12-09: combined spawn tails and selected wide-context replay

The active C++ source now expresses both native spawn argument tails explicitly.
`0x100`/`0x101` share `secondary_host_spawn_normal_tail`;
`0x104`/`0x105` share `secondary_host_spawn_mirrored_tail`. The later entries
compute their own position and first two values before joining the appropriate
tail. The `0x101` and `0x105` bodies use local `const SecondaryValue *payload`
aliases for their own fallback reads. The mirrored tail calls
`CreateSecondaryHostActor` using the current instruction's script pointer
expression (`self->owner->current->instruction + 0x14`) rather than the shared
`SpawnActor` expression; this keeps the third actor-creation call distinct.

The controlled 40-support-TU diagnostic and selected wide-context unit were
rebuilt from this combined source, without a full cohort replay:

| Measure | 40-support diagnostic | Selected wide context | Native |
| --- | ---: | ---: | ---: |
| PDB owner contribution | 16,224 B | 16,216 B | 16,556 B |
| Executable code | 15,448 B | 15,440 B | 15,780 B |
| Dispatch data | 776 B | 776 B | 776 B |
| Instructions | 3,937 | 3,959 | 4,003 |
| Direct calls | 459 | 461 | 465 |
| Indirect calls | 2 | 2 | 2 |
| Stack frame | `0x310` | `0x310` | `0x310` |

The diagnostic call audit restores all three `CreateSecondaryHostActor`
callsites (3 versus 3). The remaining argument-reader counts are each one short
in both contexts: `ReadSecondaryHostIntegerValue` 10 versus 11,
`ReadSecondaryFloatArgument` 106 versus 107, and
`ReadSecondaryIntArgument` 82 versus 83. The combined spawn source changes the
LTCG profile of the earlier record-speed tail: its isolated 107-float-reader
match no longer holds in the combined build.

The selected complete-owner comparator still rejects the 16,216-byte PDB
contribution: it is 340 bytes short of the native 16,556-byte owner. No exactness
is claimed. Continue with the three one-call reader deficits and the remaining
entry stack-home differences; keep `ExecuteSecondaryActorInstruction` as the
sole active function.

## 2026-11-27: native case layout of ExecuteSecondaryActorInstruction

VC9 lays switch case bodies out in lexical order, and the native order of
this 135-body switch (first label of each body, from the jump table) is far
from numeric: 0x109, 0x100, 0x10a, 0x101, 0x10f, 0x10e, 0x10b, 0x104, 0x10c,
0x105, 0x102, 0x130, 0x1ba, 0x174, 0x1c2, 0x103, ... The four old fragment
files listed the cases almost by number. They are now one
`SecondaryActorInstructionCases.inc` in native order, written by
`.analysis/claude-case-reorder.py`, which keeps every fall-through run
together. The spawn cases (0x109, 0x100, 0x10a, 0x101, 0x10f, 0x10e, 0x10b,
0x104, 0x10c, 0x105) are adjacent in native order, so they still share one
block scope holding the spawn packet and word count. With that scope the frame
is native 0x310 bytes; as function-scope locals the packet took a separate
0x50-byte slot (0x360).

In `execute-secondary-actor-instruction-frontier` (wide gameplay context,
push and game-state probes, the interpreter as primary TU) this moved the
owner from 1,332 to 2,712 aligned instructions and from 1,184 to 3,353 of
4,003 register-normalized (16,172 bytes against 15,780). All 135 bodies are now in native order
(`.analysis/claude-case-order.py` compares them). Remaining: register
assignment at entry (native keeps the instruction in EDI and spills self, the
instruction and the zero-extended opcode to 0x1C/0x20/0x18; ours keeps the
opcode in DI), argument-read scheduling, and about 45 callees that exist only as declarations
(`.analysis/claude-anchor-callees.py`).

## 2026-12-09 active source frontier: difficulty count calls

The sole active function remains `SecondaryActorStateView::ExecuteInstruction` (native entry `0x00412E30`). It is not exact; do not switch to another function until the full dispatcher is exact.

The current C++ reconstruction now preserves the native argument-reader ownership for the difficulty record setters:

- `0x1A6` reads its record index directly through `Integer(self, 0)`.
- `0x1A7` reads its record index through `ReadSecondaryHostInteger(self, 0)`.
- `0x1B4` reads the record index, then its first difficulty count, then obtains an unsigned-16-bit view of the adjacent count fields at record offset `0x1F8`, and finally reads/stores the second difficulty count. This preserves the native zero-extended 16-bit writes and the separate `ReadSecondaryIntArgument` call.

The supporting VM reader and actor-creation definitions are marked `__declspec(noinline)` in source so the LTCG probe retains the observed standalone call boundaries. The focused VC9/LTCG build succeeds with the dispatcher stack frame still `0x310`. The callsite comparison now reports `ReadSecondaryIntArgument` at 83/83. The dispatcher remains provisional: `ReadSecondaryFloatArgument` is 106/107 and `ReadSecondaryHostIntegerValue` is 10/11. The remaining differences are still inside this same function, including the spawn argument tail and the shared record-speed tail; they are not grounds to move focus.

## 2026-12-09: record-speed call-boundary experiments

The `0x1B3` second float read was temporarily staged through a `volatile`
local. In the selected wide-context build this restored the float-reader
count to 107/107, but expanded the dispatcher frame from `0x310` to `0x948`
and reduced executable code from 15,440 to 15,392 bytes. Replacing the local
with a pointer to a volatile field did not help: the frame remained `0x948`
and the float-reader count returned to 106/107. Both shapes are rejected;
keep the direct natural assignment in `0x1B3` until a non-volatile source
shape preserves the native call boundary.

The active selected-wide baseline remains 16,216 bytes of PDB contribution
(15,440 code + 776 dispatch data), 3,960 instructions, 464 calls and a
`0x310` frame. `ReadSecondaryIntArgument` is 83/83; the float reader is
106/107 and `ReadSecondaryHostIntegerValue` is 10/11. The complete dispatcher
is still 340 bytes short and is not exact.

## 2026-12-09: normal-spawn reader tail probes

The remaining `ReadSecondaryHostIntegerValue` deficit is the `0x100`/`0x101`
index-4 read: native has distinct calls at `0x412FFC` and `0x4130C9`, while the
selected wide candidate shares the equivalent call block. Changing `self` to
`this`, introducing `fallbackWords`, using a raw instruction-word alias,
loading through a volatile payload view, and storing through local/volatile
field aliases did not restore the missing call in the selected wide build.
These probes are rejected; retain the direct `arguments.value00c` assignment.

A normal COFF dispatcher object is 15,924 bytes and retains the
`SelectSecondaryHostCamera` and `D3DXVec3Project` calls, but still has only ten
`ReadSecondaryHostIntegerValue` call relocations. LTCG removes the unresolved
`SelectSecondaryHostCamera` anchor entirely. The native `0x00401EA0` call is a
real camera-selection/update routine; it remains a direct dependency to
resolve while keeping the dispatcher as the sole active target.

## 2026-12-09: restore the secondary projection-camera dependency

The native projected-spawn path calls `FUN_00401EA0` at `0x412F7C`. Its
62-byte body selects a camera slot at renderer+`0x204` with `0x118` stride,
stores the active camera at `+0x54C`, calls `ApplyPerspectiveCamera`, invokes
the device's `SetViewport` vtable entry, and stores the active index at
`+0x550`. The call uses the VC9/LTCG private ESI/EBX argument convention.

`SelectSecondaryHostCamera` is now a real C++ implementation in
`src/SecondaryActorCreation.cpp`; the renderer view exposes its device,
active-camera and active-index fields with offset assertions. This replaces
the unresolved zero-filled function anchor. The selected-wide dispatcher now
contains a call to the selector and a call to `D3DXVec3Project`; its PDB owner
is 16,232 bytes (15,456 code + 776 dispatch data), with 3,962 instructions,
464 calls and frame `0x310`. The owner is still 324 bytes short and is not
exact. `ReadSecondaryIntArgument` remains 83/83; the host integer and float
readers remain 10/11 and 106/107.

The current helper's selected-wide body is 52 bytes rather than the native
62: LTCG propagates the only observed call's constant camera index `0` and
specializes away the multiply/index store. `__declspec(noinline)` does not
prevent this specialization; a volatile parameter expands the helper to 71
bytes and a normal exported ABI, so that experiment is rejected. Keep the
natural non-exported C++ implementation and continue with the dispatcher as
the sole focus. `ApplyPerspectiveCamera` and `D3DXVec3Project` still resolve
through the selected unit's external anchors; their call relocations are not
claimed exact.

## 2026-12-09: speed-tail call ownership

The remaining float-reader deficit has been narrowed to the second read in
opcode `0x1B3`. Native has two distinct calls for that opcode (difficulty
indices 4 and 8); the selected-wide candidate emits only one. Its second
`0x1B3` read is folded into the shared speed-tail call used by `0x195`,
`0x1A6` and `0x1A7`. This is a call-boundary/codegen difference, not a missing
runtime speed assignment.

Moved the `0x195`/`0x1A6`/`0x1A7` speed-tail labels immediately after `0x195`,
matching the native backward joins and native case-body layout. The resulting
candidate has the two `0x195` reader calls in the expected owner region, while
the shared tail is still merged with the second `0x1B3` read. The owner remains
16,232 bytes (15,456 code + 776 dispatch table), 3,958 instructions, 464 calls,
frame `0x310`; the focused reader counts remain float 106/107, host integer
10/11 and direct integer 83/83. Volatile-value, volatile-field and
volatile-destination probes can restore float 107/107, but expand the frame to
`0x940`-`0x948`; these are rejected. Narrow `secondIndex` types and reordering
`0x1B3`'s ordinary C++ locals do not resolve the merged call. The active target
remains `SecondaryActorStateView::ExecuteInstruction` only.

## 2026-12-09: preserve both difficulty-speed reads

The `0x1B3` source now evaluates the first difficulty-selected speed, resolves
the record, evaluates the second selected speed into a separate local, and
then stores both fields. This natural C++ ordering prevents LTCG from folding
the second `0x1B3` read into the shared `0x195`/`0x1A6`/`0x1A7` speed tail.
It restores the selected-wide owner to 107 `ReadSecondaryFloatArgument`
calls while retaining frame `0x310`; the volatile-field version also restored
the call count but expanded the frame to `0x948` and was discarded.

The `record`, `secondIndex`, and `firstCount` temporaries are scoped to the
contiguous `0x195` through `0x1AA` case region rather than kept live across the
whole switch. Latest owner: PDB contribution 16,248 bytes (15,472 code + 776
dispatch table), 3,965 instructions, 465 calls, frame `0x310`; float readers
107/107, host integer readers 10/11, direct integer readers 83/83. The
remaining 1A6/1A7 code layout is not yet native: the candidate emits the four
first-speed calls in the 1A7 region where native places two in 1A6 and two in
1A7. Continue on this dispatcher; exact oracle replay still rejects the
contribution-size mismatch (target 16,556 bytes).

## 2026-12-09: native 1A6/1A7 speed branch ownership

The \`0x1A6\` and \`0x1A7\` cases now spell out their shared 5/3 speed writes as
ordinary C++ in both case bodies, with one shared speed2 tail. LTCG folds the
duplicate 5/3 paths into the earlier \`0x1A6\` region: \`0x1A6\` owns the 5 and 3
reader calls, and \`0x1A7\`'s lower-selection branches jump backward to those
blocks. This matches the native high-level control-flow layout rather than
placing all four first-speed calls in the \`0x1A7\` region.

Current selected-wide owner: PDB contribution 16,232 bytes (15,456 code + 776
dispatch table), 3,964 instructions, 465 direct calls, frame \`0x310\`. Float
reader calls are 107/107; host integer reader is 10/11; direct integer reader
is 83/83. The native contribution is 16,556 bytes / 15,780 code bytes and
contains 4,003 instructions and 467 direct calls. The candidate remains 324
bytes and 39 instructions short, with two direct calls still unaccounted for.
Do not switch functions; continue matching the remaining dispatcher body and
its source-level call boundaries.

## 2026-12-09: normal spawn tail call ownership

The 0x100 and 0x101 normal-spawn cases now duplicate the final argument
reads and spawn submission in natural C++ instead of using the forward shared
label. LTCG folds the duplicate into the earlier 0x100 region; the 0x101
path now joins the native earlier tail. This restores ReadSecondaryHostIntegerValue
to 11/11 without changing the 0x310 frame. The float and direct integer
readers remain 107/107 and 83/83.

Latest selected-wide owner: PDB contribution 16,248 bytes (15,472 code + 776
table), 3,967 instructions, 464 direct calls, frame 0x310. The native owner
has 16,556 bytes, 4,003 instructions and 465 direct calls. Remaining focused
mismatches include the mirrored 0x104/0x105 tail ownership, the 0x1A9/
0x1AA integer-read distribution, and one missing call in the 0x1AD/
0x1B2 combined case. Keep the current non-volatile normal-spawn implementation;
a duplicated mirrored-tail experiment raised the integer-reader count to 14
and was discarded.

## 2026-12-09: keep the advanced-packet creation call in 1AD/1B2

The 0x19D/0x1B0 and 0x1AD/0x1B2 cases have similar advanced-packet
creation tails. LTCG had merged their CreateSecondaryHostObject(&packet, 1)
calls into the earlier 0x19D/0x1B0 body, leaving the native 0x1AD/
0x1B2 owner without its own call site. In the latter case only, resolve
SecondaryHostIntegerDestination(self) after object creation and then store
the returned id. This is safe for the current helper: it reads only the
current instruction's reference metadata and VM stack destination; object
creation does not modify that VM instruction or stack. The changed ordering
keeps the two creation tails distinct without adding a helper or a dummy call.

Latest selected-wide owner: PDB contribution 16,268 bytes (15,492 code + 776
dispatch table), 3,972 instructions, 467 calls (465 direct, 2 indirect), frame
0x310. This restores the missing direct call and the 0x1AD/0x1B2 call
ownership. Reader totals remain float 107/107, host integer 11/11, direct
integer 83/83. Native remains 16,556 bytes (15,780 code + 776 table), 4,003
instructions, 467 calls. Remaining gap: 288 code bytes and 31 instructions.
The focused replay still rejects the complete contribution; continue only on
SecondaryActorStateView::ExecuteInstruction.

## 2026-12-09: mirrored spawn backward tail

Reordered the source case groups so 0x105 precedes 0x104 while preserving
the 0x10C/0x105 and 0x10B/0x104 fallthrough pairs. Both cases use the same
payload pointer form and share the mirrored argument tail in the later
0x104 body. LTCG now assigns the three integer reads, SpawnParameters and
CreateSecondaryHostActor call to 0x104; 0x105 contains only its memset and two
real reads and jumps forward to the common tail. This matches the native
0x104/0x105 ownership without duplicated calls.

Latest selected-wide owner: 16,280 bytes (15,504 code + 776 dispatch table),
3,976 instructions, 467 calls (465 direct, 2 indirect), frame 0x310. Reader
totals remain float 107/107, host integer 11/11 and direct integer 83/83.
The 0x104/0x105 per-case call distribution now matches. Native is 16,556 bytes,
4,003 instructions and 467 calls; remaining gap 276 code bytes and 27
instructions. Exact replay still rejects the incomplete contribution.

## 2026-12-09: native animation screen-position and angle tail

The 0x111 path now calls the existing RuntimeGameScreenPosition implementation,
which performs the native persistent screen-space conversion, rather than the
unimplemented OffsetSecondaryHostPosition anchor. Removed that stale declaration.
The 0x111 and 0x115 cases now spell out the same angle-publication tail as natural
C++ assignments instead of using a forward goto. LTCG places the shared
ReadSecondaryFloatArgument call in the 0x115 region, with 0x111 joining it,
matching native per-case call ownership. The 0x111/0x115 call distributions
now match the native handlers.

Latest selected-wide owner: 16,296 bytes (15,520 code + 776 table), 3,979
instructions, 467 calls (465 direct, 2 indirect), frame 0x310. Reader totals
remain 107/107 float, 11/11 host integer and 83/83 direct integer. The 0x111
and 0x115 per-case calls now match; remaining call-placement mismatch is
0x1A9/0x1AA. Native owner is 16,556 bytes (15,780 code + 776 table), 4,003
instructions; remaining gap 260 code bytes and 24 instructions.

## 2026-12-09: 1A9/1AA shared threshold placement

Kept both count cases in the same enclosing C++ switch scope, with source
order 1AA then 1A9. The 1AA final difficulty bands jump to the 1A9 -512
threshold test; the 1A9 low (arguments 1/2) and lower (3/4) tails are shared
with the three upper 1AA bands (9/10, 7/8, 5/6). Per-case call distribution
now matches native exactly: seven ReadSecondaryHostInteger calls in 1A9 and
four in 1AA. No duplicate reads or artificial call sites.

Selected-wide owner: 16,280 bytes (15,504 code + 776 dispatch table), 3,975
instructions, 467 calls (465 direct, 2 indirect), frame 0x310. Native:
16,556 bytes (15,780 code + 776 table), 4,003 instructions. Remaining gap:
276 code bytes and 28 instructions. Local blocks are 1AA 123 bytes/30
instructions versus native 118/27 (+5 bytes, +3 instructions), and 1A9
171/37 versus 165/35 (+6 bytes, +2 instructions). Candidate entry order is
1AA then 1A9; native entry order is 1A9 then 1AA. The selected exact-unit
replay still rejects the incomplete PDB contribution; keep focus on
ExecuteInstruction.

## 2026-12-11: difficulty integer read

A fresh selected wide-context cold build of cc74fed gives 16,540 bytes,
4,032 instructions and 467 calls. The native total is 16,556 bytes, 4,003
instructions and 467 calls. Reader totals (83 direct integer, 11 fallback
integer, 107 float) agree; old measurements used a different context.

In case 163, perform the corresponding integer read inside each difficulty
arm, then publish the result through the common destination. The pinned
compiler merges the calls into one shared call block preceded by immediate
pushes 1/2/3/4. The native 59-byte interval at 414F3A now has the same
instruction and operand sequence as the candidate after accounting for
linked addresses; the old candidate used four five-byte MOVs and a PUSH EAX
(72 bytes). The neighboring 164 float dispatch is unchanged. The full
candidate is 16,528 bytes, 4,030 instructions and 467 calls. Its strict
complete-owner comparison still rejects the extent; no partial case earns
exact credit. Private diagnostics:
`.analysis/gpt-web-host-baseline-20261211.txt` and
`.analysis/gpt-web-host-difficulty-read-20261211.txt`.

## 2026-12-11: real record emission and singleton identity

Case 191 writes the spawn-distance cutoff at bullet-manager +60, emits the
record and clears that cutoff. The older SceneClearPool view and BulletInf
are views of the same native global at 4A8D68, but their distinct names
were resolved as independent diagnostic anchors. Use the BulletInf
singleton in this case, and include the existing BulletEmission,
SecondaryPlayerControllerHelpers, SecondaryDamageSound and BulletSpawn
producers only in the selected dispatcher context. VC9 now passes the
record to the real emission function in ESI, rather than pushing it for a
diagnostic anchor. No callee source was changed.

The selected cold owner is 16,528 bytes (15,752 code plus 776 table), 4,029
instructions and 467 calls. All three reader totals remain native (83, 11,
107), as do the host integer and real wrapper totals. The strict extent
comparison remains non-exact. The deferred record-address trial gave
better local offset addressing but merged one of the 1B4 integer reader
sites; the explicit per-difficulty count-reader trials introduced extra
sites. Those variants were discarded. The remaining record-position
arithmetic and register scheduling are open.

## 2026-12-11: animation ID initialization and angle publication

Case 111 initializes the by-value animation ID with a conditional
expression. The two operand reads are sequenced explicitly because the
VM reader can pop a value. The old default construction and branch-local
assignments copied the factory result separately in each arm. VC9 now
keeps the distinct hidden-result slots and emits one shared dereference
and copy after the two calls, as at native 413699.

Spell out the angle assignment in 115 and 111 rather than transferring
control across their lexical scopes. VC9 now merges the expressions with
the single float-reader site physically in 115; both position-copy
branches of 111 perform the complete three-word copy and jump backward
to the earlier angle tail. The 115 interval is 66 bytes/15 instructions
(native 66/15); the 111 interval is 229 bytes/58 instructions (native
233 bytes). Linked addresses, stack slots, register allocation and the
factory private ABIs still differ. A memcpy copy variant produced
identical code and was not retained. The selected cold owner is
16,528 bytes, 4,025 instructions and 467 calls; native is 16,556,
4,003 and 467. Reader totals agree, including the physical 111/115
distribution; 1A9/1AA is still the remaining reader-placement mismatch.
The full owner fails the strict extent check. The explicit __thiscall
header trial reproduced the identical owner hash before these changes;
its redundant header spelling was not retained.

## 2026-12-11: count-band decision and shared publication

The prior three commits passed the 16 affected exact units across 14
contexts. The 1A9/1AA pair still had the wrong physical reader distribution
(5/6 instead of 7/4). Separate their local lifetimes from the speed cases;
snapshot the rank after reading the record index, compare the distinct
lower thresholds, and express the shared lower-band decision in C++.
The first count is retained as an integer until its 16-bit store.

In the selected cold build, all 467 calls and all per-case reader counts
are preserved, including 7/4 in 1A9/1AA. Their intervals change from
131/171 to 175/118 bytes (native 165/118). The shared second comparison
still materializes SETL/TEST; the entry order is reversed relative to
the original. The complete owner is 16,512 bytes and 4,022 instructions,
versus native 16,556 and 4,003. The strict comparison rejects the extent.
The better physical distribution, not the size alone, selects this
candidate. Diagnostic variants and full case windows are retained in
`.analysis/gpt-web-20261211-count/`. Keep the thresholds distinct;
do not duplicate reader calls or insert padding.

## 2026-12-11: existing polar member and sound argument staging

Case 1B5 calls 4197B0, the same ECX/two-stack-float polar member already
declared as SecondaryHostBulletPolarVector::SetPolar by the host
bullet-effects and circular-sampling owners. Use that identical member
declaration and a local two-float value. The former free-function
declaration passed an extra stack argument for the receiver. The
selected build now emits the native member-call shape (LEA ECX of the
local result and CALL without a receiver push). The separate FSINCOS
callee remains source-open; neither an assembly body nor a synthetic
exactness claim is introduced.

Case 150 directly expresses the sound call with the actor X position
argument. The pinned VC9 evaluates and pushes the position before the
VM integer reader, as at native 415A7F. The earlier explicit sound
local caused the float to be spilled and reloaded. Both intervals are
now 28 bytes, with the same instruction pattern apart from the existing
integer-reader register assignment and linked addresses.

The selected cold owner is 16,512 bytes, 4,021 instructions and 467
calls. All per-case reader multiplicities still agree. The complete
owner fails the strict extent check. The 191 deferred receiver probes
were not retained: even an equal-sized owner dropped a distinct 1B4
integer-read call. Motion 133 reference/pointer probes also failed to
recover the independent native flag masks. Private observations and
rejected variants: `.analysis/gpt-web-20261211-record/` and
`.analysis/gpt-web-20261211-motion/`.

## 2026-12-11: scene-offset arithmetic in 10E

The 10E branch's X and Y scene-offset additions consume the VM float
reader's x87 return directly. The two explicit float temporaries caused
the candidate to round to memory and reload before the additions, which
is not the native evaluation sequence. Use the reader expressions
directly in the coordinate assignments. Both FADDs now immediately follow
the corresponding reader call. The case interval is 234 bytes instead of
250 (native 233), with four fewer instructions in the whole owner.

Selected cold contribution: 16,496 bytes, 4,017 instructions, 467 calls.
All physical per-case reader multiplicities still agree. The remaining
spawn factory argument convention and stack locations are open. Do not
select by total byte length: this corrects native floating evaluation
while making the overall extent numerically shorter. The integer and
float rank-expression rewrites produced no substantive improvement and
were discarded. Diagnostic windows:
`.analysis/gpt-web-20261211-spawn-rank/`.

## 2026-12-11: mirrored spawn script provenance

Native 104/105 passes the script name at entry instruction +0x14, using
the instruction pointer saved in its frame before argument decoding.
The old candidate reread the live VM's current instruction at the
creation call. Preserve the original instruction's provenance instead:
derive the script name from the payload shared by the mirrored cases,
one four-byte word after the payload header. This removes the extra
current-owner/current-VM/current-instruction lookup while retaining the
three physical actor creation calls.

A cold selected build gives a 16,508-byte owner, 4,022 instructions,
467 calls, all per-case reader multiplicities and three actor creation
sites. The 104 interval is 235 bytes (native 222); the 105 branch still
joins its tail. The additional saved payload pointer and the factory's
private ABI prevent an exact match. The direct entry-instruction and
mirrored-instruction-base alternatives were rejected because the compiler
merged two distinct factory call sites. The extra emitter-reset caller
did not change the factory hidden-result ABI and was discarded. The
saved payload version is retained for correct data provenance, not
because a total byte-count delta establishes exactness. Private trial
windows: `.analysis/gpt-web-20261211-spawn-origin/`.

## 2026-12-11: native packet reset, vector copy, and destination lifetime

The native advanced-object branches call 410880 before filling the
0x204-byte request. Bind that call to the existing exact
ResetSecondaryHostEffectSnapshot, preserving its default speed write
at +0x2C. For 19F bind 4108A0 to the existing CopySecondaryHostVector:
the destination is the object view at +0x44C and the source is the
three-float temporary. Both now use the observed private register
conventions in the selected linked context. The spell-animation release
also resolves to its existing source body. Include the real Laser.cpp
factory and its existing support producers rather than the prior
address-only factory anchor. A duplicate AdvanceStageTimer owner was
detected and removed from this context, not from its source.

1AD/1B2 resolves the VM integer destination immediately after the packet
reset, as at 41624F; the previous late destination lookup was a
layout workaround. Preserve the original read and result-publication
order. With the correct lifetime VC9 merges two factory tails, losing
one physical call site: three versus four. This remains an explicit
layout defect, not grounds to change the semantic ordering again.
The complete selected cold owner is 16,392 bytes and 4,013 instructions,
466 calls, with all per-case reader multiplicities preserved. The
strict comparator rejects its extent. No exact credit is claimed.
Evidence: `.analysis/gpt-web-20261211-packet-bindings/laser-diagnostic.txt`.

## 2026-12-11: real control and progress owners

Replace the declaration-only host aliases by the existing implementations
identified at 438440, 4489E0, 41D2A0, 40B3A0, 412880, 40CD60, 419790,
and 404F20. These are the native popup, screen effect, dialogue start,
scene boundary effects, dialogue actor cleanup, spell finish, game-state
progress setter and stage-script seek. The 151 argument list now
generates the native right-to-left reader/push sequence under VC9.
The real clear-object and dialogue helpers are linked in the selected
dispatcher unit; their source implementations are unchanged.

The extra existing ItemUpdate and menu-partner calls prevent screen
effect and popup constant specialization. SecondaryPlayerController
provides the actual mixed clearing calls; the resulting dispatcher
retains all four native radius-clear pairs. Without it, LTCG merges
one pair. All per-case reader multiplicities still agree. The selected
cold owner is 16,372 bytes, 4,002 instructions and 466 calls. One
advanced-packet factory site remains merged. The entry uses a stack
receiver instead of native ECX, and its frame is 0x2F8 rather than
0x310. Excluding the added real callers one at a time did not restore
ECX. Neither the body size nor the instruction count constitutes exact
credit. The full-owner comparator rejects the extent. Observations:
`.analysis/gpt-web-20261211-control-bindings/callers-diagnostic.txt`;
cached link and packet-tail trials are in the corresponding private
analysis directories.

The focused consumer replay caught the screen-effect factory shrinking
from 80 to 72 bytes: VC9 specialized the mode and priority from the newly
bound dispatcher call. Adding the existing menu-partner caller to both
units sharing the ScreenEffectInitialization context restores the full
native argument interface. Both strict comparisons passed in one cold
context (57 seconds), and the two fallback-reader comparisons passed
separately. No comparison fields or callee bodies were changed.

## 2026-12-11: preserve the state member entry ABI

The expanded real-callee context had specialized the state member to a
stack receiver and RET4; the actual manager adapter at 412E20 requires an
ECX state receiver and a direct tail jump. A split-source diagnostic found
that the existing adapter compiled as normal COFF preserves the state
member's ordinary thiscall boundary. Compiling the split adapter with /GL,
or adding the existing manager probe as normal COFF without splitting it,
does not recover that boundary.

Move the unchanged manager method to SecondaryActorManagerAdapter.cpp;
keep both source owners in all dependent unit configurations, and use a
normal-COFF adapter only in the selected dispatcher context. The dispatcher
itself remains /GL. The selected cold result is 16,368 bytes, 4,003
instructions, 466 calls and frame 0x2F8. Its receiver is now ECX and its
adapter is an 11-byte tail jump. All per-case argument-reader multiplicities
remain native. The adapter's original TU partition is unknown and its
separate frontier is not promoted. Four affected screen-effect and
fallback-reader exact units passed (127 seconds). Full dispatcher extent
still differs. Diagnostic links: .analysis/gpt-web-20261211-receiver/.

## 2026-12-11: record position and typed count fields

In the restored thiscall context, the deferred record-address variant of
191 produces the native state-plus-record-stride addressing and computes
the emitter receiver after the position copies. Its interval is now 235
bytes instead of 214 (native 244). The operand scheduling still differs.
Combining this with independent typed count0/count1 assignments in 1B4
preserves the three native integer reader sites and removes the raw
unsigned-short pointer into the record. An isolated deferred-address
variant still merged one reader; explicit read-arm variants duplicated
reader sites. Preserve the combined source.

Selected cold owner: 16,400 bytes, 4,006 instructions, 466 calls; ECX
receiver and frame 0x2F8. All per-case reader multiplicities remain native.
Full extent fails strict comparison. Diagnostic evidence:
.analysis/gpt-web-20261211-receiver/record/selected-cold.txt.

## 2026-12-11: real spell-name consumer

The decoded spell name in 156/15C/165/166/167 is passed to the existing
InitializeSecondarySpellStage owner, not a declaration-only address
anchor. Add SecondarySpellStageInitialization.cpp and
StageAnimationVmBind.cpp to the selected dispatcher context. Including
AnimationVm.cpp duplicated the 111 float-reader site and was not
retained. The selected owner remains 16,400 bytes, 4,006 instructions,
466 calls, with all native argument-reader multiplicities, ECX receiver
and frame 0x2F8. The initializer's native EAX name argument remains a
private ABI mismatch. Decoder byte-key/loop trials did not recover
native local allocation; retain the existing byte-width algorithm.
Evidence: .analysis/gpt-web-20261211-spell-decoder/.

## 2026-12-11: difficulty speed publication order

The native 1B3 branch stores its first speed before loading difficulty
and reading the second speed. The prior source read both values before
either store. Restore the observed sequencing, with the record's typed
speed fields accessed independently. The early-store/retained-pointer
variant lost a reader site elsewhere, whereas the independent record
accesses preserve all per-case reader multiplicities. The selected cold
owner is 16,384 bytes, 4,000 instructions and 466 calls. The 1B3 interval
is 135 bytes versus native 160; the native temporary float spills and
difficulty-branch register sequence remain open. Evidence:
.analysis/gpt-web-20261211-speed-store/cold.txt.

## 2026-12-11: sequential difficulty-speed publication

Native 1B3 publishes the first speed before reading the second difficulty
operand. Restore that ordering with two typed record accesses and two
reader results. Holding a record pointer across both operations can merge
a reader in the neighboring 1B4; the retained form preserves every native
per-case reader count. The cold owner is 16,384 bytes, 4,000 instructions
and 466 calls. The compiler still folds the intermediate float store/load
and uses a different difficulty-index sequence. The complete owner is
non-exact. The interrupted build was recovered by checking every source
hash in the completed linked receipt. Evidence:
.analysis/gpt-web-20261211-speed-store/selected.txt.

## 2026-12-11: real basic laser request type

Use the existing LaserLineParams in 19C/1AF and 1AC/1B1. Its constructor
clears the complete 0x1E4-byte request; the command copy covers the same
0x1B0 bytes as the previous pattern view, and the named sprite, speed and
sound fields map to the observed offsets. No additional constructor or
factory call was introduced. The selected cold build retains 16,384
bytes, 4,000 instructions, 466 calls and native per-case reader counts.
The basic branch intervals are unchanged; this is type/ownership
recovery, not an exact byte match. Evidence:
.analysis/gpt-web-20261211-laser-types/basic-resume.txt.

## 2026-12-11: real slot setup in the 14E call context

The 14E branch invokes the slot setter at 417AD0 only after storing the
life threshold and checking it is nonnegative. The callee updates
frameLimit, lifeScript and frameScript on that same slot; both script
pointers receive the instruction's name. Implement this dependency in
SecondaryActorSlotSetup.cpp and include it only in the selected
dispatcher context. The real call now uses EAX for the slot and ECX for
the script; the manager still uses a stack argument rather than EDX.
The selected cold dispatcher is 16,384 bytes, 3,999 instructions and
466 calls, with all per-case argument reader multiplicities intact.
The helper remains unclassified and is not a separate exact target.

A direct LaserInfiniteParams constructor trial in the advanced cases
lost both original calls to the already reconstructed packet reset.
Keep the existing out-of-line reset binding while resolving the
factory-tail and stack lifetime differences.
Evidence: .analysis/gpt-web-20261211-slot-call/case.txt and
.analysis/gpt-web-20261211-infinite-type/typed.txt.

## 2026-12-11: slot setup dependency in 14E

The incoming slot-setup source writes frameLimit and both script fields
of the selected manager slot, as observed at 417AD0. Include that real
implementation in the dispatcher context; the declaration-only target
is no longer an address anchor. The caller now carries the slot and
script in registers, but the manager remains a stack argument instead
of native EDX. No independent exact claim is made for the helper.
Selected cold dispatcher: 16,384 bytes, 3,999 instructions, 466 calls;
all argument-reader multiplicities agree. The direct infinite-parameter
type trial inlined its constructor and lost the two native 410880 calls;
retain the existing reset boundary. The original constant at 497FDC is
8.0f, agreeing with the typed constructor. Evidence:
.analysis/gpt-web-20261211-slot-call/case.txt and
.analysis/gpt-web-20261211-laser-types/advanced.txt.

## 2026-12-11: mesh cleanup call in 1B8

Hash-attested Ghidra decompilation and the independent complete 21-byte
PE body at 4029A0 confirm ReleaseVmBindingBlock followed by operator
delete. Implement the existing DestroySecondaryHostMesh declaration
with these two operations on the known six-word mesh view. Link it and
the existing VM binding release owner in the selected dispatcher unit.
The 1B8 caller now loads the mesh into EAX, tests it and calls without
a receiver push, matching native. The helper's full body is not
independently claimed exact. Selected cold dispatcher remains 16,384
bytes, now 3,998 instructions, 466 calls; all native per-case reader
counts agree. The advanced packet tail is still merged. Private
evidence: .analysis/gpt-web-20261211-mesh-cleanup/diagnostic.txt and
.analysis/gpt-web-20261211-mesh-cleanup-decompile.txt.

## 2026-12-11: shared controller gauge

The dispatcher's rank thresholds and interpolations read native 4A5744,
the same signed global used by the player controller and item gauge.
Existing exact-unit field bindings independently identify
g_SecondaryControllerGauge at this address. Use that existing identity
instead of g_SecondaryHostSelectionValue so game-side writes and script
reads refer to the same storage. The selected cold context has a single
gauge symbol, preserves all physical argument-reader counts, and retains
16,384 bytes / 3,998 instructions / 466 calls. The two interpolation
expressions still share a loaded rank in the candidate while native
loads it twice. No complete-byte claim. Six natural packet-tail
lifetime variants were also rejected because none restored the fourth
creation site. Evidence: .analysis/gpt-web-20261211-gauge/diagnostic.txt.

## 2026-12-11: direct typed record publication

Use independent typed record-field assignments in 199, 1A8 and 1AB.
The 199 pattern setter's eight reader calls retain their original
order; VC9 now uses the state-relative base and the original
0x3AC/0x3A0/0x3A4/0x398/0x39C offsets rather than pre-adding the
pattern's full offset to its pointer. The separately calculated
value4 address is still emitted. The 199 interval is 181 bytes and
44 instructions, matching native in extent/count; private integer
reader ABI, stack homes and linked operands still differ. Direct
interpolation writes similarly recover the 0x38C/0x390 and 0x56C/0x56E
addressing. Do not retain memcpy variants: they add intermediate
float stores absent from the original and still coalesce rank reads.

Selected cold owner: 16,400 bytes, 3,999 instructions, 466 calls,
all per-case reader multiplicities intact. Complete strict comparison
still rejects the extent. Diagnostics:
.analysis/gpt-web-20261211-pattern-publication/selected.txt.

## 2026-12-11: shared projection storage

At 412F6A the projection selector receives the MainRuntime root 4C3280.
The subsequent projection call uses its first camera's matrix/viewport
members and the shared sixteen-float matrix at 4A5900. The scene-relative
10E coordinates read the same runtime camera's leading vector at
4C3484/4C3488. Reuse g_MainRuntime and g_AudioAdjacentScratchMatrix;
the latter is independently bound by the existing matrix-writing exact
unit. The projection view is still partial and SelectSecondaryHostCamera
remains distinct from the non-perspective selector. The two duplicate
global identities disappear from the selected link. Complete owner:
16,400 bytes, 3,999 instructions, 466 calls; all per-case reader counts
agree. Native private call conventions remain open. Evidence:
.analysis/gpt-web-20261211-projection-globals/diagnostic.txt.

## 2026-12-11: shared motion and animation vector

Native 133 and 119/11B read the mutable three-float preset at 4C326C;
the 4198C0 vector reset helper reads the same three words. The animation
executor's ZeroControls has independently reviewed references to that
storage. Use the existing g_AnimationExecutionZero symbol in both the
dispatcher and its reset dependency, rather than inventing a second
mutable vector. The selected link has one preset identity and retains
16,400 bytes, 3,999 instructions, 466 calls and every native per-case
reader multiplicity. The reset flags and stack homes still differ.
Including both existing laser Initialize owners in the selected context
did not change the factory's stack request ABI or recover its merged
tail; that context trial was discarded. Evidence:
.analysis/gpt-web-20261211-shared-vector/diagnostic.txt.

## 2026-12-11: difficulty-speed reader result lifetime

The previous 1B3 argument-index expression preserved publication order
but eliminated both native float round trips. Express the per-difficulty
reader result as an ordinary float local, with a fresh current VM in
each of the two read groups. VC9 retains one physical float reader per
group and emits the original FSTP/FLD/FSTP publication sequence with
state-relative record addressing. This restores a concrete instruction
sequence, not merely a larger contribution. The 170-byte branch remains
10 bytes longer than native because VM fetch and difficulty selection
are scheduled differently. The complete cold owner is 16,496 bytes,
4,002 instructions, 466 calls and frame 0x300; every physical argument
reader count agrees. No exact credit. The analogous explicit integer
reader branches in 1B4 duplicated sites and were not selected.
Private evidence: .analysis/gpt-web-20261211-speed-refine/selected.txt.

## 2026-12-11: grouped actor cleanup call

The dispatcher 173 reads the group operand and calls 412900. Its complete
135-byte native body is the adjacent dialogue-actor list cleanup pattern
with the additional comparison at manager+1158 (state+11C). Bind the
existing declaration to the real ordinary C++ implementation in
SecondaryDialogueActorCleanup.cpp. Preserve the next node before the
animation creation call, the A0/C0400 masks with 100 override, the group
comparison, the optional positioned animation and the 200000 flag. The
captured master's timer advances once after the traversal.

The selected context emits a real 136-byte body for the dependency with
matching field operations and RET4. The dispatcher itself retains
16,496 bytes, 4,002 instructions, 466 calls and all native reader
multiplicities. Neither owner is exact. The complete dispatcher extent
check still rejects the contribution. Evidence:
.analysis/gpt-web-20261211-group-cleanup/diagnostic.txt.

## 2026-12-11: typed state record storage

The dispatcher record view at state+374 is eight 0x214-byte entries,
followed by eight local and eight offset vectors (1414 and 1474).
Replace the byte-only record member with the already recovered physical
parameter type, retaining the wrapper constructor's full zeroing and
value208=-1. Keep both coordinate arrays as named CameraVector members
with offset assertions. Record/RecordLocal/RecordOffset now return
ordinary member addresses, not type-punned byte arrays. The selected
cold dispatcher has the same complete contribution hash as before,
16,496 bytes/4,002 instructions/466 calls. This is a physical source
layout recovery, not a new byte-match credit. The state-constructor and
both fallback-reader exact units passed their three-context replay;
other header consumers remain to be replayed. Evidence:
.analysis/gpt-web-20261211-record-storage/.

## 2026-12-11: manager-scoped difficulty operand selection

The 1B4 integer reader needs the four stack-argument pushes to join before
loading the current VM and calling the reader. Selecting a difficulty
index first generates a register index and omits the native MOVZX
truncation. Explicitly select the reader result using the captured current
manager in each of the two groups. VC9 now generates the eight immediate
push arms, three integer reader sites and both MOVZX instructions.
The corresponding manager-scoped 1B3 conditional result restores the
native LEA-based difficulty selections and both FSTP/FLD/FSTP sequences.

The selected cold intervals are 160 bytes/45 instructions for 1B3 and
139 bytes/45 instructions for 1B4, exactly their native lengths and
instruction counts. Earlier variants cached the VM itself, duplicated
integer reader sites, or selected a register index; these were rejected.
The current manager loads are still earlier than native, and stack homes
differ. Selected owner 16,480 bytes, 4,004 instructions, 466 calls,
frame 0x300; every native per-case reader multiplicity agrees. Whole
contribution strict comparison rejects its extent; no exact credit.
Evidence: .analysis/gpt-web-20261211-manager-selection/selected.txt.

## 2026-12-11: animation replacement result objects

Native 10D and 112 release the selected ID, clear its slot, and consume
the emitter creator's hidden-result pointer in EAX. Assign the returned
AnimationVmId object directly to a typed view of the original slot.
Keeping a named scalar ID result instead had caused VC9 to load the
result from a local stack slot. Direct scalar assignment merged two
distinct creator/lookup sites; typed object assignment retains both.
The selected cold result emits the native return-pointer dereference
and release argument staging in both cases. The private result register,
slot receiver register, and remaining scheduling still differ.

The selected owner is 16,512 bytes, 4,003 instructions, 466 calls,
135 entries, and frame 0x308. All per-case reader multiplicities agree.
Full strict comparison still rejects the contribution extent. No exact
credit. Evidence: .analysis/gpt-web-20261211-animation-id-result/selected.txt.

## 2026-12-11: consistent animation ID object lifetimes

The 103 and 106 replacements also consume their creator's returned
AnimationVmId through the hidden result pointer. Use the same direct
typed assignment as 10D/112 rather than copying a separately named
scalar result. The selected combined source preserves all four
distinct replacement creation and lookup sites, including the native
return-pointer dereference in each. The four replacement result slots
now have distinct stack lifetimes. The compiler allocates the native
0x310-byte frame (previous 0x308), with 16,512 owner bytes, 4,003
instructions, 466 calls, all per-case reader counts and ECX entry.
Native field and private register scheduling are still different.
The isolated file-first 112 variant merged two call sites and was
rejected. This is actual result-object recovery, not padding or an
extent-only match. Strict comparison still rejects the full extent.
Evidence: .analysis/gpt-web-20261211-animation-id-others/selected.txt.

## 2026-12-11: actual advanced request storage

Unify the dispatcher 19D/1B0 and 1AD/1B2 advanced packet with the
complete SecondaryHostEffectSnapshot storage used by the native
410880 reset function. The old code passed a different struct to the
reset function via reinterpret_cast and declared another unused reset
anchor. The actual type now contains the recovered 0x204-byte packet
fields, including the default float at 0x2C, and retains the existing
exact reset's name, signature and implementation. All original offset
assertions remain. The selected cold owner is 16,512 bytes, 4,003
instructions, 466 calls, with frame 0x310 and all native reader
multiplicities. The reset and copy-vector exact units passed the shared
128-second cold replay. No byte-match claim for the dispatcher.
Evidence: .analysis/gpt-web-20261211-advanced-storage/.

## 2026-12-11: distinct motion-mode field resets

Native 133 clears the low two motion flags in separate passes: the
polar mode on the offset and local records, then the elliptical mode
on both records. The raw mask expressions in the candidate had been
combined to a single ~3 mask and two stores. Use the known individual
mode fields of the same 32-bit word, retaining its raw view for the
other motion users. The actual union and field references reproduce
the two distinct masks and four writes without volatile, additional
calls or synthetic barriers. The offset reference participates in the
original position sum, reset and mode accesses. The existing 0x34
motion record size and the mode word offset 0x30 remain asserted.
The chosen case interval is 197 bytes/42 instructions (native 201);
the x87 input order and EAX/ESI allocation remain different. The
selected owner is 16,512 bytes, 4,006 instructions, 466 calls, with
native frame 0x310 and all per-case reader multiplicities. Six affected
exact units passed: constructor, tracking, reference status, motion
advance and both fallback readers. Earlier direct-index count-band
variants failed to improve the physical call ownership and were
discarded. Full owner still fails the strict extent comparison.
Evidence: .analysis/gpt-web-20261211-motion-native-bits/.

## 2026-12-11: direct record reset publication

Native 190 retains the state-plus-record-stride base for the initial
memset address and all subsequent parameter writes. The previous
pre-offset record pointer moved 0x374 into that base and reversed the
two count writes. Use direct indexed members of the now-typed record
array, with the count pair initialized by ordinary chained assignment.
The compiler recovers the state-relative offsets 384,56E,56C,38C,
578,57C,574 and publishes count1 before count0. Preserve the separate
local x/y and offset x/y/z stores; local z is not cleared by native.
The selected interval is 161 bytes/33 instructions rather than 153,
versus native159/32. Initial address staging and x87 scheduling still
differ. The coordinate-reference and aggregate variants either
reordered count0 far later or introduced extra stores and were rejected.
The full owner is 16,528 bytes, 4,007 instructions, 466 calls, native
frame 0x310, and all per-case reader multiplicities intact. The 133
interval also becomes 201 bytes; neither interval is claimed exact.
The strict whole-owner comparator rejects the extent. Evidence:
.analysis/gpt-web-20261211-record-reset-refine/selected.txt.

## 2026-12-11: actual laser identity lookup

The native factory and 4108D0 lookup share the manager pointer at
4A8E94. LaserInf embeds the head node at 0x10 and its first live object
is head.next at 0x18. LaserDataInf::next and id occupy 0x08 and 0x6C.
Replace the duplicate lookup node and manager alias with the existing
LaserInf and LaserDataInf types. The 31-byte lookup's canonical COFF
comparison passes with the real global symbol at its unchanged native
relocation target; the lookup is an existing exact dependency, not new
credit. The dispatcher uses the actual laser virtual Clear slot and
position/speed/angle/ID members. Keep the 19F copy boundary and the
1A3 physical 45C parameter view: their concrete derived-class meaning
is not established. Other legacy clear-manager consumers are unchanged.
Selected cold dispatcher: 16,528 bytes, 4,007 instructions, 466 calls,
135 entries, native frame 0x310 and all per-case reader multiplicities.
The complete extent check still fails. Evidence:
.analysis/gpt-web-20261211-real-laser-lookup/.

## 2026-12-11: advanced laser publication order and angular velocity

The native 19D/1B0 and 1AD/1B2 cases write request flags at +0x50
before the two record-derived integer fields. Express this order
directly. The selected cold compilation now emits the flag store
before both stores; 19D still tests the register instead of the memory
byte, and 1AD still joins the 19D factory tail. Opcode 1A3 writes
object+0x45C, which is LaserInfiniteInf::params.angularVelocity
(base extent 0x440 plus parameter offset 0x1C). Its ID-oriented
family is used with the advanced laser request; the native code does
not test the derived type. Keep that unchecked contract rather than
introduce a type test. The generated offset remains 0x45C. The
selected dispatcher is 16,528 bytes, 4,009 instructions and 466 calls,
with all 135 switch entries and reader multiplicities retained.
The strict whole-owner extent comparison fails. All 16 exact
consumers of the changed cases include pass their cold replay in
14 contexts. Evidence: .analysis/gpt-web-20261211-boss-leaf/.

## 2026-12-11: exact vector reset dependency

The sole native call to 4198C0 is the dispatcher motion reset at
41397E. Its complete 27-byte extent copies the three words at
4C326C into the destination in EAX, with no stack argument. The
existing natural assignment in SecondaryHostMotion.cpp produces
the same private ABI in the real dispatcher context. Compile that
TU as primary while retaining the dispatcher as a support producer.
The cold linked Oracle validates unique PE/MAP/PDB ownership and
all three DIR32 fields (offsets 2, 10, 19; addends 0, 4, 8) with
zero differences. The original class/TU and data origin remain open.
Evidence: .analysis/gpt-web-20261211-boss-leaf/vector-compare.json.

## 2026-12-11: real host polar dependency

The six calls to 4197B0 share the ECX two-float member convention.
Implement the XY operation in natural C++ using double-argument
cos/sin and one final float store per component; this avoids the
premature float rounding of VC9's float overload. The native single
FSINCOS is not reproduced (36-byte normal-COFF candidate, two math
calls), so this owner is source-present only. Link the real member
as a normal-COFF support source in the dispatcher and the host
bullet-effect/circular-sampling contexts, preserving the observed
ECX/RET8 call boundary. All three affected exact bullet/circular
units and the exact vector-reset unit passed their cold replay.
The cold dispatcher preserves 16,528 bytes, 4,009 instructions,
466 calls, 135 entries and its per-case reader multiplicities.
Evidence: .analysis/gpt-web-20261211-boss-leaf/polar-*.

## 2026-12-11: grouped motion-position return and polar dependency

The five dispatcher calls at 4141C5, 4143C2, 414441, 4145B3 and
4148C9 resolve to the complete 181-byte recomposition owner at
459670. It differs from the motion integration owner 459590:
only polar/elliptical mode recomputes the position, followed by
unconditional quantization. The existing natural C++ implementation
now returns the vector sum through an inline helper. In the selected
VC9 context, this delays the X/Y stores until both coordinates are
computed and restores the 0x1C local allocation. The original X
operand order, EBX receiver (candidate stack argument) and RET remain
open; the full contribution is still 189 bytes. Converting to a
member, using a branch-local reference, and the two alternative vector
publication spellings were tested and did not recover the native ABI.
An earlier daac3fc dispatcher context did recover EBX and 181 bytes;
trace the context and caller-lifetime changes rather than forcing it.

Provide the real SecondaryVector2::SetPolar implementation for the
separate 459AA0 copy, with double-argument sin/cos and final float
rounding. It remains source-present, not exact. The selected
dispatcher and the projectile-spawn frontier compile with the real
normal-COFF member; the exact motion-advance and vector-reset units
pass their scoped cold comparisons. The dispatcher retains 16,528
bytes, 4,009 instructions, 466 calls and all reader sites. Both large
frontiers still fail their complete PDB extent comparisons. Evidence:
.analysis/gpt-web-20261211-motion-owner/.

## 2026-12-11: motion selection and integer destination stack base

12A/12B starts from the local motion and conditionally selects the
offset motion, as in the native branch. The selected source recovers
that default-receiver staging and reduces its interval from 141 to
139 bytes (native 128). Case 133 also returns to its native 201-byte
interval. The complete dispatcher retains 16,528 bytes, 4,007
instructions, 466 calls, frame 0x310 and all reader multiplicities.
The complete contribution remains non-exact.

417D90 now uses the actual SecondaryStack base, adds the frame
offset and the nonnegative operand reference, and retains the negative
reference virtual call on the VM's manager. Its selected linked owner
recovers 61 bytes (previously 58). The complete native and candidate
bodies differ only at +0x23 and +0x25: the final two ADD operands
are swapped. Both the integer-value and real-value primary contexts
reproduce the same two differences. The leaf remains non-exact.

Six equivalent offset expressions did not alter ADD scheduling.
The explicit switch for difficulty 170 changed the branch order;
splitting 19D's output/no-output paths produced five factory calls
instead of the native four. Retain the single factory per opcode
family rather than duplicating side-effectful calls. All 17 affected
exact units passed scoped cold replay across 15 contexts. Evidence:
.analysis/gpt-web-20261211-dispatch-resume/.

## 2026-12-11: native slot setter indexing

417AD0 shifts the slot index by four and adds the manager base before
writing frameLimit and both script pointers at manager-relative
25D4/25D8/25DC. The direct indexed C++ member expressions restore
these three displacements and the index/base sequence. The older
pre-offset slot reference folded the displacement into the index.
The selected 34-byte owner still fetches the manager from the stack
and returns with RET8, rather than native EDX/RET4. Changing parameter
order or converting the setter to a member did not resolve that ABI.
The complete dispatcher retains 16,528 bytes, 4,007 instructions,
466 calls and all native reader multiplicities; its strict extent
comparison still fails. The two affected exact contexts (record
emission and vector reset) passed their scoped cold replay.
Evidence: .analysis/gpt-web-20261211-dependency-resume/.

The related integer-read experiment reduced the 146-byte owner to
two masked byte differences, but changed the exact 83-byte generic
pop contribution; it was discarded. Three real-wide /GL adapter
contexts still emit the 13-byte non-tail form. No new exact claim
is made for either trial.

## 2026-12-11: independent advanced factory call recovered

Use the real return of the 410880 request reset for the position
reference and the factory invocation in 1AD/1B2. The reset returns
the same object, so the scalar and pattern stores still target the
initialized packet. Resolve the integer destination before reading
operands, as in native. This natural alias lifetime keeps the 1AD/1B2
factory call independent of 19D/1B0. The compiler now retains all four
physical laser factory calls, without adding a second source-level
call on any execution path. The 1AD/1B2 interval is 505 bytes versus
native 510. The complete cold owner is 16,544 bytes, 4,017
instructions, 467 calls, 135 switch entries and frame 0x310. Every
per-case argument-reader count agrees. Factory argument placement,
stack homes and instruction scheduling still differ; the complete
PDB extent comparison rejects the candidate.

The all-fields-through-pointer variant also restored four sites but
changed the frame to 0x308 and shortened the raw branch excessively.
Using the reset return only at the factory or for pattern copy did
not restore ownership. Explicit output/no-output factory calls
produced five sites and were rejected. The selected position
reference retains the native frame and improves call ownership.
All 18 affected exact units across 16 contexts passed their scoped
cold replay. Evidence: .analysis/gpt-web-20261211-dependency-resume/
(factory-tail-cold.txt and factory-tail-affected.log).

## 2026-12-11: exact manager-to-state adapter

The 11-byte virtual adapter at 412E20 uses a fixed ECX receiver
adjustment of 0x103C and a direct tail transfer to 412E30. The all-
LTCG adapter trial changed the dispatcher ABI and produced a 13-byte
call/return sequence. Keep the actual dispatcher source in the
adapter's independent link context, but compile that support TU as
normal COFF so its established ECX entry is visible. The primary
adapter still uses pinned VC9 /GL; the full dispatcher's own unit and
profile are unchanged. Cold strict comparison authenticates its
complete primary-TU PDB extent and single reviewed REL32, with zero
byte differences. Evidence: .analysis/gpt-web-20261211-adapter-abi/strict.json.

## 2026-12-11: real perspective-camera call and active-camera reload

The 62-byte camera selector at 401EA0 calls 42A970 with EDI pointing
to the selected camera, then reloads the renderer's active-camera
member before calling SetViewport. Include the existing real
PerspectiveCamera.cpp implementation in the dispatcher link context;
the private EDI argument and complete 361-byte perspective-camera
contribution are recovered there. Use the activeCamera member in the
viewport expression, rather than the saved local. The selected
selector is now 57 bytes; the remaining constant-index specialization
removes the native generic index calculation and EBX parameter. Its
complete body remains non-exact. The dispatcher retains 16,544 bytes,
4,017 instructions, 467 calls, 135 entries and every per-case reader
count. All 19 affected exact units passed in 17 cold contexts.
Evidence: .analysis/gpt-web-20261211-camera-abi/.

## 2026-12-11: retain the generic stage-progress boundary

The existing variable-input diagnostic caller for the independently exact
419790 SetProgress is included in the selected dispatcher link. This
prevents the single global-address call from specializing away its
object argument. The callee is again the original 16-byte EAX/ECX
body, verified byte-for-byte in the cold dispatcher build. Case 158
recovers the progress-value move, global-object address load, and
26-byte interval (previously 19). The reader register assignment
still differs. The complete dispatcher is 16,552 bytes, 4,019
instructions, 467 calls, frame 0x310, 135 entries, with all reader
multiplicities unchanged. The full strict comparison rejects its
extent. This context is diagnostic; no additional native call site
is claimed. No existing exact context inputs changed. Evidence:
.analysis/gpt-web-20261211-stage-progress-wide/cold-diagnostic.txt.

## 2026-12-11: restore branch-local record-offset Z stores

Case 1B7 uses a separate ordinary C++ assignment on each side of the
ordered comparison. This eliminates the non-native stack float store/load
and restores the two native conditional indexed Z stores. The native
case interval is 121 bytes; the selected cold candidate also has 121
bytes (previously 116), with residual register assignment differences.
The full owner is 16,552 bytes, 4,018 instructions, 467 calls, frame
0x310, with all reader multiplicities unchanged. Its complete strict
comparison still rejects the extent. The original-instruction-base
spawn experiment was rejected because it merged a native call.
Evidence: .analysis/gpt-web-20261211-web-resume/cold-diagnostic.txt.
Scoped cold replay passed 14 of the 19 exact consumers, including the
manager adapter, both fallback readers, record emission and vector reset.
The wide context replay hit a tool timeout. Five consumers remain unchecked:
copy-secondary-host-vector, reset-secondary-host-effect-snapshot,
load-secondary-debug-script, apply-menu-joystick-bindings and
clear-scene-projectiles. See .analysis/gpt-web-20261211-web-resume/dispatcher-affected-*.log.

## 2026-12-11: retained transition slot accessors

The explicit Ghidra span 417AD0..417B3A contains three complete owners,
with independent PE decoding and no external interior references. Only
417AD0 has a known call (dispatcher 415A3E). The retained 417AF0 sets
the life threshold, then conditionally initializes the time limit and
two independent script pointers. 417B30 writes the selected frame
script. Both use the existing manager-relative slot layout.

A variable-input diagnostic caller reproduces the entire 30-byte setup
helper and the 56-byte life-slot helper in two cold primary-TU contexts.
The 11-byte frame-script helper retains the two ModRM/SIB differences
from its swapped manager/script registers. Five call-order and signature
controls did not close that gap. No additional original call is claimed.
Evidence: .analysis/gpt-web-20261211-next/slot-span.txt, slot-refs.txt,
slot-cold.log and the three strict JSON reports.

The isolated exact slot setup does not restore the manager EDX argument
in the full dispatcher: both a minimal variable-input caller and the
complete slot-probe family still emit 34 bytes and RET8 there. Neither
context addition was retained. See slot-wide.log.

The 40B3A0 scene-region scan now uses the captured pool and correct
ordered overlap predicates, preserves the wide projectile half sizes,
and consumes the actual positioned-VM result directly. Its selected
cold contribution is 538 bytes/147 instructions/three calls versus
native 537/147/three; see SECONDARY_CLEARING.md for residual differences.
The real player-drop producer and existing variable-input probes are
linked in the dispatcher frontier only. Dispatcher metrics remain
16,552 bytes, 4,018 instructions, 467 calls with all reader counts
unchanged. The two exact consumers of the revised source passed cold
replay. Evidence: .analysis/gpt-web-20261211-next/scene-boss-diagnostic.txt.

## 2026-12-11: retained animation, vector and node operations

Explicit span review of 4198E0..419BA2 revealed additional retained
operations between the already registered motion helpers. Ten complete
primary-TU functions reproduce 160 bytes, including scaled VM dimensions,
float-rounded XY squared length, Z and angle reads, velocity address,
three-component vector copy, previous-link read and reciprocal node unlink.
The 38-byte normalize/scale function calls the real D3DXVec3Normalize
import thunk at 45F9BC; its single REL32 field is independently verified.
The node unlink uses ordered volatile pointer references for the two
observed final stores. No original nominal class or incoming caller is
claimed. The second-color setter at 4199D0 is source-present but differs
in one ModRM byte (swapped receiver and value). The ten exact units all
passed one cold context. Evidence: .analysis/gpt-web-20261211-continue/
accessor-span.txt, accessor-xrefs.txt, retained-cold.log and strict JSON.

## 2026-12-11: independent scene and grouped cleanup controls

An independent scene primary-TU link with real drop, mesh, animation
factory and renderer-dispatch sources reproduces native 0x3C frame size
and the principal local stack offsets, including the hidden VM result
slot and count. Its 549-byte candidate still adds an aligned frame
prologue; the selected dispatcher-context 538-byte source remains
unchanged. Repeated half-size expressions remove alignment but lose
native stack homes. Six expression/selection trials did not close it.
The isolated grouped cleanup emits 135 bytes and 44 instructions with
the real positioned VM EAX boundary and timer ESI boundary, but script
register and EDI save/restore scheduling remain different. No exact
credit or source changes to these two owners. See .analysis/
gpt-web-20261211-continue/scene-independent.log, scene-expression*.log,
group-trial.log and group-expressions.log. Adding the whole renderer
producer to the full dispatcher via cached objects failed to resolve
additional renderer dependencies; that context was not selected.

## 2026-12-11: exact retained member setters and next-link test

Ordinary nonvirtual C++ methods on layout-compatible receiver views
recover the private registers for 417B30 (11 bytes, EAX slot/ECX
manager/EDX script) and 4199D0 (7 bytes, EAX VM/ECX color). Eight
independent free-function call forms left the old swapped registers
unchanged. The views add no instance storage and do not assert original
nominal class or TU identity. 419B90 is a separate 9-byte next-link
predicate (ECX node, EAX 0/1 result); the existing attested span and
entry review establish its complete retained extent. All 15 affected
exact units across three cold contexts pass, including the three new
proofs. Evidence: .analysis/gpt-web-20261211-resume3/setters-final-cold.log
and the three final strict JSON reports.

## 2026-12-11: native indexed record type and count writes

Cases 192 and 196 now resolve the record by its typed state-array index
for both decoded values. VC9 produces the native state-relative
displacements 374/376 and 56C/56E, rather than forming the record
receiver at +374 and using smaller record-relative offsets. Both case
intervals are 70 bytes, as native. The candidate still stages VM
reads differently; these are not exact case claims. Of seven direct
field trials, the combined 192/196 change retains the previous 133
interval, frame 310 and all 467 call sites and reader multiplicities.
Full cold dispatcher remains 16552 bytes/4018 instructions and fails
strict extent. Adapter and host integer-value reader pass cold replay.
Other affected exact contexts remain pending. Evidence: .analysis/
gpt-web-20261211-resume3/dispatcher-cold-diagnostic.txt, record-trials.log,
record-combine.log and dispatcher-affected.log.

### 2026-12-11: factory capture and bitfield publication

The selected 621-byte CreateSecondaryHostActor body now stores the
captured master in a local stack slot, reads its packet through EBX
and uses typed one-bit assignments to restore the native in-place
scene XOR/OR operations. The complete dispatcher retains 16,552 bytes,
4,018 instructions, 467 calls and all argument reader counts. Changing
the factory to a packet member failed to restore its private entry ABI
and is not selected. The 191 branch-scoped vector trials likewise
regressed its case interval or the full frame size and were rejected.
See .analysis/gpt-web-20261211-resume5/factory-cold-disasm.txt,
factory-boss-diagnostic.txt, factory-affected.log and case191-trials.log.

### 2026-12-11: exact generic camera selector

The maintained selector at 401EA0 is exact in an independent generic
renderer/index context. Including the real perspective, render-batch
and render-target sources and the existing render-target probe yields
ESI renderer, EBX index and EDI camera, a complete 62-byte body with
one independently bound direct call to ApplyPerspectiveCamera at
42A970. The smaller context swaps ESI/EDI; the full dispatcher still
specializes its constant-zero input. Cold proof has zero differences;
no existing consumer source changed. Evidence:
.analysis/gpt-web-20261211-resume6/camera-trials.log and camera-strict.json.

### 2026-12-11: exact current-VM float reader

The 417DD0 wrapper now retains the separate owner and current-VM
loads through ordered pointer references. The dynamic reader context
with the real SecondaryScript producer emits the native EAX/EAX loads
and tail transfer to ReadSecondaryFloatArgument (45D550). Cold
complete 14-byte proof has one reviewed REL32 field and zero
differences. Adapter and integer/real fallback value readers also
pass scoped replay, incorporating the preceding actor-detach change.
Other consumer contexts remain pending. The same rewrite of the integer
and float-destination wrappers did not close their private ABI and was
not retained. See .analysis/gpt-web-20261211-resume7/reader-selective.log,
real-reader-strict.json and reader-affected.log.

### 2026-12-11: integer reader and dispatcher ABI recovery

The 417D80 wrapper now uses the same separate owner/current pointer
reads as the float adapter. With the actual dispatcher call graph,
VC9 assigns EAX state and ECX index, loads EDX VM, pushes the index
and calls the real integer reader at 45D4B0. The primary-TU cold
integer-value-reader context reproduces all 16 bytes with one reviewed
REL32 field. The whole dispatcher cold contribution is 16,564 bytes,
4,021 instructions, 467 calls, 135 entries and frame 0x310. All per-case
reader counts agree, including the 85 integer adapter sites. Case 170
recovers its native 123-byte interval from 110, with native argument
staging in all four difficulty branches; 1A9 shrinks 175 to 173.
Stack homes, remaining register scheduling and complete extent/field
replay are open. The adapter, real reader and both fallback readers
passed after this change; 16 existing wider consumers remain pending.
Member and argument-order controls did not close the integer ABI and
were not retained. Evidence: .analysis/gpt-web-20261211-resume7/
integer-member.log, integer-strict.json, integer-cold.log,
integer-adapter-cold.log, boss-cold-diagnostic.txt.

### 2026-12-11: exact VM and host float destinations

The real VM destination 45D740 now compares the referenced float
in place and uses the typed stack base plus combined frame offset.
Its 89-byte body and both truncation calls are independently exact.
The host wrapper 417DE0 retains the separate owner/current reads,
restoring EAX state, EDX VM and ECX zero at the tail boundary. Its
16-byte primary-TU cold proof replays the sole REL32 field with zero
differences. The actual dispatcher cold context now reproduces the
complete VM destination, host destination and both host reader bodies
under their reviewed bindings. Its total extent and all 467 calls
and per-case reader counts remain unchanged at 16564/4021. The
integer adapter, real reader, VM destination, dispatcher adapter and
both fallback readers passed scoped replay; other wider consumers
remain pending. Evidence: .analysis/gpt-web-20261211-resume8/
host-dest-strict.json, host-dest-cold.log, host-dest-affected.log and
boss-dest-diagnostic.txt.

### 2026-12-11: indexed record pair in 198

Use the original integer record index for both value204/value208
assignments in 198, rather than retaining a pre-offset parameters
pointer. The cold dispatcher now generates state-plus-stride addressing
and native 578/57C displacements. The 59-byte case window reproduces
the native instruction sequence with its three integer-reader calls
and common exit; previously the candidate was 63 bytes. This is a
case diagnostic, not a separate exact function. The complete owner
is 16,548 bytes, 4,019 instructions, 467 calls, 135 entries, frame
0x310; all per-case reader counts agree. Strict whole-owner extent
comparison still rejects it. The adapter and both integer-reader
units pass the selected replay; other exact consumers remain pending.
The typed194/count-index/rank-reload controls were not selected; the
last expands the frame to 0x950. Other local interval sizes, including
133 (201 to 197), shift with global allocation. Evidence:
.analysis/gpt-web-20261211-resume8/boss-record-trial.log,
record-cold-diagnostic.txt, record-cold-metrics.txt and record-affected.log.

### 2026-12-11: shared lower count branches without materialized boolean

The 1A9/1AA lower-band decision is now expressed as the actual pair
of middle/lowest branch targets rather than a shared bool. VC9
merges the condition-code edge and no longer emits SETL/TEST. The
1A9 interval contracts from 173 bytes/38 instructions to 168/36
(native165/35); 1AA remains native118 bytes, with the distinct
-512/-600 thresholds and original seven/four reader sites retained.
The full cold dispatcher remains 16548 bytes/4019 instructions,
467 calls, 135 entries and frame 0x310, with no per-case reader
count differences. Strict full-owner extent still fails. The
adapter and both integer reader units pass. The opposite branch
order loses the 7/4 physical call distribution and is not selected.
The 194 field and 12A reference controls alter global allocation
without sufficient improvement; the clear-loop control is identical.
Evidence: .analysis/gpt-web-20261211-resume9/boss-trials.log,
count-cold-diagnostic.txt, count-cold-metrics.txt and count-affected.log.

### 2026-12-11: exact integer destination pair

The const operand reference restores the last two ADD ModRM bytes
in 417D90; the corresponding 48-byte VM owner 45D710 is also exact
in a separate primary-TU cold context. No relocation fields or
manual instruction substitution are needed. Both retain the mask,
frame base and negative-reference virtual lookup. Fourteen existing
scoped units pass; wider dispatcher contexts remain to be replayed.
See .analysis/gpt-web-20261211-resume10/int-dest-cold.log.

### 2026-12-11: indexed speed pair publication

The shared 195/1A6/1A7 speed branches now retain the original record
index and use typed indexed fields for both speed stores. VC9
restores the state-relative 38C/390 displacements, retaining the
real shared tail and every per-case argument-reader site. The 195
interval remains native74 bytes; 1A6 contracts from120 to native112,
while 1A7 is130 versus native136. The selected cold owner remains
16548 bytes, with4021 instructions rather than4019, 467 calls,
135 entries and frame0x310. The 156/15C/165/166/167 shared interval
is now231 versus native221; allocation differences elsewhere remain.
Both integer destination bodies (45D710/417D90) are byte-identical
in this actual wide context. Strict whole-owner extent still rejects.
The adapter, integer reader and both fallback reader exact units
pass scoped replay; other consumers remain pending. The alternative
shared-first-value form added a reader and was rejected. The rank
volatile controls grow the frame to0x950, and shared pop controls
regress exact owners, so neither is retained. Evidence:
.analysis/gpt-web-20261211-resume10/speed-address.log,
speed-cold-diagnostic.txt, speed-cold-metrics.txt, speed-affected.log,
rank-forms.log and pop-trials.log.

### 2026-12-11: indexed angle pair publication

Case 194 retains the record index and explicitly refreshes the actor
manager between the two float reads. The native state-relative 384/388
stores, first EDX manager load and final EBX owner reload are recovered.
The cold 74-byte case window reproduces the native instruction sequence
under its call/exit bindings. The complete dispatcher is 16532 bytes,
4018 instructions, 467 calls, 135 entries and frame 0x310. The spell
name decoder's allocation also changes; full-owner extent and other
case differences remain open. All physical reader counts agree.
The adapter and three reader units passed scoped replay. The forced
decoder local-storage controls enlarge the frame and may lose calls;
they are not selected. Evidence: .analysis/gpt-web-20261211-resume12/
angle-cold-diagnostic.txt, angle-cold-metrics.txt, angle-affected.log,
angle-record.log and decoder.log.

### 2026-12-11: record operand owner reloads

The 1B6 indexed value20 store now uses the native EAX current-VM
chain, restoring its complete 49-byte case sequence. Case 199
refreshes the manager between the real0/real1 reads; both chains
match the native registers, but the record-stride home is still
+1C instead of +38. The shared speed tail likewise recovers the
EBX manager reload and the 1A7 second high-band reader now loads
its owner before computing the record stride. The whole cold
owner is 16548/4021 versus the previous 16532/4018; the native
owner is 16556/4003. All 467 calls, reader multiplicities and frame
0x310 are retained. Four selected exact consumers pass. Explicit
difficulty-index selection loses the native float temporary and
alters the global frame; those variants were rejected. Evidence:
.analysis/gpt-web-20261211-resume14/record-cold-diagnostic.txt,
record-cold-metrics.txt, record-affected.log, combined.log and
difficulty-pair{,2}.log.

### Mirrored spawn operand and name lifetimes (2026-12-11)

Cases 104/105 now retain the script-name pointer independently and read
the arguments through the original instruction's typed payload. This
recovers the native instruction-relative 10/14/18/1C/20 operand
displacements and avoids keeping a pre-offset payload base live across
the readers. The 104 interval contracts from233 to227 bytes (native222);
105 is86 versus native82. The cold owner is16532 bytes/4016 instructions
(previous16548/4021), with 467 calls, all reader multiplicities, three
factory sites,135 entries and frame0x310 unchanged. Using the original
instruction for the script name as well merges two factory sites, so
those controls were not selected. Factory ABI and stack homes still
differ; strict whole-owner extent rejects. The adapter and three reader
units pass scoped replay. Other consumers remain pending. Evidence:
.analysis/gpt-web-20261211-resume18/spawn-{refine,typed}.log,
spawn-cold-diagnostic.txt, spawn-cold-metrics.txt and spawn-affected.log.

## 2026-12-22: the 13-byte residual, measured per cause

Target `0x412E30`, VC9 RTM 21022, `/GL` frontier unit. Variants were relinked
with `scripts/probe-variant.py` (primary TU only, about 5 s each); about 1,200
spellings were measured.

**`156` group (7 bytes).** The native arm shape appears only when `encoded` is
defined before the counter is zeroed: `length` then loads through the reloaded
instruction and `encoded` is `lea edx,[edi+0x20]` from the entry register. Every
such spelling (declaration order, loop-scoped counter, cursor forms, helper
locals) reproduces that arm but shrinks the frame from `0x310` to `0x308`: the
`100` spawn arm then keeps `instruction` in EDI and spills `words`, while the
original does the opposite. The only whole-function differences left are that
swap, the resulting slot order and `114`. Diagnostics put the margin at about
two register uses: two extra `words` uses, or removing `instruction` from both
the `14E` and `155` address computations, restores `0x310`. No neutral
spelling of the spawn arm, the declarations or a VM-chain read supplies it.
With `instruction` read through `self->owner->current` for both `encoded` and
`length`, the frame stays `0x310` and only this arm differs, so the shape is a
question of which value supplies the arm's base, not of the decode loop.

**`114` (6 bytes).** The original allocates result, script and file to
EDX/EAX/ECX; the candidate uses EAX/ECX/EDX. Named `unsigned int` results,
read order, flag-reference forms and inline publication helpers leave the order
result-first. Forms without a named result (direct store of the returned ID)
change the spawn-arm decision above and shrink the frame as well.

## 2026-12-27: the `100` arm decision, reduced to two priority points

Three source changes make every arm native except `100`, but together they
leave the frame at `0x308`. The next section says which of them `src` now has:

- switch on `static_cast<short>(instruction->opcode)`, with no opcode union local;
- in `114`, store `CreateSecondaryEmitterAnimationVmId(...).value` directly into
  `animationIds[0]`, then clear flag `0x10000` and `direction`, then save the
  script and file;
- in `156`, write the decoder as `output[i] = encoded[i] ^ key` over
  `unsigned char` values, with `output` and `encoded` as pointers and
  `length` initialized beside `i` in the loop header.

What remains is C2's choice between `instruction` and `words` in `100`. A
symbol's priority is the sum over blocks of `cost * P`. `P` counts the
registers already allocated in the block plus its referenced candidates. A
block that the symbol only passes through subtracts `P`. The code is at
C2 RVA `0x3345F..0x334D1`.

`words` has priority 90: 36 + 12 + 12 + 30 over the arm's four blocks. The
piece of `instruction` left after the other arms split off has 92: 76 in the
arm itself, and 16 net from the last uses after calls in `12c` (2), `14E` (3),
`155` (6) and `1AD` (6), less 1. The original needs `instruction` at 90 or
lower. One fewer candidate in the last block of `14E`, `155` or `1AD` is
enough, and so is one more in the first block of `100`.

Evaluating the `155` script before the reader call does restore the native
registers, but it moves `add edi,0x18` ahead of that call, so `155` is then
wrong. Slot references and accessors, rereading the owner, constructors or
pointers for the spawn arguments, name and length locals, and the `14E` and
`1AD` branch forms do not change the decision without also changing their own
arm.

## 2026-12-27 (later): one instruction left

`src` now differs in `2D09..2D0E` only: the original computes the encoded name
with `lea edx,[edi+0x20]` after loading the length, and ours uses the reloaded
`eax` one instruction earlier. The changes that got there:

- `14E` is an inlined setter. Its reader calls run in the order limit, life,
  slot, which is right-to-left argument evaluation of
  `SetLifeSlot(owner, slot, life, limit, script)`.
- `114` writes the created ID straight into `animationIds[0]`.
- The `156` decoder has no length local. The loop condition reads
  `instruction[7]`, and C2 hoists that load, which is why the original reloads
  `instruction` from the stack for it.
- The unflagged `191` arm adds `recordLocal[index].x` and `world.position.x`
  through full member paths, which gives the native x operand order.

The original order in `156` needs `encoded` assigned before `i = 0`. Doing that
keeps `instruction` in `edi` through the block, adds `2 * 7` to its priority
and brings back the 92 against 90 tie-break in `100`. The sum behind 92 is
28 (dispatch) + 10 + 12 + 16 (`100`) + 2 (`12c`) + 8 (`14E`) + 6 (`155`) + 14
(`156`) + 4 (`1AD`) - 8 (blocks it only crosses). The 16 is the `else` block of
`100`: constant 4 is split there in the second priority pass, so `P` is 4
instead of 3. With `P` at 3 the total would be 88.

Decoder bodies tried with `encoded` first, all without the native result: a
cursor into the output, assign then `^=`, a named source byte, swapped XOR
operands and a named step. A reference to the output byte (`letter = encoded[i];
letter ^= key`) restores the `0x310` frame, but the loop turns into a countdown
with memory operands.

With the ordered decoder, passing the instruction record and output array to
an inline helper still shrinks the frame to `0x308`. Moving opcode `100`'s
word-count read after the packet clear also moves the clear call and does not
recover the native registers. Inlining the name address into the byte
subscript gives a 16,516-byte owner; keep the explicit name pointer. The
tracked 16,556-byte owner still has the same six differences after all 770
fields are replayed.

A typed view over the count and first encoded byte does not separate the two
base-pointer uses. With the index initialized first it still forms the name
from EAX and also reverses an unrelated float sum (`+0xC5E`); with the index
initialized last it reproduces the `0x308` frame. Changing the cipher's byte
types does not recover the frame either. The tracked six-byte difference is
still the best full comparison.

Keeping the native name-address order while moving opcode `100`'s projected
position into an inline helper still loses the native frame. Passing the
record, payload plus offset, or coordinate tail gives 16,528–16,540 bytes;
extracting only the coordinate read gives 16,536. These forms do not isolate
the affected live range.

Reading the final opcode before the ID reader keeps the native name-address
instructions and recovers the `0x310` frame. It still gives the instruction
spill `+0x30` instead of `+0x20`, swaps the index and record registers in
`100`, and moves fields in the following spell branches. That rules out the
frame size alone as a useful proxy for the register decision.

Moving the name address into the loop initializer keeps all 770 fields
and the same six differences. Building the address through an integer
record base does not recover EDI and changes an earlier float sum. Moving the
destination pointer, key or step declaration still swaps the registers in
`100` whenever the encoded pointer precedes the index initialization. In
`100`, initializing the projected vector from three values restores the full
16,556-byte extent but still gives ESI to the word count, shrinks the frame to
`0x308`, and moves linked fields. Inline coordinate stores do not fix the
allocation either. The next question is how to shorten the instruction
pointer's live range against the word count without moving the argument reads.

An explicit shared entry for `109`/`100` and a position reader using the
integer tail's operand-index convention both leave the ordered-name control
at 16,540 bytes with the `0x308` frame. The motion target reference and the
typed `14E` script displacement also leave that allocation unchanged.

Splitting the name-size load and signed word-count division around the
spawn packet clear does not isolate the count. A byte-count value, rounded
numerator, reference, and inline clear taking the name size all let VC9 move
the clear ahead of the count setup. Each leaves 16,540 bytes and frame
`0x308` in the ordered-name control. Sharing the coordinate operand addresses
across the projected and unprojected paths also leaves the same 16,540-byte
extent and `0x308` frame. Naming the X address alone ties the ordered control;
keeping independent X and Y references makes it worse. The six-byte tracked
candidate remains best. See `.analysis/actor-last/spawn-coordinate-lvalues.log`.

A shared first X operand by value recovers EDI for the word count and ESI
for the instruction in `100`, while keeping the native `156` entry and
`0x310` frame. It spills and reloads X before the first reader, though,
adding eight bytes at that call. Later alignment absorbs those bytes, so the
16,556-byte total conceals the shift. All 770 fields retain their kind and
order and the external fields bind to the same symbols, but 306 field sites
and 51 local landings move. A reference to the operand loses the register
allocation. An outer variable set separately in each branch also leaves the
word count in ESI. Keep the six-byte tracked candidate; the useful control
is `ordered-spawn-first-x-value`.
Evidence: `.analysis/actor-last/{spawn-first-x-value-side,spawn-first-x-value-spell-side,spawn-first-x-ordered-fields,spawn-first-operand-followup}.log`.

An explicit empty-name guard, a guarded `do` loop, and a loop with its
exit test inside all retain the 16,540-byte layout when the name address is
formed first. Exchanging the projected and unprojected spawn branches does
not fix the first-reader spill: with the shared X value it restores the full
extent but moves both branches. Replacing the signed-selector union with an
ordinary cast also moves linked sites even with the tracked decoder. The
current cold image still differs only at `+0x2D09..+0x2D0E` after all 770
fields. See `.analysis/actor-last/{name-decode-empty-boundary,dispatch-selector-name-order,spawn-projection-edge}.log` and `after-mode5-checkpoint-strict.json`.

Capturing the second coordinate operand by value before the projection test
also restores the `0x310` frame and the 16,556-byte extent with the native name
entry. It moves the Y read before the X reader call and shifts field sites, so
it is not a valid replacement. An address, lvalue reference, or word index for
Y leaves the frame at `0x308`. Passing the name pointer and its length
separately to an inline decoder instead shrinks the owner to 16,512–16,516
bytes and changes earlier float operand ordering. The maintained body still
has six differences after replaying all 770 fields against its verified cold
receipt. See `.analysis/actor-last/{spawn-argument-home,spawn-second-coordinate-home,spell-name-split-inline}.log`
and `name-boundary-baseline-strict.json` in the same directory.

The cold item-height checkpoint reproduces the six differences. With the
native spell entry, passing the projected spawn's origin and offset by
value yields 16,572 bytes; passing the operand span or offset reference
instead ties the 16,540-byte control with swapped registers. Neither moves
the Y read before the X reader. Evidence: `.analysis/actor-last/{goal7-post-item-baseline.json,projected-relative-coordinate-formals-goal7.log}`.

Keeping the native name entry while changing the existing record reads in
`12C`, `155`, or `1AD` did not recover the `0x310` frame. The frame also stays
at `0x308` when an inline helper returns the `100` word count after clearing
the spawn packet, or when an inline `155` accessor returns the destination
slot by reference. See `.analysis/actor-last/record-result-boundary.log`. The selector local,
selector reference, and conditional pattern-copy helper in `1AD` retain its
post-call observation but still leave the earlier spawn with the register
swap. The verified baseline from the current item support link remains six
bytes off. Evidence: `.analysis/actor-last/{record-use-after-calls.log,resume-item-context-strict.json}`.

With the native `156` entry, sharing only the world-X snapshot in `100`
leaves the 16,540-byte owner and the `0x308` frame. Sharing the X reader
result after capturing the projection flag restores 16,556 bytes, but
still gives the word count to ESI and moves relocation sites. Neither
form reads Y ahead of the X reader. The unchanged cold comparison still
has six differences after 770 fields. Evidence:
`.analysis/actor-last/{spawn-origin-snapshot.log,shared-x-baseline.json}`.
Using one or two byte cursors for the `156` decoder still gives 16,540 bytes
and a `0x308` frame. Binding `1AD`'s opcode address before the calls, but
still reading the value afterward, gives 16,552 bytes with the same wrong
frame. See `.analysis/actor-last/spell-name-cursor-boundaries.log`.

Naming the integer tail in `100` at the word count or as an array reference
at the first integer read also leaves the 16,540-byte owner and `0x308` frame.
One address shared by both float readers and the integer tail shrinks it to
16,524 bytes; in that control the count is shifted in EAX instead of being
moved to EDI. All three controls preserve X/Y read order but none recovers
the native allocation. Changing the decoder's output from bytes to `char`
or moving its index to dispatcher scope still gives 16,540 bytes with the
native decoder order. Moving the name buffer itself to dispatcher scope
shortens the body to 16,460 bytes in either character type. Keep the buffer
local to the spell arm. Evidence:
`.analysis/actor-last/{spawn-payload-slice-lifetimes,decoded-name-workspace-lifetime}.log`.

With the spell name address first, capturing projected X and Y as named
world coordinates before constructing the vector restores the 16,556-byte
extent without moving the Y read ahead of the X reader. It still emits the
`0x308` frame, puts the word count in ESI, and moves linked fields. Passing
one raw operand and origin to a coordinate reader, naming each relative
result in its own branch, and binding the projection destination by
reference do not restore the frame either. The original six-byte residual
still reproduces with the current cold receipt. In the next probe, inspect
the allocation at `+0x9D` before treating an equal extent as progress.
Evidence: `.analysis/actor-last/{ordered-name-relative-spawn-operands.log,actor-goal-initial.json}`.

With the native `156` entry, using the packet-clear return pointer makes
`100` carry the packet address across the following calls and grows the owner
to 16,596 bytes. Naming the packet through a reference has the same result.
`register` on the instruction or the word count does not reverse the `100`
choice: those controls stay at 16,540. The maintained cold image still
replays all 770 fields with six differences. Evidence:
`.analysis/actor-last/{spawn-packet-live-result-goal.log,actor-goal-turn2-control.json}`.

Sharing an operand cursor or extent between relative spawn and spell-name
reading does not recover the frame. The common variable and the separate
scoped extents all leave 16,540 bytes, a `0x308` frame, and ESI for the
spawn word count. The maintained cold receipt still has six differences
across 16,556 bytes after all 770 fields. See
`.analysis/actor-last/{shared-operand-workspace-goal.log,goal-live-cold-actor-control.json}`.

The index change can be confined to the projected branch, where C2 splits
constant 4. A typed X/Y pair, byte offsets, and an independently named Y
index still choose ESI for the count and leave a `0x308` frame. The next
comparison should change a value's lifetime, not just its address spelling.
Evidence: `.analysis/actor-last/projected-coordinate-index-goal.log`.

Moving the entire relative-spawn arm or spell arm into an inlined helper
still gives `0x308` with the native decoder order. With the index first, the
spell helper keeps `0x310` but leaves 14 differences: the original six plus
an earlier x87 sum. Moving the projection operation alone into a helper
shrinks the owner further. Binding the world-position address across the
packet clear keeps the `0x308` frame and adds differences around the
coordinate setup. Changing the word offset's signedness or sharing the
payload base also leaves the allocation unchanged. Keep both arms in the
dispatcher. Evidence:
`.analysis/actor-last/{dispatch-arm-boundaries-goal.log,goal-arm-control-strict.json,spawn-prefix-lifetimes-continuation.log}`.

Moving the spawn packet declaration ahead of the word-count read or isolating
its projected X and Y assignments in separate scopes still gives a 16,540-byte
owner and the `0x308` frame with the native name entry. An explicit projected
edge and common submission label also leave `0x308`. The configured cold
owner still has six differences after all 770 fields. Evidence:
`.analysis/actor-last/{projected-spawn-block-lifetimes.log,goal4-baseline.json}`.

With the native name entry, expressing the signed count division as a shift
with a sign correction gives the native 16,556-byte extent and EDI word
count. It replaces `cdq` with `sar`, shifts the first X-reader setup, and
moves linked sites; the matching extent does not recover the spawn prefix.
Widening or restating the sign test and changing the Y displacement do not
help. Keep the tracked calculation and use the shift variant only as an
allocation control. Negating a quotient with divisor `-4` reproduces the
short ordered-decoder control. Two successive divisions by two also keep
the short frame, and subtracting the remainder before division grows the
owner. Neither recovers the native allocation with `cdq`. Evidence:
`.analysis/actor-last/{actor-goal11-signed-divide-full-hunks,spawn-division-sign-goal11,spawn-signed-word-quotient-goal24}.log`.

## Keep the dispatch ABI in a smaller link

`ExecuteSecondaryActorInstructionReduced` drops 22 support objects while
retaining the real entry, adapter, and every previously linked direct
callee. The cold 16,556-byte contribution has the same six instruction-byte
differences after all 770 fields are replayed. The colocated
`ResetSecondaryHostVector` still matches all 27 bytes after three fields.
Keep `MenuPracticeStageSupport`: excluding it removes the `push 8` at
`+0x792`. Excluding both dialogue initialization and its HUD caller shifts
the dialogue call near `+0x2CA6`. The lower-level geometry can be split,
but dropping `AnimationVmDraw` and `RenderBatch` together with it changes
the spawn count register.

The cold positioned-VM caller links are not substitutes for this graph.
Both emit a 16,560-byte dispatcher. At `+0x1F7D` they push two stack arguments
because `ResetSecondaryStateWithEffect` resolves to a link anchor. The
original passes the position in EAX and the effect in ESI. Keep the real
callee in dispatcher comparisons. Evidence:
`.analysis/actor-last/{dispatcher-in-clear-event-cold-callers-goal70,effect-reset-abi-in-direct-position-goal70}.log`.

Copying the projected X origin with `memcpy` restores the extent with the
native spell-entry order, but changes the capture schedule and moves fields.
Copying Y or Z, or copying decode bytes, keeps the 16,540-byte control.

A positive length guard with a trailing index test preserves the full extent
when the decode index is initialized outside the guard, but still takes the
name address from EAX and changes the seed and early x87 schedules. Moving the
signed word-count division to after the spawn packet clear leaves 16,540 bytes
with the native spell entry. A separate padded byte count does not restore EDI.
Evidence: `.analysis/actor-last/{decoder-guard-and-bound-scope-goal41,spawn-length-across-clear-goal41}.log`.
With the native spell-entry order, naming the projected-spawn predicate
as a `bool` also restores the `0x310` frame and the 16,556-byte extent,
but still gives the word count to ESI and moves linked fields. A snapshot
of the flags word, an unsigned shift and a two-way flag switch all stay
at `0x308`. The maintained cold image still has six differences after
770 field replays. Evidence: `.analysis/actor-last/{projected-flag-value-home.log,current-slot-resume.json}`.

Adding the spell-stage initializer's independent VM callers does not change
this allocation. A warm link using the initializer object from its exact
context still replays all 770 actor fields with six differences. With the
native spell-entry order, that graph still emits 16,540 bytes and assigns
the spawn word count to ESI. Keep the smaller graph and work on the
instruction/word-count lifetimes within the dispatcher.
Evidence: `.analysis/actor-last/spell-stage-native-caller-control.log`.

With the native `156` entry, an inline output-reference helper on either
projected axis still gives `0x308` and ESI for the word count. Naming the
X reader result is equivalent. Loading the raw X operand before its world
origin in just one branch grows the contribution to 16,572 bytes without
changing either allocation. The current cold image, now with the rebuilt
interpreter, still has six differences after all 770 fields. Evidence:
`.analysis/actor-last/spawn-{scalar-call-boundaries,coordinate-output-call}-goal56.log`.

Constructing the projected spawn position did not settle the competition
between the instruction pointer and the word count. With the native spell
entry, computing the coordinates inside the constructor gives 16,536 bytes;
passing captured values restores 16,556 but still gives the count to ESI
with a `0x308` frame. The rebuilt cold dispatcher after the dialogue
constructor change still has exactly the six `+0x2D09..+0x2D0E` differences
with all 770 fields replayed. Evidence:
`.analysis/actor-last/{projected-position-after-constructor-goal65.log,dialogue-position-consumer-goal65.json}`.

Capturing a float origin and a shared double X operand before the projection
branch keeps the native spell-entry order, the `0x310` frame and the EDI word
count. The saved X origin moves from `[esp+0x14]` to `[esp+0x18]` in the
store at `+0xBD`. At `+0xD0`, VC9 starts the branch before packing the
first float argument and emits a separate spill, reload and push sequence on
each path. The first X reader call moves from `+0xD9` to `+0xE1` on the
ordinary path and from `+0x111` to `+0x126` on the projected path. Both
calls still reach the real reader. The relative-spawn arm adds 21 bytes.
The loop at native `+0x1E90` absorbs five of those bytes: its alignment
shrinks from a six-byte `LEA` to one `NOP`. After replay of all 770 field
roles and checking the branches across that shift, the body from the
shared spawn tail at `+0x1AC` onward has no other instruction changes.
Recover the argument packing in the spawn arm, not the later alignment.
Storing the rounded operand
before the branch restores the extent but loses the native frame; a
constructed float operand retains the duplicate spill. Capturing the
projection flag before rounding or sharing the reader call again gives the
word count to ESI. Keep the shared wide operand as the control for
call-argument placement. The inlined wide-axis helper ties that control.
Constructing the life-slot arguments or passing the frame-script record by
reference leaves ESI for the count and a `0x308` frame instead. The rebuilt
reduced graph after the shared clear-event change still differs only at
`+0x2D09..+0x2D0E` after replaying all 770 fields. Evidence:
`.analysis/actor-last/{wide-x-argument-byte-budget-goal75.log,dispatcher-after-clear-replay-goal75.json,wide-x-two-alignment-domains-goal97.log,wide-x-offset-shift-absorption-goal97.log}`
and the earlier `projected-*goal66` and `life-slot-value-receivers-goal67` logs.

A typed instruction view containing both the spell-name count and byte span
still computes the address from EAX before loading the count. It also swaps
an earlier pair of x87 operands, leaving 14 differences at the same extent.
Taking the count before the span, or returning the span with the count as an
output reference, keeps the early dispatcher layout but puts the count in EDX
and grows the owner by four bytes. The configured strict comparison remains
six differences with all 770 fields replayed. Evidence:
`.analysis/actor-last/{spell-count-and-byte-origin-goal59.log,current-strict-goal59.json}`.

A shared narrow X input object keeps the native spell entry, EDI count,
`0x310` frame and 16,556-byte extent together. It does not keep layout:
it spills and reloads the encoded X before the push, delaying all four
spawn reader calls by eight bytes. All 770 field roles pair, but only 316
stay at native sites; even the recovered spell entry sits five bytes early.
The wide object keeps the duplicate argument packing of the earlier wide
scalar control. Reordering narrow construction, borrowing either input,
and passing both inputs as scalar formals did not solve the spill. Binding
the narrowed X argument within each branch reduces the wide scalar
control's two pack sequences to one. The four reader calls are still eight
bytes late, although the full 16,556-byte extent and all 770 field roles
remain. Directly borrowing the narrow field keeps those calls at native
sites but shifts fields in other arms. Keep the six-byte cold baseline.
Evidence: `.analysis/actor-last/{relative-spawn-argument-reference-goal229,relative-spawn-argument-window-goal229,relative-spawn-other-arms-goal229}.log`. Evidence:
`.analysis/actor-last/{projected-x-receiver-width-goal135,x-narrow-aggregate-field-shifts-goal135,x-input-order-instruction-audit-goal136,projected-x-borrowed-input-goal137,projected-x-scalar-formals-goal138}.log`.

Moving the life-slot script address inside its existing nonnegative-life
guard does not change the ordered-name control's allocation. Neither does
copying the dispatcher selector as a word. Those links keep 770 fields,
but still use a `0x308` frame and put the spawn word count in ESI.
Evidence: `.analysis/actor-last/ordered-spell-peer-entry-audit-goal166.log`.

With the cold movement transition object substituted in the reduced link,
the dispatcher still emits 16,556 bytes with the same six differences after
all 770 fields are replayed. The reduced graph's own cold rebuild agrees,
and `ResetSecondaryHostVector` remains exact at 27 bytes and three fields.
Reading the spell length once through a volatile field before or after
the span declaration makes both loads use
EDI and puts the index in ESI. Both controls retain 770 fields but shrink
to 16,488 bytes. Keep the existing bound and test its register lifetime
separately from forcing an earlier memory read. Evidence:
`.analysis/actor-last/{dispatch-with-current-movement-goal199.log,spell-length-entry-audit-goal199.log,current-movement-cold-dispatch-goal210.json,current-movement-cold-reset-goal210.json}`.

The cold reduced graph with the shared movement blend still differs only
in the six spell-entry bytes. With the native name-address order, widening the
X origin on either spawn path restores the 16,556-byte extent but still uses
frame `0x308` and moves the field sites. Capturing the encoded X as a word
likewise misses the native frame and introduces differences in other arms.
Typed frame-script payload addressing and a labelled beam-pattern join
reproduce the same 16,540-byte ordered-name control. Keep the six-byte
baseline; the useful distinction is the allocation and field placement, not
just the total extent. Evidence:
`.analysis/actor-last/{current-shared-blend-strict.json,spell-order-and-spawn-operand-epochs.log}`.

Evidence for the smaller link: `.analysis/actor-last/{dispatcher-context-scope-goal35.log,dispatcher-context-scope-strict-goal35.json,reset-host-vector-scoped-goal35.json,projected-origin-and-decoder-cursor-goal35.log}`.
