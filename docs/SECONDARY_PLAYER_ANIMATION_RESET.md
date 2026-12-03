# Secondary player animation-pair and controller reset

The complete native TH11 controller animation-clear owner is
`0x42F580..0x42F69D` (286 bytes). Ghidra reports two body ranges separated
by a three-byte alignment instruction at `42F59D`: all 97 instructions,
286 bytes, one plain `RET`, no callees or jump tables were checked against
the pinned original executable. Its one caller at `42FFE2` is part of
the complete 304-byte controller reset at `42FEC0..0x42FFEF`, also now
source-present. This parent has 65 original instructions, four native
callees and one plain return.

The maintained code in `src/SecondaryPlayerAnimationReset.cpp` uses
ordinary C++ typed arguments. The native optimized child receives
the controller in **EBX**, scans eight 0xE4-stride entries from
`controller+0x7624` and propagates event 2 to each pair of animation VM
IDs and their related nodes, using the two render-batch lists.
It clears controller flags bit 3 on entry and zeroes +8BC8 on exit.
The `ids[-1]` / `ids[0]` pointer walk, rather than indexed structure
access, naturally emits the original byte ordering. Its only
absolute-address field points to the render-batch singleton at
`0x004C3268`.

The 304-byte parent resets three timers and the firing state, releases the
focused VM, updates the lives display, then resets the animation pairs and
emitters. The pattern timer initializes its zero fields only if needed;
its final values are −1.0, −1, and −2. Expressing that directly removes
stores introduced by calling `SetFrame` and overwriting its results.

The current linked build has all 304 bytes and ten reviewed fields. With
real emitter dependencies and a typed focused ID, it differs only in how
VC9 schedules the HUD load, ID clear, and life arguments at `42FFC4`:
17 bytes after replay. The complete animation-pair reset at `42F580`
remains independently exact, and all seven exact consumers passed the six
cold contexts after the timer and focused-ID changes. Evidence:
`.analysis/player-state-reset-maintained-fields-20261204.log`,
`.analysis/player-state-reset-tail-order-20261204.log`, and the final replay
in `.analysis/ending-clock-and-reset-cold-20261204.log`.

Local evidence: `.analysis/pause-next-big-20261111-review.txt`,
`.analysis/secondary-player-pairs-shifted-compare.json`, and
`build/probe-ltcg/SecondaryPlayerAnimationResetContext/`.


## Exact dialogue-side animation pause (2026-12-02)

The existing dialogue declaration `MarkSecondaryDialoguePlayerClear` now has a
complete implementation at `41A0F0..41A20E`: **287 bytes, all two DIR32 fields,
zero differences** after cold VC9 RTM `/GL` compilation. Its actual role is to
pause the player's animation pairs: set flag `0x8`, signal event3 to both IDs in
each of eight E4-byte records and clear8BC8. Resolved VMs propagate the event to
related nodes only when marker018 is null. Missing/zero IDs leave their stored
values unchanged. Renderer4C3268 and player4A8EB4 are captured once.

The no-argument function ends with plain RET. It owns all98 instructions,
including11 bytes of compiler-generated loop alignment; one following CC byte
is excluded. There are no calls, tables or foreign interior entries. Opcode21
in the existing `RunSecondaryDialogue` source already calls this declaration;
native41EB1C calls41A0F0 immediately after41EB17 calls41F2B0, agreeing with the
source's prepare/mark order. The implementation lives in the isolated
`SecondaryPlayerAnimationPause.cpp`, so no existing exact source input changed.

Evidence: direct Ghidra `.analysis/secondary-emitter-stop-review-20261202g.txt`;
independent full instruction/branch/field/neighbor review
`.analysis/secondary-player-animation-pause-native-20261202g.json`; cold family
`.analysis/secondary-player-animation-pause-caller-cold-20261202g.log`; complete
proof `.analysis/secondary-player-animation-pause-caller-strict-20261202g.json`.
Canonical unit: `secondary-player-animation-pairs-pause`.
