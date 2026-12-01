# TH11 private artifacts and storage hygiene

The durable reconstruction is tracked in `src/`, `probes/`, `config/`,
`scripts/` and `docs/`. Resume from [RE_HANDOFF](RE_HANDOFF.md); generated totals
are in [PROGRESS](PROGRESS.md).

## Retain

- `resources/th11.exe`: the pinned original Japanese v1.00a target.
- `.tools/`, including the configured TH11 Wine prefix and pinned compiler.
- `ghidra-project/` and `.analysis/factory-runtime/`: the analyzer database,
  settings and isolated runtime state.
- All configured build families, including their complete objects, PE/MAP/PDB
  outputs and receipts. Several units can share one family.
- Useful analysis sources, recipes, traces, comparisons and target reviews.
- Current private models identified in the handoff, including any support
  objects reused by incremental experiments.

Before deletion, inspect every build path in `config/match-units.toml`.
Protect configured descendants as well as directly configured directories.
An unconfigured parent can contain a configured exact child. Preserve active
jobs and the inputs they reuse. A historical path reference alone does not
make an obsolete generated cache an active model.

## Handoff cleanup on 2026-12-01

Reclaimed **74,077,242 bytes (70.65 MiB)** of file content:

| Action | Result |
| --- | --- |
| Removed obsolete unconfigured private build caches | 44 directories, 788 files, 52,851,472 bytes |
| Compressed old complete manifest snapshots | 28 files, from 23,451,122 to 2,225,352 bytes |

All configured artifact families were protected, including nested families;
6,880 retained files had unchanged size and modification time. The original
target, compiler, game-specific prefix, analyzer state and useful analysis
sources/logs were untouched. The retained private caches are listed in
[RE_HANDOFF](RE_HANDOFF.md). Removed cache outputs can be rebuilt from their
retained recipes if a historical experiment is needed again.

Private inventories:

- `.analysis/storage-delete-candidates-20261201.tsv`: removed build paths,
  file counts and bytes.
- `.analysis/storage-snapshot-candidates-20261201.txt`: archived snapshot paths.
- `.analysis/storage-cleanup-summary-20261201.json`: measured totals.

The 28 snapshots are preserved byte-for-byte in
`.analysis/archives/config-snapshots-20261201-handoff.tar.gz`; archive contents
were compared with the originals before removing the loose copies. Inspect
or extract an individual historical file from the repository root:

```bash
tar -tzf .analysis/archives/config-snapshots-20261201-handoff.tar.gz
tar -xzf .analysis/archives/config-snapshots-20261201-handoff.tar.gz .analysis/OLD_FILENAME
```

After cleanup, measured usage was about 602 MiB for `build/`, 101 MiB for
`.analysis/`, 764 MiB for `.tools/` and 14 MiB for `ghidra-project/`.

## Earlier cleanup records

| Date | Recorded cleanup |
| --- | --- |
| 2026-11-22/23 | Inventories in `.analysis/storage-cleanup-20261122.txt` and `storage-cleanup-20261123.txt` |
| 2026-11-26 | 347.71 MiB across two passes; inventories `storage-cleanup-20261126.tsv` and `storage-prune-20261126.tsv` |
| 2026-11-28 | About 170 MiB of obsolete experiments/intermediates, then about 4.6 GB, mainly eight unused Wine prefix copies |

Detailed historical descriptions remain in Git. The November 28 second pass
removed the old `build/probe-ltcg/Execution*` models; earlier notes saying they
remain describe an intermediate state. Their findings and source records stay
in `.analysis/` and [ANIMATION_EXECUTION](ANIMATION_EXECUTION.md).

A November 26 pass initially missed configured children and deleted two exact
caches. Both were recovered with cold compilation and complete zero-difference
comparisons. Logs are
`.analysis/storage-recovery-scale-animation-color-channel.log` and
`.analysis/storage-recovery-build-animation-vm-quad.log`. This is why cleanup
must protect ancestors and descendants of configured families.

## Rebuilding

Rebuild only the context needed for the next task. Missing intermediates or
stale inputs require that context's cold build before comparison. Never rewrite
historical receipts to make a pruned family appear current. Storage and prose
cleanup do not require a full cohort replay or broad runtime suite.
