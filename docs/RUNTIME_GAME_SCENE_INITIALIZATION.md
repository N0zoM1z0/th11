# Gameplay scene initialization and double timing setters

The complete 1,292-byte owner at 0x41F8F0 now has source in
`RuntimeGameSceneInitialization.cpp`. Its maintained VC9 RTM
`/O2 /Ob1 /EHsc /GL` context emits the same 1,292 bytes and 343 instructions.
Strict comparison replays all 122 fields and finds 75 byte differences, so
the initializer remains a frontier. The two neighbouring timing setters at
0x41F7D0/0x41F7E0 are independently exact: 15 bytes and one field each, with
a two-unit cold family.

The initializer waits for the renderer, signals the loading VM and resets
scene state. Fresh setup reads the selected statistics record, initializes
player values/lives, creates the player and resets its emitters. Reused setup
updates the score floor. Both paths initialize the gauge timer, register game
update/draw chains at priorities 10/55, and copy the 60-byte settings block.
The normal path creates the recording, stage, HUD, bullet/item/laser/pause/hint
managers and replay browser. The alternate path restores replay state through
0x436F30, now exact in [RuntimeReplaySceneRestore](RUNTIME_REPLAY_SCENE_RESTORE.md),
and refreshes the HUD/stage. It then
creates or resets the master, creates the remaining owners, settles music and
timing, waits for the first sound command to drain, and publishes completion.
All failure paths settle the prompt/worker and pause any registered chains.

Statistics groups have stride 0x68D4. The selected difficulty record has stride
0x118, score at +0x18 and a signed lives byte at +0x1D. The played counter is
at group +0x590 and stops increasing at 99999. The two five-word player-value
tables start at 0x4A79E8/0x4A79FC; their values remain private target data.
The sound wait binds to g_SoundManagerQueue+0x1F88 (0x4C5E08).

The timing setters accept a stack double, store it at owner +0x24/+0x2C and
return it in ST0. Defining them inline in this TU and calling them for the
zero resets recovers the target's aligned frame, including the second EBP
save and both complete epilogues. A controlled build with the same probe,
dependencies and setter definitions, changing only these calls to direct
stores, returns to 1,281 bytes/336 instructions and loses the aligned frame.
Adding the real thread-entry producer alone did not recover it.

Separating the initial and rounded player-value calculations from their stores
recovers both native store positions and reduces strict differences from 91
to 75. All 281 instructions after the initial-value table reads now align
diagnostically. The remaining differences swap EAX/ECX for difficulty and the
statistics-record pointer. A separate difficulty
local does not help; the ternary variant emits 1,300 bytes and caches constant
four in EDI. Both experiments were reverted. The maintained body has its first
40 instructions aligned and 330/343 diagnostic instruction keys aligned.
An inline difficulty getter, the established difficulty global and an expanded
byte-address expression for the statistics record leave the same register
allocation. An inline record-index method and score/lives getters also leave
330 instruction keys aligned. Reading the initial-value table before the
maximum-value table changes allocation but reduces alignment to 328 keys.
A private five-value difficulty enum also leaves 330 diagnostic keys aligned;
it was reverted (`.analysis/runtime-game-scene-init-difficulty-enum-diff-20261130.txt`).
These experiments were reverted. Retain the inline-setter context and the
separated value calculations for further register-allocation work.

The statistics receiver pattern that made the spell finisher exact does not
change this initializer: a receiver taking character/shot/difficulty and a
record method loading score/tag both leave 330 instruction keys aligned.
Viewing the adjacent default-value tables through one data root also leaves
330 keys; complete replay still finds 75 differences across all 122 fields.
These three variants were reverted. Evidence:
`.analysis/runtime-game-scene-init-statistics-receiver-diff-20261130.txt`,
`.analysis/runtime-game-scene-init-load-record-diff-20261130.txt` and
`.analysis/runtime-game-scene-init-defaults-root-full-replay-20261130.json`.

Direct Ghidra and independent PE review cover the full extent, sole incoming
tail jump at 0x41FE00, returns and four following CC bytes. Evidence:
`.analysis/runtime-game-scene-boundaries-review-20261130.txt`,
`.analysis/runtime-game-scene-initialization-extents-20261130.txt`,
`.analysis/runtime-game-scene-initialization-direct-timing-control-diff-20261130.txt`,
`.analysis/runtime-game-scene-init-value-locals-diff-20261130.txt`,
`.analysis/runtime-game-scene-init-value-locals-strict-20261130.json` and
`.analysis/runtime-game-scene-init-value-locals-cold-20261130.log`.
