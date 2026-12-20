# TH11 reconstruction handoff

Use the original Japanese v1.00a `resources/th11.exe`, pinned VC9 RTM 21022,
and direct `scripts/ghidra.py`. Read [AGENTS.md](../AGENTS.md),
[RE_WORKFLOW.md](RE_WORKFLOW.md), and [ORACLES.md](ORACLES.md). Serialize Wine
and Ghidra. Replay only changed owners and their affected exact consumers.
The committed exact ledger is `config/matches.csv` at `HEAD`; the live ledger
and [generated progress](PROGRESS.md) may include the pending change below.

## First: separate the two uncommitted changes

- **Integer scalar tween candidate.** `src/AnimationTween.{cpp,hpp}` moves
  `AnimationIntScalarTweenFactor` to an inline definition while retaining
  its out-of-line call. The cold primary matches the full 332-byte step
  (six fields) and 39-byte factor (one field). All 16 narrow units and the
  three canonical-path leaves passed. The two cold VM contexts retained
  their previous code and field roles; their pre-existing masked frontier
  reports do not indicate a regression.
- **Finish the scoped scalar replay before committing.** Inspect
  `.analysis/anm-resume/int-scalar-inline-factor-scoped-cold.{log,exit}`.
  The running snapshot is `$HOME/th11-scalar-factor-inline-cold`; it uses
  the committed reader. Require all 27 selected units in 23 contexts to
  pass, check source and ledger parity with the snapshot, then stage only
  the tween sources, `config/{functions.csv,match-units.toml,matches.csv}`
  and `docs/PROGRESS.md`. See the [tween evidence](ANIMATION_TWEEN_DISPATCH.md#keep-the-factors-inline-definition-and-its-call)
  and `.analysis/anm-resume/CONTINUE.md`.
- **Independent script reader experiment.** Leave `src/SecondaryScript.cpp`
  unstaged and use the committed reader in unrelated cold links. The two
  diffs are backed up separately under `.analysis/handoff-20261220/`.

## Large owners

| Owner | Verified baseline and next useful work |
| --- | --- |
| `ExecuteSecondaryActorInstruction` (`0x412E30`) | `228faddb`: 89 strict differences (69 masked) over 16,556 bytes, 195 selectors and 770 fields. The exact 27-byte reset now keeps the `133` destination in ESI. Its remaining 42 bytes are the velocity-copy register rotation. Trace the real `112` factory-result and `113` event ID deliveries; another spelling of the copy is unlikely to help. The private 81-byte packet composition regresses `128`'s Y add; a separate 88-byte `114` control leaves the publication register cycle. Cold baseline: `$HOME/th11-dispatch-inline-reset-cold`. |
| `ExecuteAnimationVm` (`0x44B4B0`) | Maintained cold primary: 12,056 bytes and 415 fields, with non-native selector offsets. The separate `pair-compose-ring-first-base-other-x-direct` diagnostic has 104 native selectors, 68 differing code bytes, and no table differences. Start from `.analysis/anm-resume/trials/pair-compose-ring-first-base-other-x-direct/`. Keep its matching math exits, 1,212-byte update and 450-byte arc; its constructed tween return types are not the maintained ABI. Opcode 13's multiply order first diverges in `FactCanonSort`. |
| `InitializeSecondarySpellStage` (`0x40C650`) | `1f062b62`: 301 strict differences over 1,808 bytes, seven table entries and 101 fields. Cold narrow and wide agree. First recover follower result storage and publication. The free binder's argument load order accounts for 54 suffix differences; the private file-member binder recovers that order but is still 191/204 bytes. A separate 298-byte position control moves the renderer field. Cold baseline: `$HOME/th11-spell-record-copy-cold`. |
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
