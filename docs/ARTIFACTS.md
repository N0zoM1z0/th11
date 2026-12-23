# TH11 private artifacts and storage

Tracked source, probes, ledgers, scripts and notes are the durable project.
Keep these private inputs intact: `resources/th11.exe`, `.tools/msvc900`,
`.tools/wineprefix-msvc900`, `ghidra-project/` and
`.analysis/factory-runtime/`. `build/` is disposable: every unit cold-builds.

## Cleanup on 2026-12-23

About 7.5 GB was released.

- Deleted `build/` outputs (probe copies, linked images and receipts, 4.7 GB).
- Deleted compiled outputs in the `$HOME/th11-*` snapshot trees (2.1 GB), then
  replaced the 52 trees with
  `.analysis/archives/th11-home-snapshots-20261223.tar.zst` (52 MB; source,
  logs, receipts and docs; verified with `tar -d` before removal; SHA-256
  `405a70b46f33e8eb42e8eaea86cfd15f4da85258352554c58f871b5affb77ddb`).
- Deleted compiled outputs and one-off probe scripts in `.analysis/`.
- Packed Git objects without pruning or expiring reflogs.

Restore one snapshot into an empty directory:

```bash
tar --zstd -xf .analysis/archives/th11-home-snapshots-20261223.tar.zst \
    -C /path/to/empty/dir th11-dispatch-slot-13-cold
```

## Older notes

Archives named by earlier handoffs (December 13 to 21) are no longer present.
Historical notes and receipts may name binaries under `build/` or
`$HOME/th11-*` that do not exist; rebuild the named unit instead. The index
`.analysis/storage/th11-paused-git-copies-20261217.tsv` maps removed trial
copies to reachable Git blobs.
