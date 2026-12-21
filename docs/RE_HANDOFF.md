# TH11 reconstruction handoff

Use the original Japanese v1.00a `resources/th11.exe`, pinned VC9 RTM 21022,
and direct `scripts/ghidra.py`. Read [AGENTS.md](../AGENTS.md),
[RE_WORKFLOW.md](RE_WORKFLOW.md), and [ORACLES.md](ORACLES.md). Serialize Wine
and Ghidra. Replay only changed owners and their affected exact consumers.
See [generated progress](PROGRESS.md) for the canonical ledger totals.

`StepAnimationIntScalarTween` now matches all 332 bytes and six fields;
the inline-defined factor still has its own exact 39-byte body. All 46
exact units that compile the tween implementation passed, and both VM
contexts retained their previous code and linkage roles. See the
[tween evidence](ANIMATION_TWEEN_DISPATCH.md#keep-the-factors-inline-definition-and-its-call).

`CullStageObject` now matches all 1,643 bytes and 11 fields. The promoted
half-depth and eye-X references recover both x87 load orders; the late
lower-Z write reuses the upper rounding slot. `DrawStageLayer` and
`DrawStage` remain exact. See [stage culling](STAGE_CULLING.md).

The independent `src/SecondaryScript.cpp` experiment remains unstaged.
Use the committed reader in unrelated links. The experiment is backed up
under `.analysis/handoff-20261220/`.

## Large owners

| Owner | Verified baseline and next useful work |
| --- | --- |
| `ExecuteSecondaryActorInstruction` (`0x412E30`) | Maintained cold: **13 strict differences** over 16,556 bytes, 195 selectors and 770 fields. The planar axis update matches the full `128/129` and `1AC/1B1` arms. All 27 affected exact units passed, including the 27-byte reset. Cold baseline: `$HOME/th11-dispatch-slot-13-cold`. Only `114`'s result registers and the `156` arm's instruction-address operands still differ. |
| `ExecuteAnimationVm` (`0x44B4B0`) | Maintained cold primary: 12,056 bytes and 415 fields, with non-native selector offsets. The separate `pair-compose-ring-first-base-other-x-direct` diagnostic has 104 native selectors, 68 differing code bytes, and no table differences. Start from `.analysis/anm-resume/trials/pair-compose-ring-first-base-other-x-direct/`. Keep its matching math exits, 1,212-byte update and 450-byte arc; its constructed tween return types are not the maintained ABI. Opcode 13's multiply order first diverges in `FactCanonSort`. |
| `RunSecondaryDialogue` (`0x41D380`) | Maintained cold: 7,008/6,980 bytes, 455 fields, seven native primary entries. Opcode 21 now reads the replay root; both field bindings changed without moving instructions, and all 30 affected exact units passed. The 6,980-byte warm composition locally matches opcodes 2 and 24 at native entries. Next fix the factory result homes in 1/3 and the file-load widths in 14. See [dialogue evidence](SECONDARY_DIALOGUE.md#opcode-21-reads-the-replay-state-not-the-player-controller). |
| `RunSecondaryScript` (`0x45B860`) | Maintained cold: 7,085/7,093 bytes. The 7,109-byte probe keeps the native frame with two arm-width gaps. A separate 7,081-byte probe now has one: 59 is short by 12 bytes. Restore its right operand's long displacement without moving both 68 operands past the threshold. The VM still enters ESI rather than EDI. See [interpreter evidence](SECONDARY_INTERPRETER_CODEGEN.md#share-the-time-and-geometry-scratch-with-trace). |
| `InitializeSecondarySpellStage` (`0x40C650`) | Maintained cold: **195 strict differences** over 1,808 bytes, seven table entries and 101 fields. Typed follower handles restore the four factory return homes. The first result read, the follower publication order and position routing still differ; the free binder's argument load order accounts for 54 suffix bytes. Both cold contexts agree and all eight affected exact units passed. Cold baseline: `$HOME/th11-spell-typed-followers-cold`. |
| `UpdateSecondaryActorState` (`0x411750`) | The dispatcher cold family yields 4,151/4,230 bytes. A private shared Y-step control returns both normalize calls to the mesh backedge without changing the dispatcher digest; its frame is `0x60`, not the native self-aligned `0x5C`. See [mesh evidence](SECONDARY_ACTOR_STATE.md#the-shared-y-step-constant-restores-the-native-frame). |

Use `.analysis/{dispatch-child,anm-resume}/CONTINUE.md` for current local
experiments, [animation evidence](ANIMATION_EXECUTION.md#writing-out-the-ring-loop-leaves-one-reversed-strip-addition),
and [spell evidence](SECONDARY_SPELL_STAGE.md#keep-the-destination-returned-by-the-record-name-copy).
`resume/...` in older notes is under `.analysis/gpt-6.2-sol-boss190/`.

[ARTIFACTS.md](ARTIFACTS.md) lists retained private inputs and archived build
outputs. A historical receipt may outlive its binaries; restore or rebuild
only the needed family. The active scalar snapshot, current dispatcher and
spell baselines, VM diagnostic, target, compiler and analyzer project are
not part of the storage cleanup.
