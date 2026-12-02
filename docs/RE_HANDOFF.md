# TH11 reconstruction handoff — 2026-12-02

Reconstruction is active. The current checkpoint adds complete 1,175-byte
line-laser Update source and reviews its full boundary. The latest exact
addition remains the 181-byte Draw owner. No heavy job is active at this checkpoint.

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

## Current work: line-laser initialization and patterns

Two complete public primary-TU contributions are newly exact:

- `TransformLaserSprite`, `0x425330`, 59 bytes and two table fields; checkpoint
  `11eddcf`. Final proof: `.analysis/laser-sprite-transform-final-strict-20261202o.json`.
- `LaserLineInf::Unknown34`, `0x425AD0`, 248 bytes and four fields. This slot 13
  angular-step owner uses the real timer/sound bodies to recover their ESI
  interfaces. Proof: `.analysis/laser-line-angular-step-final-strict-20261202o.json`.

The latest checkpoint also makes `LaserLineInf::Draw` at `0x426160` exact:
181 bytes and all 12 fields pass `.analysis/laser-line-draw-first-strict-20261202s.json`.
Its real renderer-owner body needs an independent dynamic renderer caller;
otherwise LTCG removes the two native ECX renderer loads and emits 169 bytes.
The draw and all 45 earlier exact header consumers pass
`.analysis/laser-draw-header-affected-cold-20261202s.log` (46 units, eight contexts).

Both new owners and all 43 earlier exact `Laser.hpp` consumers pass the final
scoped cold replay: `.analysis/laser-pattern-header-affected-cold-20261202o.log`
(45 units in seven contexts). No full-cohort replay was run.

| Complete source frontier | Current gap | Next useful action |
| --- | --- | --- |
| Line Update `0x425CC0`, 1,175 bytes | Source 1,174; 34 resolved fields; 923 differences | Reconstruct collision helper `0x432070` to recover its EAX point interface; investigate aligned frame and FPU scheduling. |
| Line initializer `0x4250B0`, 636 bytes | Source 618; 15 resolved fields; 587 differences | Trace aligned-frame/saved-pointer and float-selection choices. Direct embedded-VM members now preserve separate flag stores. |
| Reflection slot 16 `0x425850`, 639 bytes | Source 641; 19 resolved fields; 459 differences | Inspect spawn callee parameter optimization for its EDI request/stack-kind interface. The source callee still uses two stack arguments. |
| Command slot 0 `0x425370`, 1,236 bytes | Source 1,220; 27 resolved fields; 1,007 differences | Constant-one sharing, temporary registers, tail merging and float stores. |

For the first two rows, complete final diagnostics are
`.analysis/laser-line-{initialize,reflection}-final-20261202o-full-replay-20261201.json`;
strict extent rejections are `.analysis/laser-line-{initialize,reflection}-final-strict-20261202o.log`.
The command proof remains at `.analysis/laser-line-commands-checkpoint-20261202g-full-replay-20261201.json`.

Preserve the two distinct VM binders and spawn/command sound fields. Command
speed tag `0x100` accepts zero; tags `0x10/0x20/0x40` require `>-999.0`, with
NaN fallback. Reflection tests are strict and independent after an inclusive
outer field test. Source, controls and target evidence are in
[LASER](LASER.md#line-initialization-and-shared-sprite-callback-2026-12-02).
The initializer's `/Oy-`, `/fp:fast`, reference and double-value controls remain
private; their failures are recorded there. The real embedded-VM constructor
removes the spawn's extra EH frame but leaves its parameter gap. No laser C2
trace has been run; existing read-only recipes are under `.analysis/compiler-vc9/`.
Update now has complete source in `src/LaserLineUpdate.cpp`. The full target
review covers 348 instructions, 33 branches and three returns with no interior
entry or table. Preserve the positive growth predicate and ordered-zero
secondary-VM execution; the decompiler's inverted growth condition mishandles NaN.
Full diagnostic: `.analysis/laser-line-update-full-replay-20261201.json`;
strict complete-size rejection: `.analysis/laser-line-update-strict-20261202u.log`.
Double-width/direct-scale controls did not help and remain private. Slot 6's
first two arguments now use pointer types, confirmed by the collision call;
its four-word physical ABI is unchanged. The infinite initializer remains open.
All 46 existing exact header/base-source consumers pass eight scoped contexts:
`.analysis/laser-update-header-affected-cold-20261202w.log`. Update remains a
frontier; exact totals are unchanged.
Adding the complete real ECL instruction caller did not change spawn's RET8
interface. Putting factory and reflection in one TU, in either definition order,
also leaves reflection at 641 bytes/19 fields/459 differences. Controls are in
`.analysis/laser-spawn-real-ecl-20261202p.log` and
`.analysis/laser-spawn-same-tu-20261202t.log`. Next inspect callee parameter
optimization rather than repeating these caller/partition controls.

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
