# Hints (hint.cpp)

The hint manager (`hint.cpp:194 HintInf`, global 0x4A8E8C, 0x1A8 bytes) loads
`hint/hint_auto.txt` and `hint/hint_user.txt` (0x421BD0) when the hint mode
byte at `g_MainRuntime + 0x1EA` is set, keeps sixteen lists of hint data
(two groups of eight) from +0x18 and ten animation VM IDs from +0xDC.
`PauseSecondaryGameplaySceneEffect` (0x421070) pauses its chains. Source:
`src/Hint.{hpp,cpp}`, context `build/match-linked/HintManager` (`/EHs`).

Exact (2026-11-28): `InitializeHintManager` (0x420F90, EDI this; update
priority 25, draw priority 51; the draw element clears its two extra callbacks
before the callback store) and `FreeHintLists` (0x421210, EAX this).
The separate singleton deletion at0x4212E0 is now exact too (28 bytes).
The complete 2,470-byte save at 0x422650 is also exact, including both final
lookup-success tails; see [HINT_PERSISTENCE](HINT_PERSISTENCE.md).
Two neighbouring inventory gaps are also exact in `HintRuntime.cpp`: positive
remaining-count decrement (39 bytes) and timeline-frame selection (20 bytes).
See [HINT_RUNTIME](HINT_RUNTIME.md).
Both initialized chain callbacks are now exact (10/6 bytes). Their complete
record processor and update body have source at 1,342/1,371 and 654/681 bytes;
see [HINT_CALLBACKS](HINT_CALLBACKS.md).
The five text parsing/lookup helpers are also exact (519 bytes/twelve fields); see
[HINT_PARSING](HINT_PARSING.md).
`LoadHints` is now exact across all 2,002 bytes/72 fields, together with record
construction/list append (60/50 bytes); see [HINT_LOADING](HINT_LOADING.md).
Eight unreferenced string/tween helpers at 0x423070..0x423113 are exact too
(99 bytes/two fields), using existing physical views; see
[HINT_TWEEN_HELPERS](HINT_TWEEN_HELPERS.md).
The shared scale setup at 0x423120 is exact across all 138 bytes; its initial
pair precedes its target pair. See [ANIMATION_SCALE_TWEEN](ANIMATION_SCALE_TWEEN.md).
Lifetime source and its two larger frontiers are in
[HINT_LIFETIME](HINT_LIFETIME.md).

Open:

- The constructor (0x420E90) has the native size; only the order of its
  sixteen list-head stores differs. Native writes the sixteen lists as
  straight-line code (a loop stays a loop in VC9), and reordering the three
  field stores in source does not change the scheduled order.
- Destruction (0x4210A0) now has complete 362-byte source with the first90
  instructions aligned diagnostically. Register restoration around the last
  save/list calls still differs with the real save producer connected.
- Creation (0x421270) emits69/73 bytes: ESI save placement and the temporary
  stack slot differ. Its real constructor, initializer and destructor are linked.
