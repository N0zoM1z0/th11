# TH11 private artifacts and storage hygiene

Tracked source, probes, ledgers, scripts and notes are the durable project.
Start at [RE_HANDOFF](RE_HANDOFF.md). Keep `resources/th11.exe`, the pinned
compiler, the game-specific Wine prefix, the Ghidra project and
`.analysis/factory-runtime/` private and intact. Keep the reviews, source and
proof needed for current work; unsuccessful runs do not need a complete
binary cache or another copy of every header.

## Current handoff (2026-12-21)

Archived 8,636 retired `.obj`, `.exe`, `.map`, and `.pdb` files. The archive
uses 145 MiB and reclaimed **1.27 GiB net**. Before removing the originals,
we verified decompression, the complete member list, and `tar --compare`
against the unpacked files. No trial source, logs, receipts, or tools were
removed.

- Archive: `.analysis/archives/th11-handoff-cache-20261221.tar.zst`
- SHA-256: `45ca3ff3da0fef8efe597f94ca3fbc58d2f32e3100c1b1f46249088012c007dc`
- Member paths relative to `$HOME`:
  `.analysis/storage/th11-handoff-cache-20261221.files`
- Scope: older non-primary outputs in the dispatcher line-position, inline
  reset, slot-34 and slot-74 cold snapshots, and rejected dispatcher,
  animation and dialogue warm variants. The dispatcher frontier support in
  those four snapshots and objects referenced by link-input inventories were
  excluded.

Keep the current `$HOME/th11-dialogue-replay-root-cold`,
`$HOME/th11-dispatch-slot-13-cold`, `$HOME/th11-spell-typed-followers-cold`,
`$HOME/th11-scalar-factor-inline-cold`, and `$HOME/th11-dispatch-beam-75-cold`
roots. The active dialogue composition and 68-difference animation VM
comparison are still unpacked. The independent reader patch is in
`.analysis/handoff-20261220/`; it was not archived or changed.

For a retired member, use its exact path from the inventory and extract
into an empty scratch directory first:

```bash
archive="$PWD/.analysis/archives/th11-handoff-cache-20261221.tar.zst"
tar --zstd -xf "$archive" -C /path/to/empty/scratch -- 'exact/member/from/the/list'
```

## Agent handoff (2026-12-20)

Packed 16,376 retired `.obj`, `.exe`, `.map`, and `.pdb` files into
`.analysis/archives/th11-retired-builds-20261220.tar.zst`. Decompression and
`tar --compare` passed before the unpacked copies were removed. The archive
uses 272 MiB and freed **2.36 GiB net**. It does not contain source, receipts,
or logs. It remains local and is not a Git artifact.

- SHA-256: `29265ae0125a2a8c8b4f830f5d0039d4bad87d41501e015c1d2a22032adca5b1`
- Member paths relative to `$HOME`:
  `.analysis/storage/th11-retired-builds-20261220.files`
- Scope: seven older cold snapshots and rejected slot, spell-binder and
  animation VM trials. The current scalar replay, dispatcher and spell
  baselines, aligned VM diagnostic, and VM equivalence comparison families
  remain unpacked. The paused inputs and earlier archives are unchanged.

To restore a single member, copy its exact path from the list and extract it
in an empty scratch directory first:

```bash
archive="$PWD/.analysis/archives/th11-retired-builds-20261220.tar.zst"
tar --zstd -xf "$archive" -C /path/to/empty/scratch -- 'exact/member/from/the/list'
```

## Paused workspace (2026-12-17; historical)

The build caches in this checkout and the `$HOME/th11-*` snapshots were
pruned, including the most recent cold outputs. Keep the private target,
compiler, Wine prefix, Ghidra project, trial sources and proof summaries.
The three binary-only archives listed in the next two sections were deleted;
the two mixed archives with private trial source were kept.

Local trial inputs formerly under `build/` are in
`.analysis/paused-20261217/trial-inputs/`, with their former paths preserved
below that directory. The private index
`.analysis/storage/th11-paused-git-copies-20261217.tsv` records the original
path, reachable Git blob ID and file mode of each removed Git copy. Restore
only what you need: copy the relocated trial input back, or write the recorded
`git cat-file blob <id>` to its old path and restore its mode. Old receipts
and logs are unchanged; cold-build only the named family before comparing it.

## Handoff cleanup (2026-12-17; historical)

Archived **18,763** retired compiler/linker files and reclaimed **2.36 GiB**
net. Both archives passed decompression, member-list and byte comparisons
before unpacked files were removed. Trial source, logs, historical receipts,
active warm controls, shared object inputs and the current
`$HOME/th11-animation-axis-aggregate-cold` family stayed unpacked.

| Archive under `.analysis/archives/` | Extract at | SHA-256 |
| --- | --- | --- |
| `th11-warm-retired-20261217.tar.zst` | Repository root | `d762c1ae9afbd52d8dca3109253ffdbe377b574e064b220cecb749a415b721c2` |
| `th11-cold-retired-20261217.tar.zst` | `$HOME` | `44b690bbb7a14810143c568974b5b599227fa5bed5649e54f7a476238c14184b` |

The retained file lists are
`.analysis/storage/th11-{warm,cold}-retired-20261217.files`. The cold archive
covered the older scale, quad scheduling, ring guard, UV scheduling and fan
reset snapshots.

## Handoff cleanup (2026-12-16; historical)

Compressed 11,216 retired compiler and linker outputs from five historical
`$HOME/th11-*` snapshots. All members were compared byte-for-byte with the
unpacked files before removal. This reclaimed **1.50 GiB net**. Kept source,
logs, receipts, and the build families referenced by existing `objects.txt`
files. The current opcode 56/59 archives and the dispatcher and spell support
roots in the handoff remain unpacked.

- Archive: `.analysis/archives/th11-handoff-retired-cold-cache-20261216.tar.zst`
- SHA-256: `2a55fe7766926a60013d1b309ae8e71be07c9274e066a2a4e77f7f6e884af3e7`
- File list: `.analysis/storage/th11-handoff-retired-cold-cache-20261216.files`
- Roots: `th11-scheduler142`, `th11-flash425`, `th11-d174`,
  `th11-actor-phase-y`, `th11-animation-fan-cold`, all relative to `$HOME`.

The inventory still identifies the families that were removed. Historical
receipts were not changed.

## Focus cleanup (2026-12-16)

Removed stale and unconfigured linked binaries outside the current dependency
chain, retired warm-probe binaries, header copies identical to tracked source,
and two temporary archive member lists. The workspace reclaimed **2.61 GiB**.
Unique trial source, logs and receipts were left in place, along with the
current dispatcher, spell and updater inputs. The local inventory and removal
summary are `.analysis/storage/th11-focus-retention-audit.tsv` and
`.analysis/storage/th11-focus-pruned-20261216.tsv`.

A historical receipt may now sit beside missing outputs. Cold-build only the
named unit you need; an old receipt does not make the cache current. If reviving
a retired warm trial, restore missing unchanged headers from the Git revision
in the removal summary. Keep its altered headers and source. For active work
use the support roots named in [RE_HANDOFF](RE_HANDOFF.md), not the retired
in-tree fallback.

## Archive of retired trials (2026-12-16)

Archived retired dispatcher and spell trial copies and the old `clean-root`
build tree. The archive holds 739 MiB of file data in 16 MiB; removing the
verified unpacked copies freed 1.06 GiB of allocated space. The archive stays
in this workspace; Git does not transfer it or the warm trial directories.

- Archive: `.analysis/archives/retired-boss190-handoff-20261216.tar.zst`
- SHA-256: `d86b501393df0d942f9692878ca2aebef464ba1ff456caf903ff076cc514cf01`
- Directory inventory: `.analysis/archives/retired-boss190-handoff-20261216.dirs`

## Earlier cleanup (2026-12-15)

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

## When work resumes

Keep the trial inputs and objects reused by active warm links. Before pruning
outputs from a working tree, check running jobs, `config/match-units.toml`,
and the active links' `objects.txt` inventories. Keep the original receipts
intact rather than editing them to mark a restored build current.

## Restore only the needed family

Find the exact path in the inventory and extract just that directory. The
`.tar.zst` archives store files rather than directory entries; pass the
inventory path followed by `/*` to tar. Restore into a scratch directory
instead if the original path has since been rebuilt.

```bash
archive=.analysis/archives/retired-boss190-handoff-20261216
dir=$(rg -Fx 'build/probe-ltcg/gpt-6.2-sol-boss190/resume-spell-request-layout-single-ordinary-request' "$archive.dirs")
[ -n "$dir" ] && tar --zstd -xf "$archive.tar.zst" --wildcards "$dir/*"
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
