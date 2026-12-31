# TH11 private artifacts and storage

Tracked source, probes, ledgers, scripts and notes are the durable project.
Keep these private inputs intact: `resources/th11.exe`, `.tools/msvc900`,
`.tools/wineprefix-msvc900`, `.tools/shared-runtimes.json`, `ghidra-project/`
and `.analysis/factory-runtime/`. A fresh clone has none of them. Do not use
`git clean -xfd` to prune this checkout.

Before removing outputs, check for running jobs and inspect `output_dir` in
`config/match-units.toml`: **some configured cold contexts live in
`build/probe-ltcg/`**, not `build/match-linked/`. Keep receipts with the full
PE/MAP/PDB and object family. A receipt alone cannot verify a missing image.
Keep private source overlays under `build/probe-ltcg/vr/`, useful warm control
images under `build/probe-ltcg/lk/`, and evidence under `.analysis/`.
`build/probe-ltcg/objcache/` contains regenerable compiler objects; pruning cold
entries saves space at the cost of recompiling them if a later probe needs them.

## Agent transfer cleanup

Removed 285 probe cache objects unused for more than three hours and 16
superseded browser/movement warm links, freeing **68.2 MiB** of allocated
files. Cold artifact families, current warm controls, overlays, and logs
were retained. Inventory: `.analysis/storage/agent-transfer-cleanup.log`.

## Recent cleanup inventories

Removed 40 rejected item, device, program-browser and rectangle-clear links
(about 16 MiB). Inventory: `.analysis/storage/item-device-browser-and-rectangle-cleanup.log`.

The preceding actor-dispatch and player-controller pass freed about 9.5 MiB.
Inventory: `.analysis/storage/actor-record-and-controller-plans-cleanup.log`.

The previous pass removed 52 rejected dialogue, HUD, item and ASCII links
(about 25 MiB). Inventory: `.analysis/storage/dialogue-hud-item-and-ascii-controls-cleanup.log`.

The preceding pass removed 60 rejected warm interpreter, menu, item and ASCII
links (about 28 MiB). Inventory: `.analysis/storage/current-codegen-rejected-links.list`.

## Earlier handoff cleanup

Removed 43 rejected warm actor and pause-ranking links, freeing about 30 MiB.
Kept the cold receipts and their artifacts, the actor Y-operand control, the
closest pause-ranking controls, and all private source overlays and logs.
See `.analysis/storage/{actor-lifetime,pause-ranking}-rejected-links.list`.

## Previous handoff cleanup

Removed 97 cached probe objects older than three hours and eight rejected
pair-tween/dialogue links, freeing 24 MiB. The preceding pass removed 58
rejected menu, actor, and reader links (30 MiB). The hot object cache,
configured proof families, source variants, and named comparison logs remain.
Local inventories: `.analysis/storage/agent-handoff-cleanup.log`,
`agent-handoff-pruned.list`, and `continuation-36-cleanup.log`.

## Earlier handoff: menu controller proof

Removed 836 older regenerable objects and
nine rejected probe links, freeing about 181 MiB. The hot probe cache, candidate
sources, named logs and the kept comparison images are still available. The
`MenuController.cpp` cold replay was writing separate canonical outputs during
cleanup; none of its objects, receipts or PE/MAP/PDB files were removed. See
[RE_HANDOFF.md](RE_HANDOFF.md) for the checkpoint and next comparisons.

## Earlier cleanup on 2026-12-30

After checking for running compiler jobs, removed 988 regenerable objects
from `build/probe-ltcg/objcache` and 14 rejected pause-ranking links, freeing
about 211 MiB. Kept `build/match-linked/`, private source overlays, warm
controls listed in [RE_HANDOFF.md](RE_HANDOFF.md), logs and compiler traces,
the original target, the Wine prefix and the Ghidra project. The first probe
link after cleanup may recompile support objects; reuse an existing verified
image for a read-only comparison.

## Handoff cleanup on 2026-12-29

Removed 1,729 disposable cached VC9 objects and 30 rejected or duplicate warm
links (about 378 MiB). Kept the cold match contexts and receipts, private tools
and target, Ghidra project, logs, and source overlays. The useful ASCII warm
link and its intermediate row-cursor control remain. The complete candidate
change is also saved as `.analysis/ascii-next/row-and-glyph-snapshots.patch`,
so it can be reproduced without the object cache.

## Cleanup on 2026-12-28

Removed the private probe object cache and 14 rejected or duplicate dialogue
and interpreter links (195 MB). Kept the verified link images, receipts, logs,
source overlays, and the closest controls for open functions. The HUD replay
was still running at the time, so its build directories were left intact.
See [RE_HANDOFF.md](RE_HANDOFF.md) for the current work.

## Cleanup on 2026-12-27

- Removed the old `build/` tree (2.4 GB), including its object cache, variant
  links and linked images. Rebuild missing canonical units rather than
  treating their historical receipts as current artifacts.
- Archived the experiment folder `.analysis/s26/` (44 MB) as
  `.analysis/archives/th11-analysis-s26-20261227.tar.zst` (2.6 MB, verified with
  `tar -d`; SHA-256
  `3edd1f0cba9e6bc2ffc017611bc029be73536fb30c81a6b2ff43fea549214795`). Only the
  variant scripts of the open interpreters stay unpacked. Some private recipes
  still import those scripts by their original paths.
- Inspect `.analysis/tmp/` before cleaning it. It can contain private patches
  and source overlays as well as temporary outputs. Keep useful evidence even
  if no tool is currently using it.

`build/probe-ltcg/objcache` can grow by gigabytes during sweeps. It is
regenerable; clear it when no probe that uses it is running and storage is
needed. Keep useful overlays under `build/probe-ltcg/vr` and evidence under
`.analysis/` rather than deleting an entire probe tree.

## Cleanup on 2026-12-24

About 3.6 GB was released.

- Deleted `build/` (3.3 GB, mostly source-variant probes).
- Moved the 102 experiment folders under `.analysis/` (250 MB) into
  `.analysis/archives/th11-analysis-runs-20261224.tar.zst` (3 MB, verified with
  `tar -d`; SHA-256
  `eed166b544a999965f1541f99a908149d1d963a52d0427d5b10c879eb22ec0e1`).
  If a pre-cleanup note cites a missing `.analysis/<folder>/...` path, check
  that archive before rerunning the experiment.
- Compressed `.analysis/storage/th11-paused-git-copies-20261217.tsv` with zstd.
- Deleted stale `reg*.tmp` registry files from the Wine prefix.

Kept unpacked: the helper scripts at the top of `.analysis/`, `bullet/`,
`helpers/`, `factory-runtime/`, `archives/` and `storage/`.

```bash
tar --zstd -xf .analysis/archives/th11-analysis-runs-20261224.tar.zst \
    .analysis/gpt-6.2-sol-dispatch
```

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
`.analysis/storage/th11-paused-git-copies-20261217.tsv.zst` maps removed trial
copies to reachable Git blobs.
