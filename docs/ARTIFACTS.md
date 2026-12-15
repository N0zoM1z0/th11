# TH11 private artifacts and storage hygiene

Tracked source, probes, ledgers, scripts and notes are the durable project.
Start at [RE_HANDOFF](RE_HANDOFF.md). Keep `resources/th11.exe`, the pinned
compiler, the game-specific Wine prefix, the Ghidra project and
`.analysis/factory-runtime/` private and intact. Keep target reviews, compiler
traces, trial source, comparison logs and receipts.

## Latest cleanup (2026-12-15)

Archived 1,042 inactive dispatcher trial-source directories and their 1,042
warm build directories. The 36 MiB archive replaces 2.7 GiB of file data.
Every archived member was compared to its original before removal. Reports,
current trial sources, configured outputs and private inputs remain unpacked.
The archive is local and ignored by Git.

- Archive: `.analysis/archives/older-boss190-variants-20261215.tar.zst`
- SHA-256: `5b44fd6aabc8c8866f01fbe2df099abe7a2fb863f981b008acde7bfc012b94ae`
- Directory inventory: `.analysis/archives/older-boss190-variants-20261215.dirs`

## Earlier cleanup (2026-12-13)

Archived 392 older, unconfigured dispatcher probe directories (4,004 files).
The 55 MiB archive replaces about 415 MiB of unpacked outputs. Each member
was verified by size and SHA-256 before removal. The current actor-update
probes, prior comparison bases, configured outputs, active replay and private
trial sources and logs remain unpacked. Git objects were also packed without
expiring reflogs or pruning objects.

- Archive: `.analysis/archives/older-dispatcher-probes-20261213.tar.xz`
- SHA-256: `5d513db432afd3e83a922f71e841d710ce9796426f87d1407e667ea0f8fc1919`
- Inventory: `.analysis/storage-handoff-verified-files-20261213.tsv`
- Summary: `.analysis/storage-handoff-summary-20261213.json`

## Keep unpacked

Keep configured exact and frontier outputs, the active family's trial inputs,
and any paths that a running replay or private probe reuses. Path presence
does not establish receipt freshness. Before pruning again, check active jobs
and `config/match-units.toml` for configured ancestors and descendants. Never
edit an old receipt to make a restored build appear current.

## Restore only the needed family

Find the exact path in the inventory and extract just that directory. For the
2026-12-15 archive, use a wildcard for its files because directory entries
are not stored separately:

```bash
rg -F '/164-binary-owner' .analysis/archives/older-boss190-variants-20261215.dirs
tar --zstd -xf .analysis/archives/older-boss190-variants-20261215.tar.zst \
  --wildcards 'build/probe-ltcg/gpt-6.2-sol-boss190/164-binary-owner/*'
```

Older archives were made in previous workspaces and may not be present here.
For `.tar.xz` archives, use `tar -xJf` with the recorded directory path.

| Earlier archive under `.analysis/archives/` | Inventory |
| --- | --- |
| `inactive-builds-handoff-20261212.tar.xz` | `.analysis/storage-handoff-verified-files-20261212.tsv` |
| `inactive-builds-handoff-20261206.tar.xz` | `.analysis/storage-handoff-verified-files-20261206.tsv` |
| `inactive-builds-handoff-20261204.tar.xz` | `.analysis/storage-handoff-verified-files-20261204.tsv` |
| `inactive-builds-handoff-20261203.tar.xz` | `.analysis/storage-handoff-verified-files-20261203.tsv` |
| `inactive-builds-agent-handoff-20261202h.tar.xz` | `.analysis/storage-handoff-verified-files-20261202h.tsv` |
| `inactive-builds-handoff-20261202.tar.xz` | `.analysis/storage-archive-verified-files-20261202.tsv` |
| `inactive-probe-builds-agent-handoff-20261201.tar.xz` | `.analysis/agent-handoff-archive-files-20261201.json` (archive was formerly `.tar.gz`) |
| `config-snapshots-20261201-handoff.tar.gz` | Historical manifest snapshots; use `tar -tzf` or `tar -xzf` |

Rebuild only the selected family if its restored receipt is stale. Storage
and prose cleanup do not require a build or replay.
