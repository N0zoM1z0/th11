# TH11 private artifacts and storage

Tracked source, probes, ledgers, scripts and notes are the durable project.
Do not use `git clean -xfd`: the ignored files include the private inputs and
verified artifacts another agent needs.

| Path | Keep or regenerate |
| --- | --- |
| `resources/th11.exe`, `.tools/`, `ghidra-project/`, `.analysis/factory-runtime/` | Keep. These hold the target, pinned compiler, runtime selectors, isolated Wine state and analyzer state. Use [SHARED_TOOLS.md](SHARED_TOOLS.md) to recover local tools. |
| Configured `output_dir` in `config/match-units.toml` | Keep the receipt with its complete PE/MAP/PDB or COFF family. Some configured outputs live under `build/probe-ltcg/`, not `build/match-linked/`. A receipt without its artifacts cannot be verified. |
| `build/probe-ltcg/lk/` and `build/probe-ltcg/vr/` | Keep working controls listed in [RE_HANDOFF.md](RE_HANDOFF.md) and source variants that are not otherwise saved. Remove superseded trial links and generated source copies only when the recipe and useful evidence are retained. |
| `build/probe-ltcg/objcache/` | Regenerable compiler inputs. Prune unused entries only when no probe build is running; the next probe may need to recompile them. |
| `.analysis/` | Keep evidence, variant scripts, patches and archives. Inspect `.analysis/tmp/` before deleting anything from it. |

Check the worktree, running jobs and configured paths before cleanup. If a
required output is missing or stale, cold-build only its unit. A warm link can
still be a useful diagnostic, but does not replace a verified receipt.

## Latest handoff cleanup

Pruned 587 content-keyed probe objects last used over 48 hours ago or with
no matching source stem in the checkout's source and private probe paths.
This freed **117.9 MiB** and kept the 791 recent reusable objects. No linked
control, configured proof family, receipt, or source variant was removed in
this pass. Inventory: `.analysis/storage/handoff-stale-object-cache.tsv`.

Earlier replay-stage cleanup retained the useful 387-, 388-, and 386-byte
controls. Its inventory is `.analysis/storage/handoff-stage-and-retired-cleanup.log`.
The receipts in `.analysis/storage/handoff-retired-receipts/` are historical;
they cannot verify artifacts that were removed.

## Archived evidence

Old notes may point to local outputs that were removed. Check the archives for
source and evidence before rerunning an experiment; build outputs referenced
by historical receipts may still need regeneration.

- `.analysis/archives/th11-analysis-runs-20261224.tar.zst` — older experiment
  folders. Restore only the needed path with `tar --zstd -xf ARCHIVE PATH`.
- `.analysis/archives/th11-analysis-s26-20261227.tar.zst` — earlier interpreter
  probe work. Keep active scripts unpacked when other recipes import them.
- `.analysis/archives/th11-home-snapshots-20261223.tar.zst` — old private
  snapshot source, logs and receipts. Extract into an empty directory, not over
  this checkout. `.analysis/storage/th11-paused-git-copies-20261217.tsv.zst`
  maps the removed trial copies to reachable Git blobs.

Archives mentioned in handoffs dated December 13–21 are no longer present.
