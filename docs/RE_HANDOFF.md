# TH11 reconstruction handoff

Start with [AGENTS](../AGENTS.md), [workflow](RE_WORKFLOW.md), and [Oracles](ORACLES.md).
Use the original Japanese 1.00a `resources/th11.exe`, VC9 RTM 21022, and
`scripts/ghidra.py` directly. Keep compiler and analyzer jobs serialized.
The [generated progress](PROGRESS.md) and `config/{functions,matches}.csv`
are the source of record for exact owners. See [ARTIFACTS](ARTIFACTS.md)
for private files and archive restoration.

## Main frontier: actor instruction dispatcher (`0x412E30`)

The tracked dispatcher now has **174 masked / 200 strict byte differences**
across 16,556 bytes. All 195 selectors agree and all 770 fields replay.
`UpdateSecondaryActorPosition` (`0x411610`) passes the strict Oracle for
all 309 bytes and both fields. The combined change passed the scoped cold
replay of 30 units in 23 contexts. The verified build is in `$HOME/th11-d174`;
see `resume/front174-final-oracle.json`, `resume/front174-position-exact.json`,
and `resume/combined-affected.log` under `.analysis/gpt-6.2-sol-boss190/`.
These builds used the committed `src/SecondaryScript.cpp`. Keep the
separate worktree reader experiment out of further dispatcher proofs.

The clean `$HOME/th11-d170` candidate reaches **170 masked / 196 strict**
by fixing the relative Z operand in the flagged `0x19D`/`0x1B0` and line
`0x1AC`/`0x1B1` arms. Both complete arm windows replay, with no new strict
offsets in the dispatcher. Promotion is pending the 27 affected exact units
in `resume/dispatch-record-z-affected.log`. Do not include the separate
reader experiment when staging the packet changes.

The best diagnostic, `resume-recombine-beam-combined-x-first-cursor`,
has **137 masked / 160 strict** differences. Naming the merged X in
`0x133` combines the tracked beam fix with the earlier typed-slot and
output-cursor changes. All selectors and fields agree, but the diagnostic
introduces two strict differences in `0x114` (`+0xA0A`, `+0xA10`) and six
in `0x128` (`+0xD00..0xD05`). See `resume/recombine-beam-strict.log` and
`resume/front137-strict-offsets.txt`.

## Next reconstruction work

- **`0x133` is the largest gap.** Native retains the offset in ESI and
  copies it to EAX for the 27-byte vector reset. A diagnostic copy loop
  retains the EAX argument and restores the ESI lifetime by clobbering EAX,
  but its callee is not exact. The exact unrolled reset still leaves C2
  free to keep the pointer in EAX. See the
  [register trace](KNOWLEDGE_BASE.md#case-133-keeps-its-reset-argument-in-eax-instead-of-preserving-it-in-esi).
- **`0x114` and `0x128` are the promotion gates for 137.** The typed
  slot repairs the factory setup, but the returned ID, saved script and
  saved file land in the wrong registers. Swapping snapshots does not
  change C2's register choices. Also open: install setup in `0x10D`, the
  instruction reload in `0x156`, and the x87 schedule in `0x1AD`. The Z-add
  differences in `0x19D` and `0x1AC` are fixed in the pending 170 candidate.
- **`0x103` matches in a separate diagnostic.** Name `layerBase` after
  resolving the file, then add six at the factory call. The full replay
  confirms the 232-byte arm in the 148 / 168 candidate, but the change
  reverses arithmetic in `0x128` and `0x191`. See
  `resume/front148-layer-strict.log` and `c2-record191-{137,148}.trace`.
- `FactCanonSort` reorders `0x128`'s Y-add before machine lowering. Both
  field and reader keys can change when unrelated expressions move, so
  recheck the whole owner after edits. See `c2-beam137facts.trace` and
  `c2-beam144facts.trace`.

| Related owner | Where to resume |
| --- | --- |
| `UpdateSecondaryActorState` (`0x411750`) | 4,151 bytes maintained vs. 4,230 native. The 4,208-byte mesh diagnostic pairs all 126 fields and restores the point/falloff homes and guarded radius square in the `0x5C` frame. Its direct word-ID variant also replays the raw animation loop, death window, and flash block. The flash-only source change still regresses a fresh source-only baseline despite 27 affected exact units passing. Resolve the damage reloads and the remaining mesh stack/scheduling differences. [Actor state notes](SECONDARY_ACTOR_STATE.md#put-the-zero-flash-count-first). |
| `UpdateSecondaryScripts` (`0x45D420`) | Exact, 142 bytes / three fields. All affected exact consumers pass. [Script notes](SECONDARY_SCRIPT.md#script-scheduler-preserve-the-first-thread-flag-and-unlink-order). |
| `ReadSecondaryFloatArgument` (`0x45D550`) | Exact, 175 bytes / three fields. All 73 affected exact owners pass in `$HOME/th11-reader175`; the dispatcher body is unchanged. Build from the committed source, not the separate worktree experiment. [Script notes](SECONDARY_SCRIPT.md#the-float-reader-uses-the-typed-pop-result-without-initializing-a-fallback). |
| `InitializeSecondarySpellStage` (`0x40C650`) | Case-1 fallthrough restores the 1,808-byte layout and all seven destinations. All eight affected exact owners pass; the dispatcher body is unchanged. 344 strict differences in the cold wide link, 311 in the warm narrow file-member binder variant. Follower result homes and early scheduling remain open. [Spell stage notes](SECONDARY_SPELL_STAGE.md#the-case-1-fallthrough-restores-the-entire-initializer-layout). |
| `ReadGlobalInt` (`0x416EE0`) | 1,204-byte candidate with 135 paired field roles; some field offsets and destinations still move. First remote-X master load uses EAX instead of EDX. [Global reads](SECONDARY_GLOBALS.md). |

For the main dispatcher, build only the named context and use the strict
linked Oracle; replay changed exact consumers rather than the whole cohort.
The [knowledge base](KNOWLEDGE_BASE.md) indexes older findings. The previous
handoff at `3d97f02c` retains subsystem checkpoints and historical replay
notes; use current ledgers and receipts for their status.
