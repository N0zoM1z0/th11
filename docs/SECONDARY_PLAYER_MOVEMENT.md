# Complete player movement and emitter update publication

Movement430290 now has complete maintained source in SecondaryPlayerMovement.cpp.
Its previously reviewed2,896-byte owner retains2,829 code bytes, three alignment
bytes and two eight-entry tables through430DDF. Sparse Ghidra2811 missed18 internal
alignment bytes. The source preserves the EAX0/RET4 contract with one real owner;
the earlier void declaration is corrected. Source presence grants no exact credit.

## Distinct callback slots

Reset's orbit/aim publications432FDE/43317E write `[EDI+74]` with EDI at player75D8:
the slot is764C, or emitter7570+DC. Movement reads `[EDI+7C]` with EDI at75D0 and
calls it using the emitter base as ECX. Draw431BC0 instead starts its callback
slots at7650 and subtractsE0 to obtain that same emitter base. These are distinct
DC update and E0 draw callbacks. The earlier shared view left DC unknown and
published orbit/aim into E0; both publication sites and the physical view are
corrected. Emitter sizeE4 and all existing position/ID offsets remain intact.

The prior orbit/aim primary bodies are unchanged. The support publication fix
and movement return declaration change require selected cold replay of actual
receipt dependencies, not new exact credit or a claim about original TU ownership.

## Full native movement contract

- Direction masks preserve diagonal precedence50/60/90/A0 before20/10/40/80.
  Focus requires the host's enabled70 and auxiliary timer95C at least4; otherwise
  focus clears and emitter blend8BA0 becomes30. Fire states99/100 use horizontal
  speed-150/+150 and skip focus VM creation/release.
- Normal/focused cardinal and diagonal integer speeds occupy890/894/898/89C.
  Focus VM756C uses script4A/layerB. Unfocus validates and signals event1 before
  clearing that ID. Animation transitions use scripts1..4 or1B..1E according to
  flags bit2 and previous horizontal direction914. Real post-bind field reads
  remain observable; the branches cannot be reduced to one pre-bind snapshot.
- Selection2 doubles integer steps after more than10 released fire/focus frames,
  creates script13, binds the actual signed sprite word at player3B0 through the
  found VM file and publishes its position. This word is not VM.spriteIndex374.
  Scaled current movement8A0/8A4 retains z; remembered movement8AC copies all three
  components only when direction is nonzero. The signed X step is published
  first. Both fixed coordinates are accumulated before the signed Y step is
  stored.
- Selection0 calls the actual horizontal-wrap helper430E50. Selection1 calls
  item attraction4245E0 after more than10 still/released frames. Both helpers now
  have complete source; see [WRAP_ITEMS](SECONDARY_PLAYER_WRAP_ITEMS.md). For fire state below99, x clamps to
  +/-5C00 and y to1000..D800; horizontal selection0 boundary contact also starts
  fire state1/3 and clears924. Float position uses double1/128.
- Focus VM position snapshots separate double x+32+192 and y+16 before raw
  publication. Selection4 with unblocked HUD cycles the signed multiplier modulo5
  on the gameplay `pressed` mask's `0x400` edge, replaces active emitter VM IDs,
  and copies eight selected pairs into both normal and focused offsets. Movement
  and focus read the replay/gameplay `current` mask, not the UI input mask.
- Flag8 increments collapse time. Each active emitter either receives focused/
  normal offsets and its DC update callback, or moves toward the owner during
  collapse. At collapse time30 it disables and signals both VMs without clearing
  their IDs, clears the slot, and skips position publication. Otherwise refresh
  snaps both coordinates; blend at least30 applies wrapped difference*blend/100,
  snapping only when both integer increments vanish. Two real VM publications
  share one float3 position snapshot with z0. Renderer recapture follows them.

## Event helper and evidence

SignalSecondaryAnimationEvent456230 has complete source for67 bytes including
six internal alignment bytes omitted by sparse61. Independent review covers
20 instructions, one RET4, one FindAnimationVmById call,42 incoming entry refs,
all branches/neighbors and no foreign interior entry. The stack ID and SI event
word are actual inputs. It writes VM37C and propagates to related nodes when
marker18 is zero, without clearing the ID. Origin remains indeterminate.

## Compiler checkpoints

The first complete movement source emits2724 bytes with2421 masked diagnostic
differences. Its animation-base expression leaves four BindAnimationScript sites
versus the native five. Explicit normal/alternate animation branches emit2868/
2393 but retain seven sites. Selecting the right/stop-right script for one shared
real bind call restores all twelve direct target multiplicities:22 direct calls
and one indirect update callback. Source and target each have one RET4. The final
full contribution is2836/2434 versus the complete2896 target, including its own
switch tables; the native code ends at offset2829 and candidate code at2771.
Both allocate18 hex stack bytes. Register allocation, branches and vector/store
scheduling remain non-exact; no shorter native extent is registered.
The corrected reset source emits2412/1970 in this same cold movement context;
older2444/1967 numbers concern the previous callback publication/context.

Keeping the event API's ID in the existing four-byte AnimationVmId value wrapper
preserves its stack word while the event remains in SI. Flattening this logical
ID to unsigned int lets VC9 promote it to EAX and emits53/57 in the same independent
renderer context. The wrapper reproduces all67 bytes diagnostically; its transport
matches native evidence without encoding a private register ABI. This does not
establish the original C++ type or TU identity. The independent renderer argument
also prevents global-only specialization of the actual FindAnimationVmById API.

The complete67-byte helper now passes the strict linked Oracle after a cold
primary-TU build. Its current PE/MAP/PDB/source/header/support/tool receipt and
unique complete primary contribution agree; exhaustive DIR32 at6 binds renderer
global4C3268, and REL32 at12 binds FindAnimationVmById4561E0. Every byte, including
the six internal alignment bytes, matches. The source encodes ordinary value
arguments, not the private SI register. No target code, padding or cropped extent
is introduced. This adds one exact function/67 bytes independently of the movement
body's remaining differences.

The callback-slot and return-declaration corrections cold-replay23 actually affected
old units:1,925 bytes and82 fields/relocations pass. Dependency selection follows
current receipt inputs. The complete previous six motion/HUD proofs retain their
full extents and all13 literal uses/92 bytes after this correction. No full cohort
or public Oracle/infrastructure suite is replayed.
Together with the new helper proof,24 selected units pass1,992 bytes/84 fields
and relocations.

Later [animation-value work](SECONDARY_ANIMATION_VALUES.md) makes release66 and
raw position97 exact and updates the current movement contribution to2928/2447.
Its 12 direct targets at 22 sites, indirect callback, and RET4 still agree.
The older 2,836/2,434 result above predates the API correction. Reset was
2,412/1,951 in that context.

### Reach movement through the real controller

The standalone movement probe made VC9 realign ESP and use EDI for the player.
Use `UpdateSecondaryPlayerController` as the frontier entry with the same
movement source and support TUs. The cold movement body now starts with
`sub esp, 0x18`, puts the player in EBP, and reuses the incoming argument
slot at `esp+0x2C`, all as in the native body. The renderer stays live across
both collapse scans, removing two duplicate global loads and bringing the
count to the native five. The complete comparison is 2,848 of 2,896 bytes
with 2,429 masked differences. There are still 22 direct calls with unchanged
destination multiplicities, one indirect call, two eight-entry tables, and
RET4. The exact integer-pair and animation-event units retain their own entry
and build directory.

A named focus position and typed ID recover the two x87 reloads after lookup
in the standalone link. Combining that form with a pointer countdown gives
2,904 bytes there, but shrinks the controller-entry link to 2,832 bytes with
a larger residual. Keep it as a control. Next recover the focus-ID reload
and refresh path ordering while keeping the native stack and renderer
lifetimes.

Evidence: `.analysis/movement-next/{controller-entry-minimal,controller-entry-cold-fields,focus-publication-windows,emitter-cursor-and-refresh,native-controller-entry}.log`.

### Let VC9 unroll the eight offset copies

A counted loop over the eight emitters makes VC9 emit the repeated offset
copies itself. The handwritten sequence missed all eight indexed address
calculations. The unroll recovers seven. The copy window grows from 416 to 469
bytes against 464 native; the load/store schedule within it is still wrong.
Chaining the integer-pair assignments shrinks the window instead.

The four right and stop-right paths now enter one bind block directly instead
of setting a negative-sentinel local. This keeps all five bind sites and brings
the transition section from 262 to 267 bytes against 269 native. Together with
the host snapshot and unroll, the owner reaches **2,896 bytes**, with its
native `0x18` frame, return at `+0xB0A`, and both table bases (`+0xB10`, `+0xB30`).
That link leaves 2,322 masked bytes differing, down from 2,429.

### Bind movement to the gameplay input block

The native direction, focus and fire tests read `g_InputState+0x118`.
The multiplier toggle reads `+0x124`, the gameplay `pressed` mask, rather
than UI `repeat`. Binding the `ReplayInputRepeatView` fixes all five input
references and naturally restores the focus reread. A volatile UI reread
had grown the frame to `0x28`; the correct view keeps `0x18`.

The cold body keeps the native extent, return and both table bases, and
recovers two focused table cells. The full comparison leaves 1,991 masked
bytes, or 2,177 after replay of all 69 emitted fields at their actual
positions. The first difference after replay is at `+0x10C`. The cold link
still omits one read of each selection word and packs the focused cardinal
arms in direction order instead of the native horizontal-first order.

Evidence: `.analysis/movement-next/{static-count-owner-shapes,transition-local-widths,gameplay-input-cold-fields,gameplay-input-cold-shapes,gameplay-input-positioned}.log`.

Putting only the focused direction arms in native order (`4,3,1,2,5,7,6,8`)
restores all eight focused table cells in a warm link. The 2,896-byte extent
and frame survive, and the residual falls to 1,936 masked differences.
Reordering the unfocused arms alone leaves its table displaced. The compiler
reuses the first focus ID across the lookup instead of reloading it before
the event call. Forcing that reread adds 16 bytes to both owner and frame;
merely naming the IDs changes neither. Work on that setup before moving the
unfocused table. See `.analysis/movement-next/{direction-order-table-cells,unfocus-id-reload}.log`.

### Compile movement with its real wrap and sound callees

The real wrap and sound bodies preserve the native EAX receiver at the wrap
call. In that graph, movement carries the first selection word across the
mid-update checks, refreshing it after wrap and on the attraction exit. The
second word is read at each check. All eleven selection reads now match the
native multiplicities (five first-word and six second-word reads). The
separate X/Y step stores follow the native publication order.

Sharing the focus and emitter position scratch vector restores the `0x18`
frame after these changes. The cold contribution is **2,896 bytes**, with
all eight focused table cells, both table bases and the return at `+0xB0A`.
It leaves **1,876 masked or 2,055 positioned differences across 71 fields**.
There are no missing native data reads. The 263-byte selection and bounds
window starts 24 bytes early but differs in only four bytes after local
field replay: two selection sums use ECX rather than EDX. In this graph
the 540-byte wrap helper retains its 68 differences; the attraction and
sound bodies remain byte-identical after masking their address fields.

The step publication removes the old alias-sensitive caller of the dead
integer-pair `+=` copy. An independent pair-operand probe restores that
copy's exact 23 bytes in a separate cold link, without changing its source.
See [the pair notes](SECONDARY_PATTERN.md#integer-pair-source-and-exact-owners)
and `.analysis/movement-next/pair-independent-standard-strict.json`.

All eight unfocused cells remain displaced. Reordering only those arms keeps
`0x18` but leaves dispatch six bytes early. Forced ID rereads grow the frame
to `0x20` and lose the focused cells even when the two lookups share a typed
ID local. The typed position ID keeps the stack argument but not the native
late reload or the x87 position reloads after lookup. Laying out the emitter
refresh and collapse paths with explicit joins also moves the update callback
past both scans, contrary to the native layout.

Evidence: `.analysis/movement-next/{live-wrap-cold,live-wrap-cold-fields,live-wrap-cold-consumers,real-wrap-position-lifetimes,real-wrap-focus-id-reload}.log`.

### Recover both direction tables with a typed focus-ID slot

Pass the focus-ID slot as an `AnimationVmId &` into an inline release helper.
The helper tests the old ID, rereads it for the event, then clears it before
reading direction. Ordered unfocused arms now reproduce both dispatches at
`+0x163` and `+0x225` and all 16 native destinations. The volatile slot form
moves the frame instead; no volatile read is needed in the typed form.

The best warm owner still spans 2,896 bytes with the `0x18` frame. Replaying
all 71 field roles leaves 1,938 differences (was 2,055), starting at `+0x2A0`,
the first animation-transition branch displacement. The next gap is the
transition layout: native rereads the previous direction after binding the
left script and keeps the right/stop-right bind join later. Grouping the zero
checks alone leaves the residual unchanged. Keep the overlay private while
closing that block; changing the shared movement source would cold-replay
88 exact units in 49 contexts.

Evidence: `.analysis/movement-next/{unfocus-dispatch-binding-fields,unfocus-dispatch-binding-tables,unfocus-dispatch-next-window,unfocus-and-transition-flow}.log`.

### Reload the published focus coordinates after lookup

The typed ID slot also works for position publication. Pass it and the
published position into an inline helper that looks up the VM, clears a
missing ID, and builds the offset from fresh coordinate reads. Binding the
coordinates as volatile lvalues removes the two intermediate float spills
and restores native `FIMUL` for the fixed Y coordinate. Capture the ID before
computing the offset and name the lookup result. The complete 128-byte window
then differs only in the ID load and push: EAX instead of ECX. Its absolute
start remains 18 bytes early because of the preceding transitions.

Naming the following selection value gives the best full warm comparison:
2,896 bytes, frame `0x18`, 1,679 masked and 1,841 positioned differences after
replaying 71 field roles. Both direction tables still match. The animation
transition layout and emitter ID factory are the next separate gaps. Sharing
the focus and emitter factory results did not recover the native result slot.

Evidence: `.analysis/movement-next/{focus-position-inline-evidence,focus-id-positioned-window,focus-and-selection-binding-fields,focus-and-emitter-factory-slot}.log`.

### Use the stored emitter IDs and snapshot the blend factor

Passing the two stored emitter IDs as `AnimationVmId` lvalues removes the
`push`/`mov [esp]` construction sequences. Both calls now push the loaded
ID directly, and the 51-byte publication window matches after replaying the
scale constant and the two position calls. Naming the blend factor before
testing its threshold also matches all 55 bytes of the two fixed-point
products and signed divisions. Expanding those operations into scalar
expressions instead changes the division schedule.

The two windows match together in a 2,892-byte trial with frame `0x18`; the
publication starts one byte later than native. The ordinary refresh test
still puts the blend behind the collapse scans. Inverting that test brings
the blend forward, but the optimizer sinks the cached renderer reads. Making
either renderer read volatile restores both native field roles and the full
2,896-byte extent at the cost of a `0x20` frame. Neither is a better full-body
candidate than the existing focus overlay. Recover the renderer lifetime
without a spill and keep the two matching windows when changing the loop
layout.

The transition experiments are independent: in the best focus overlay the
bind region is 256 bytes versus 269 native. An idle entry label only in the
normal mode adds two bytes while keeping frame `0x18`. Splitting both sign
paths moves the preceding dispatch; it does not restore those 13 bytes.

Evidence: `.analysis/movement-next/{emitter-local-field-check,emitter-blend-loop-layout,emitter-renderer-read-fields,transition-idle-entry}.log`.

### Keep the focus reloads with ordinary references

Release the typed ID slot before reading direction, and pass the published
position by const reference to the success path of the focus lookup. Name
the live ID and the later selection value. This preserves the two coordinate
reloads without adding volatile accesses. The configured cold owner is
2,896 bytes with all 16 direction-table destinations in place. Replaying
22 calls, 31 data uses, and the 18 table fields leaves 1,841 positioned
differences (previously 2,055). The first difference is at `+0x2A0`. The frontier manifest now records those
71 fields at the native sites; the shifted transition calls still prevent
strict replay. See `.analysis/movement-next/current-reviewed-linkages.log`.
The 128-byte focus window begins at
`+0x5B1` instead of `+0x5C3` but, after rebasing both calls, differs only
in the register used to copy and push the ID. The two animation-transition
layouts and the later emitter loop remain open.

Both transition modes are nine bytes short before the shared bind. In each,
VC9 folds the idle `previousX` compare against EDI and uses that zero again
in `lea ebx, [edi + script]`. It also omits the separate `test edi, edi` on
the route to the final stop-right guard. The first bind call stays at
`+0x2B9`; the shared bind block starts at `+0x380` instead of `+0x392`.
The previous-X store is only 13 bytes early because the candidate hoists
the first selection-word load above it. Measure the bind and both stop
edges before using the store as the layout anchor.

After the transition and accelerated-movement blocks, the next 517 bytes
have just ten differences once the six direct calls are rebased. The fixed
position adds run Y before X rather than X before Y (four bytes); two
selection sums use ECX rather than EDX (four bytes); the focused-ID load
and push account for the other two. The selection-toggle and offset-copy
span is 11 bytes longer than native, and the emitter block is seven bytes
longer. Together they cancel the 18-byte deficit before this region.
The loop advance and epilogue differ only in the back-edge displacement.
See `.analysis/movement-next/movement-ordinary-focus-local-span-budget.log`.

Passing the lookup as a function pointer or template argument loses the
unfocused table again. Adding the stored emitter IDs on top of the ordinary
focus control shrinks the owner to 2,888 bytes; keep that separate.

The scoped cold replay passed all 88 exact consumers in 49 contexts. The
refreshed actor dispatcher still differs by six bytes after 770 field
replays. Evidence: `.analysis/movement-next/{movement-ordinary-focus-configured-cold-fields,movement-ordinary-focus-configured-window,movement-ordinary-focus-complete-field-roles,movement-ordinary-focus-affected-cold,movement-current-focus-and-emitter-composition}.log`
and `.analysis/actor-last/movement-focus-consumer-strict.json`.

Returning whether the stop-left bind ran does not split the idle paths.
Using that result in either or both modes, with the horizontal value passed
by value or by reference, produces the same complete candidate after all
71 fields are replayed. Rechecking the previous X after a stop-left call in
both modes shrinks the owner to 2,864 bytes; spelling a zero guard before
the two idle tests leaves it unchanged. In the multiplier refresh, passing
the stored `AnimationVmId` recovers the native `mov edx` / `push edx` release
but moves the factory four bytes earlier. Replaying all 71 field roles leaves
1,901 positioned differences. Keep the direct guards and current factory
slot. Evidence: `.analysis/movement-next/{movement-transition-stop-result,current-emitters-configured-fields,current-stop-and-toggle-roles,current-toggle-typed-release-side}.log`.

Rebuilding against the current controller inputs reproduces the full
1,841-position baseline. Giving the idle path a separate guard after the
stop-left call and a snapshot on the no-call path shrinks the owner to
2,864–2,880 bytes and loses the matching prefix. Keep that control separate.
Evidence: `.analysis/movement-next/{post-death-movement-fields,transition-stopped-sign-edges}.log`.

A warm link with the current emitter reset and projectile objects still pairs
all 71 fields and gives 1,841 positioned differences. Routing the idle edges
through shared labels produces 2,848 bytes and loses the matching prefix.
Placing the idle cases before the sign changes keeps 2,896 bytes but raises
the residual to 1,886. In the late emitter loop, moving conversion into an
inline publisher adds two differences at the same extent; passing the stored
ID references shrinks the body to 2,888 bytes. Keep the transition and
publisher changes separate. Evidence:
`.analysis/movement-next/{transition-idle-labels-goal57,transition-signed-edge-order-goal57-fields,emitter-publish-boundary-goal57-fields}.log`.

The cold `WideSecondaryClearing` family reproduces that 2,896-byte movement
body after rebasing all 71 fields, so it is a current donor even when the
configured movement receipt is stale. In the reduced actor and dialogue
caller links, movement places both previous-input stores before reading
selection and adds fixed X before Y, as native does. Those links resolve
horizontal wrap to an anchor and push the receiver; `WideSecondaryClearing`
uses the real callee and puts the receiver in EAX. The two layouts differ
across 429 positioned bytes despite their nearly identical total residuals.
Keep the real wrap callee and compare those stores locally rather than
choosing by the full-body count. Evidence:
`.analysis/movement-next/{movement-in-passed-clear-families-goal76,movement-rebuilt-donor-disagreements-goal76,movement-selection-window-goal76}.log`.

Adding the verified wrap object to the reduced actor link preserves both
native store orders but initially moves the wrap receiver to EDI. Adding
its real emitter reset as well restores the EAX receiver. In this warm
control, the 23-byte previous-input and selection-load window and the
126-byte float movement and step window both match after local field replay.
The complete movement body still has 1,842 positioned differences over
2,896 bytes and 71 fields. The dispatcher remains six bytes off. Splitting just the normal-mode
idle and post-bind reread edges in this graph shrinks movement to 2,832
bytes, so keep the original guards. After the interpreter rebuild, the
cold wide link and the saved wrap/reset control agree byte-for-byte from
`+0x298` to `+0x393` after rebasing all five bind calls. They also agree
on the four exits from that window. Use the smaller wrap/reset control
for transition probes; it retains the real wrap ABI and the two correct
post-transition windows. Evidence:
`.analysis/movement-next/{relink-actor-with-real-wrap-and-reset-goal77,movement-real-reset-mixed-windows-goal77,movement-real-reset-local-window-goal77,relink-actor-with-real-wrap-normal-reread-goal77,wrap-reset-transition-prefix-goal90}.log`.

Make stop-left the `else if` of the full start-left test in both modes.
In the reduced real-wrap/reset link this restores all five bind sites and
all 22 direct edges in `+0x298..+0x3A5`. Only four bytes differ in that
269-byte window: the two reloads after the common bind are exchanged.
Passing the stored ID values to refresh release and both position calls
also restores the final 51-byte position window at shift `+0xA`. That
combined control is 2,904 bytes with 71 roles and 960 positioned differences.

The same source is not ready for the configured movement context. Reusing
current verified support objects there reproduces the maintained 2,896-byte
baseline, but the combined variant emits 2,856 bytes with 2,674 positioned
differences. The verified wide clearing graph emits the very same rebased
body. Changing the link entry, adding the movement probe to the reduced
link, and substituting real emitter callbacks/motion there do not move that
link away from its 2,904-byte result. In both shapes the signal helper still
writes the event from SI; the difference starts in the movement caller's
register allocation, before the transition.

Initializing `dy` after direction decoding while leaving `dx` at entry
recovers the same five bind sites, 22 edges, and four exchanged-reload
bytes in the configured graph. It also restores all field positions in
`+0x146..+0x248`, where only two bytes differ. This control has 2,904 bytes,
71 roles, and 1,878 positioned differences overall versus the maintained
2,896/1,841. Keep it as a configured-graph transition control. The next
useful check is the direction prologue and the first allocation/position
sequence after the transition (`+0x3A5..+0x4D0`), not another caller swap.
Evidence: `.analysis/movement-next/{compound-transition-typed-output-audit-goal179,transition-graph-family-equivalence-goal186,transition-dx-before-direction-window-goal187}.log`.

The missing late selection-base read explains most of that regression.
The target reads the base before accelerated movement and again after the
float-to-int position updates. With those observations kept separate, both
motion accumulators can again be initialized at entry. The configured warm
link reproduces all 238 bytes at `+0x3BC..+0x4AA`, including ten fields, and
retains the recovered transition edges.

Combining this with the selected-offset assignment result and the typed
release operand gives a 2,896-byte candidate with 71 roles and 1,056
positioned differences. The entire prefix to `+0x298` matches. Of the 71
fields, 63 are at their native sites. The cold configured primary repeats
all 2,896 rebased bytes. All 22 call targets, both selector fields, and all
16 table entries agree; the switch-table tail is byte-identical. All 91
affected exact units passed across 52 cold contexts. Relative
to the prior baseline it recovers 896 positions and introduces 111
differences, 104 of them in the unrolled
copies: rows 2–7 are byte-identical four bytes early. With typed position
operands instead of typed release, rows 2–8 match all 409 bytes in place;
the whole body instead grows to 2,904 bytes. Keep that sibling for the
emitter loop. Its entry and back edge hold the renderer in ESI and compare
state against immediate zero; native holds the renderer in EDX and clears
EBX for the state, focus, and refresh guards. The native refresh edge jumps
out of line while the sibling falls through to the refresh stores.
Explicit pending components still schedule the Y store first, and a
separate refresh label still leaves refresh on the compiler's fallthrough
path. The latter also anchors the loop cursor 12 bytes later in the record.
Neither fixes the renderer lifetime; keep the seven-row sibling intact.
The first selection read still hoists ahead of the velocity stores even
when it has its own volatile lvalue; naming it widens the frame from
`0x18` to `0x20`. An inline helper that publishes velocity and then reads
selection instead reproduces the complete cold body unchanged.
Evidence: `.analysis/movement-next/{distinct-selection-cold-full-proof-goal193,distinct-selection-cold-exact-fields-goal195,chain-offset-rows-goal193,emitter-loop-anchor-edges-goal193,movement-goal194-pending-components-window-goal198,movement-goal194-defer-refresh-capture-pending-x-window-goal198,first-selection-observation-audit-goal203}.log`.

Keeping the matching VM in the collapse signal block, rather than
returning it from a lookup, retains the seven matching offset rows and all
71 field roles. That warm body is 2,888 bytes with 754 positioned
differences. Changing only the first collapsed ID's scan gives the same
extent; changing only the second leaves 2,904 bytes. In the shorter control
both position calls are six bytes early and the renderer reload uses EBX,
not the native EDX. Keep it alongside the longer seven-row control.
Taking the normal and collapsed records to an explicit shared blend edge
restores the full 2,896-byte extent in this shorter control. It matches all
409 bytes of offset rows 2–8 in place and leaves 735 positioned differences,
versus 1,056 in the maintained cold body. The initial renderer field aligns,
but the two positioning calls are three bytes late. It recovers 492 byte
positions and introduces 171 differences; retain it as a warm probe.
Moving collapse after position publication or giving refresh its own label
produces exactly the same rebased body in this control. Splitting the first
offset out of the unroll instead shortens the owner to 2,880 bytes and
moves the seven locally matching rows. Keep the repeated loop and work on
the factory-to-first-row register lifetime rather than the label order.
A separate inline blend helper ties the 735-difference body. Returning
whether a record needs publication changes 13 collapse bytes without
recovering a native position. Typing the refreshed ID and capturing the
file before the script reduces the factory-window residual from 87 to 35,
but displaces 230 previously matching bytes in rows 2–8. Specializing
the first row inside the same loop does not recover those rows.
Evidence: `.analysis/movement-next/{emitter-collapse-scan-budget-goal212,emitter-shared-blend-byte-audit-goal213,out-of-line-collapse-and-first-row-audit-goal214,emitter-publish-and-factory-epoch-audit-goal215,first-row-within-unroll-goal215}.log`.

Computing the pending components separately and capturing the collapse
frame count recover `+0x924` and `+0xA2C` without new differences. The warm
body stays at 2,896 bytes and 71 fields, with 733 positioned differences
and rows 2–8 still matching. Indexed offset selection alone puts both
position calls one byte early but shrinks the owner by four bytes; pairing
it with late refresh restores the extent and puts those calls four bytes
late. The 733-difference component-and-count probe removes the inlined
use of `SecondaryIntegerPair::operator+`, and the cold link then omits the
native 18-byte out-of-line owner. Keep the real pair addition in the pending
position update. With that expression restored, the cold primary has 734
positioned differences and 700 masked, and all 91 affected exact units pass.
Evidence: `.analysis/movement-next/retained-pending-pair-{cold,remaining-cold,cold-primary-audit}-goal233.log`.

The maintained loop keeps the renderer in EBX; native uses EDX and clears
EBX for the state, refresh and scan comparisons. Loading the renderer only
when collapse expires erases a field and shortens the owner to 2,888 bytes;
it does not recover the layout. A counted cursor keeps the 71 fields and
2,896 bytes but shifts the entry register assignments and leaves 770
positioned differences. Moving collapse below publication or making the
lookup result explicitly nullable reproduces the maintained code. Keep the
renderer read after both position calls while working on the register split.
Evidence: `.analysis/movement-next/collapse-scan-and-loop-epochs.log`.

The fresh wide joystick and clearing links repeat all 2,896 movement bytes
with the 71 fields replayed. `ClearSceneProjectiles` remains exact at 99
bytes and three fields. The fresh fog-tween, copy-vector and debug-load
graphs instead agree on a shorter 2,864-byte support body with 2,707
positioned differences. Their own exact owners pass; use the configured
movement or wide joystick context when comparing this movement shape.
Evidence: `.analysis/movement-next/{movement-current-cold-caller-families-goal206.log,current-movement-clearing-cold-goal206.fields.log,current-movement-clearing-goal206.strict.json}`.

The rebuilt wide copy-vector and debug-load links agree over their complete
2,864-byte movement bodies after rebasing 71 fields. Both call the real
horizontal wrap with EAX, but both are 32 bytes short of native. An EAX
receiver and the native field count alone do not select the 2,896-byte
control. Evidence: `.analysis/emitter-next/affected-motion-owners-goal131.log`.
