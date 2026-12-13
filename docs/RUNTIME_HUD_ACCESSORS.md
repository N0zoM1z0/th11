# HUD state accessors

Thirteen complete functions in `RuntimeHudAccessors.cpp` reproduce 242 bytes
and eighteen address fields under VC9 RTM `/O2 /Ob1 /EHsc /GL`. All thirteen
pass one cold family. Ten entries were absent from the inventory. Direct
Ghidra and independent PE review found no owned table or foreign interior
entry; original nominal classes and TU partition remain unknown.

| Target | Operation | Bytes |
| --- | --- | ---: |
| 0x41F410 | Read stage extra score | 6 |
| 0x41F420 / 0x41F430 | Read / set replay-status bit two | 12 / 8 |
| 0x41F450 | Advance stage selection and publish its record | 30 |
| 0x41F470 | Read current replay-header byte ten, bit zero | 16 |
| 0x41F4E0 | Collision count divided by 100, capped at 899 | 36 |
| 0x41F570 | Read power unit | 6 |
| 0x41F580 / 0x41F590 | Two separate signed power-level quotients | 13 / 13 |
| 0x41F5C0 | Set both Ascii scale components | 28 |
| 0x41F640 / 0x41F680 | Capped / uncapped gauge percentage | 41 / 27 |
| 0x41F6A0 | Read replay-mode word | 6 |

Stage advancement uses a signed comparison against seven, then publishes the
64-byte record rooted at g_RuntimeStageSelections (0x4A3828). The collision
helper preserves negative quotients. Gauge percentage multiplies with 32-bit
wrap before signed division by 10000; the capped form returns 100 immediately
when the original gauge is at least 10000. Both gauge fields bind to the
existing g_SecondaryHostSelectionState root with addend 0x14.

Evidence: `.analysis/runtime-game-hud-followup-review-20261130.txt`,
`.analysis/runtime-hud-accessors-extents-20261130.txt`,
`.analysis/runtime-hud-accessors-build-20261130.log` and
`.analysis/runtime-hud-accessors-cold-20261130.log`.

## Secondary HUD countdown and embedded VM access (2026-12-13)

Two previously omitted owners at 0x410740..0x41076D (46 bytes) and
0x410770..0x41077A (11 bytes) access the existing secondary HUD singleton
at 0x4A8D84. The countdown setter compares seconds to 99 twice: if it
exceeds 99, both seconds (+4440) and hundredths (+4444) become 99.
Otherwise both caller-provided values are preserved, including signed
negative inputs. The getter returns the actual embedded VM at +3F1C.

The new independent source uses the maintained HUD views. The ordinary
dynamic countdown caller recovers ECX seconds and stacked hundredths
under VC9 /GL. The complete linked setter and normal-COFF getter each
replay their single global address field with zero byte differences.
Both explicit Ghidra spans have distinct RET/CC boundaries and no observed
entry or foreign interior references. Shared headers remain unchanged.
Evidence: `.analysis/gpt-web-20261213g/hud-{accessors,persistent-vm}-review.txt`,
`hud-countdown-strict.json`, and `hud-vm-strict.json` in that directory.

## Independent replay mode getter (2026-12-13)

The omitted six-byte owner at 0x437220..0x437225 reads the same
g_ReplayModeFlags word (0x4C37E4) as RuntimeHudReplayMode, but occupies
a separate native span between independently decoded RET/CC boundaries.
Its normal COFF source replays the sole global field and all six bytes
exactly. No original source/TU identity is inferred from the duplicate
behavior. Evidence: `.analysis/gpt-web-20261213i/replay-mode-copy-review.txt`
and `replay-mode-strict.json` in that directory.
