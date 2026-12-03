# TH11 private artifacts and storage hygiene

Tracked source, probes, ledgers, scripts and notes are the durable project.
Start at [RE_HANDOFF](RE_HANDOFF.md); totals come from [PROGRESS](PROGRESS.md).
Original game input, tool payloads and generated artifacts remain private.

## Handoff cleanup — 2026-12-04

Archived 475 inactive, unconfigured build directories (3,909 files). All
archived file sizes and SHA-256 digests matched the originals before removing
the unpacked copies. The single-threaded archive reduced 294,151,706 bytes
to 6,685,940 bytes, saving 287,465,766 bytes (about 274 MiB).

Archive: `.analysis/archives/inactive-builds-handoff-20261204.tar.xz`.
SHA-256: `e42892e18c4cbc22ea3d213b70a68330b9569cf949da4b0c25e449185180db5e`.
See `.analysis/storage-handoff-candidates-20261204.tsv`,
`.analysis/storage-handoff-verified-files-20261204.tsv` and
`.analysis/storage-handoff-summary-20261204.json` for the inventory and verification.

No configured family, active replay output, private input, analyzer project,
compiler, Wine prefix or analysis evidence was removed. All 425 configured
exact outputs were still present after archival. The trees occupied about
846 MiB (`build/`) and 332 MiB (`.analysis/`) afterward.

## Earlier cleanup — 2026-12-03

Archived 327 inactive, unconfigured build directories containing 1,804 files.
Every archived file was checked against its original SHA-256 before the loose
copy was removed. File content shrank from 129,564,441 to 3,513,868 bytes,
freeing 126,050,573 bytes (about 120 MiB). Compression used one CPU at nice 10.

Archive: `.analysis/archives/inactive-builds-handoff-20261203.tar.xz`.
SHA-256: `6ef245065075329e947f7574744f426482cae301c3268e8e2c5d86532cd6d158`.
Selection, verified file hashes and result are recorded in:

- `.analysis/storage-handoff-candidates-20261203.tsv`
- `.analysis/storage-handoff-verified-files-20261203.tsv`
- `.analysis/storage-handoff-summary-20261203.json`

All configured build paths, their ancestors/descendants and the private models
below were protected. All 9,291 protected files retained their sizes and
modification times. Every configured exact output path remains present.
Twenty frontier paths were already absent before cleanup; their names are in
`.analysis/storage-handoff-missing-outputs-20261203.tsv`. Cold-build a missing
frontier when needed. No TH11 compiler, Ghidra or debugger job was running.

Allocated storage after cleanup: `build/` about 826 MiB, `.analysis/` 305 MiB,
`.tools/` 764 MiB and `ghidra-project/` 14 MiB. These are storage snapshots,
not requirements for a new checkout.

## Retained working state

The original `resources/th11.exe`, compiler, game-specific Wine prefix,
Ghidra database and `.analysis/factory-runtime/` were retained. All analysis
sources, recipes, target reviews, comparisons, traces and prior archives remain.
Configured exact and existing frontier families stay unpacked, with their
objects, PE/MAP/PDB files and receipts.

These unconfigured private models also remain unpacked in `build/probe-ltcg/`:

- `BulletMotion-base-copy-value-return`
- `BulletMotion-integrated-value`
- `BulletMotion-typed-previous-value-return`
- `StageTween-integrated-value`
- `PlayerFactory-direct-members-20261201`
- `PlayerFactory-real-initializer-20261201`
- `AngularConversionWalk-20261202hw-walk-state`
- `TextFontLifetime-20261203jv`
- `TextFontGeneric-20261203jw`

Before another prune, inspect every build path in `config/match-units.toml`.
An unconfigured parent can contain a configured exact child. Preserve running
jobs and their reused inputs. A historical path in an analysis recipe may now
refer to an archived cache; that does not require keeping every trial unpacked.

## Restore only the needed family

Run from the repository root. List the archive, then extract the selected path:

```bash
tar -tJf .analysis/archives/inactive-builds-handoff-20261204.tar.xz
tar -xJf .analysis/archives/inactive-builds-handoff-20261204.tar.xz build/match-linked/FindSecondaryDialogueChild
```

Earlier archives are retained:

| Archive under `.analysis/archives/` | Contents / inventory |
| --- | --- |
| `inactive-builds-handoff-20261203.tar.xz` | 327 inactive families; `.analysis/storage-handoff-verified-files-20261203.tsv` |
| `inactive-builds-agent-handoff-20261202h.tar.xz` | 96 inactive families; `.analysis/storage-handoff-verified-files-20261202h.tsv` |
| `inactive-builds-handoff-20261202.tar.xz` | 245 inactive families; `.analysis/storage-archive-verified-files-20261202.tsv` |
| `inactive-probe-builds-agent-handoff-20261201.tar.gz` | 181 inactive families; `.analysis/agent-handoff-archive-files-20261201.json` |
| `config-snapshots-20261201-handoff.tar.gz` | 28 historical manifest snapshots |

Use `tar -tzf` / `tar -xzf` for gzip archives. Older cleanup narratives and
storage snapshots remain in Git history. Restoring an old cache does not make
its receipt current: rebuild only that selected context if its inputs changed.
Never edit historical receipts to manufacture a pass. Documentation and storage
cleanup require no compiler, analyzer, broad replay or runtime suite.
