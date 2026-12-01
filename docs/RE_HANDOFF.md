# TH11 reconstruction handoff — 2026-12-01

## Resume rules

Follow [AGENTS](../AGENTS.md), [RE_WORKFLOW](RE_WORKFLOW.md) and
[ORACLES](ORACLES.md). Use only the original Japanese TH11 v1.00a at
`resources/th11.exe`, SHA-256
`2978b17f6184d100d249d4311348dd30c5c32ec75c014b667a525b797d3d8813`.
The compiler candidate is VC9 RTM 21022. Preserve established `/GL` owners.
Use `scripts/repo-python` and direct `scripts/ghidra.py`, without REA.
Ghidra and compiler jobs stay serialized, at one CPU and nice 10; Ghidra's
Java heap limit is 768 MiB.

Inspect Git status and the current diff, then verify target/toolchain identity
once on resume. Commit with `gpt-6.1-sol: ` and push meaningful checkpoints.
Current totals come from [PROGRESS](PROGRESS.md), generated from the ledgers.
There is no reconstruction job left running at this handoff.

## Current work: complete item update

Maintained source is [ItemUpdate.cpp](../src/ItemUpdate.cpp), with
[item-update-context.cpp](../probes/item-update-context.cpp). Unit
`update-item-manager` is a **nonexact frontier**, compiled under
`/O2 /Ob1 /EHs /GL` into `build/match-linked/ItemUpdate`.

The target at 0x423550 owns **2,544 bytes through 0x423F3F**: 2,478 code
bytes, two alignment bytes, an eleven-entry table and a five-entry table.
The next owner is item draw at 0x423F40. Do not crop the tables.

The current cold public primary-TU contribution is **2,512/2,544 bytes**.
All **111 candidate fields** have been replayed against the full target;
**2,271 byte positions differ**. Both tables remain in the candidate, including
five identical entries in the second. This is source progress, not exact credit.

Evidence:

- `.analysis/item-update-sound-order-build-20261201.log`
- `.analysis/item-update-sound-order-full-replay-20261201.json`
- `.analysis/item-update-sound-order-semantic-diff-20261201.txt`
- Full target code/table reviews and layout findings in [ITEM](ITEM.md).

The next useful work is to resolve:

1. The linked emitter reset receives the player in EDI rather than native
   EBX, constraining the item pointer's allocation. Adding its two real VM
   factories changes both complete owners but does not fix that allocation.
2. Script binding's ECX script argument versus native EBX. The linked binder
   is 197/204 bytes and VM execution still uses its private EBX input rather
   than native's stack argument.
3. Floating spills and the final `ConvertItemsToDrops` call convention.

The separate conversion frontier now has a reproducible **308/308-byte**
owner in `build/match-linked/ItemConversion`, with all eight fields replayed.
Its manager and four positioned-VM result slots agree; 52 byte differences
remain only at four drop-spawn register setups. Its real VM/factory/publisher
supports provide a narrower ABI reference; this does not resolve the updater's
conversion call. See [ITEM](ITEM.md) for failed boundary/layout trials.

The maintained vector bounds reproduce native's twelve-byte bounds spacing
and floating store/reload order; their slots are still eight bytes higher.
Output-parameter scaling also restores twelve-byte movement slots, but its
private combined trial has a 0x54-byte frame versus native 0x5C and keeps the
extra position-y cache. Simply expanding locals or adding vector operators
does not close it. See [ITEM](ITEM.md) for recipes and failed trials.

An independent address-returning execution probe restores the VM's stack
argument and binder's EBX script argument. It leaves the binder at 191/204
bytes and the updater at 2,492/2,544 with 113 fields; do not adopt it as a fix.
`/Oy-` and early file-ID capture do not recover the binder's aligned frame.
Evidence: `.analysis/item-update-executor-address-*` and
`.analysis/item-script-binding-trials-repaired-20261201.log`.

For a source/probe edit, rebuild this frontier and inspect its complete owner:

```bash
scripts/repo-python scripts/build-match-unit.py --unit update-item-manager
scripts/repo-python .analysis/item-update-full-field-diagnostic-20261201.py update-item-manager
```

The second command is a retained private diagnostic, not an acceptance Oracle.
Instruction-alignment helpers can mask literals and grant no exact credit.
Acceptance still requires the canonical full owner/field comparison and cold
proof. Existing exact item lifetime/draw contexts do not include ItemUpdate.cpp;
adding this separate source did not change their executable inputs.

## Dependency and completed nearby work

Five newly mapped bullet viewport/reflection methods now pass complete strict
proof: 0x408820/0x408890 at 103 bytes each, 0x40A7F0/0x40A850 at 94 each and
0x40A8F0 at 64. All 19 fields agree. Only the two new compilation contexts
were cold-built; no shared source changed. Lazy height calculation and the
right/bottom equality tests matter. Recipes and scope are in
[BULLET](BULLET.md#exact-viewport-and-boundary-methods).

The complete 150-byte bullet layer draw and previously uninventoried
44-byte draw-chain callback are exact too, including all nine fields.
`BulletDrawing.cpp` uses direct physical fields to avoid a retained EDI VM
address; the probe exposes the original callback registration boundary.
Both units pass one cold context. See
[BULLET](BULLET.md#exact-layer-drawing-and-draw-chain-callback).

Bullet update now has complete source in `BulletManagerUpdate.cpp` and
`BulletRecordUpdate.cpp`. Reset 0x408270 is exact at 162 bytes/two fields;
the complete 0x408EC0 update callback is exact at 40 bytes/two fields and
replaces the bogus 0x408EDE row. Both pass two affected cold contexts.
The manager frontier is 256/256 bytes with six fields and **two differences**,
at offsets 200/202: the timer fraction/scale floating-add operands are reversed.
Sound-record read order and pointer queue traversal restore native record EBX;
an indexed record loop restores timer EDI and induction setup. With twelve real
motion/boundary bodies, the record frontier is **1,023/1,019 bytes**, with 35
fields and 775 differences. All seven affected exact units pass six cold contexts after
the shared sound change; the item updater retains its measurements above.
Timer spelling/helper trials leave the same two manager bytes.
Evidence and recipes are in
[BULLET](BULLET.md#complete-update-source-and-exact-resetupdate-entry).

`BulletMotionPatterns.cpp` adds nine complete mappings across 2,090 target
bytes. Repeated relative/absolute/aim turns, homing and position drift are
**exact across 1,185 bytes and 24 fields**. The five new units plus reset and
callback pass strict comparison against three affected cold contexts.
Initial speed, acceleration, angular acceleration and velocity tween remain
complete frontiers. Position drift always resets its timer and clears mask
0xA at expiry; velocity tween uses the embedded tween at record +0x8C0.
See [BULLET](BULLET.md#five-exact-motion-patterns-and-four-complete-frontiers)
for full evidence, measurements and failed source forms.

`BulletBounceWrap.cpp` now exactly recovers wall bounce and both wraps:
609 bytes and 21 fields. All three units and the affected update callback
pass two cold contexts in 57 seconds. Integer reflection state and retaining
timer/sound handling in each directional branch recover the native layout.
See [BULLET](BULLET.md#exact-wall-bounce-and-horizontalvertical-wrapping).

Next useful bullet work is the 0x409700 command interpreter, the last declared
pattern body. Review its trailing tables beyond Ghidra's default code extent
before defining its complete comparison. Initial speed
also needs the 0x40B9D0 polar callee's register-preservation information; its
FSINCOS body remains open to natural C++ reconstruction.

The positioned secondary append factories at 0x455E60/0x455F00 now match
all 151/167 bytes and 11/14 fields. Moving their implementations onto the file
receiver recovers the native file/hidden-result stack order; the old free
APIs forward to the members. Both new units and six existing consumers pass
eight comparisons in six cold contexts. See
[SECONDARY_EMITTER_RESET](SECONDARY_EMITTER_RESET.md#file-owned-positioned-factories-recover-the-native-stack-order).

The formerly unmapped `ActivateSecondaryPlayerDrop` at 0x424590 is now exact
across all 67 bytes and three fields. Reuse trials still leave the larger
updater nonexact; the local-inline, independent-call, emitter-factory and
game-state address experiments are recorded in [ITEM](ITEM.md#activation-reuse-and-emitter-dependency-trials).
`src/ItemActivation.cpp` naturally
recovers EAX-item and the binder's EBX-script/EDI-file/EAX-VM sequence using
the existing VM TU and a generic caller. Direct review and strict cold proof
are linked in [ITEM](ITEM.md#standalone-item-activation). Its narrow-context
ABI supplies a useful reference while the linked callees remain nonexact.

`SecondaryDialogueClearValue` at 0x41F510 is mapped to its existing definition
in `SecondaryDialogue.cpp`. Its separate `secondary-dialogue-clear-value`
frontier is **43/37 bytes**, with no address fields and 22 differing positions.
Native uses `IDIV` for the final remainder; `/Os` and `/O1` change both divisions
and give 24 bytes. Reuse this implementation rather than adding a duplicate.

Item draw at 0x423F40 is already exact across 336 bytes and 15 fields. Numeric
popup constructors, destructor, factory, initialization, singleton deletion,
update and chain callbacks also have exact units. `ShowSmallScorePopup` at
0x438440 now matches all 225 bytes and both fields; its negative tail needs a
live outer do-loop around decimal extraction. Related cold replay passes all
four runtime units; the updater retains its prior full-comparison measurements.
Popup draw now calls the actual renderer member at 0x44F880 instead of its
separate thirteen-byte facade. Its argument sequence matches native, but the
843/845-byte owner still has an aligned frame and register/UV gaps. All four
exact runtime units pass the latest affected cold replay. See
[SMOLL_SCORE](SMOLL_SCORE.md#popup-draw-calls-the-renderer-body-directly).
Preserve the member lifetime,
explicit standard `free` contract and relevant `/EHs` profiles. Their evidence
is in [ITEM](ITEM.md), [SMOLL_SCORE](SMOLL_SCORE.md) and
[REPLAY_FILE_BROWSER](REPLAY_FILE_BROWSER.md).

The primary prepend positioned pair at 0x455C30/0x455CD0 remains nonexact:
a private file-member trial aligns all body instructions and argument slots,
but EBX/ESI entry/exit save placement leaves 54 byte differences per owner.
Real publisher/reset dependencies and `/EHs` do not change it. Cross-TU
float/double timer helpers likewise fail to recover binding's aligned frame.
Recipes and scope are in [SECONDARY_EMITTER_RESET](SECONDARY_EMITTER_RESET.md#primary-prepend-factories-still-need-entry-register-saves)
and [RUNTIME_SURFACES](RUNTIME_SURFACES.md#remaining-codegen-differences).

Three older claims remain withdrawn: `secondary-actor-instruction-adapter`,
`draw-fan-animation-vm` and `animation-distance-root`. They are frontier units,
with no exact match rows.

## Other work and storage

Other substantial frontiers have their own current notes:
[animation VM](ANIMATION_EXECUTION.md), [secondary script](SECONDARY_SCRIPT.md),
[dialogue](SECONDARY_DIALOGUE.md), [stage script](STAGE_SCRIPT.md),
[hint](HINT.md) and [front/HUD](FRONT.md). Rebuild an old frontier before
quoting its measurements. Prioritize complete functions, including substantial
owners, and their exact byte gaps.

All configured build families, useful analysis sources/logs, target, toolchain,
Wine prefix and Ghidra project are retained. Use the current
`build/match-linked/ItemUpdate` receipt for new incremental trials. Historical
trial caches retain their original source epochs; older private receipts may
need rebuilding before reuse.
Other obsolete experiment binaries were removed; their sources, recipes and
findings remain. Old full-manifest backups are compressed in a private archive.
See [ARTIFACTS](ARTIFACTS.md) for the cleanup inventory and extraction command.

Use affected exact replays after executable changes, not the full cohort.
Documentation cleanup needs diff review; do not run compiler/analyzer jobs or
refresh historical receipts for prose.
