# TH11 reconstruction handoff — 2026-12-02

Reconstruction is active. The current checkpoint makes the complete line-laser
initializer exact and adds full source for infinite initialization. The real VM
interpreter and visible caller recover the shared aligned-frame gap.

## Resume

Read [AGENTS](../AGENTS.md), [RE_WORKFLOW](RE_WORKFLOW.md), [ORACLES](ORACLES.md)
and [SHARED_TOOLS](SHARED_TOOLS.md). Inspect status/diff and verify target and
compiler once. Only original Japanese TH11 v1.00a is allowed: ignored
`resources/th11.exe`, SHA-256
`2978b17f6184d100d249d4311348dd30c5c32ec75c014b667a525b797d3d8813`.

Use `scripts/repo-python`, direct `scripts/ghidra.py` and VC9 RTM21022. Preserve
established `/GL` owners. Serialize compiler/Wine and Ghidra jobs; retain the
one-CPU, nice 10, 768 MiB Java defaults. Replay changed exact units and actual
shared-input consumers only. Commit with `gpt-6.1-sol: ` and push. Counts come
from [PROGRESS](PROGRESS.md).

## Current laser work

Recent complete exact contributions are the shared sprite callback at
`0x425330` (59 bytes), angular-step slot at `0x425AD0` (248 bytes) and Draw at
`0x426160` (181 bytes). Final proofs are respectively
`.analysis/laser-sprite-transform-final-strict-20261202o.json`,
`.analysis/laser-line-angular-step-final-strict-20261202o.json` and
`.analysis/laser-line-draw-final-strict-20261202s.json`.

`BeginLaserIteration` at `0x424910` and `NextLaserIteration` at `0x424920` are
now exact complete 16-/29-byte owners, each with one global address field.
Final proofs are `.analysis/laser-iteration-{begin,next}-final-strict-20261202an.json`.
The positive main block in next recovers its native null-return layout;
an early null return produces 27 bytes. The cursor header change and new owners
pass all 48 selected exact functions in nine contexts:
`.analysis/laser-traversal-header-affected-cold-20261202an.log`.

The line initializer at `0x4250B0` is now a complete exact 636-byte public
primary-TU owner with all 16 fields replayed. Proof:
`.analysis/laser-line-initialize-final-strict-20261202aw.json`.
Its family now includes the real animation interpreter with its existing
`/Oy- /Ob2 /GL` profile and primitive normal supports. Script/file/VM declaration
order restores the second-VM saves, explicit positive/fallback assignments avoid
an extra float spill, and position-before-value assignment recovers stack slot
`+0x14`. All 49 affected exact owners pass in nine contexts:
`.analysis/laser-initializers-header-affected-cold-20261202ax.log`.

| Complete source frontier | Current gap | Next useful action |
| --- | --- | --- |
| Shared collision `0x432070`, 639 bytes | Source 643; 7 fields; 481 differences | Resolve vector-slot permutation, EDI versus ESI player and FPU scheduling. Native 52-byte frame recovered. |
| Line Update `0x425CC0`, 1,175 bytes | Source 1,174; 34 fields; 955 differences with real collision support | EAX point/RET12 interface recovered; aligned frame and FPU scheduling remain. |
| Infinite initializer `0x4270F0`, 455 bytes | Source 457; 12 fields; 115 differences | Resolve tail ESI zero sharing and one parameter-pointer/FPU load order; first 340 bytes equal. |
| Reflection `0x425850`, 639 bytes | Source 641; 19 fields; 459 differences | Inspect spawn callee parameter optimization for EDI request/stack kind. |
| Commands `0x425370`, 1,236 bytes | Source 1,220; 27 fields; 1,007 differences | Constant-one sharing, integer temporaries, tail merging and float stores. |

The infinite initializer's current full replay is
`.analysis/laser-infinite-initialize-checkpoint-20261202ay-full-replay-20261201.json`;
strict extent rejection is `laser-infinite-initialize-checkpoint-strict-20261202ay.log`.

The collision and Update contexts were cold-built independently. Current full
reports are `.analysis/{laser-player-collision,laser-line-update}-checkpoint-20261202af-full-replay-20261201.json`;
strict size rejections use the same prefix with `-strict.log`. Both remain
frontiers. Their implementation files have no existing exact consumer, as confirmed by
`.analysis/laser-collision-exact-consumer-selection-20261202af.log`.
The later cursor header change also cold-rebuilt both frontiers; current reports
use `cursor-header-20261202an` and retain the same sizes/fields/differences.

C2 traces are `.analysis/compiler-vc9/laser-collision-stacktrace-stack-20261202{ac,ag}.txt`.
Each debugger link equals its ordinary control over all 6,246 text bytes.
Two-dimensional value helpers allocate 28 local bytes. Three-dimensional output
helpers allocate 48 plus alignment, recovering the native 52-byte frame;
three-dimensional value returns use 60. The current vector colors place
maximum/difference/center at -12, minimum at -24 and scaled half-size at -36.
Simple declaration reordering leaves the same 643-byte/481-difference result.
Other unsuccessful controls and complete target evidence are in
[LASER](LASER.md#shared-laserplayer-collision-and-the-recovered-point-interface-2026-12-02).
New controls under `.analysis/laser-collision-{targeted,scale-controls,vectorclass}-20261202*.log`
also failed to recover the target. Float/reference scale parameters lose the
aligned frame; `/fp:strict` replaces the native CI intrinsics with ordinary calls.
Local references, reversed Y sum and vector class forms leave the main gap.

Preserve ordered outside rejection in collision, the positive Update growth
predicate, and ordered-zero secondary-VM execution. The decompiler's positive
collision gates and inverted growth condition mishandle unordered inputs.
Keep the two VM binders and spawn/command sound fields distinct. Command tag
`0x100` accepts zero; tags `0x10/0x20/0x40` require `>-999.0` with NaN fallback.

The full ECL caller and same-TU factory/reflection controls did not recover
spawn's EDI request parameter. Logs are
`.analysis/laser-spawn-real-ecl-20261202p.log` and
`.analysis/laser-spawn-same-tu-20261202t.log`; do not repeat those unchanged.
The infinite initializer has a reviewed complete boundary and full source;
its Update remains a further substantial target.

## Other useful frontiers

| Scope | Remaining gap | Evidence |
| --- | --- | --- |
| Integer reader `0x416EE0` | Source 1,188/target 1,204; world-X merge and pointer registers | [SECONDARY_GLOBALS](SECONDARY_GLOBALS.md); retain the independent random-state caller |
| Dialogue constructor/replacement/cleanup | Result slot, index/zero registers, frame/save placement | [SECONDARY_DIALOGUE](SECONDARY_DIALOGUE.md) |
| Replay recorder `0x435FE0` | Source 418/target 417; constant 5 sharing | [REPLAY_INPUT_RECORDING](REPLAY_INPUT_RECORDING.md) |
| Angular conversion `0x418D20` | 16 stack-displacement bytes in complete 1,220-byte owner | [SECONDARY_HOST_BULLET_EFFECTS](SECONDARY_HOST_BULLET_EFFECTS.md) |
| Arc collision `0x418050` | Six operand-order bytes in complete 284-byte owner | [circular sampling](SECONDARY_HOST_BULLET_EFFECTS.md#complete-circular-sampling-and-oriented-collision-source) |
| Ending `0x40F4A0` | 22 bytes in complete 1,648-byte owner | [ENDING_SEQUENCE](ENDING_SEQUENCE.md) |
| Scene cleanup `0x41FE10` | Nine call/result bytes in complete 1,203-byte owner | [RUNTIME_GAME_CLEANUP](RUNTIME_GAME_CLEANUP.md) |

The publisher `0x4556E0` and allocator `0x4569C0` are already exact. Positioned
factories `0x455A70`/`0x455B10` remain separate 153-/171-byte targets.
Preserve original input, tools, Wine prefix, Ghidra DB and useful private
artifacts. Consult [ARTIFACTS](ARTIFACTS.md) before using an old cache path;
restore only the needed family. Native product closure/runtime/portability are
later work.
