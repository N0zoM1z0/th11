# TH11 private artifacts and storage hygiene

Tracked source, probes, ledgers, scripts and notes are the durable project.
Start at [RE_HANDOFF](RE_HANDOFF.md). Keep the original `resources/th11.exe`,
compiler, game-specific Wine prefix, Ghidra project and
`.analysis/factory-runtime/` private and intact. Keep target reviews, compiler
traces, trial source, comparison logs and receipts.

## Latest cleanup

Archived 803 inactive, unconfigured `build/probe-ltcg/` directories (4,156
files), reducing 306,596,229 bytes to 2,933,828 bytes. Each member was checked
by size and SHA-256 before removing the unpacked copy. The active interpreter
replay in `build/match-linked/` and all configured outputs were excluded.
All 427 configured exact output paths were present after cleanup; path
presence does not establish receipt freshness.

- Archive: `.analysis/archives/inactive-builds-handoff-20261206.tar.xz`
- SHA-256: `7644741cbe810ed3567055a820ff8eaea7ec13ac6c5ab74f704e39e67738c3d2`
- Inventory: `.analysis/storage-handoff-verified-files-20261206.tsv`

Recompressed the 2026-12-01 probe archive from gzip to xz, verifying that the
uncompressed tar stream has the same SHA-256. This saved another 99,987,966
bytes without changing members or extraction paths. Total file-content
savings were 403,650,367 bytes (about 385 MiB). See
`.analysis/storage-handoff-summary-20261206.json` and
`.analysis/storage-archive-recompression-20261206.log`.

## Keep unpacked

Configured exact and existing frontier families stay unpacked, with their
objects, PE/MAP/PDB files and receipts. A historical recipe may point into an
archived cache; that does not require the entire cache to remain unpacked.

The current interpreter controls are available under `build/probe-ltcg/`:

- `animation-execution-child-tail-draw-position-snapshot-20261206`
- `animation-execution-zero-lifetime-copy-20261206`
- `animation-execution-dynamic-lookup-20261206`

The cleanup also kept the manually retained bullet-motion, stage-tween,
player-factory, angular-conversion and font-lifetime contexts. Before a new
prune, check `config/match-units.toml` for configured ancestors and descendants,
and check active jobs and the inputs they reuse. Never edit a receipt to make
an old build appear current.

## Restore only the needed family

From the repository root, list the archive and extract the selected path:

```bash
tar -tJf .analysis/archives/inactive-builds-handoff-20261206.tar.xz
tar -xJf .analysis/archives/inactive-builds-handoff-20261206.tar.xz build/probe-ltcg/animation-execution-child-tail-shared-copy-20261206
```

| Earlier archive under `.analysis/archives/` | Inventory |
| --- | --- |
| `inactive-builds-handoff-20261204.tar.xz` | `.analysis/storage-handoff-verified-files-20261204.tsv` |
| `inactive-builds-handoff-20261203.tar.xz` | `.analysis/storage-handoff-verified-files-20261203.tsv` |
| `inactive-builds-agent-handoff-20261202h.tar.xz` | `.analysis/storage-handoff-verified-files-20261202h.tsv` |
| `inactive-builds-handoff-20261202.tar.xz` | `.analysis/storage-archive-verified-files-20261202.tsv` |
| `inactive-probe-builds-agent-handoff-20261201.tar.xz` | `.analysis/agent-handoff-archive-files-20261201.json` (archive was formerly `.tar.gz`) |
| `config-snapshots-20261201-handoff.tar.gz` | Historical manifest snapshots; use `tar -tzf` or `tar -xzf` |

Rebuild only the selected family if a restored receipt is stale. Storage and
prose cleanup do not require a build or replay.
