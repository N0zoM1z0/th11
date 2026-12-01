# Numeric popup manager

The singleton at 0x4A8EC0 manages numeric gameplay popups. Its existing
`ReplayFileBrowser*` source names are legacy view labels; the earlier replay
browser interpretation is withdrawn. Link order associates this owner with
`.\src\game\smollscore.cpp:59 SmollScoreInf` at 0x495908. That association is
an inference; no original C++ symbol table is available.

The 0x78C-byte object holds its animation document at +10, ring cursor at +14,
an embedded 0x434-byte VM from +18, and thirteen 0x40-byte popup records from
+44C. Startup's thirteen flag clears from +478 address those records' timer
flags. The legacy allocation at +418 is the embedded VM's vertex pointer at
VM+400. This layout explains the existing lifetime source without replay-file
storage.

| Address | Complete bytes | Observed operation |
| --- | ---: | --- |
| 0x438020 | 162 | Update thirteen popup slots; fourteen following INT3 bytes |
| 0x4380D0 | 845 | Draw numeric glyphs; three following INT3 bytes |
| 0x438420 | 7 | ECX-to-EAX update adapter, tail jump |
| 0x438430 | 7 | Push ECX and call the stack-owner draw, RET |
| 0x438440 | 225 | Publish numeric popup; includes negative-value tail after RET |

Publication wraps cursor values >=10 to zero and selects slot +44C+cursor*40.
It stores decimal digits least-significant first, with one zero digit for zero
and glyph ten for any negative value. It sets active +38 and digit count +39,
copies color +18, resets the timer +1C with `SetFrame(-1)`, copies position +C,
and advances the cursor. All nine observed calls come from gameplay code,
including eight pickup paths in the item updater.

Update scans all thirteen slots. Active slots move upward by
`g_AnimationTimeScale * 0.5`, advance their own timer through the usual
0.99/1.01 scale window, and become inactive strictly after frame 60. Draw uses
spacing `8.0 / timer.fraction` before frame 8 and 8.0 afterward. Its distance
alpha is 48 within squared distance 4096, 208 above 16384, and a signed integer
interpolation in between. Digits use sprite base C4, then CF from frame 52 and
D9 from frame 56; glyph ten keeps C4. It emits digits most-significant first,
sets their UVs and width, builds the real VM quad and draws it. Fog disable
uses the existing cached state and D3D9 render-state path.

Direct Ghidra span/reference review is
`.analysis/smollscore-runtime-span-review-20261201.txt`; complete decompilation
hypotheses for publication/draw are
`.analysis/smollscore-runtime-decompile-20261201.c`. Independent per-owner
review is `.analysis/smollscore-runtime-extents-20261201.txt`. Combined-span
outside references all target the listed entries. Raw apparent interior
pointers in other code are ModRM/offset byte windows; the data window at
0x49839D crosses floats 265.0/2.0. They are not foreign entries.

These runtime owners remain without maintained source or exact credit.
A private publication/update draft is
`.analysis/SmollScoreRuntime-first-20261201.cpp`. Next: compile that scope with
the real registration producer, then reconstruct the complete draw and both
adapters. Existing lifetime bodies and their exact singleton delete remain
under the legacy names documented in [REPLAY_FILE_BROWSER](REPLAY_FILE_BROWSER.md).
