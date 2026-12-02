# TH11 reconstruction handoff — 2026-12-02

Reconstruction is active. The current checkpoint adds complete line-laser
initialization source and an exact shared sprite callback. No compiler, Ghidra
or debugger job is active at this checkpoint.

## Start here

Read [AGENTS](../AGENTS.md), [RE_WORKFLOW](RE_WORKFLOW.md), [ORACLES](ORACLES.md)
and [SHARED_TOOLS](SHARED_TOOLS.md). Inspect status/diff and verify the target and
compiler once on resume. The only target is the original Japanese TH11 v1.00a at
ignored `resources/th11.exe`, SHA-256
`2978b17f6184d100d249d4311348dd30c5c32ec75c014b667a525b797d3d8813`.

Use `scripts/repo-python`, direct `scripts/ghidra.py` and VC9 RTM21022. Preserve
established `/GL` owners. Serialize Wine/compiler and Ghidra jobs; retain one CPU
affinity, nice 10 and the 768 MiB Java heap default. Cold-replay changed exact units
and actual shared-input consumers only. Documentation edits need diff review.
Commit with `gpt-6.1-sol: ` and push. Counts come from [PROGRESS](PROGRESS.md).

## Current work: line-laser initialization and commands

`TransformLaserSprite` at `0x425330` is now canonical exact: the complete
59-byte public primary-TU contribution and both `g_BulletTypes + 4` address
fields pass `.analysis/laser-sprite-transform-strict-20261202i.json`.

`LaserLineInf::Initialize` at `0x4250B0` now has complete source and a reviewed
636-byte extent. Its current contribution is 600 bytes, with 15 resolved fields
and 591 full-owner differences. Remaining gaps include aligned frame/saved
pointers, member addressing, flag-store merging and float selection. Preserve
the distinct VM binders and spawn/command sound fields. See
[LASER](LASER.md#line-initialization-and-shared-sprite-callback-2026-12-02).

- New family: `laser-line-initialize` / `laser-sprite-transform`,
  `src/LaserLineInitialization.cpp`.
- Cold proof of the callback and all 43 existing exact `Laser.hpp` consumers:
  `.analysis/laser-initialization-header-affected-cold-20261202i.log`
  (44/44 in six contexts).
- Initializer diagnostic: `.analysis/laser-line-initialize-full-replay-20261201.json`;
  strict extent rejection: `.analysis/laser-line-initialize-strict-20261202i.log`.
- Next test the initializer's frame and pointer choices or review the complete
  line update at `0x425850`. A double zero arm adds a double constant and does
  not recover the native float selection.

`LaserLineInf::Unknown00` at `0x425370` has complete source in
`src/LaserLineCommands.cpp` and canonical frontier `laser-line-commands`.
The reviewed owner is 1,236 bytes: 1,197 code, three alignment, five jump cells
and 16 selector bytes. Current source is 1,220 bytes; all 27 source fields resolve
diagnostically, with 1,007 complete-owner byte differences. It is not exact.

Preserve the ordered speed predicates: tag `0x100` accepts zero; tags `0x10/0x20/0x40` use
`>-999.0` with NaN fallback. The command-tag reference restores the direct ECX
prefix. Remaining differences concern constant-one sharing, integer temporary
registers, tail merging and selected float stores. Next inspect these compiler
choices or the related initialization/update bodies; avoid repeating the failed
spelling/type controls listed in [LASER](LASER.md#complete-line-command-processor-2026-12-02).

Latest private controls changed no maintained source: signed tag and first-flag
bitfield did not help; a signed counter view made the body larger. No laser C2
trace has been run. Existing read-only compiler tracing recipes are under
`.analysis/compiler-vc9/`.

- Cold build: `.analysis/laser-line-commands-checkpoint-cold-20261202g.log`.
- Full diagnostic: `.analysis/laser-line-commands-checkpoint-20261202g-full-replay-20261201.json`.
- Strict extent rejection: `.analysis/laser-line-commands-checkpoint-strict-20261202g.log`.
- Adding the slot 0 declaration changed `Laser.hpp`; all 43 existing exact
  consumers passed five scoped cold contexts:
  `.analysis/laser-header-affected-exact-replay-20261202g.log`.

## Recent accepted work

| Checkpoint | Complete primary exact contributions |
| --- | --- |
| `d132fda` | Global float reader at `0x4174B0`: 1,272 bytes, 117 fields including 69 table cells |
| `c3cbcdf` | Integer/float destination methods at `0x4173A0`/`0x4179B0`: 270/278 bytes, 21/19 fields |
| `f6f66f7` | Dialogue-side player animation pause at `0x41A0F0`: 287 bytes, 2 fields |

The pause implementation fills the existing `MarkSecondaryDialoguePlayerClear`
declaration called by dialogue opcode 21 at `0x41EB1C`. It signals event 3 across eight
animation-ID pairs, sets player flag `0x8` and clears `+0x8BC8`. See
[animation reset/pause](SECONDARY_PLAYER_ANIMATION_RESET.md) and
[global references](SECONDARY_GLOBALS.md) for full proofs and semantics.

## Other useful frontiers

These are distinct complete-owner gaps; no exact credit is implied.

| Scope | Remaining gap | Evidence and failed controls |
| --- | --- | --- |
| Global integer reader `0x416EE0` | Source 1,188/target 1,204; world-X tail merge and pointer registers | [SECONDARY_GLOBALS](SECONDARY_GLOBALS.md); retain the independent random-state caller |
| Dialogue constructor/replacement/actor cleanup | Constructor ID-result slot; factory index/zero register; cleanup frame/save placement | [SECONDARY_DIALOGUE](SECONDARY_DIALOGUE.md) |
| Replay recorder `0x435FE0` | Source 418/target 417; constant 5 sharing changes paired count checks | [REPLAY_INPUT_RECORDING](REPLAY_INPUT_RECORDING.md) |
| Angular conversion `0x418D20` | 16 stack-displacement bytes in complete 1,220-byte owner | [SECONDARY_HOST_BULLET_EFFECTS](SECONDARY_HOST_BULLET_EFFECTS.md) |
| Arc collision `0x418050` | Six operand-order bytes in complete 284-byte owner | [circular sampling](SECONDARY_HOST_BULLET_EFFECTS.md#complete-circular-sampling-and-oriented-collision-source) |
| Ending processor `0x40F4A0` | 22 bytes in complete 1,648-byte owner; text/case5 registers | [ENDING_SEQUENCE](ENDING_SEQUENCE.md) |
| Scene cleanup `0x41FE10` | Nine call/result-setup bytes in complete 1,203-byte owner | [RUNTIME_GAME_CLEANUP](RUNTIME_GAME_CLEANUP.md) |

The publisher `0x4556E0` and allocator `0x4569C0` are already canonical exact; older notes
calling them external or 116/123 are superseded. Positioned factories `0x455A70` and
`0x455B10` are separate 153- and 171-byte targets and remain open.

## Private artifacts

All configured exact output paths are present; existing frontier families,
original input, tools, TH11 Wine prefix, Ghidra project and useful analysis
sources/reports/traces are retained. Nineteen older frontier cache paths were
already absent; ARTIFACTS records them and the scoped rebuild procedure.
Obsolete unconfigured caches are archived; consult [ARTIFACTS](ARTIFACTS.md) before
following an old build path. Restore only the family needed for the next trial.
Native product closure, broad runtime testing and portability are later work.
