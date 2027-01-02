# Complete secondary actor state update

`UpdateSecondaryActorState` is [byte exact](#2026-12-26-updatesecondaryactorstate-is-exact)
in `update-secondary-actor-state-backlog`: all 4,230 bytes and 126 linked fields.
This is the state updater at `0x411750`, not the separate 16,556-byte
[instruction dispatcher](SECONDARY_HOST_DISPATCH.md), which remains open.
Earlier measurements below are historical checkpoints.

| Owner | Address | Full target bytes | Current result |
| --- | --- | ---: | --- |
| UpdateSecondaryActorState | 411750 | 4230 | Exact; 126 fields |
| SelectSecondaryActorTransition | 417B40 | 561 | Exact; 8 fields |
| AdvanceSecondaryMotion | 459540 | 75 | Exact; 2 fields |
| ComposeSecondaryMotion | 459590 | 215 | Source present; non-exact |
| OffsetSecondaryTimer | 459210 | 96 | Exact; 4 fields |
| ClearMissingAnimationId | 456520 | 21 | Exact; 2 fields; returns VM pointer |
| ValidateSecondaryAnimationId | 419A20 | 30 | Exact; 2 fields; returns integer 0/1 |
| SignalSecondaryAnimation | 4070E0 | 70 | Exact; 2 fields |
| ReleaseSecondaryAnimation | 4562E0 | 66 | Exact; 2 fields |
| PositionSecondaryAnimation | 4563A0 | 132 | Exact; 5 fields |
| PositionSecondaryAnimationVm | 456430 | 110 | Exact; 3 fields |
| PositionSecondaryAnimationRaw | 456330 | 97 | Exact; 2 fields |
| SecondaryGlobalStatusBits | 410780 | 28 | Exact; 1 field |
| AddSecondaryActorScore | 40CEB0 | 51 | Exact; 3 fields |
| IncrementSecondaryCollisionCount | 40BB10 | 19 | Exact; 2 fields |
| AddSecondaryCollisionValue | 40BAA0 | 95 | Exact; 11 fields (`add-secondary-collision-value-backlog`) |

### Scene displacement and graze table ownership (2026-12-13)

The updater reads the three scene displacement coordinates from the main
runtime camera at `g_MainRuntime+0x2F4/2F8/2FC`. Its difficulty-indexed graze
value comes from the separate table at `0x4A79D4`, not the laser table at
`0x4A7A68`. The cold wide contribution remains 4,125 bytes with 120 fields;
four bindings change to their native owners. After field replay only four
other bytes change in a commuted mesh addition. The entire 16,556-byte
instruction dispatcher is unchanged in this comparison. The affected exact
consumer replay has not yet finished; this is a source checkpoint, not a new
exact owner. Evidence: `state69-scene-offset-owner.txt`,
`state72-graze-callers.txt`, `state72-cold-actor-delta.log` and
`state72-cold-dispatcher-delta.log` in `.analysis/gpt-6.2-sol-dispatch/`.

## Complete large-owner flow and compiler context

State update retains4230, including nine internal alignment bytes omitted from
the sparse4221-byte Ghidra body. Independent decoding covers1108 instructions and
five returns, with no table or foreign interior entry. Source implements all of:

- Processed4000 guard/publication and13-DWORD snapshot; four pair/two vector
  tweens, motion, scene offsets, composition/clamp and per-axis outside gates.
- Conditional animation scripts, script stepping and three callback contracts;
  damage modifiers/counter, transition restarts, score and terminal effects.
- Collision/timer gates, periodic effects/counters/sound, direction-dependent
  scripts, eight animation IDs, tracking, flashing and low-life status.
- Complete mesh row/column deformation, radius/fade progression, color-byte
  conversion, normalized3D displacement, sine offsets, Z/phase updates and timers.

Original double/float constants were decoded independently, including outside
bounds-192/192/0/448, mesh32/64, radius increment2, center32+192/16, extent20/40,
color255 and phase steps. Source preserves float stores and ordered comparisons,
including NaN-sensitive mesh/outside/direction paths. It reuses the existing D3DX
normalization declaration and native imported thunk45F9BC. No alternative SDK,
approximate normalization, missing-ID guard or geometry shortcut is introduced.

Motion field18 is Cartesian speed or angular increment depending on flags, and
1C is angle: SetPolar receives1C then18. Earlier names were ambiguous. New asserted
state fields cover hit dimensions, flash frames, script-pointer slots, mesh
limit/color/phases and callback/reference types. Spell/enemy views reuse existing
MeshEffect global pointer declarations. Original class identities remain open.

Transition561 retains both life-threshold and timed-slot selection, signed UI
seconds/hundredths, frame resets, distinct script returns and global-state gates.
Tracking preserves the counterintuitive native comparison between existing and
current horizontal distances, then the tracking gate and lock-byte publication.

The initial link assigned the receiver to EAX. Real script, actor, tween,
animation, mesh and math callees recovered the native stack input without
forcing the ABI. Those early candidates used different link contexts; their
size and difference counts are not the current baseline. The wide dispatcher
context below is the baseline for the verified mesh checkpoint.

### Pair-tween calls and tracking distance (2026-12-13)

The dispatcher frontier now links the actual pair-tween producer instead of
an unresolved anchor. The four state-update call sites pass the result in
EBX and the tween in EDI. In the tracking comparison, calling `fabs` on a
promoted, float-rounded difference emits `FABS` rather than calling
`fabsf`. Rounding the result back to float preserves both native store/load
pairs per distance and the `0x41` comparison test. The candidate still uses
different registers and scratch homes there.

Before the mesh change, the wide updater was 4,077 bytes and 1,067
instructions. All 67 calls, including three indirect sites, pair in order.
The mesh checkpoint has 56 absolute fields versus 62 native when the indexed
graze-table operand is counted. Duplicate reads and staging remain open.
The complete dispatcher is unchanged after field, edge and table replay.

Native reuses the same pre-push `ESP+0x30` result home for the early pair
updates and all three later VM factories. The candidate splits the factory
results between two homes. The target aligns its stack to eight bytes and
allocates `0x5C`. An aligned local with the real LTCG scheduler and chain
registration instead gives `SUB ESP, 0x60` without realigning ESP. Making
only the scheduler opaque in a diagnostic link restores both `AND ESP, -8`
and `SUB ESP, 0x5C`. That control changes the dispatcher and reverses the
pair-tween's private register assignment. By-value pair returns leave the
same register gap. Keep the real LTCG caller context.

The pinned C2 trace isolates the decision to the call graph. The updater
enters `CgNewDoubleAlignDecision` with flags `0x400110` and local weight
218 in both controls. It leaves with `0x700110` when the scheduler is visible
and `0x580110` when it is opaque. The latter adds the local-realignment bit
`0x80000` instead of `0x200000`; the traced updater, actor factory and
dispatcher agree byte-for-byte with their ordinary links. The frame thus
cannot be inferred from scratch size alone.

Evidence: `state46-ghidra-part-{a,b}.txt`, `state57-chain-opacity.log`,
`state60-pair-return.log` and `state63-align-graph-*-observations.txt` in
`.analysis/gpt-6.2-sol-dispatch/`.

### Adding the native callers does not recover stack alignment

The initial Ghidra xref query for `0x411750` reported actor creation
(`0x410A21`) and the master tick (`0x41147`). Actor creation was already
present in the wide dispatcher family. Adding the real master tick, then its callback and
host registration with the extension loader, leaves all 4,125 masked bytes
of the updater unchanged, including `SUB ESP, 0x60` without realignment.
The tick matches all 105 bytes after replaying its two call fields when
added alone or with the callback; host registration grows the tick to 123
bytes in that diagnostic link. The dispatcher is identical to the tracked
body after replaying all 770 fields in all three links.

The missing inbound edge alone does not explain the frame. A read-only C2
trace shows that the wide actor factory inherits stack alignment and the
updater inherits it in turn (`0x400110` to `0x700110`). With the real chain
registration and a normal-COFF callback, C2 realigns the 123-byte master tick
itself. Both of the updater's callers then belong to aligned regions, so the
updater still omits its own `AND ESP, -8`. The exact script scheduler and the
radius-based Y phase change leave the decision unchanged.

Compiling the master tick itself as normal COFF for a diagnostic makes the
updater align locally (`0x400110` to `0x580110`). With the Y phase fix, the
updater is 4,242 bytes with 124 fields. Its EBP frame, EBX state pointer and
`ESP+0x10` world pointer return, but it reserves `0x6C` instead of `0x5C` and
passes the pair result in EDI instead of EBX. With the old Y-phase source,
the aligned frame was `0x64`. The 106-byte normal-COFF tick
is not a substitute for the established 105-byte `/GL` tick. The dispatcher
remains identical after all 770 fields replay.

See `c2-align-*.trace`, `resume/trace-actor-doublealign*.log`,
`resume/relink-actor-normal-master-phase-y.log`, and
`resume/actor-state-aligned-windows.txt` under `.analysis/gpt-6.2-sol-boss190/`.
The traced links reproduce every byte of the four inspected owners: actor
factory, state updater, script scheduler and dispatcher.

The retained 12-byte adapter at `0x411600` provides a third call at `0x411606`.
It is not defined as a function in Ghidra, so review its explicit span rather
than relying on the first xref list. As `/GL` support, the real adapter keeps
all 12 bytes but does not change the updater's alignment. As normal-COFF
support, the adapter takes a stack input and grows to 18 bytes; C2 sees the
updater as externally referenced (symbol flags `0x2030`) and realigns it.
Unlike the normal-master control, this preserves the real `/GL` timer call:
the master matches 105 bytes after replay of its two fields, and the pair
calls keep the native EDI tween and EBX output. The result home is still
`ESP+0x38` instead of `ESP+0x30`. The 4,274-byte updater in this diagnostic
is not exact. See `resume/native-actor-tail-adapter.txt`,
`resume/actor-adapter-pair-abi.txt`, and `c2-align-adapter-normal.trace`.

The earlier normal-master control had reversed the pair registers because
its ordinary call made `AdvanceStageTimer` take a stack input. Exposing
only the state adapter does not change the timer's ESI entry. Substituting
the maintained `StageTimer.cpp` body for the duplicate in `StageTween.cpp`
also recovers all 83 timer bytes and four fields in both warm actor graphs.
The updater and dispatcher keep the same address-masked bodies.
Evidence: `resume/actor-actual-timer-relink.log` and
`resume/actor-actual-timer-normalized-proof.txt`.

### The pair result displacement comes from stack packing

In the aligned direct-vertex diagnostic, C2 puts the 12-byte displacement,
center, and writable delta at offsets `-0x0C`, `-0x20`, and `-0x2C` from
aligned ESP before the frame allocation. The native homes are `-0x0C`,
`-0x18`, and `-0x24`. The center itself asks for four-byte alignment;
two unnamed 12-byte temporaries with eight-byte alignment share its color.
VC9 rounds the color size up before placing it. The gap propagates to the
squared-radius and pair-result colors. The latter already shares its color
with all three VM factory return buffers, so naming the results or narrowing
the pair's C++ scope does not fix the displacement.

Changing the center's initial snapshot into a separate variable moves the
aligned color to the beginning and reduces the frame to `0x64`, but leaves
the pair at `ESP+0x38`. Sharing the local/offset tween result also gives
`0x64` with the same pair home. Neither reproduces the native vector homes.

Moving each by-value `StepStageVectorTween` call behind a diagnostic
out-parameter wrapper removes both unnamed temporaries from the updater.
The center and squared-radius colors move to `-0x18` and `-0x30`, and the
tween results share the center color, as in the native storage layout.
The frame is still `0x64` and the pair still starts at `ESP+0x38`, since
scalar scratch extends the bottom of the frame. The wrapper also changes
the call target, so it is not a source candidate. Test the actual vector
tween return contract next without changing its exact producer or callers
on the strength of this control alone.

Evidence under `.analysis/gpt-6.2-sol-boss190/`:
`c2-actor-stack-direct-vertex.trace`, `c2-vertex-center-snapshot.trace`,
`c2-vertex-tween-out-control.trace`, `resume/actor-direct-vertex-factory-homes.txt`,
and `resume/actor-tween-result-storage.log`. The traced links reproduce
the full updater and dispatcher bodies.

A non-POD return type provides a by-value alternative to the wrapper.
In the warm link, a three-float class derived from `CameraVector` with
an inline converting constructor removes the same caller-side vector
copies. The class-returning producer has four byte differences in mode 17:
VC9 reverses the Y and Z additions to the second control vector. A separate
inline vector addition with X written `right.x + left.x` and Y/Z written
`left + right`, called with target then control, restores all 883 producer
bytes after replaying the four fields. This holds with both angle contexts.

With the established `/GL` angle, the aligned updater is 4,214 bytes and
still uses `ESP+0x38` rather than `ESP+0x30` for the pair result. The C2
trace now matches the native frame-relative vector and pair homes, but
ends at `-0x60` with the last four-byte scalar color. Removing one color
would let the three saved registers and locals fit the native aligned
frame. Neither a word alpha nor a conditional-expression alpha removes
that color. The dispatcher
retains all 195 selectors and the identical body after replaying 770 fields
(174 masked / 200 strict differences). The normal-COFF angle control instead
grows the dispatcher to 16,588 bytes. Keep the class as a diagnostic until
its real type and exact-caller impact are resolved; the canonical tween
producer has not changed. See `c2-actor-stack-class-return-gl-angle.trace`,
`resume/actor-class-tween-replay{,-gl-angle}.log`, and
`resume/actor-tween-class-gl-dispatch-digest.txt`. Grouping the two phase
seeds in a `SecondaryVector2` puts the pair result back at `ESP+0x30`, but
only by inserting a separate eight-byte phase color above it. The frame
remains `0x64`; the angle and scalar slots still differ. See
`c2-actor-stack-class-phase-pair.trace`.

### Direction-dependent animation replacement

TH10's direction selection initializes the script offset before the velocity
comparisons and switches on the previous direction. In TH11's aligned updater
this restores the native zero initialization in EDI, the LEA for `-1`, and
the case order. Passing the old ID as an `AnimationVmId` value read from the
slot lets EDI keep the script offset across the two calls; passing the word
through the converting constructor instead keeps the slot address in EDI
and spills the script offset. The typed read also restores the one-instruction
stack push. The byte flag test and naming the factory result each recover
another instruction in this window.

The combined byte test and factory result local match 48 of 62 native
instructions after masking addresses and branch destinations. C2 shrinks
the alpha color from four bytes to two once the script offset lives in
EDI; total packed locals go from `0x60` to `0x5E`, so frame alignment
still rounds the reservation to `0x64`. Evidence:
`resume/actor-direction-byte-result.log` and
`c2-actor-stack-direction-register.trace` under `.analysis/gpt-6.2-sol-boss190/`.

### The shared Y-step constant restores the native frame

An externally defined, non-volatile `const double` for the Y-wave step
keeps VC9 from hoisting the radius subtraction and normalization out of
the vertex loop. Direct Ghidra found the same double at `0x497FB8` used by
this loop, two stage-camera calculations, and a laser angle comparison.
The warm definition has the same eight bytes. Unlike the old, incorrect
Y recurrence, this control still uses the pre-growth radius.

Combined with the class-returning vector tween and direction changes,
the updater now self-aligns with the native `0x5C` reservation and uses
`ESP+0x30` for the pair output. C2 packs `0x5A` bytes of locals; the
invariant Y argument no longer conflicts with the mesh's live scratch.
The two-FPU-call back edge now has the native sequence, except the radius
and Y-phase homes are swapped (`ESP+0x24` and `ESP+0x28` before pushes).
The point cursor and falloff homes are also swapped. Declaration order
alone did not change the frame or extent.

This is a 4,203-byte warm diagnostic for the 4,230-byte owner: 124 fields,
all 67 calls in native order, and 823 of 1,108 address-masked instructions
matched within call windows, up from 700 in the direction control. The
full dispatcher is identical after replay of 770 fields, with all 195
selectors and the same 200 strict residuals. The read-only C2 trace
reproduces both complete linked bodies.

Evidence under `.analysis/gpt-6.2-sol-boss190/`:
`c2-actor-stack-y-external-const.trace`, `resume/native-mesh-y-step-constant-xrefs.txt`,
`resume/actor-y-external-const-byte-proof.txt`, and
`resume/actor-y-external-const-windows.log`. The main source still uses the
literal; the external constant and alternate vector return are not promoted.

The same data boundary works on the current 89-byte dispatcher family,
without changing the angle helper's compilation lane. An inline definition
with an out-of-line `NormalizeAngle` call does not, by itself, stop the
hoist. Reading the real double through normal-COFF data restores both
normalization calls to the inner-loop backedge; the linked field reads the
same eight bytes as `0x497FB8`. The frame shrinks from `0x68` to `0x60`,
not yet the native self-aligned `0x5C`, and the body is 4,125 of 4,230 bytes.
The dispatcher retains all 195 selectors and the same full-body digest
with 770 fields replayed. See
`.analysis/dispatch-child/actor-mesh-{angle-summary,shared-step,shared-step-strict-dispatch}.log`.

The four pair-tween calls in the 4,203-byte control occupy their native
offsets.
In the first 266 bytes, replay of all six call fields leaves only the
processed-guard branch displacement at `+0x1C`. Beyond that, naming the
local and offset motion receivers across the vector-tween/advance and
compose branches improves the complete window comparison to 846 of 1,108
instructions, with the frame and pair home retained. Inlining the vector
difference as a separate expression reduces that to 827. The named-motion
control still has 124 fields and all 67 calls; its dispatcher retains 195
selectors and 200 strict differences. See
`resume/actor-y-external-const-pair-prefix.txt` and
`resume/actor-motion-tween-frame-windows.log`.

### The animation-ID loops share a home with the mesh Y phase

Native `ESP+0x24` holds the local-motion receiver across the tween calls, the
remaining count in both animation-position loops, and finally the Y phase.
The aligned warm control spills the receiver at `ESP+0x2C` and reuses the
count's slot for radius, leaving Y phase at `ESP+0x28`. The mismatch is
already visible before the mesh. TH10's common cursor and count are a
better lead than moving the mesh declarations again.

Passing the existing ID class through a typed cursor still builds an argument
slot before `PositionSecondaryAnimationRaw`. A scalar ID removes that slot
but shrinks the callee to 86 bytes. A plain one-word struct replays all 97
callee bytes and both fields in the warm graph. Reading the struct directly
from the ID array restores the push in ECX and matches the 18-byte loop from
`0x412010` through the back edge after replaying its call. There is one extra
alignment byte before the loop. The whole updater is still 4,171 bytes and
has more damage-window differences. The dispatcher retains 200 strict
differences after all 770 fields replay.

Sharing the animation count and mesh phase through a scratch union restores
`ESP+0x28` for radius and `ESP+0x24` for Y phase with the `0x5C` frame. VC9
moves the count to `ESP+0x14` and expands its decrement. Both variants retain
the exact 70-byte death window and pair all 124 emitted field roles. See
`resume/actor-stack-mesh-home-windows.txt`,
`resume/actor-raw-animation-exact-loop.txt`,
`resume/actor-raw-animation-loop-replay.txt`, and
`resume/actor-word-call-death-window.txt`.

### Real damage and transition callees recover the death branch

Replace the unresolved damage, collision, transition, animation script,
thread reset, counter and effect-finish calls with their maintained bodies
in the aligned diagnostic. The frame stays `0x5C`, and the all-owner score
rises from 848 to 865 of 1,108 address-masked instructions within call
windows. The real counter, script change, auxiliary-thread release and
main-thread reset each retain zero differences after their fields replay.
The transition selector still has one field at a different offset.

Use a bitwise `&` between the two pure Boolean death tests (depleted counter
and the inhibit flag clear). VC9 emits the native `SETLE`, `SHR`, `NOT`,
`AND` and branch, instead of the two branches from `&&`. Combined with
named frame deltas and the first spell-pointer snapshot, the warm updater
matches the entire 70-byte death-and-return window, with both calls replayed.
The complete updater is still non-exact: 4,171 bytes and 884 of 1,108
matched instructions in the call-window diagnostic. The dispatcher still
has 200 strict differences after replaying its 770 fields.

The real effect-finish body is 156 bytes with six register-byte differences
after all eight fields replay. Three of the differences follow the drop
allocator's private ABI: the native caller sends position in EAX and kind
in ECX; the warm link chooses the reverse. Adding the maintained item,
laser, and clearing callers does not change that assignment. Routing all
21 native call sites through a TH10-style item-manager member, across the
16 maintained caller TUs, retains the same six residual bytes and the
851-byte allocator extent. The reduced member links specialize constants
and misstate the real ABI. See `resume/native-spawn-drop-callers.txt` and
`resume/actor-drop-member-all.log`. A normal-COFF split for the
reference-status predicate is also worse for the updater; keep its existing
linked body.

Evidence: `resume/actor-real-damage-graph.log`,
`resume/actor-real-damage-producer-replay.txt`, `resume/actor-death-window-replay.txt`,
and `resume/actor-damage-source-dispatch-strict.log` under
`.analysis/gpt-6.2-sol-boss190/`.

### Put the zero flash count first

Putting the zero-count flash path before the decrement path moves the HUD
flag load past both sound calls, as in the target. In the first 160 bytes of
this block, after replaying the spell pointer, the only four differing bytes
are branch displacements into the still-different threshold and decrement
tails. Replacing the numerical threshold selection with TH10-style repeated
flag-word tests restores the separate comparisons in both tails. Put the
zero-modulo idle path before its clear-bit alternative. The warm aligned
updater now matches the entire **425-byte flash block**, including both sound
calls, both spell-pointer fields, and the HUD-pointer field. Its complete
owner is 4,202 bytes with the native `0x5C` frame and 958 of 1,108 matched
instructions in the call-window diagnostic. The 4,218-byte scratch/ID
combination retains the full flash block but matches fewer instructions
elsewhere. See `resume/actor-flash-th10-full-window.txt` and
`resume/actor-flash-word-combine-replay.txt`.

The 4,202-byte flash control emits 124 of the 126 native field roles. Both
missing loads are in the second damage gate. Testing bit 0 of the saved
spell flag word in both gates, instead of saving the already-masked result,
restores the second test and the enemy-pointer reload. The 4,218-byte
variant keeps the `0x5C` frame and all 32 bytes of the reference-status
predicate. C2 keeps the spell pointer in EDI, however, so the second gate
still does not load it from the global. Changing the spell layout view does
not change that result. See `resume/actor-two-guard-mask-assembly.txt`.

The native enemy and spell globals have separate lifecycle writes; the
reviewed references show no address escape. Retaining the real auxiliary,
spell, and player lifecycle writers together in the aligned link still
leaves 125 of 126 roles. The native status predicate has one direct caller.
A normal member, const member, or explicit player receiver all compile back
to the same 32-byte singleton load and predicate, but do not restore the
late spell load. See `resume/actor-damage-global-xrefs.txt`,
`resume/actor-real-singleton-writers.log`, and
`resume/actor-reference-status-receiver.log`.

A volatile diagnostic can restore both second-gate pointers. The missing
field then moves to the first gate: C2 reuses the earlier reference pointer
to check its flags after the status call. Explicitly reloading that pointer
restores all 126 roles. This alone is not a source fix: the late spell load
changes VC9's stack packing. The read-only trace shows a 12-byte tween
return sharing the eight-byte-aligned squared-radius slot. Reserving one
caller-owned vector for both tween results and the mesh center removes
that conflict and brings the frame back to `0x5C`.

The combined 4,202-byte diagnostic preserves the exact 425-byte flash
block, replays the 883-byte class-returning tween and its four fields, and
leaves the dispatcher body unchanged. In the mesh, write the normalize call
in each alpha branch so VC9 can merge the call while retaining separate
argument setup. Reuse one float for the squared distance, remainder, and
falloff. Together these recover the native push order in the alpha tail and
raise the all-field diagnostic to 4,210 bytes and 935 of 1,108 matched
instructions in call windows. The magnitude slot and other stack homes
still differ. See `resume/actor-damage-first-reference-role.log`,
`resume/actor-full-field-window-replay.txt`, `resume/actor-all-fields-mesh-scratch.log`,
and `c2-actor-stack-flash-all-fields.trace`.

Put the squared radius inside the column loop. VC9 hoists it just past
`columns > 0`, feeds the first iteration directly from x87, and reloads
from the double slot on the backedge, as in the target. This also restores
`ESP+0x18` for the point and `ESP+0x14` for falloff. A reference to the
post-reset world position keeps ESI as the base of all three center loads.
Together these changes give a 4,208-byte diagnostic with 945 of 1,108
matched instructions in call windows and all 126 fields paired. The row
check and the first displacement copy still schedule differently.

The direct word-ID variant also replays the 18-byte raw animation loop,
alongside the 70-byte death window, 425-byte flash block, and exact
883-byte tween body. Sharing the loop count and Y phase instead recovers
the mesh radius home `ESP+0x28`, but moves the point to `ESP+0x1C` and
loses the raw-loop match. Extending the shared slot to the early motion
receiver produces the same body; separate count/phase locals reach the
same 4,224-byte extent with slightly better call-window matches. An
explicit three-float scale or publication copy grows the frame to `0x64`
or `0x74`, so it does not explain the target's Z multiplication in the
`0x5C` frame. See `resume/actor-mesh-full-center-row-snapshot-windows.txt`,
`resume/actor-mesh-combined-small-windows.txt`, and
`resume/actor-mesh-combined-vector-triple.log`.

The clean flash-only cold build reaches 4,181 bytes in the real dispatcher
family, leaves the replayed dispatcher body unchanged, and passes all 27
affected exact units. The recorded source-only backlog used an older
artifact (4,223 bytes / 3,472 masked differences). A fresh baseline of the
maintained source gives 4,224 bytes / 3,434 differences. The flash candidate
still regresses this context: 4,256 bytes / 3,503 differences, including
269 previously matching offsets. None of the six proper subsets preserves
the recorded residual set either. See `resume/flash425-affected-cold.log`,
`resume/flash425-backlog-fresh-delta.txt`, and
`resume/actor-flash-backlog-subsets.log`.

Evidence under `.analysis/gpt-6.2-sol-boss190/resume/`:
`actor-flash-zero-first-prefix.txt`, `actor-damage-fields-flash-zero-first.txt`,
`actor-damage-fields-combined-source-normal-reference.txt`, and
`actor-flash-zero-first-dispatch-strict.log`.

### Mesh staging (2026-12-13)

Before `ResetStageMesh`, the native updater copies the world vector into
three consecutive floats. It rereads all three coordinates after the call
to form the deformation center. Keeping those two phases in the source
restores both sets of stores. The distance test now reads a rounded
three-axis displacement separately from the writable vector passed to
`D3DXVec3Normalize`; the center and writable vector recover their native
`ESP+0x50` and `ESP+0x44` homes.

The cold reset-to-normalize interval grows from 503 to 530 bytes (549
native). The full owner grows from 4,077 to 4,125 bytes, retaining all 67
calls and a 120-field inventory. It uses a `0x60` local frame without
realigning ESP; the normalized Z component's scale store is still absent. See
`state62-cold-mesh-window.log` and `state62-cold-updater-owner.log`.

### Mesh Y phase uses the captured radius after the first vertex

The native updater seeds the local Y phase from actor `+0x162C`. Each vertex
then replaces it with `NormalizeAngle(radius - step)`, using the radius read
before the mesh-growth check. This is not a recurrence on the previous Y
phase: `0x41227D` saves the radius at `ESP+0x28`, `0x412687` loads that same
slot, and `0x4126A7` writes the new Y phase at `ESP+0x24`. The persistent
actor phase still advances from its own field after the mesh loops.

The corrected source gives a 4,151-byte cold wide owner with 67 calls and
120 linked fields. All 26 affected exact units pass in 22 contexts. The
cold dispatcher retains all 195 destinations and an identical full body
after replay of its 770 fields. VC9 hoists the radius-based `NormalizeAngle`
call to the inner-loop preheader, whereas the native call stays at the back
edge. The real angle normalizer compiled as normal COFF keeps the call at
that edge, but also grows the dispatcher to 16,588 bytes in the same link.
See `state-native-mesh-phase.txt`, `actor-phase-y-cold-owner.txt`,
`actor-phase-y-cold-affected.log`, `actor-phase-y-cold-dispatch-offsets.txt`,
`actor-phase-y-loop-placement.txt`, and `actor-state-world-and-homes.log` in
`.analysis/gpt-6.2-sol-boss190/resume/`.

In the aligned diagnostic with the normal-COFF angle helper, address the
mesh color channels directly on the vertex view rather than through a
separate byte pointer. VC9 then keeps ESI as the vertex base, uses it for X,
Y, Z and alpha, and advances only that vertex cursor. The same change
through an intermediate channel reference does not recover the lifetime.
The complete contribution is 4,231 bytes and still has stack-home and x87
operand differences. See `actor-mesh-color-owner.log` in the same directory.

### Motion composition's nested quantization receiver

The current wide family gets the native EBX receiver, separate Cartesian
and polar returns, and `0x1C` local frame for `ComposeSecondaryMotion`
(`0x459590`). Its full PDB body is 213 bytes versus 215 native. Both calls
to the normal-COFF quantizer push EBX instead of copying EBX to ESI. The
ellipse angle also rounds through `ESP+0x14` rather than `ESP+0x10` before
normalization; in the polar tail, X and Y publish earlier than in the
target. The `/GL` aligned quantizer recovers all 99 of its own bytes but
grows the composer to 226 bytes and displaces all dispatcher selectors.
An unaligned `/GL` quantizer control leaves the dispatcher unchanged and
recovers the 215-byte composer extent, but the composer still differs at
28 offsets after pairing all seven fields, and the quantizer shrinks to
88 bytes. Keep the accepted quantizer source. The narrow quantizer context
keeps all 99 bytes but emits a 231-byte stack-entry composer. Real member
receivers and a motion-reference parameter leave that code unchanged, so
changing only the declaration does not recover the native EBX entry.
See `native-compose-and-advance.txt`, `compose-wide-candidate.txt`, and
`actor-compose-abi.log` in the same evidence directory, and
`.analysis/dispatch-child/compose-narrow-receivers.log` for the narrow controls.

The rebuilt `SecondaryPlayerControllerHelpers` composer agrees with the saved
world link over all 213 bytes and seven field roles after rebasing. The helper
link anchors `SetPolar`, but the world link uses its real body. Both use a
normal-COFF quantizer. The rebuilt `DrawAnimationVm` link uses the 99-byte ESI
quantizer (all five fields match), but its composer takes the receiver on the
stack. The stack ABI accounts for all eleven extra composer bytes: five at
entry and three at each return. The remaining 195 bytes have no net growth,
though the position stores still move. Keep the quantizer and composer ABIs
separate when testing real callers.
Evidence: `.analysis/player-controller-next/{compose-live-donor-budget-goal113,quantizer-caller-and-callee-goal114,compose-ltcg-quantizer-byte-budget-goal115}.log`.

## Pointer-return correction and exact helpers

The21-byte456520 helper returns the VM pointer in EAX: the complete state caller
immediately dereferences VM3B0. The earlier "no boolean promise" description was
insufficient. Separate30-byte419A20 returns full integer0/1. Both clear a missing
ID and use the complete79-byte lookup. The initial probe always passed the global
renderer, allowing LTCG to remove that lookup parameter and six-byte caller load.
An independent variable renderer input retains both real inputs; complete21/30/70
then agree naturally. Receipts capture this explicit context, without a fabricated
target calling convention. Event70 writes only word37C=1 and propagates when
marker18 is null. Release66 marks04000000; raw position97 includes three native
alignment bytes. Later ID-value work closes release66 and
raw position97. Later pointer capture before position publication also closes
complete direct110 and offset132; see [ANIMATION_VALUES](SECONDARY_ANIMATION_VALUES.md).

Advance75 retains the real FSINCOS-member and angle-normalizer boundaries.
FSINCOS30 remains source-open; no sin/cos substitute is invented. Quantizer99
and rotation86 now have complete non-exact source; real VC9 CRT floor identity
is independently established. See [SECONDARY_PAIR_MATH](SECONDARY_PAIR_MATH.md).
Variable timer96 remains96/6, differing only in near-one FLD/FADD scheduling. Compound and reversed
addition spelling do not close it; no precision/volatile/ABI workaround is used.
Score51 preserves signed-truncated input/10, wrapped addition and signed cap at
999999999, without lower clamping or overflow saturation. Direct global assignment
recovers51/0 from50/29. Count19 increments only below99999999. Value95 wraps/caps
at13000, gates only scale initialization and stores current10/fraction10/previous9;
its private EAX/native stack-input gap remains open. No generic timer reset adds
unobserved stores.

## Wider review and selected cold proof

Twenty-one complete owners were decoded, thirteen newly reviewed. New reviews
cover damage1579, collision244, positional sound148, effect457, FSINCOS30,
timer96, event70/release66/direct position110/raw position97 and three counters.
Full650-limit damage export replaces the bounded prefix:510 instructions/two RET8,
256-record/32-record collision paths, callbacks, animation/damage transitions,
nonlinear accumulation and score cap. Sparse1566 omits13 alignment bytes. Effect457
covers eleven random count buckets and a48-byte count-storage clear. Full flow,
returns, neighbors and incoming references are checked. Engine callers and generic
math/queue patterns do not independently establish authorship.

Independent exact bindings: Advance REL32 at27/66 to459AA0/458ED0; ID/event helpers
DIR32 at4 to4C3268 and REL32 at10 to4561E0; status DIR32 at1 to4A8D6C; score DIR32
at10/32/40 to4A56E4; count DIR32 at2/14 to4A5754. All14 fields and every byte pass
unique public primary-TU ownership, current source/header/support/tool/producer/
PE/MAP/PDB receipts and exhaustive replay.

Cold replay passed7 new and7 directly affected prior units across seven contexts. Actual receipt dependencies select the old actor
lifetime/thread/pair families and ordinary12-byte adapter. Common script/stage/renderer headers are
unchanged; no full cohort or unrelated family replay. The first13-unit pass preceded correction of the declaration header
comment that still called state source-open. Because receipts bind complete
header hashes, that correction requires the final14-unit selected replay; no
old receipt is relabeled. Source froze again before those cold builds. Oracle/build tools are unchanged; no broad
behavior or infrastructure suite ran.

Later complete damage1579/collision244/sound148 source, the124-byte special
dispatcher correction and four new exact helper proofs are recorded in
[SECONDARY_DAMAGE](SECONDARY_DAMAGE.md).

## Complete 457-byte actor effect emission boss (2026-11-12)

`src/SecondaryActorEffects.cpp` now reconstructs the complete original
`EmitSecondaryActorEffects` at `0x4101D0..0x410398`, rather than just the
short emitter/callback leaf. The hash-attested native body is **457 bytes,
122 instructions, seven calls and one RET4**, and its real incoming edges
come from the 58-byte effect-reset entrance and the actor finish path.

The source uses the full unsigned 32-bit `RandomNext32` from the original
text RNG, taking care to store float intermediates before double scaling.
It generates an initial polar angle, then loops over **eleven** 32-bit
count buckets at effect+4, uses the independent two-component elliptical
`SetPolar` helper at `0x419BB0` with the configured width/height, applies
a randomized scale to an XYZ around the originating actor position, and
passes the category, all-ones color, fixed signed angle and 2.2f speed to
the real `SpawnSecondaryPlayerDrop` at `0x424230`. It advances the angle
through `NormalizeAngle` at `0x458ED0` using a second random sample on each
iteration. The final `memset` clears **0x30 bytes**, including the extra
physical count field outside the eleven emitted buckets. The implementation
does not add caller checks, alternative RNG distributions or shortened loops.

Three independently scoped pinned VC9 `/GL` PE/MAP/PDB source contribution
links were compared. With both original math producer TUs and the natural
polar helper, the candidate is **436/457 bytes, 122/122 instructions, 7/7
calls and native RET4**, with 24 candidate relocation fields. The opaque
context is **442/457, 121 instructions**, while the partial real-math context
is **427/457, 118 instructions**. None has zero exhaustive byte differences;
**this is source coverage, not strict exact credit**. The polar helper's own
original 30-byte extent and the real 58-byte reset caller are tracked
separately. Bounded reproduction:
`.analysis/probe-secondary-actor-effects-20261112.py` and the corresponding
`.analysis/secondary-actor-effects-20261112.log`; independent public caller:
`probes/secondary-actor-effects-context.cpp`. Full cold replay was not run.

## Full 58-byte effect-reset gate (2026-11-12)

`src/SecondaryActorEffectReset.cpp` now maintains the complete native
`ResetSecondaryStateWithEffect` at `0x410190..0x4101C9`. It checks the
record's leading ID and, only for positive IDs, invokes the real
`SpawnSecondaryPlayerDrop` at `0x424230` with its original color `-1`,
angle `-1.5707963705062866f` and speed `2.200000047683716f`.
It then **always** calls the full 457-byte `EmitSecondaryActorEffects`
at `0x4101D0`, finally zeros the ID, preserving the native one-RET owner
and both calls without inventing a buffer guard or an alternate effect.
The original private ESI/EAX/EDI allocation is compiler-owned.

Focused pinned VC9 `/GL` gives **57/58 bytes, 19/18 instructions and
2/2 calls** with an opaque emitter. Adding the real emitter and x87 math
producers yields **60–65/58** or **63/58**, still with two native calls.
A separate bounded link includes the actual `SecondaryActorInstructions.cpp`
interpreter as the *producer* of case 0x149 and compares the whole reset
owner; it does not close the private callee/caller allocation gap.
The current source is **non-exact**, not included in the strict match ledger.
Diagnostics: `.analysis/probe-secondary-actor-effect-reset-20261112.py`,
`.analysis/probe-secondary-actor-effect-real-parent-20261112.py` and logs;
independent public caller `probes/secondary-actor-effect-reset-context.cpp`.
The duplicate untracked scratch owner was reconciled into this single source.

## Complete 30-byte elliptical polar math leaf (2026-11-12)

The 457-byte effect emitter's real dependency at `0x419BB0..0x419BCD`
is now independently mapped to `src/SecondaryEffectPolar.cpp`, with a
bounded physical `SecondaryEffectPolarVector` of two 32-bit floats.
The original 30-byte/11-instruction native owner reads angle, ellipse
width and height from the stack and writes `cos(angle)*width` and
`sin(angle)*height` through its ECX receiver. Direct hash-attested Ghidra
and PE/Capstone verification find one incoming caller from `0x410251`,
**no interior foreign reference**, and `RET12`; following CC padding is
excluded. No original nominal class or authored origin is inferred.

The original uses one x87 **`FSINCOS`** to compute both components from a
single argument. Ordinary VC9 `/O2` C++ with `cos`/`sin` and the observed
three-float member signature compiles to a **56-byte** normal-COFF owner
with separate `__CIcos`/`__CIsin` references; `/fp:fast` reduces it to a
**26-byte** owner using separate `FCOS` and `FSIN`, but not the native
`FSINCOS`. Neither is byte-exact. The source retains natural math and the
complete owner; no forced x87 assembly, injected bytes or false strict
credit is introduced. Its bounded diagnostics are
`.analysis/probe-secondary-effect-polar-20261112.py`, together with the
local compiler-option probe objects in the ignored `build/probe` tree.
The full actor interpreter producer for the 58-byte reset owner is also
available as `probes/secondary-actor-effect-real-parent-context.cpp`.

## 2026-12-11: separate slot discovery and selected transition

The 417B40 life and time scans now retain their own indices and resolve
the selected slot independently, with an explicit control-flow boundary
for each successful search. The life return reindexes the script field
against the manager, as native. The threshold, timer and spell-state
semantics remain unchanged. Independent VC9 RTM /GL cold compilation
produces 554 bytes and 153 instructions (previously 521/143, native
561/150); exact comparison rejects the full extent. The native signed
division, private register allocation and field replay remain open.
Five additional scan/remainder forms were compared; none was retained
merely for its length. Two affected exact units (vector copy and effect
snapshot reset) passed; the other four are pending. Evidence:
.analysis/gpt-web-20261211-continue/transition-trials*.log,
transition-cold-disasm.txt and transition-affected-copy.log.

### Shared signed quotient and remainder

The native 417B40 timer path performs one signed IDIV by 60, uses its
remainder times 100 and computes the final division by reciprocal
multiplication. Reuse the caller-owned `div_t`/const-reference-divisor
idiom already proved in SecondarySpellRecordChecksum.cpp. The 534-byte
independent cold contribution now has one IDIV and the native arithmetic
sequence (145 instructions versus native 150). The previous 554-byte
candidate independently synthesized quotient and remainder. Register and
scan allocation still differ; no exact or size-only improvement claim.
Two copy/snapshot exact consumers passed scoped replay; four remain.
Evidence: .analysis/gpt-web-20261211-resume3/transition-pair*.log,
transition-cold.txt and transition-affected-copy.log.

### Paired signed frame-time division

The native timed transition computes quotient and remainder with one IDIV,
then scales the remainder by 100 and divides it by 60 using the signed
reciprocal sequence. A force-inlined ordinary C++ quotient/remainder
helper taking the divisor by const reference recovers that IDIV and
removes the candidate's quotient-to-remainder reconstruction. The
selected cold owner is 534 bytes/145 instructions versus native 561/150.
The preceding 554-byte form was closer in extent but used the wrong
division sequence. The copy and snapshot exact consumers passed their
scoped cold replay; four other affected exact units remain pending.
Evidence: .analysis/gpt-web-20261211-resume3/transition-cold.txt,
transition-pair*.log and transition-affected-copy.log.

### Exact variable-step timer (459210)

The 96-byte variable-step timer now reproduces the near-unit-scale
branch's fraction-first x87 load and amount addition. Explicit ordered
reads through const volatile references preserve this order; the wide
sum retains the existing final float store, without introducing a
rounding intermediate. The other branch retains the native float
rounding of scaled amount. All four native fields (two constants and
two truncation calls) replay with zero differences. The same cold
context preserves AdvanceSecondaryMotion and the three timer-offset
wrapper contexts pass. The other 72 existing shared-source exact units
remain pending. Evidence: .analysis/gpt-web-20261211-resume5/
timer-strict.json, timer-cold.log and timer-wrapper-cold.log.

### Effect emission coordinate publication (2026-12-11)

Native 4101D0 writes the ellipse to the XY words of the eventual drop
position, multiplies each component by the random scale and rounds to
float before adding the world origin. The maintained source now uses
one real CameraVector with the existing two-float polar view, not two
independent temporaries or a fused scale/add expression. The pointer
walk retains the eleven native count buckets and the full 48-byte
clear. With real generic RNG, normal-COFF polar and drop producers the
cold primary owner is 457 bytes/123 instructions/seven calls/RET4,
with native 0x1C frame (previous isolated body 436/122). The drop
call ABI, first-loop initialization scheduling and complete field
replay remain open; equal extent is not exact. The two copy/snapshot
consumers passed; fog tween, debug-script load, joystick binding and
scene clear remain pending. Evidence: .analysis/gpt-web-20261211-resume6/
effect-vector.log, effect-cold-disasm.txt, effect-affected-copy.log.

### Timed slot scan and shared transition miss (2026-12-11)

The 417B40 transition's timed scan now walks the frame-limit word of
each 16-byte slot, using the enclosing array's object representation
and the actual field offset. It reindexes the selected life/frame
fields after HUD publication and reads the selected frame script at
the final return. Both timed-miss paths share the native failure exit.
This restores the independent timed scan, native zero-register stores,
signed quotient/remainder sequence, manager-relative selected-slot
accesses and the second timer initialization. The complete cold primary
owner is now 560 bytes and 150 instructions (previous534/145, native
561/150); 128 of150 instruction keys align, including register and
base-relative operands. Exact extent, remaining register scheduling
and full field replay are still open. The copy/snapshot exact consumers
pass; four other contexts remain pending. Evidence:
.analysis/gpt-web-20261211-resume11/transition-{safe,final-trials}.log,
transition-cold-disasm.txt and transition-affected.log.

### Exact actor life/time transition (2026-12-11)

Direct indexed life-threshold accesses preserve the life index in EAX
and selected slot in EDX, as in the native 417B40 owner. Initializing
each scan index before forming the scan pointer recovers both original
loop-entry instruction sequences. The complete 561-byte / 150-instruction
cold primary owner now matches with all eight independently reviewed
DIR32 fields. The two copy/snapshot exact consumers also pass; the four
other affected consumers remain pending. Evidence:
.analysis/gpt-web-20261211-resume12/transition-strict.json,
transition-cold.log, transition-affected.log and transition-init.log.

### Effect emitter loop initialization and real drop callees (2026-12-11)

The 4101D0 emitter initializes the category index before the count
pointer, restoring the native order of the two stack writes. Its
canonical frontier now links the actual drop producer's animation,
sound and laser caller dependencies. This recovers the three-register
RET12 drop-call boundary in place of the earlier two-register RET16
control, although EAX and ECX still carry the opposite operands. The
whole cold emitter has native457 bytes,122 instructions, seven calls
and frame0x1C; 116/122 operand-sensitive instruction keys align.
The 27 candidate address fields still require complete binding replay.
Copy/snapshot exact consumers pass after both drop and emitter changes;
four other shared consumers remain pending. Evidence:
.analysis/gpt-web-20261211-resume15/emitter-context.log,
emitter-cold-disasm.txt, emitter-strict.txt and emitter-affected.log.

### Retained auxiliary effect motion owner family (2026-12-14)

The independent auxiliary-effect update at 40E4A0 reads the motion record
at VM+400, calls 40E990, and copies the resulting position to VM+3E8.
The sibling setup at 40E4E0 allocates a 0x34-byte record, copies all thirteen
words from its input, stores the new allocation and initializes the VM
position. The allocation and the advance/compose calls independently identify
the same SecondaryMotionView layout used by the actor motion owners.
The scoped natural C++ link reproduces the complete 44-byte update and
64-byte setup, with one reviewed REL32 each. The real 96-byte 40E990
advance-plus-compose owner is restored as source, not yet exact: the
100-byte contribution dynamically aligns ESP, whereas native reserves
eight bytes and saves EBX. Both motion modes, all four call sites and
the two return paths remain present. Separate angle locals, an aligned
local and alternate independent caller sequences failed to close the
frame gap. Original nominal class and TU ownership remain indeterminate.
Evidence: `.analysis/gpt-web-20261214c/aux-motion-build.log` and
`aux-motion-final-cold.log` in the same directory.

The four retained scene-state entries at 406840, 407620, 407650 and 4106B0
now pass cold exact replay (15/16/18/18 bytes). The first tests the enemy's
active field, the second sets the player's damage mode, and the latter two
read the same player flag bit. The original physical global roots and all
four linked fields are verified; nominal ownership is undetermined.
Evidence: `.analysis/gpt-web-20261214aa/scene-flags-cold.log`.

The independent actor effect-control entries at 410150, 4103A0 and 4103C0
now have exact 17/26/17-byte owners. The size setter stores the two float
fields, the initializer clears the whole 0x3c-byte record before setting
both dimensions to 32, and the counter reset clears all twelve words at
+4..+0x33. The two memset calls and float constant are independently
bound; all three pass cold replay. Nominal ownership remains unknown.
Evidence: `.analysis/gpt-web-20261214ae/effect-controls-cold.log`.

Five independent scene-control entries now pass cold replay: resume both
present chains (40DFF0, 30 bytes), read spell bit 3 (4107E0, 18), read stage
completion (41F750, 18), set player bit 2 (407630, 28), and unsigned random
remainder (448FD0, 16). Their four linked fields bind the maintained global
owners and RandomNext32. Original nominal ownership remains unknown.
Evidence: `.analysis/gpt-web-20261214af/state-cold.log`.

### Independent player and HUD state entries (2026-12-14)

Nine retained owners now match their complete extents: 406170 tests the spell
age, 407610 reads the player damage mode, 408350 returns the actor animation
file, 410680 locks actor tracking, 410710 tests the HUD dialogue pointer,
419FF0/41A000 read the HUD marker and retained file, and 41A010/41A040 set HUD
state bits. The bit-4 setter also clears the separate word at +4454, as in the
stage-clear path. They use the existing physical player, spell and HUD views;
unknown original class ownership is not inferred. The two ECX predicates use
ordinary fastcall declarations with a separately compiled caller. The scoped
cold replay passes all nine owners, including seven DIR32 fields and 122 total
bytes. Evidence: `.analysis/gpt-web-20261214-next2/state-leaves-cold.log`.

### Retained actor, input and selection operations (2026-12-14)

Fourteen independent retained entries in the actor and HUD ranges now have
complete natural C++ owners in `RetainedActorInputQueries.cpp`. They read the
master's actor count, program and subroutine count, test the effect ID, access
pressed/released masks, snapshot the selection and enable wrapping, clear
three physical words, return the counter and tracked actor, and access HUD
reset and flag fields. The three master root bindings replay exactly. The
original nominal type of the cleared three-word storage is not established;
integer stores reproduce the native operation without asserting a float
vector. A value-first reset setter and real dynamic LTCG callers recover the
native private register interfaces. All fourteen cold strict comparisons pass
in one scoped context, including all owned bytes and fields. Evidence:
`.analysis/gpt-web-20261214-next3/leaves-final-cold.log`.

### Retained gameplay flag and power operations (2026-12-14)

Eleven independent entries now have complete C++ owners in
`RetainedGameplayFlagQueries.cpp`. The GameInf flag queries use the established
bit fields, the actor/state predicates preserve their separate low-byte and
high-bit tests, and the player shape accessor uses the established physical
collision view. The two power subtraction entries remain distinct: 433D80
clamps below zero and returns zero on both paths, while 433DA0 subtracts the
configured unit without a clamp. The game clock reset clears its two adjacent
counters. All eleven complete contributions and eight linked fields pass a
single scoped cold replay. The original nominal owners remain indeterminate.
Evidence: `.analysis/gpt-web-20261214-next4/leaves-final-cold.log`.

### Retained VM and selection controls (2026-12-14)

Twelve independent retained entries now have complete C++ owners in
`RetainedVmAndSelectionControls.cpp`. The VM accessors use the established
instruction, event, translation and flag fields; player queries return the
existing position and animation-file views. The ASCII setter writes the
reviewed color word. The debug selection initializer preserves the five
native field stores, and the eight-word clear leaves the original nominal
storage type open. The 33-byte record initializer at 408320 clears the
complete 0x214-byte physical record, writes -1 at +208 and returns its
address. Direct initialization, rather than placement new with its
additional null test, reproduces the native body. All twelve complete
contributions and three linked fields pass scoped cold replay. Evidence:
`.analysis/gpt-web-20261214-next5/leaves-final-cold.log`.

### Retained runtime and script controls (2026-12-14)

Thirteen retained entries in `RetainedRuntimeAndScriptControls.cpp` now
have complete cold exact contributions. The runtime accessors set ASCII
mode and stage tint, return the signed timer remainder, and distinguish
the live input current mask from the replay input block's current and
pressed masks. The two ECL stack clears retain their distinct physical
receiver offsets. Other entries read the master flag, replay-mode
predicate, signed VM marker and indexed animation document, and clear
selection exclusions. These use the established physical layouts rather
than inventing nominal owners. All thirteen contributions and their five
linked fields pass the scoped cold comparison. Evidence:
`.analysis/gpt-web-20261214-next6/leaves-cold.log`.

### Retained replay and player controls (2026-12-14)

Twelve retained owners now have complete cold exact contributions in
`RetainedReplayAndPlayerControls.cpp`. The replay user label at 437060 copies
four filename bytes and terminates the shared buffer; 437090 initializes the
four-byte USER tag. The ECL table/name queries use the existing subroutine
layout. The HUD setter retains separate fraction and threshold arguments;
the VM script query sign-extends the stored short. Player lives, power unit,
maximum power, stage flag 4, zero-word predicate and replay mode accessors
preserve their independent native interfaces. All twelve contributions and
ten linked fields pass the scoped cold comparison. The original nominal
owners remain open. Evidence: `.analysis/gpt-web-20261214-next7/leaves-cold.log`.

### Retained host object and chain operations (2026-12-14)

Twelve independent retained entries in `RetainedHostObjectControls.cpp`
now cold-replay exactly. The actor-manager accessor returns its embedded
counter; the ECL manager queries read the current VM's instruction and test
it for non-null. The six host-object controls copy the position and write
four observed scalar fields and the identity field. The projectile-scale
setter uses the existing scene pool root. The two chain initializers clear
the ownership bit, priority and auxiliary callbacks, establish the embedded
node's self pointer and reset its links, leaving context untouched. One
initializer accepts the initial callback, while the other clears it. The
natural destination-first vector copy preserves the native ECX destination
and EAX source. All complete contributions and the single linked root
field pass scoped cold replay. Original nominal classes remain open.
Evidence: `.analysis/gpt-web-20261214-next8/leaves-final-cold.log`.

### Retained tween and script controls (2026-12-14)

Ten independent entries now cold-replay exactly in
`RetainedTweenAndScriptControls.cpp`. The fog record and tween-target
copies preserve the complete 28-byte physical record and the target's
observed offset. The vector and fog mode/duration accessors use the
existing tween layouts, with the native argument order recovered through
LTCG. The script-time subtraction updates the current VM, and the controller
gauge clamp changes the signed gauge only below -1024. All ten complete
contributions and both linked gauge fields pass scoped cold replay.
Original nominal owners remain open. Evidence:
`.analysis/gpt-web-20261214-next10/leaves-cold.log`.

### Retained record and time entries (2026-12-14)

Twelve separate physical entries now cold-replay exactly in
`RetainedRecordAndTimeEntries.cpp`. The two bullet-table queries at
408370/408380 use the 0xD0 stride and the script and collision-size fields.
The previous/next selection adapters at 40DF50/40DF60 invoke the maintained
selection movement body with -1/+1. The 410860 and 456AB0 initializers
clear the complete 0x1E4-byte host packet and 0x134-byte animation document
respectively and return the original address. Three independent pairs
of CRT localtime/time adapters at 423030/423040, 437080/437120 and
441500/441590 retain their observed return contracts and distinct physical
entry addresses. All twelve contributions and twelve linked fields pass
scoped cold replay. Their original nominal ownership remains open.
Evidence: `.analysis/gpt-web-20261214-next13/leaves-cold.log`.

## Direct callees linked (2026-12-23)

The frontier linked 30 of its 39 direct callees as data anchors. Linking their
implementations gives VC9 their real register use and aligns the call
sequence. Three source corrections followed from the native listing:

- The second mesh phase advances from itself (`phaseY - 0.0490...`), not from
  the radius.
- The flash sound thresholds test
  `((flags & 1) && counter < 200) || (!(flags & 1) && counter < 900)`
  (and 100/500 for the colour flash), not a conditional expression.
- The animation branch is `if (!flashFrames)` with the countdown in `else`.


## Source forms that align the frontier (2026-12-23)

The frontier measures 4,184/4,230 bytes with 2,559 differing bytes and 52
aligned instruction hunks (previously 3,309 and 125).

Linking: `SecondaryMotionMath.cpp` and `SecondaryCounter.cpp` are `/GL`
support; `SecondaryMotionQuantize.cpp` and `SecondaryMotionPolar.cpp` must be
normal COFF. As `/GL` input, the quantizer's `align(64)` local moves
`ComposeSecondaryMotion` and the pair tween to stack arguments.

Source forms confirmed by the native listing:

- `motion.velocity = StepStageVectorTween(&tween) - motion.position;` with a
  free `operator-` on `CameraVector`. A named result adds three copies.
- The scene displacement is added through `CameraVector &position`.
- The script swap is two conditions that each read the enemy flag:
  `active && !(flags & 0x2000000)`, else
  `!active && (flags & 0x2000000)`.
- The direction script selection is a `switch`.
- The finish test is `(counter.value <= 0) & !(flags & 0x80)`, which yields
  the native `setle`/`not`/`and`.
- The time scale is copied to a local before each `UpdateSecondaryScripts`.
- The animation slots are passed by value as existing `AnimationVmId` objects.
- The two mesh phases are copied as one two-component vector (integer moves),
  declared after the point cursor; vertex color channels are accessed through
  `vertex->color` each time (no cached byte pointer); the squared radius is
  computed inside the column loop, where VC9 hoists it.

Open: the native code re-reads the spell and enemy globals for the second
spell test; the pair and tween result slots sit 8 and 4 bytes higher; the
selected script stays in EDI; `CreatePositionedVmId` and
`FindAnimationVmById` take different registers.

## Direction, blink and mesh forms (2026-12-24)

- The direction script is initialized after the direction is computed.
- The blink test is `else if (current % 4 == 0) { ... } else` clear the bit,
  so the clearing arm follows the colour arm.
- The mesh centre is read through a `const CameraVector &` to the world
  position.
- The two sine terms are written into the displacement without a named
  `wave` local.

Open: the global load order before the second spell test, `test byte` against
our `test dword` for the direction flag, two callee argument conventions and
the x87 order of the displacement scale.

## 2026-12-26: `UpdateSecondaryActorState` is exact

All 4,230 bytes and 126 fields match. It started the day at 4,184 bytes with
2,538 differing. What closed it, in order of effect:

- `SecondaryActorReferenceStatus` and `TrackSecondaryActor` are header functions
  (`SecondaryActorReferences.hpp`), so the caller treats them as opaque.
- The first spell test reads the flags through a cached spell pointer while a
  separate `active` local feeds the second test, which sets `damage = 0`.
- The link needs `AnimationRendererDispatch.cpp` and `AnimationVm.cpp`; they give
  `CreatePositionedVmId` its stack arguments. A much wider context is worse.
  A caller that passes an arbitrary renderer keeps `FindAnimationVmById` from
  absorbing `g_RenderBatch` as a constant.
- Reading the file as `ClearMissingAnimationId(...)->file`, without a `vm` local,
  gives the script offset EDI. Dozens of other forms left it on the stack.
- The slot loops advance an ID pointer taken before the coordinate test.
- The mesh loop reuses one `factor`, keeps its two vectors outside the loops and
  has separate `phaseX` and `phaseY`.
- `operator-` returns through a constructor. This alone moved three vectors by
  four bytes on the stack.

`AddSecondaryCollisionValue` (95 bytes) is exact with a plain `+=` and clamp on
the global.
