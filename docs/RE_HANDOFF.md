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

The independent `src/SecondaryScript.cpp` experiment remains unstaged.
Use the committed reader in unrelated links. The experiment is backed up
under `.analysis/handoff-20261220/`.

## Large owners

| Owner | Verified baseline and next useful work |
| --- | --- |
| `ExecuteSecondaryActorInstruction` (`0x412E30`) | `228faddb`: 89 strict differences (69 masked) over 16,556 bytes, 195 selectors and 770 fields. The late-file reference plus the offset-position view recovers the 33-byte `112` suffix and all 250 bytes of `113`/`133` after field and exit replay. The extra file-value load still lengthens `112` by two bytes, shifting both selectors; the whole owner is 16,552 bytes. Recover the indexed file read without losing the local register rotation. The separate 81-byte packet composition regresses `128`'s Y add. Cold baseline: `$HOME/th11-dispatch-inline-reset-cold`. |
| `ExecuteAnimationVm` (`0x44B4B0`) | Maintained cold primary: 12,056 bytes and 415 fields, with non-native selector offsets. The separate `pair-compose-ring-first-base-other-x-direct` diagnostic has 104 native selectors, 68 differing code bytes, and no table differences. Start from `.analysis/anm-resume/trials/pair-compose-ring-first-base-other-x-direct/`. Keep its matching math exits, 1,212-byte update and 450-byte arc; its constructed tween return types are not the maintained ABI. Opcode 13's multiply order first diverges in `FactCanonSort`. |
| `RunSecondaryScript` (`0x45B860`) | The 7,085/7,093-byte cold baseline has all 89 selector bytes but only 22 native entry offsets. The 7,109-byte composite has the native frame, both formerly missing calls, and 40 native entry offsets. Only 68's left spill (+12 bytes) and the trace arm (+4) remain off in physical width. The receiver still enters ESI rather than EDI; a cross-arm stack cache changes its calling convention. See [interpreter evidence](SECONDARY_INTERPRETER_CODEGEN.md#recover-the-two-missing-result-calls-before-tuning-stack-slots). |
| `InitializeSecondarySpellStage` (`0x40C650`) | `1f062b62`: 301 strict differences over 1,808 bytes, seven table entries and 101 fields. Cold narrow and wide agree. First recover follower result storage and publication. The free binder's argument load order accounts for 54 suffix differences; the private file-member binder recovers that order but is still 191/204 bytes. A separate 298-byte position control moves the renderer field. Cold baseline: `$HOME/th11-spell-record-copy-cold`. |
| `UpdateSecondaryActorState` (`0x411750`) | The dispatcher cold family yields 4,151/4,230 bytes. A private shared Y-step control returns both normalize calls to the mesh backedge without changing the dispatcher digest; its frame is `0x60`, not the native self-aligned `0x5C`. See [mesh evidence](SECONDARY_ACTOR_STATE.md#the-shared-y-step-constant-restores-the-native-frame). |
| `CullStageObject` (`0x403950`) | The cold owner still has 46 strict differences over 1,643 bytes and 11 fields. The late lower-Z control fixes the second write but is four bytes long. [`FactCanonSort` evidence](STAGE_CULLING.md#cullstageobject-current-code-generation) ties the first Z load to C2's synthesized `object + 0xC` base; trace its distance-setup inputs next. |

Use `.analysis/{dispatch-child,anm-resume}/CONTINUE.md` for current local
experiments, [animation evidence](ANIMATION_EXECUTION.md#writing-out-the-ring-loop-leaves-one-reversed-strip-addition),
and [spell evidence](SECONDARY_SPELL_STAGE.md#keep-the-destination-returned-by-the-record-name-copy).
`resume/...` in older notes is under `.analysis/gpt-6.2-sol-boss190/`.

[ARTIFACTS.md](ARTIFACTS.md) lists retained private inputs and archived build
outputs. A historical receipt may outlive its binaries; restore or rebuild
only the needed family. The active scalar snapshot, current dispatcher and
spell baselines, VM diagnostic, target, compiler and analyzer project are
not part of the storage cleanup.
