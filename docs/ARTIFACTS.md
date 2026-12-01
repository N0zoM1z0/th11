# TH11 private artifacts and storage hygiene

The durable reconstruction is tracked in `src/`, `probes/`, `config/`,
`scripts/` and `docs/`. Resume from [RE_HANDOFF](RE_HANDOFF.md); generated totals
are in [PROGRESS](PROGRESS.md).

## Current handoff cleanup — 2026-12-02

After the final affected replay passed, 245 inactive build directories
containing 4,293 files were archived. Every archived file was compared with
its expanded source before those directories were removed. Selection excluded
all manifest output families and their ancestors/descendants, plus the four
paired vector experiments and both current factory-frame experiments.

| Item | Bytes | MiB |
| --- | ---: | ---: |
| Expanded files archived | 361,755,610 | 345.00 |
| Single-threaded xz archive | 10,148,328 | 9.68 |
| Net reduction | 351,607,282 | 335.32 |

Archive: `.analysis/archives/inactive-builds-handoff-20261202.tar.xz`.
Its SHA-256 is
`2f3ff810a24b0b94f1240cc746ed8afa2232a37018727a97ca7ff9191647a916`.
Private selection and verification records are
`.analysis/storage-archive-candidates-20261202.tsv`,
`.analysis/storage-archive-verified-files-20261202.tsv` and
`.analysis/storage-cleanup-summary-20261202.txt`.

The eight reference/configured probe families from the preceding archive
remain unpacked. Two newer families also remain available:
`PlayerFactory-direct-members-20261201` and
`PlayerFactory-real-initializer-20261201`. All configured exact and frontier
outputs, analysis sources/reports/logs, earlier archives, target, toolchain,
Wine prefixes and Ghidra project are retained. No compiler or Ghidra job
was running during archiving/removal.

Restore only a family needed for the next experiment, from the repository root:

```bash
tar -tJf .analysis/archives/inactive-builds-handoff-20261202.tar.xz
tar -xJf .analysis/archives/inactive-builds-handoff-20261202.tar.xz build/probe-ltcg/PlayerStorage-typed-emitter-timer-20261201
```

After this pass, allocated usage is about 734 MiB for `build/`, 243 MiB for
`.analysis/` including all archives, 764 MiB for `.tools/` and 14 MiB for
`ghidra-project/`. These are a cleanup snapshot, not build requirements.

## What must remain available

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

## Previous archive on 2026-12-01

Archived 181 unconfigured, inactive probe-build directories
(3,862 files), then removed their loose copies after verifying
every archived file against its original SHA-256. The archive preserves the
complete objects, PE/MAP/PDB outputs and receipts byte-for-byte.

| Measure | File-content bytes | MiB |
| --- | ---: | ---: |
| Loose caches archived | 386,107,422 | 368.22 |
| Compressed archive | 109,595,682 | 104.52 |
| Net storage reduction | 276,511,740 | 263.70 |

All configured build families, including configured descendants, were retained.
The 7,367 protected files kept their sizes and modification
times. The target, compiler, TH11 Wine prefix, analyzer project/settings and
analysis sources/logs were untouched. No TH11 compiler or Ghidra process was
active during the cleanup. No configured `build/match-linked/` cache was removed.

The archive is
`.analysis/archives/inactive-probe-builds-agent-handoff-20261201.tar.gz`.
Private inventories are `.analysis/agent-handoff-storage-plan-20261201.json`,
`.analysis/agent-handoff-archive-files-20261201.json` and
`.analysis/agent-handoff-storage-summary-20261201.json`.

That pass left these `build/probe-ltcg/` families unpacked:

- `AnimationSurfaceCopyTracked`
- `BulletMotion-base-copy-value-return`
- `BulletMotion-integrated-value`
- `BulletMotion-typed-previous-value-return`
- `MenuControllerOwner`
- `PauseContinueMenuOwner`
- `SecondaryBrowserModeThreadTracked`
- `StageTween-integrated-value`

The four BulletMotion/StageTween value-return families are the current paired
frontier. The other four are configured families. Other historical recipes
still refer to their original paths; restore only the needed family before
using those artifacts, for example from the repository root:

```bash
tar -tzf .analysis/archives/inactive-probe-builds-agent-handoff-20261201.tar.gz
tar -xzf .analysis/archives/inactive-probe-builds-agent-handoff-20261201.tar.gz build/probe-ltcg/SpellRecordChecksum-output-pairs
```

Immediately after that earlier pass, allocated usage was about 651 MiB for `build/`,
217 MiB for `.analysis/` (including the archive), 764 MiB for `.tools/` and
14 MiB for `ghidra-project/`.

## Earlier pass on 2026-12-01

The earlier pass reclaimed 74,077,242 bytes (70.65 MiB): 44 unconfigured build
caches were removed and 28 complete manifest snapshots were compressed.
Its records remain in `.analysis/storage-delete-candidates-20261201.tsv`,
`.analysis/storage-snapshot-candidates-20261201.txt` and
`.analysis/storage-cleanup-summary-20261201.json`.
The snapshots are byte-for-byte preserved in
`.analysis/archives/config-snapshots-20261201-handoff.tar.gz`:

```bash
tar -tzf .analysis/archives/config-snapshots-20261201-handoff.tar.gz
tar -xzf .analysis/archives/config-snapshots-20261201-handoff.tar.gz .analysis/OLD_FILENAME
```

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
