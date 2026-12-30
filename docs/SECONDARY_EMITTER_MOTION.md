# Emitter motion and player death

Nine complete source mappings cover2,053 target bytes. Six functions close
1,019 bytes through the public primary-TU linked Oracle; the703-byte death
transition and the229/102-byte effect caller chain have complete non-exact source. All observations concern
the hash-pinned Japanese TH11v1.00a image and direct local Ghidra.

| Function | Address | Full target bytes | Current result |
| --- | --- | ---: | --- |
| SecondaryEmitterOrbitCallback | 433690 | 12 | Exact linked;1 field |
| OrbitSecondaryEmitter | 4336A0 | 255 | Exact linked;10 fields |
| SecondaryEmitterAimCallback | 4337A0 | 12 | Exact linked;1 field |
| AimSecondaryEmitter | 4337B0 | 495 | Exact linked;20 fields |
| SecondaryDamageAngleDifference | 433BE0 | 101 | Exact linked;3 fields |
| UpdateSecondaryLivesDisplay | 41A060 | 144 | Exact linked;empty field set |
| BeginSecondaryPlayerDeath | 4327D0 | 703 | 715 candidate bytes, 427 masked differences in `begin-secondary-player-death-backlog`; global bindings need correction |

## Native motion contracts

Reset publishes orbit/aim into DC, and movement invokes that update slot with
the emitter base in ECX. Draw uses an independent E0 slot. The earlier support
source published orbit/aim into E0; movement review corrects it and cold-replays
the affected exact units. See [PLAYER_MOVEMENT](SECONDARY_PLAYER_MOVEMENT.md). The
orbit callback preserves its ECX input in ESI; aim preserves it in EDI. Ordinary
one-owner helper declarations let VC9 choose those private registers through
the real callers. No fabricated ESI/EDI calling convention is encoded.

Orbit selects radius64 unfocused or24 focused, calls the real paired polar
member433CD0, and converts each component after multiplication by double-128.
The integer differences retain wrapped32 subtraction. Angle advances by
double(float0.10471976), with an actual float argument to NormalizeAngle.
Horizontal values below-0x6600 or above0x6600 wrap by0xCC00, set flag1 and request
refresh. Returning inside the band requests refresh if the prior wrap flag was
set, then clears that flag. All three native returns belong to the255-byte owner.

Aim uses the first emitter, unfocused state and rounded absolute movement above
float0.001. Its actual atan2 inputs are remembered movement8AC/8B0, not current
movement8A0/8A4. Absolute wrapped difference below double(float pi/16) snaps to
the target. Otherwise it recomputes the difference and turns by one third below
double(float pi/4), or one fifth otherwise, with the native normalization and
float stores. Focus selects each emitter's angle/radius pair. Position publication
then follows the same double-128 conversion and player-relative integer difference.

The physical polar receiver follows the12-byte native caller local and the
existing float3 motion receiver usage. The30-byte member writes only x/y using
FSINCOS and leaves z untouched. Its source implementation and original vector
class identity remain open; no separate sine/cosine implementation replaces it.

## Compiler observations and exact proof

AngleMath already has an established normal-COFF context. Retaining that context
as normal support prevents whole-program common-expression elimination across
NormalizeAngle. Compiling it as /GL support instead merges the two observed
angle-difference/normalization calls. The new primary owners remain /GL. No
established LTCG primary source is moved to the COFF Oracle.

A float3 local recovers the native stack slots without padding or constructors.
Separate signed integer conversion locals avoid an unsigned floating conversion
introduced when the cast is nested inside wrapped subtraction. Reading Player()
at the component expression preserves the native global-load schedule; retaining
an earlier player pointer hoists that load. Natural right-wrap assignment order
recovers the remaining arithmetic/flag/refresh stores. Explicit double fabs for
the first returned angle difference preserves its native x87 rounding sequence.

Three cold families prove all six complete primary contributions. The motion
family owns255/495/101, the callback family owns12/12, and the death family owns
the HUD144. Current source/header/support/tool/producer/PE/MAP/PDB receipts,
unique complete public primary ownership, exhaustive35-field replay and zero
full-byte differences are required. All13 emitted literal uses are independently
checked across92 bytes. No extent is cropped and no instruction padding is added.

Original TU partition and normal-COFF/LTCG ownership remain unknown. The linked
diagnostic context does not establish complete game linkage or runtime closure.
No prior canonical family depends on these new source files, so only these six
units are cold-replayed. No broad behavioral or Oracle/infrastructure suite is run.

## Death source and additional reviews

`BeginSecondaryPlayerDeath` owns 703 bytes, including seven internal alignment
bytes. Its three direct calls are to the lives display, script binder and
position-bearing death penalty. It sets player mode 2, resets the state
timer, starts the 180-frame status timer, binds script 0, disables eight
emitters and signals both VM IDs without clearing them.

The current C++ binds several globals to the wrong objects. The native x86
operands and already reviewed game-state bindings identify these corrections:

| Owner offset | Native binding | Current source spelling |
| --- | --- | --- |
| `+0x07`, `+0x12..+0x2D` | `g_SecondaryPlayerValue` (`0x4A56F0`) minus 10,000,000, clamped against `g_SecondaryPlayerValueMinimum` (`0x4A5768`) | `g_SecondaryActorScore`, `g_SecondaryScoreFloor` |
| `+0x37` | Clear `g_SecondaryCollisionValue` (`0x4A56F4`) | `g_SecondaryScoreFraction` |
| `+0x216..+0x226` | Skip the penalty when `g_SecondaryReplayCurrent->mode` (`0x4A8EB8`, member `+0x10`) is 1 | `g_SecondaryControllerMode->mode` |
| `+0x282..+0x2AF` | Subtract `0x400` from `g_SecondaryControllerGauge` (`0x4A5744`), then clamp to `[-0x400, 0x400]` | `g_SecondaryPlayerValue` |

A warm overlay with those bindings pairs all 24 linked fields. Start the
emitter cursor at `idB0`, read the ID before clearing the earlier `state`
field, and use an ascending eight-record loop. VC9 lowers its ascending
index to the native stack countdown. The complete loop at `+0x120..+0x215`
matches all 246 bytes, including both list searches and the back edge.
The full overlay has 699 of 703 bytes and 205 positioned differences after
replaying all 24 fields; the lives-display sibling remains byte-identical.
The remaining gaps include the entry debit and register saves, status-timer
store order, and the restores split around the gauge clamp. `/Os` shrinks the
body to 656 bytes and is not a substitute for the pinned `/O2` profile.

The overlay does not change `src/SecondaryPlayerDeath.cpp`. Keep the corrected
bindings and ID cursor for the next source pass, then replay only exact units
that consume the changed file. Evidence:
`.analysis/player-controller-next/{death-owner-current.txt,death-counter-and-timer.log,death-fields-current.log}`
and the warm `death-value-debit-in-place` image.

Two additional boundary/origin reviews cover246 bytes/74 instructions/two RET4:

- HUD41A060 owns144, including12 internal alignment bytes omitted by sparse132.
  Five incoming entry calls, all branches, neighbors and the empty interior-entry
  set are reviewed. Nine434-stride VMs start at HUD10. Full lives get flag2/event2;
  the next icon gets flag2/event(fragments+7), then remaining icons lose flag2.
  No bounds clamp is added before the native full-lives loop.
- Penalty42F6F0 owns102. Its real stack position is loaded into EBX and forwarded
  to422560; the no-argument Ghidra hypothesis missed it. Selection-specific list
  aging, returned effect lifetime floor, timers and color are observed. It remains
  a real source declaration at that checkpoint. Its complete source is now
  present as described below.

The ledger now marks both owners as authored. The lives display is exact;
the penalty remains open. Canonical artifacts are in `build/match-linked`.

## Complete death-effect caller chain

Further direct Ghidra and independent native review adds the complete229-byte
allocator422560 and source for it and penalty42F6F0/102. These two mappings cover
331 bytes; neither earns exact credit. The allocator owns three internal alignment
bytes beyond sparse226,67 instructions, one RET4 and three direct calls. Its sole
incoming call is42F723, with no foreign interior entries. Origin is indeterminate.

The effect occupies88 bytes: float3 position0, linked nodeC, text1C/64 bytes,
lifetime60, cleared word64, mode68, duration6C, delay70, scale7C and color84.
Construction clears all88, resets the embedded node, sets scale1/colorFFFFFFFF/
duration300/delay-1. Allocation appends its node to the selected manager head at
78+variant*C, sets delay30, snapshots the input position, copies bounded text
`Caution!`, and reads globals4A5730/34/38 for mode/lifetime. A null allocation is
only handled around construction; no later guard is added to the native path.
Text remains an external constant-data binding; full data ownership is open.

Penalty captures each iterator's next before aging positive delay, then allocates
using the real manager and position. It subtracts60 from lifetime with a floor1,
sets duration90/colorFFFF8080/delay30. Node Reset/Append members naturally recover
the allocator's native construction/list instruction sequence through offset96;
the remaining private position register is EDI versus target EBX, and mode/lifetime
store scheduling remains open. In the focused cold context rooted at the real
death caller, the penalty has all 102 bytes and three fields, with 18 byte
differences from register selection and save placement. The allocator has
228/229 bytes and eight of nine fields; it reuses the first mode load instead
of testing the global again. Earlier diagnostics used different contexts.
Member and reordered-argument controls leave the penalty unchanged. See
`.analysis/secondary-death-effect-frontiers-cold-20261204.log` and
`.analysis/secondary-death-effect-caller-controls-20261204.log`.

A 2026-12-01 private follow-up reaches229 bytes/67 instructions by retaining
`g_SecondaryDeathEffectMode` for the mode store and calling the real
`ReadHintTimelineFrame` for lifetime. Compile the latter support TU with `/Ob2`
and keep `/Ob1` on the allocator. Complete field replay resolves all nine
candidate fields and leaves32 differing byte positions. Position still arrives
in EDI instead of EBX; the clear at+64 and mode store+68 occur after the frame
preload instead of before it. This remains diagnostic; the public shared
source is unchanged at228 bytes. Evidence is
`.analysis/hint-record-allocation-frame-callee-scalar-mode-unit-20261201.json`,
`.analysis/hint-record-allocation-frame-callee-scalar-mode-full-replay-20261201.json`
and its semantic diff.

Using a lifetime local gives233 bytes/71 instructions. Reading both mode and
frame through `g_SecondaryHostSelectionState` gives the same result, including
with the real frame getter: VC9 reuses the first selection read. Keeping the
existing scalar mode access and the getter's subobject access prevents this
merge in the probe. A private position-reference signature also gives233/71
and retains EDI. A manager-member allocation form also gives229/67 with the
same position/store differences; see the private
`.analysis/hint-record-allocation-frame-callee-member-unit-20261201.json` and
its diagnostic build. These controls use two/three-TU contexts; the real frame
getter itself keeps its20-byte form. Original global declarations remain
unknown. Next work is the allocator's field-store scheduling and private
position interface, not another frame-value local or reference conversion.

Six additional death-loop/order probes fail: pointer-count loops give721/434,
end-pointer loops712/481, and field iterators721/443. Swapping score/lives updates
leaves each result unchanged. None improved that earlier 715-byte control
with 423 masked differences. The lives display stayed exact in those probes.
The configured death frontier now records 715 bytes and 427 masked differences.
