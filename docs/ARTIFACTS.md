# TH11 private artifacts and storage hygiene

The durable reconstruction is tracked in `src/`, `probes/`, `config/`,
`scripts/` and `docs/`. Resume from [RE_HANDOFF](RE_HANDOFF.md); project totals
come from [PROGRESS](PROGRESS.md).

## Handoff cleanup — 2026-12-02, pass h

Archived 96 inactive, unconfigured build directories containing 2,275 files,
verified every archived file against its original SHA-256, then removed the
loose directories. Selection protected every configured output path, including
configured descendants, and the six active private models listed below.
No repository compiler, Ghidra or debugger job was active.

| Measure | File-content bytes |
| --- | ---: |
| Loose files archived | 225,190,614 |
| Single-threaded xz archive | 9,281,120 |
| Net storage reduction | 215,909,494 (about 206 MiB) |

Archive: `.analysis/archives/inactive-builds-agent-handoff-20261202h.tar.xz`.
SHA-256: `7d1a73d19b6d10b49c87b8bac178a67f889c71b3c73df2108b1c09ba360818c9`.
Private selection, verified hashes and summary:

- `.analysis/storage-handoff-candidates-20261202h.tsv`
- `.analysis/storage-handoff-verified-files-20261202h.tsv`
- `.analysis/storage-handoff-summary-20261202h.json`

All 8,848 existing protected files retained their sizes and modification times.
All configured exact output paths are present. Nineteen older frontier output
paths were already absent and do not intersect this cleanup; their unit names
are recorded in `.analysis/storage-handoff-missing-outputs-20261202h.tsv`.
Cold-build a selected missing frontier rather than assuming its cache exists.

Allocated usage after this pass is about 795 MiB for `build/`, 283 MiB for
`.analysis/` including archives, 764 MiB for `.tools/` and 14 MiB for
`ghidra-project/`. These are storage snapshots, not build requirements.

## Retained working state

Keep the original `resources/th11.exe`, pinned compiler and TH11 Wine prefix,
Ghidra project and isolated `.analysis/factory-runtime/` state. Analysis sources,
recipes, target reviews, comparisons, compiler traces and earlier archives were
retained. Configured exact and existing frontier families remain unpacked with
their objects, PE/MAP/PDB files and receipts.

These unconfigured private models also remain unpacked under `build/probe-ltcg/`:

- `BulletMotion-base-copy-value-return`
- `BulletMotion-integrated-value`
- `BulletMotion-typed-previous-value-return`
- `StageTween-integrated-value`
- `PlayerFactory-direct-members-20261201`
- `PlayerFactory-real-initializer-20261201`

Before a future prune, inspect all build paths in `config/match-units.toml`.
Protect ancestors and descendants as well as the named family itself: an
unconfigured parent can contain a configured exact child. Preserve active jobs
and their reused inputs. An old path reference can identify an experiment
whose generated cache is now archived; it does not require keeping every trial
unpacked.

## Restore only the family needed

Run from the repository root. List the archive first, then select one family:

```bash
tar -tJf .analysis/archives/inactive-builds-agent-handoff-20261202h.tar.xz
tar -xJf .analysis/archives/inactive-builds-agent-handoff-20261202h.tar.xz build/probe-ltcg/EndingProcess-focus-20261202
```

The older archives also remain available:

| Archive under `.analysis/archives/` | Contents |
| --- | --- |
| `inactive-builds-handoff-20261202.tar.xz` | Earlier 245 inactive build families; verified inventory in `.analysis/storage-archive-verified-files-20261202.tsv` |
| `inactive-probe-builds-agent-handoff-20261201.tar.gz` | Earlier 181 inactive probe families; inventory in `.analysis/agent-handoff-archive-files-20261201.json` |
| `config-snapshots-20261201-handoff.tar.gz` | 28 historical manifest snapshots |

For gzip archives use `tar -tzf` / `tar -xzf` with the selected path. Full older
cleanup narratives remain in Git; their sizes and unpacked-path lists describe
those earlier snapshots.

Restoring an old cache does not make its receipt current. Rebuild that selected
context before an exact comparison when inputs differ. Never rewrite historical
receipts to manufacture a pass. Documentation/storage cleanup needs no compiler,
Ghidra run, broad replay or runtime suite.
