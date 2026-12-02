# TH11 reconstruction handoff — 2026-12-02

## Current checkpoint

EndingTextPlayerConstructor (0x40F1D0) is complete primary exact: 687 bytes,
220 instructions and eighteen fields, including three owned loop alignments.
Early-return VM searches, three real timers and ThreadInf construction recover
the native layout. Strict proof:
`.analysis/ending-text-player-constructor-seven-context-strict-20261202.json`.
Its changed context passes one affected cold replay. See [ending](ENDING_SEQUENCE.md).
InitializeEndingSequence (0x40EC90,559 bytes) also has complete source; its
current cold primary contribution is559 bytes/27 fields/seven differences.
Real resource/log bodies, an early index snapshot, allocation-time argument
evaluation and the difficulty address escape recover the other sequences.
Proof: `.analysis/ending-sequence-seven-primary-strict-20261202.json`.
Next: six positioned-VM argument-preparation bytes and one SIB byte at40EDD2.
The file-member variant leaves five bytes and its own151/153 factory gap.
No exact credit yet. Full cleanup reviews also identify the next substantial
owners: 178-byte text destructor at40EA90 and405-byte scene destructor at40EEC0
(`.analysis/ending-cleanup-review-20261202.txt`, `.analysis/ending-lifetime-review-20261202.txt`).

DestroyRuntimeGameScene is now a complete cold 1,203-byte primary candidate
with all 120 fields replayed and only nine differing bytes, at the positioned-
VM call/result setup (0x41FF35..0x41FF51). Its first 294 and final 881 bytes agree. The
primary /EHs/free contract, concrete destruction locals and separate scene4/16
tests to one label restore its other control flow and deletion sequences.
Proof: `.analysis/runtime-cleanup-nine-primary-cold-20261202-full-replay-20261201.json`.
Three exact player consumers pass one affected context in 36 seconds:
`.analysis/runtime-cleanup-nine-affected-cold-20261202.log`.
See [scene cleanup](RUNTIME_GAME_CLEANUP.md#current-compiler-and-source-requirements).
Next: restore native file/hidden-result stack roles and temporary registers
without disturbing the matched body. The file-member factory remains 151/153;
its missing ECX preservation and register-save placement are open. Real
allocator/overlay source and a live returned-ID probe leave that gap unchanged.

ReadPbgResourceByName (0x4421E0, 218 bytes/eleven fields) and
GetPbgResourceSizeByName (0x4422C0, 202 bytes/ten fields) are complete primary
exact. The real inline File constructor fixes EH activation order; inline
cleanup and a common Win32 size operation restore the disk paths. An ordinary-
COFF ReadWhole caller preserves ECX this/RET4 while the body remains /GL.
All eighteen actual header consumers pass eight cold contexts in 61 seconds:
`.analysis/pbg-resource-inline-affected-cold-20261202.log`. Current strict
reports use `.analysis/UNIT-local-file-inline-strict-20261202.json`.
See [the resource APIs](PBG_RESOURCE_LOOKUP.md#complete-218-byte-resource-read-and-202-byte-size-apis)
for complete extents, field meanings and useful failed forms.

OpenPbgLowLevelFile at 0x441D50 is complete primary exact: 238 bytes,
79 instructions and six fields. Conditional mode scanning retains the native
post-loop character check. An ordinary-COFF caller preserves the virtual-slot
ECX this / RET8 boundary while the actual body stays /GL. Direct Ghidra review:
`.analysis/pbg-lowlevel-open-review-20261202.txt`. Strict proof:
`.analysis/pbg-low-level-file-open-mode-scan-strict-20261202.json`.
The two destructors and path resolver also pass: four affected units in three
cold contexts, 18 seconds, `.analysis/pbg-lowlevel-open-affected-cold-20261202.log`.
See [Open proof](PBG_LOW_LEVEL_FILE.md#complete-238-byte-open-owner).

The preceding Pbg session/directory owners are also complete primary exact:

| Owner | Address | Bytes / fields |
| --- | --- | --- |
| LoadPbgSessionDirectory | 0x441910 | 336 / 10 |
| ParsePbgDirectoryEntries | 0x441A60 | 363 / 7 |
| OpenPbgFileSession | 0x4415C0 | 134 / 11 |
| OpenPbgResFileSession | 0x441650 | 101 / 6 |
| DestroyPbgResourceSession | 0x4415B0 | 10 / 1 |

Current reports use `.analysis/UNIT-standard-loop-strict-20261202.json`;
all five pass three affected cold contexts in 30 seconds:
`.analysis/pbg-entry-parser-affected-cold-20261202.log`.
The parser's local input cursor, standard string operations, stepwise metadata
and signed ascending index recover native EH slots/countdown/alignment.
Its allocator binding follows the pinned default array allocator's transparent
forwarding to the common CRT allocator. Handler-address evidence and separate
handler code remain distinct. See [directory](PBG_DIRECTORY_LOADER.md) and
[session lifetime](PBG_RESOURCE_SESSION.md) for bindings and useful failed forms.

Earlier exact startup owners include the 807-byte camera initializer,
226-byte resource callback, 174-byte version loader and 47-byte path helper.
The version marker is th11_0100a.ver; MainRuntime+0x9A0/+0x9A4 hold size/data.
See [application](RUNTIME_APPLICATION.md) and [camera](RENDER_CAMERA.md).
Progress totals are generated from canonical ledgers in [PROGRESS](PROGRESS.md).

## Open gaps and next useful work

- WinMain, 0x445510: target 2,193 bytes; candidate 2,176, 209 fields and
  1,194 differences. Its 0x12C frame/RET16 agree. Preserve the normal CRT-entry
  producer, untyped allocations and real log body. Fix chain-head scheduling
  and window-size registers. `.analysis/runtime-main-owned-stream-20261202-full-replay-20261201.json`.
- ReleaseRuntimeSession, 0x429650: full 431 bytes/35 fields; twelve entry
  differences because saves move below the sound-drain loop. Every subsequent
  byte agrees. Empty do/for, explicit nonzero comparison and backward goto
  retain this gap: `.analysis/runtime-release-entry-loop-trials-20261202.log`.
  /Zi and /EHa also leave it unchanged; /Os changes other calls and gives 352 bytes:
  `.analysis/runtime-release-prologue-profile-trials-20261202.log`.
  Full comparison: `.analysis/runtime-release-owned-stream-20261202-full-replay-20261201.json`.
- InitializeRuntimeSession, 0x4298C0: full 738 bytes/40 fields, 150 differences
  from nine context stores moving earlier. Context last instead caches the
  runtime pointer in EBP and gives 713 bytes. Preserve native EBP flags3 while
  fixing scheduling. Real resource/camera bodies leave the gap unchanged:
  `.analysis/runtime-session-initialize-real-resources-20261202-full-replay-20261201.json`.
- Larger frontiers: [scene cleanup](RUNTIME_GAME_CLEANUP.md),
  [bullet value returns](BULLET.md#paired-value-return-boundaries-and-the-remaining-four-callee-bytes)
  and [spell initialization](SECONDARY_SPELL_STAGE.md).

## Resume rules

Read [AGENTS](../AGENTS.md), [RE_WORKFLOW](RE_WORKFLOW.md), [ORACLES](ORACLES.md)
and [SHARED_TOOLS](SHARED_TOOLS.md). Inspect status/diff; verify target/toolchain
once on resume. Use only original Japanese TH11 v1.00a, resources/th11.exe,
SHA-256 `2978b17f6184d100d249d4311348dd30c5c32ec75c014b667a525b797d3d8813`.
Use scripts/repo-python and direct scripts/ghidra.py, without REA. Keep VC9
RTM21022 and established /GL owners. Serialize Wine/compiler and Ghidra jobs;
retain CPU9, nice10 and 768 MiB Java heap. No jobs remain.

Replay changed exact units and actual consumers only. Prose needs diff review,
not compilation or receipt refresh. Commit with `gpt-6.1-sol: ` and push.
Keep private artifacts in ignored locations; consult [ARTIFACTS](ARTIFACTS.md)
before restoring archived experiments. Native product closure, broad runtime
comparisons and portability remain later work.
