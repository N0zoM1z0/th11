# TH11 private artifacts and storage hygiene

Tracked source, probes, ledgers, scripts and notes are the durable project.
Start at [RE_HANDOFF](RE_HANDOFF.md). Keep `resources/th11.exe`, the pinned
compiler, the game-specific Wine prefix, the Ghidra project and
`.analysis/factory-runtime/` private and intact. Keep target reviews, compiler
traces, trial source, comparison logs and receipts.

## Latest cleanup (2026-12-12)

Archived 1,468 inactive, unconfigured `build/probe-ltcg/` directories
(33,421 files). The archive is 332 MiB and saves **3.95 GiB** after compression.
Every member was checked by size and SHA-256 before the unpacked copy was
removed. The scoped replay, configured outputs, dispatcher trial families
and previously retained manual contexts were excluded.

- Archive: `.analysis/archives/inactive-builds-handoff-20261212.tar.xz`
- SHA-256: `b38f43c780c4145f86a91b7305e0ad0460259103dfdd252cbc4f534f01278f49`
- Inventory: `.analysis/storage-handoff-verified-files-20261212.tsv`
- Summary: `.analysis/storage-handoff-summary-20261212.json`

## Keep unpacked

Keep configured exact and frontier outputs, the active family's trial inputs,
and any paths that a running replay or private probe reuses. Path presence
does not establish receipt freshness. Before pruning again, check active jobs
and `config/match-units.toml` for configured ancestors and descendants. Never
edit an old receipt to make a restored build appear current.

## Restore only the needed family

From the repository root, find the exact path in the inventory and extract it
from the corresponding archive. For example:

```bash
rg -F 'build/probe-ltcg/gpt-web-resume5-factory-member/' .analysis/storage-handoff-verified-files-20261212.tsv
tar -xJf .analysis/archives/inactive-builds-handoff-20261212.tar.xz build/probe-ltcg/gpt-web-resume5-factory-member
```

| Earlier archive under `.analysis/archives/` | Inventory |
| --- | --- |
| `inactive-builds-handoff-20261206.tar.xz` | `.analysis/storage-handoff-verified-files-20261206.tsv` |
| `inactive-builds-handoff-20261204.tar.xz` | `.analysis/storage-handoff-verified-files-20261204.tsv` |
| `inactive-builds-handoff-20261203.tar.xz` | `.analysis/storage-handoff-verified-files-20261203.tsv` |
| `inactive-builds-agent-handoff-20261202h.tar.xz` | `.analysis/storage-handoff-verified-files-20261202h.tsv` |
| `inactive-builds-handoff-20261202.tar.xz` | `.analysis/storage-archive-verified-files-20261202.tsv` |
| `inactive-probe-builds-agent-handoff-20261201.tar.xz` | `.analysis/agent-handoff-archive-files-20261201.json` (archive was formerly `.tar.gz`) |
| `config-snapshots-20261201-handoff.tar.gz` | Historical manifest snapshots; use `tar -tzf` or `tar -xzf` |

Rebuild only the selected family if its restored receipt is stale. Storage
and prose cleanup do not require a build or replay.
