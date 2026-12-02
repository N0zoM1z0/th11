# TH11 reconstruction handoff — 2026-12-02

## Current checkpoint

ParsePbgDirectoryEntries at 0x441A60 is complete primary exact: 363 bytes,
130 instructions and all seven fields. A local input cursor, standard string
operations, stepwise metadata reads and a signed ascending source index
recover the native stack countdown, EH slots and compiler alignment.
Strict proof: `.analysis/parse-pbg-directory-entries-standard-loop-strict-20261202.json`.
The array allocator binding follows pinned new2.obj's transparent tail-forward
to the common CRT allocator; the owner-named EH address does not prove separate
handler code. Details: [directory parser](PBG_DIRECTORY_LOADER.md#complete-363-byte-directory-entry-construction-and-parsing-owner).
All five affected exact units pass three cold contexts in 30 seconds:
`.analysis/pbg-entry-parser-affected-cold-20261202.log`. Their current reports
use `.analysis/UNIT-standard-loop-strict-20261202.json`.

OpenPbgResFileSession at 0x441650 and DestroyPbgResourceSession at 0x4415B0
are now complete primary exact: 101 bytes/six fields and ten bytes/one field.
Late vtable publication and an ordinary member-call producer close their gaps
without changing the /GL owners. Current strict proofs:
`.analysis/open-pbg-resfile-session-resfile-publication-strict-20261202.json`
and `.analysis/pbg-resource-session-destructor-resfile-publication-strict-20261202.json`.
All twelve actual consumers of the changed shared source pass nine cold
contexts in 209 seconds:
`.analysis/pbg-resfile-publication-affected-cold-20261202.log`.
See [Pbg lifetime proofs](PBG_RESOURCE_SESSION.md#complete-resfile-opening-and-session-destruction).

LoadPbgSessionDirectory at 0x441910 is now complete primary exact:
336 bytes, 126 instructions, 15 calls and ten fields. Source stream rereads,
header/decoded lifetimes and a packed-length snapshot restore its full frame
and register allocation. The ordinary-COFF parser producer preserves the
observed three-stack-argument boundary; the real parser remains /GL.
Proof: `.analysis/load-pbg-session-directory-resfile-publication-strict-20261202.json`.

Its real File-mode caller at 0x4415C0 is also complete primary exact:
134 bytes, 48 instructions and eleven fields, proved by
`.analysis/open-pbg-file-session-resfile-publication-strict-20261202.json`.
Their complete cold proofs cover the affected scope. See [directory](PBG_DIRECTORY_LOADER.md#complete-336-byte-directory-loader)
and [File](PBG_RESOURCE_SESSION.md#complete-file-opener-with-the-real-directory-loader).

Four initialization/path owners now have complete cold primary exact proofs:

- InitializeRuntimeCameras, 0x42AAE0: 807 bytes, 69 fields;
  `.analysis/runtime-camera-startup-primary-strict-20261202.json`.
- InitializeRuntimeSessionResources, 0x429560: 226 bytes, 27 fields;
  `.analysis/initialize-runtime-session-resources-resfile-publication-strict-20261202.json`.
- LoadRuntimeVersionData, 0x4294B0: 174 bytes, 15 fields;
  `.analysis/load-runtime-version-data-resfile-publication-strict-20261202.json`.
- DuplicatePbgResourcePath, 0x441BD0: 47 bytes, one malloc field;
  `.analysis/pbg-path-standard-primary-strict-20261202.json`.

The resource callback's canonical family now includes its real version loader,
camera, VM, renderer-buffer and text bodies. The version data is th11_0100a.ver:
MainRuntime+0x9A0 holds size and +0x9A4 holds the pointer freed at session exit.
The Pbg opener must reread its owned stream after directory/path preparation.
Standard strlen+1/strcpy recovers the path helper's EDI lifetime and the
version loader's ECX session/EAX filename call boundary. A negative version
failure branch preserves native error/return placement. See
[application](RUNTIME_APPLICATION.md#complete-archive-and-version-loading),
[camera startup](RENDER_CAMERA.md#complete-runtime-camera-startup) and
[Pbg](PBG_RESOURCE_SESSION.md#owned-stream-reload-restores-the-version-loader-boundary).

Current related strict reports use
`.analysis/UNIT-resfile-publication-strict-20261202.json`.
Progress totals come from [PROGRESS](PROGRESS.md).

Complete affected diagnostics retain these open gaps:

- WinMain, 0x445510: target 2,193 bytes; candidate 2,176 bytes, 209 fields,
  1,194 differences. Its 0x12C frame and RET16 agree. Preserve the ordinary
  COFF CRT-entry probe, untyped allocation snapshots and real log body.
  `.analysis/runtime-main-owned-stream-20261202-full-replay-20261201.json`.
- ReleaseRuntimeSession, 0x429650: complete 431 bytes, 35 fields; twelve
  entry bytes differ because register saves move below the sound-drain loop.
  All subsequent bytes agree.
  `.analysis/runtime-release-owned-stream-20261202-full-replay-20261201.json`.
- InitializeRuntimeSession, 0x4298C0: complete 738 bytes, 40 fields; nine
  context-pointer stores move earlier, leaving 150 differences. Context last
  instead caches MainRuntime in EBP and gives 713 bytes. Real resource/camera
  bodies do not change the gap:
  `.analysis/runtime-session-initialize-real-resources-20261202-full-replay-20261201.json`.

## Next useful work

1. **Application/session owners above.** Fix chain-head store scheduling and
   window-size registers in WinMain; retain the native EBP flags3 allocation
   while moving the initializer's context stores later. Whole-startup linkage
   also leaves WinMain unchanged:
   `.analysis/runtime-main-startup-graph-20261202-full-replay-20261201.json`.
2. Other substantial frontiers remain in [scene cleanup](RUNTIME_GAME_CLEANUP.md),
   [bullet value returns](BULLET.md#paired-value-return-boundaries-and-the-remaining-four-callee-bytes)
   and [spell initialization](SECONDARY_SPELL_STAGE.md). Basic PresentFrame's
   stack-alignment gap is in [frame dispatch](FRAME_LOOP.md).

## Resume rules

Read [AGENTS](../AGENTS.md), [RE_WORKFLOW](RE_WORKFLOW.md), [ORACLES](ORACLES.md)
and [SHARED_TOOLS](SHARED_TOOLS.md). Inspect status/diff; verify target/toolchain
once on resume. Use only original Japanese TH11 v1.00a, ignored resources/th11.exe,
SHA-256 `2978b17f6184d100d249d4311348dd30c5c32ec75c014b667a525b797d3d8813`.
Keep VC9 RTM21022 and established /GL owners. Use scripts/repo-python and direct
scripts/ghidra.py, without REA. Serialize compiler/Wine and Ghidra; retain CPU9,
nice10 and the 768 MiB Java heap. No compiler/analyzer jobs remain.

Replay only changed exact units and actual consumers. Prose needs diff review,
not cold compilation or receipt refreshes. Commit with `gpt-6.1-sol: ` and push.
Private artifacts remain in their existing ignored locations; consult
[ARTIFACTS](ARTIFACTS.md) before restoring archived experiments. Native product
closure, broad runtime testing and portability remain later work.
