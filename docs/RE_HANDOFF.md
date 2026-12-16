# TH11 reconstruction handoff

Start with [AGENTS](../AGENTS.md), [workflow](RE_WORKFLOW.md), and [Oracles](ORACLES.md).
Use the original Japanese 1.00a `resources/th11.exe`, VC9 RTM 21022, and
`scripts/ghidra.py` directly. Keep compiler and analyzer jobs serialized.
The [generated progress](PROGRESS.md) and `config/{functions,matches}.csv`
are the source of record for exact owners. See [ARTIFACTS](ARTIFACTS.md)
for private files and archive restoration.

## Main frontier: actor instruction dispatcher (`0x412E30`)

The tracked dispatcher has **170 masked / 196 strict byte differences**
across 16,556 bytes. All 195 selectors agree and all 770 fields replay.
The complete 554-byte `0x19D`/`0x1B0` and 462-byte `0x1AC`/`0x1B1`
windows now match. The change introduced no new strict differences and
passed all 27 affected exact units across 23 cold contexts, including the
27-byte vector reset and 309-byte position updater. The verified build is
in `$HOME/th11-d170`; see `resume/dispatch-record-z-cold-oracle.json` and
`resume/dispatch-record-z-affected.log` under
`.analysis/gpt-6.2-sol-boss190/`. Continue building from the committed
`src/SecondaryScript.cpp`, not the separate worktree experiment.

The best diagnostic, `resume-dispatch-primary-layout-direct-layout-typed-script-first`,
has **134 masked / 157 strict** differences with all 195 selectors and
770 fields. It combines the 170 packet code with typed `0x114` publication
and the actual animation-selection fields. It still adds `+0xA0A`,
`+0xA10`, and `+0xD00..0xD05` relative to 170. The file-first variant
avoids `+0xA10` at 135 / 158. See
`resume/dispatch-primary-animation-layout-strict.txt`.

## Next reconstruction work

- **`0x133` is the largest gap.** Native retains the offset in ESI and
  copies it to EAX for the 27-byte vector reset. A diagnostic copy loop
  retains the EAX argument and restores the ESI lifetime by clobbering EAX,
  but its callee is not exact. The exact unrolled reset still leaves C2
  free to keep the pointer in EAX. See the
  [register trace](KNOWLEDGE_BASE.md#case-133-keeps-its-reset-argument-in-eax-instead-of-preserving-it-in-esi).
- **`0x114` and `0x128` still prevent promotion of typed publication.** The typed
  slot repairs the factory setup, but the returned ID, saved script and
  saved file land in the wrong registers. Swapping snapshots does not
  change C2's register choices. Also open: install setup in `0x10D`, the
  instruction reload in `0x156`, and the x87 schedule in `0x1AD`.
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
| `InitializeSecondarySpellStage` (`0x40C650`) | The shared game-state view fixes 48 field-replayed positions without regressions in the maintained 1,800-byte actor link; 757 masked differences remain and the dispatcher digest is unchanged. Case-1 fallthrough plus the file-member binder and game-state view reaches 1,808 bytes and 263 strict differences, with all seven native switch targets and 101 fields, but still breaks the masked frontier at the case-7 result home `+0x699`. [Spell stage notes](SECONDARY_SPELL_STAGE.md#read-spell-inputs-through-the-shared-game-state-object). |
| `ReadGlobalInt` (`0x416EE0`) | 1,204-byte candidate with 135 paired field roles; some field offsets and destinations still move. First remote-X master load uses EAX instead of EDX. [Global reads](SECONDARY_GLOBALS.md). |

For the main dispatcher, build only the named context and use the strict
linked Oracle; replay changed exact consumers rather than the whole cohort.
The [knowledge base](KNOWLEDGE_BASE.md) indexes older findings. The previous
handoff at `3d97f02c` retains subsystem checkpoints and historical replay
notes; use current ledgers and receipts for their status.
