# TH11 reconstruction handoff — 2026-12-02

## Current checkpoint

InitializeRuntimeSessionResources at 0x429560 is now complete linked exact:
226 bytes, 58 instructions and 27 fields. Strict cold primary proof:
`.analysis/runtime-session-resources-primary-strict-20261202.json`.
The real callback includes camera, VM, renderer-buffer and text bodies; the
complete camera support contribution also agrees in this new family. See
[resource callback](RUNTIME_APPLICATION.md#complete-resource-initialization-callback).

InitializeRuntimeCameras at 0x42AAE0 is now complete linked exact: 807 bytes,
173 instructions and 69 fields. Strict cold primary proof:
`.analysis/runtime-camera-startup-primary-strict-20261202.json`.
Natural vector temporaries, late eye-offset assignments and complete viewport
branches restore every byte. See [camera startup](RENDER_CAMERA.md#complete-runtime-camera-startup).
The 174-byte dependency at 0x4294B0 is also now understood: it loads the
th11_0100a.ver marker into MainRuntime+0x9A4. Its private candidate is
177 bytes; OpenPbgFileSession's register boundary adds an EBX save.

InitializeRuntimeSession at 0x4298C0 is newly source-present. Its full cold
primary candidate is 738 bytes with 40 fields and 150 differences, confined
to nine context-pointer stores before callback fields. Writing context last
instead caches MainRuntime in EBP and shrinks the owner to 713 bytes. See
[registration](RUNTIME_APPLICATION.md#complete-session-callback-registration) and
`.analysis/runtime-session-initialize-primary-20261202-semantic-diff-20261201.txt`.
Its formerly missed 226-byte resource initializer and the 807-byte camera
callee are now exact. A private parent context containing both real bodies
retains the same 150 differences:
`.analysis/runtime-session-initialize-real-resources-20261202-full-replay-20261201.json`.

The frame-timing destructor at 0x419C90 is now complete linked exact:
95 bytes, eleven fields, strict primary proof
`.analysis/runtime-frame-timing-primary-strict-20261202.json`.
ReleaseRuntimeSession at 0x429650 is newly source-present with its complete
431-byte body. The cold candidate has 35 fields and twelve differing entry
bytes: three register saves move below the initial sound-drain loop. All
subsequent bytes agree. See [session release](RUNTIME_APPLICATION.md#session-release-and-frame-timing-ownership).

FlushRuntimeLog (0x445270, 98 bytes, 13 fields) is now complete linked exact.
The real variable-length log write restores WriteWholeFile's EDI filename
and EBX size arguments. Its strict primary proof is
`.analysis/flush-runtime-log-primary-strict-20261202.json`.
Its generic utility role leaves origin indeterminate. See
[application entry](RUNTIME_APPLICATION.md).

All three frame dispatch owners are now complete linked exact:
RunAdaptiveFrame (0x446080, 358 bytes, 30 fields),
RunFixedRateFrame (0x446420, 418 bytes, 33 fields) and
RunFrame (0x446650, 307 bytes, 28 fields). The actual WinMain call graph restores
native EBP receiver storage, EBX zero reuse and early-return scheduling.
The latest affected replay passes these three, the log and timing destructor
in four cold contexts, 168 seconds:
`.analysis/runtime-main-session-affected-cold-20261202.log`.
Current strict proofs use
`.analysis/{run-adaptive-frame,run-fixed-rate-frame,run-frame,flush-runtime-log,runtime-frame-timing-destructor}-session-family-strict-20261202.json`.
See [frame dispatch](FRAME_LOOP.md); current totals come from [PROGRESS](PROGRESS.md).

The shared presentation flags now use the MainRuntime window view instead
of an independent scalar. The affected exact update dispatcher passes its
single cold context in 10 seconds:
`.analysis/runtime-application-shared-inputs-cold-20261202.log` and
`.analysis/execute-update-chain-window-state-strict-20261202.json`.
Its complete 352-byte/26-field proof includes the nine-entry switch table.
See [callback chains](CALLBACK_CHAIN.md).

The full WinMain at 0x445510 is newly source-present with a reviewed 2,193-byte
extent. Its current cold primary contribution is 2,176 bytes and
1,194 differences after all 209 fields are replayed. Explicit critical-section
countdowns restore the first 50 native instructions; early status handling and
captured flag reads preserve observed local order. Untyped new-result snapshots
restore null merging and single publication; the real session-release callee
now restores native EBX at its call. The 0x12C frame agrees. An ordinary COFF
entry probe now preserves native RET16: the old direct `/GL` probe had
specialized away three unused WinMain arguments. The CRT's four pushes and
the target RET16 are independently reviewed;
0x4C9898 is the CreateMutexA HANDLE, now shared with CheckStartupPath as
`g_RuntimeApplicationMutex`. See [application entry](RUNTIME_APPLICATION.md).

Earlier player storage lifetime proofs remain complete linked exact:
constructor 0x42F760/272 bytes, destructor 0x430010/415 bytes and generated
iterator 0x4021A0/33 bytes. Their complete member lifetimes, normal-COFF pair
support and affected replay evidence are in [player lifetime](SECONDARY_PLAYER_INITIALIZATION.md).
The 1,292-byte gameplay initializer is also already exact.

No compiler or Ghidra jobs remain. Work used one CPU (CPU9), serialized
compiler/analyzer jobs and the existing conservative resource defaults.

## Next useful work

1. **WinMain, 0x445510.** Fix chain-head store scheduling, window-size registers
   and remaining cleanup choices. Read
   `.analysis/runtime-main-session-primary-20261202-semantic-diff-20261201.txt`.
   Preserve the real log call and ordinary-COFF CRT boundary. The 431-byte
   ReleaseRuntimeSession at 0x429650 now has real source connected to the
   application family. Resolve its twelve entry bytes. The 738-byte InitializeRuntimeSession
   at 0x4298C0 is now a separate canonical frontier. Recover its nine context
   store positions while retaining EBP flags3. Then connect its actual caller
   and exact resource-initializer/camera dependencies. The 174-byte loader/private source is
   `.analysis/runtime-version-data-20261202/RuntimeVersionData.cpp`. Replay
   only consumers actually changed.
2. **Basic PresentFrame, 0x446790.** The fresh application-family primary
   owner remains 233/226 bytes, 24 fields and 223 positional differences.
   Dynamic eight-byte stack alignment/EBP restore replace PUSH/POP ECX.
   Evidence: `.analysis/present-frame-application-20261202-full-replay-20261201.json`.
   Natural status-return forms and `/EHsc` did not fix the earlier RunFrame
   epilogues; its actual caller did. See [frame dispatch](FRAME_LOOP.md).
3. **Factory, 0x4301B0.** Direct new/delete still gives 150/152 bytes with a
   four-byte local frame versus native eight. Value-initialization and the
   actual initializer do not fix it. See [player lifetime](SECONDARY_PLAYER_INITIALIZATION.md)
   and `.analysis/player-factory-value-init-20261202.log`.
4. **Large existing frontiers.** Scene cleanup remains 1,207/1,203 bytes with
   120 fields and 972 differences; transition ordering, positioned-VM result
   layout and delete receiver copies remain open. See [scene cleanup](RUNTIME_GAME_CLEANUP.md).
   The paired bullet caller is privately exact at 352 bytes; its 883-byte callee
   has either four operand differences or six temporary-slot differences.
   See [bullet findings](BULLET.md#paired-value-return-boundaries-and-the-remaining-four-callee-bytes).
   Spell initialization owns 1,808 bytes including its table; candidate 1,828
   still has a 0x3C frame versus native four. See [spell stage](SECONDARY_SPELL_STAGE.md).

## Resume rules and retained artifacts

Read [AGENTS](../AGENTS.md), [RE_WORKFLOW](RE_WORKFLOW.md),
[ORACLES](ORACLES.md) and [SHARED_TOOLS](SHARED_TOOLS.md). Inspect status/diff,
then verify target/toolchain identity once on resume. Use only ignored
`resources/th11.exe`, original Japanese TH11 v1.00a, SHA-256
`2978b17f6184d100d249d4311348dd30c5c32ec75c014b667a525b797d3d8813`.
Keep pinned VC9 RTM 21022 and established `/GL` owners. Use
`scripts/repo-python` and direct `scripts/ghidra.py`, without REA. Serialize
compiler/Wine and Ghidra jobs; keep one CPU and the 768 MiB Ghidra heap.

Replay only changed exact units and actual consumers. Prose needs diff review,
not compiler/analyzer/receipt refreshes. Commit with `gpt-6.1-sol: ` and push
meaningful checkpoints. Native product closure/runtime/portability remain
later phases. Private target, compiler, prefixes, analyzer project, sources,
logs and configured output families remain available; consult [ARTIFACTS](ARTIFACTS.md)
before selectively restoring an older archived experimental family.
