# TH11 reconstruction handoff — 2026-12-02

## Current checkpoint

The update-chain dispatcher at0x456CB0 is now complete linked exact:
352 bytes, 26 fields, including the nine-entry switch table. Observed count
and next-node storage recover native EBX manager and EBP cached import.
The public primary-TU cold proof is
`.analysis/execute-update-chain-strict-20261202.json`.
Four actual exact consumers pass three cold contexts in16 seconds:
`.analysis/update-chain-affected-cold-20261202.log`.
See [callback chains](CALLBACK_CHAIN.md). Current totals are generated in
[PROGRESS](PROGRESS.md); source mappings and origins remain separate.

The player storage lifetime is complete linked exact: constructor
0x42F760/272 bytes/10 fields, destructor 0x430010/415 bytes/32 fields,
and compiler-generated iterator 0x4021A0/33 bytes/no fields. Commits
`852539e` and `460a80b` are pushed.

The final three-owner family passes one cold context in 37 seconds.
Both debug owners retain their unaffected cold passes. All six wide exact
consumers pass five final contexts in 905 seconds. Evidence:

- `.analysis/player-storage-final-lifetime-cold-20261201.log`
- `.analysis/player-storage-complete-members-small-cold-20261201.log`
- `.analysis/player-storage-final-members-wide-cold-20261201.log`
- `.analysis/secondary-player-storage-constructor-strict-20261201.json`
- `.analysis/secondary-player-storage-destructor-complete-members-strict-20261201.json`
- `.analysis/secondary-player-element-iterator-strict-20261201.json`

Real VM/timer/array members preserve the native unwind states. The emitter
timer at +0xB8 removes a cached array pointer and count spill, restoring
EDI owner/EBP count. The pair arrays generate the iterator automatically;
the manual iterator and raw-storage factory wrapper are removed. Preserve
the normal-COFF pair-constructor support lane in this family. See
[player lifetime](SECONDARY_PLAYER_INITIALIZATION.md).

No compiler or Ghidra jobs remain. The completed replay used one CPU
(CPU9 after measured CPU0 contention) and nice 10.
## Next useful work

1. **Factory frame gap, 0x4301B0.** Direct new/delete ownership gives
   150/152 bytes, seven fields and 127 differences. Its instructions agree
   apart from the four-byte local frame versus native eight and the resulting
   offsets/branches. Adding the actual initializer does not repair it.
   Read `.analysis/player-factory-current-support-full-replay-20261201.json`
   and `.analysis/player-factory-direct-members-semantic-diff-20261201.txt`.
   The value-initialization control is now compiled and unchanged at150 bytes;
   see `.analysis/player-factory-value-init-20261202.log`.
2. **Large scene cleanup, 0x41FE10.** The complete support contribution is
   1,207/1,203 bytes, 120 fields and 972 differences. The native player
   stack-argument boundary and 104-byte resume region are restored.
   Transition block order, positioned-VM hidden-result layout and other
   delete receiver copies remain different. Read [scene cleanup](RUNTIME_GAME_CLEANUP.md)
   and `.analysis/runtime-cleanup-final-player-lifetime-support-full-replay-20261201.json`.
3. **Other substantial frontiers.** The paired bullet/vector caller is
   privately exact at 352 bytes; its 883-byte callee still has four operand
   differences. A new volatile-left addition control preserves Hermite and
   fixes those operands but moves three temporary stores/reloads, leaving six
   stack-offset differences. Compare the two full883-byte epochs before
   changing shared interfaces. The four best paired build families remain unpacked;
   see [bullet findings](BULLET.md#paired-value-return-boundaries-and-the-remaining-four-callee-bytes).
   Spell-stage initialization owns 1,808 bytes including its switch table;
   the current 1,828-byte candidate has a 0x3C frame versus native four bytes.
   See [spell stage](SECONDARY_SPELL_STAGE.md).

The 1,292-byte gameplay scene initializer is already exact; the old
75-difference note is superseded. Its proof is
`.analysis/initialize-runtime-game-scene-strict-20261201.json`.
Texture-region upload remains 319/319 bytes with 33 differences and frame
0x40 versus native 0x38; see [textures](ANIMATION_TEXTURES.md).
Two previously unmapped frame loops are now source-present with reviewed
358/418-byte extents and a shared cold frontier. Their current383/443-byte
public owners retain native RET4 and the corrected EBX manager boundary,
but differ in stack alignment and receiver allocation. Next investigate
their real dispatcher at0x445510; see
[frame modes](FRAME_LOOP.md#scheduled-frame-modes-2026-12-02).
The existing0x446650 `RunFrame` frontier is now307/307 bytes after that same
callee repair. Its only14 differences move each early status assignment
across three register pops; all28 fields replay. See
`.analysis/run-frame-after-update-exact-20261202-full-replay-20261201.json`.
The [knowledge index](KNOWLEDGE_BASE.md#topic-index) links other completed
owners and frontiers.

## Resume rules and local artifacts

Read [AGENTS](../AGENTS.md), [RE_WORKFLOW](RE_WORKFLOW.md),
[ORACLES](ORACLES.md) and [SHARED_TOOLS](SHARED_TOOLS.md). Inspect Git status
and diff, then verify target/toolchain identity once on resume. Use only
ignored `resources/th11.exe`, original Japanese TH11 v1.00a, SHA-256
`2978b17f6184d100d249d4311348dd30c5c32ec75c014b667a525b797d3d8813`.
Keep pinned VC9 RTM 21022 and established `/GL` owners. Use
`scripts/repo-python` and direct `scripts/ghidra.py`, without REA.
Serialize compiler/Wine and Ghidra jobs; keep one CPU, nice 10 and the
768 MiB Ghidra heap. Keep this game's prefixes and project isolated.

Replay only changed exact units and their actual consumers. Documentation
needs diff review, not compiler/analyzer runs or receipt refreshes. Commit
with `gpt-6.1-sol: ` and push meaningful checkpoints. Native product closure,
broad runtime comparison and portability remain later phases.

All configured build families, target, compiler, prefixes, Ghidra project,
analysis sources and logs are retained. Inactive binary experiments have
been compressed and their expanded copies removed after content verification.
See [ARTIFACTS](ARTIFACTS.md) for the December 2 archive and selective restore
commands before using an old experimental build path.
