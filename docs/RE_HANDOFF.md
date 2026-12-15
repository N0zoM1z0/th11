# TH11 reconstruction handoff

Start with [AGENTS](../AGENTS.md), [workflow](RE_WORKFLOW.md), and [Oracles](ORACLES.md).
Use the original Japanese 1.00a `resources/th11.exe`, VC9 RTM 21022, and
`scripts/ghidra.py` directly. Keep compiler and analyzer jobs serialized.
The [generated progress](PROGRESS.md) and `config/{functions,matches}.csv`
are the source of record for exact owners. See [ARTIFACTS](ARTIFACTS.md)
for private files and archive restoration.

## Main frontier: actor instruction dispatcher (`0x412E30`)

The tracked source is checkpoint `90212077`: **210 masked / 243 strict
byte differences** across 16,556 bytes. All 195 selectors agree and 770
fields replay. The 25 affected exact units passed in 21 cold contexts.
The owner is not exact. Keep the committed `src/SecondaryScript.cpp` in
all verification roots. The worktree has a separate reader experiment
that passes the index on the stack and returns with `RET 4`; preserve it,
but do not include it in these builds or commits.

All evidence names below are relative to `.analysis/gpt-6.2-sol-boss190/`.

| Candidate | Verified status |
| --- | --- |
| Tracked 210 | `spell-210-cold-confirm.json` and `spell-210-cold-affected.log`. The old support objects under `spell-210-cold-root` were lost with its `/tmp` root. |
| Local 184 | Cold **184 / 214** with no new differing offsets. `front184-cold-oracle.json` replays 770 fields; exit `1` is the measured byte mismatch, not a field failure. The ratchet passed against the tracked 210 before the cold artifacts were lost. |
| Flagged-beam 174 | Cold **174 / 200** in the recovered combined snapshot. All 195 selectors agree and all 770 fields replay. Branch-owned beam position in `0x19D` restores the shared X load after `FNSTSW`. See `resume/front174-strict.json` and `resume/front174-ratchet.log`. |
| `resume-recombine-beam-combined-x-first-cursor` | Best diagnostic: **137 / 160**, with all 195 selectors and 770 fields. Name the merged X in `0x133` to combine the `0x19D` beam fix with the former **141 / 168** candidate. Strict regressions against 174 are `+0xA0A`, `+0xA10` in `0x114` and `+0xD00..0xD05` in `0x128`. See `resume/recombine-beam-strict.log` and `resume/front137-strict-offsets.txt`. |

`UpdateSecondaryActorPosition` (`0x411610`) again matches **309 bytes and
both fields** with the tracked dispatcher (`resume/position-exact.json`).
The combined position + 174 snapshot is in `$HOME/th11-d174`, recovered
with the checked patches in `handoff/README.md`. The serialized replay in
`resume/combined-affected.log` covers the combined position primary and
only the exact consumers of the three changed source files. Check its exit
and results before promotion. Both snapshots use the committed script
reader, not the separate worktree experiment. Update the ratchet in the
verified build root and regenerate progress only when promoting.

## Next reconstruction work

- **`0x133` is the largest gap.** Native retains the offset in ESI and
  copies it to EAX for the 27-byte vector reset. C2 gives the caller's
  pointer a one-unit EAX preference. Forcing a stack argument changes
  the callee's ABI and is not a solution. See the
  [register trace](KNOWLEDGE_BASE.md#case-133-keeps-its-reset-argument-in-eax-instead-of-preserving-it-in-esi).
- **`0x114` and `0x128` are the promotion gates for 137.** The typed
  slot repairs the factory setup, but the returned ID, saved script and
  saved file land in the wrong registers. Swapping snapshots does not
  change C2's register choices. Also open: install setup in `0x103` and
  `0x10D`, the instruction reload in `0x156`, and the x87 schedule in
  `0x1AD`. `0x19D` still has two Z-add operand differences in 174.
- `0x128` changes when a remote edit renumbers the VM-call temporary.
  `FactCanonSort` reorders its Y-add before machine lowering. Preserve the
  selected source combination and recheck the whole owner after edits.
  See `front200-190-fact-hash-proof.txt` and `front184-normalized-delta.txt`.

| Related owner | Where to resume |
| --- | --- |
| `UpdateSecondaryActorState` (`0x411750`) | The reviewed 4,230-byte owner has a 4,125-byte cold candidate. The aligned frame and the pre-push `ESP+0x30` home are open. Actor graze table `0x4A79D4` is distinct from bullet `0x4A7950` and laser `0x4A7A68`. [Actor state notes](SECONDARY_ACTOR_STATE.md). |
| `InitializeSecondarySpellStage` (`0x40C650`) | 1,800 / 1,808 bytes with 101 fields in the recorded context. Late factory result homes and separate case-1/shared overlay tails remain open. [Spell stage notes](SECONDARY_SPELL_STAGE.md). |
| `ReadGlobalInt` (`0x416EE0`) | 1,204-byte candidate with 135 paired field roles; some field offsets and destinations still move. First remote-X master load uses EAX instead of EDX. [Global reads](SECONDARY_GLOBALS.md). |

For the main dispatcher, build only the named context and use the strict
linked Oracle; replay changed exact consumers rather than the whole cohort.
The [knowledge base](KNOWLEDGE_BASE.md) indexes older findings. The previous
handoff at `3d97f02c` retains subsystem checkpoints and historical replay
notes; use current ledgers and receipts for their status.
