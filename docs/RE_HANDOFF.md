# TH11 reconstruction handoff

Start with [AGENTS](../AGENTS.md), [workflow](RE_WORKFLOW.md), and [Oracles](ORACLES.md).
Use the original Japanese 1.00a `resources/th11.exe`, VC9 RTM 21022, and
`scripts/ghidra.py` directly. Keep compiler and analyzer jobs serialized.
The [generated progress](PROGRESS.md) and `config/{functions,matches}.csv`
are the source of record for exact owners. See [ARTIFACTS](ARTIFACTS.md)
for private files and archive restoration.

Keep the separate `src/SecondaryScript.cpp` reader experiment intact. Exact
replays use the committed reader. The file-member binder remains private
trial source.

The opcode 56 control assignments recover the 315-byte arm and leave
37 strict window differences. All 42 affected exact units passed in the
cold archive and canonical follow-up; both interpreter frontiers still
miss the native extent. See `$HOME/th11-animation-tween56-cold` and
[the comparison](ANIMATION_EXECUTION.md#assign-the-two-opcode-56-control-vectors-directly).

The pending opcode 59 patch restores its 279-byte extent and all eleven
field offsets, leaving ten stack-operand differences. Naming the first
strip's base sum keeps the rest of both maintained owners unchanged.
Check `resume/anm-tween59-cold.log` and `anm-tween59-canonical-namespace.log`
before committing the two source files.
[Opcode 59 evidence](ANIMATION_EXECUTION.md#name-the-strip-base-to-preserve-both-loops-when-restoring-opcode-59).

## Main frontier: actor instruction dispatcher (`0x412E30`)

The maintained dispatcher has **133 masked / 156 strict differences**
across 16,556 bytes. The relative-Y source repairs `+0x346C` and `+0x3472`
without changing any other byte after replay, any of the 195 selectors,
or any of the 770 bindings. All 27 affected exact units passed in 23
contexts; see `resume/dispatch-beam-y-cold.log`.
Use `DISPATCH_SUPPORT_BASE=$HOME/th11-dispatch-beam-y-cold/build/match-linked/ExecuteSecondaryActorInstructionFrontier`
for warm probes. The earlier clean slot build is kept in
`$HOME/th11-dispatch-slot-cold`.

## Next reconstruction work

- **`0x133` is the largest gap.** Native retains the offset in ESI and
  copies it to EAX for the 27-byte vector reset. A diagnostic copy loop
  retains the EAX argument and restores the ESI lifetime by clobbering EAX,
  but its callee is not exact. The exact unrolled reset still leaves C2
  free to keep the pointer in EAX. See the
  [register trace](KNOWLEDGE_BASE.md#case-133-keeps-its-reset-argument-in-eax-instead-of-preserving-it-in-esi).
- **`0x114` and `0x128` still need their register and operand order.** The
  returned ID and saved script compete for EAX, and C2 swaps the Y operands
  in `0x128`. Also open: install setup in `0x10D`, the instruction reload
  in `0x156`, and the neighboring packet layouts. The private
  install probe replays all **510 bytes / 15 fields** of the `0x1AD`/`0x1B2`
  window, with 193 selectors after the indexed `0x191` X read. A second
  graph restores all 195 selectors and exact `0x1AC`, but has 217 strict
  differences overall. Resolve the coupled X/Y/Z operand choices before
  taking the [branch-head fix](KNOWLEDGE_BASE.md#unflagged-beam-get-the-same-leading-x-load-in-both-branches).
- **`0x103` matches in a separate diagnostic.** Name `layerBase` after
  resolving the file, then add six at the factory call. The full replay
  confirms the 232-byte arm in the 148 / 168 candidate, but the change
  reverses arithmetic in `0x128` and `0x191`. See
  `resume/front148-layer-strict.log` and `c2-record191-{137,148}.trace`.
- `FactCanonSort` reorders `0x128`'s Y-add before machine lowering. Both
  field and reader keys can change when unrelated expressions move, so
  recheck the whole owner after edits. See `c2-beam137facts.trace` and
  `c2-beam144facts.trace`.

| Related owner | Where to resume |
| --- | --- |
| `ExecuteAnimationVm` (`0x44B4B0`) | Cold primary: 11,964 vs. 12,056 native. The [exact fan initializer](ANIMATION_FAN.md#exact-initializer-restores-the-interpreters-native-cursor-allocation) restores EDI VM / EBX cursor and `[esp+0x18]` in both cold graphs. All 33 affected exact units pass in `$HOME/th11-animation-fan-exact-cold`; the dispatcher keeps its 158 strict differences and replayed digest. A private [opcode 41 probe](ANIMATION_EXECUTION.md#the-opcode-41-text-branch-needs-the-same-float-home-as-the-scene-branch) replays the 138-byte arm except for two text-side float operands (`+0x14` instead of `+0x10`). The 12,004-byte constructed-return probe combines the native `0xCC` frame and `[esp+0x18]` cursor with 20/104 selector offsets and the exact quad comparison. It is private: the stage tween helper still has two strict differences in its best form, the vector-result homes differ, and pause precedes opcode 86. [Frame evidence](ANIMATION_EXECUTION.md#the-native-frame-and-cursor-spill-can-coexist-in-the-primary-graph). |
| `UpdateSecondaryActorState` (`0x411750`) | 4,151 bytes maintained vs. 4,230 native. The 4,208-byte mesh diagnostic pairs all 126 fields and restores the point/falloff homes and guarded radius square in the `0x5C` frame. Its direct word-ID variant also replays the raw animation loop, death window, and flash block. The flash-only source change still regresses a fresh source-only baseline despite 27 affected exact units passing. Resolve the damage reloads and the remaining mesh stack/scheduling differences. [Actor state notes](SECONDARY_ACTOR_STATE.md#put-the-zero-flash-count-first). |
| `UpdateSecondaryScripts` (`0x45D420`) | Exact, 142 bytes / three fields. All affected exact consumers pass. [Script notes](SECONDARY_SCRIPT.md#script-scheduler-preserve-the-first-thread-flag-and-unlink-order). |
| `ReadSecondaryFloatArgument` (`0x45D550`) | Exact, 175 bytes / three fields. All 73 affected exact owners pass in `$HOME/th11-reader175`; the dispatcher body is unchanged. Build from the committed source, not the separate worktree experiment. [Script notes](SECONDARY_SCRIPT.md#the-float-reader-uses-the-typed-pop-result-without-initializing-a-fallback). |
| `InitializeSecondarySpellStage` (`0x40C650`) | Maintained: **1,808 bytes, 253 masked / 308 strict differences**. All 101 fields replay; the `0x95` result uses the native duration home, and cases 6 and 7 and the table match. The scoped warm member-binder candidate has **197 masked / 252 strict differences** and recovers all four early result homes, but their instruction schedule still differs. [Evidence](SECONDARY_SPELL_STAGE.md#discard-the-late-animation-result). |
| `ReadGlobalInt` (`0x416EE0`) | 1,204-byte candidate with 135 paired field roles; some field offsets and destinations still move. First remote-X master load uses EAX instead of EDX. [Global reads](SECONDARY_GLOBALS.md). |

The clean spell/dispatcher build is in `$HOME/th11-spell-scalar-cold`.
VC9 reuses the expired scalar spell index for the overlay IDs, so the request
union and forwarding overload are gone with no change to either normalized
owner. The early factory publications still need their register schedule.
The binder remains 191/204 bytes: C2 can choose local alignment with a
byte-identical VM reset, but the final pass transfers it to callers.
[Alignment evidence](SECONDARY_SPELL_STAGE.md#the-final-c2-pass-transfers-binder-alignment-to-its-callers).

Build only the named context and replay changed exact consumers rather than
the whole cohort. See the [knowledge base](KNOWLEDGE_BASE.md) for older findings
and use current ledgers and receipts for exact status.
