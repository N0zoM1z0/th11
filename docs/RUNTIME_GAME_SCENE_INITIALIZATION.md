# Gameplay scene initialization and double timing setters

`InitializeRuntimeGameScene` at 0x41F8F0 matches its complete 1,292-byte public
primary-TU PDB contribution: 343 instructions, all 122 address fields and zero
byte differences under pinned VC9 RTM `/O2 /Ob1 /EHsc /GL`. The two neighbouring
15-byte timing setters also pass the same affected cold family. Original
source ownership and TU partition remain unknown.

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

## Direct record fields recover the final register allocation

Read `Statistics().records[State().difficulty].highScore` and `.lives` directly
in their respective assignments. Caching that record's address in a local
pointer changes difficulty from native EAX to ECX and the record pointer from
ECX to EAX. The resulting body still has 1,292 bytes and 343 instructions, but
complete field replay finds 75 byte differences. Removing the pointer recovers
all 343 instructions and all 122 fields without changing the build context.
The manifest adjusts seven field offsets in this prefix; every destination
and addend remains unchanged.

A read-only trace of pinned C2 explains why the pointer is worth testing.
`ChoosePhysReg` (RVA 0x369A0) selects the named `_record` node before the
other prefix values. Its EAX/ECX/EDX preferences tie, and candidate order picks
EAX. The debugger and ordinary links produce identical 16,135-byte
`.text` sections. Evidence:
`.analysis/compiler-vc9/runtime-scene-register-roots-20261201.txt` and
`.analysis/compiler-vc9/trace-runtime-scene-register-roots-20261201.log`.

The pointer-to-reference control retains 75 differences. Holding a group
reference and then reading its two fields gives 94 differences. Keep the
direct expressions. These three private trials reused verified support
objects for diagnosis; acceptance comes from the subsequent canonical cold
family, including both existing exact timing setters.

Separating initial and rounded player-value calculations from their stores
had already recovered native store order, reducing the earlier 91 differences
to 75 and aligning the final 281 instructions. Preserve that calculation order
and the inline double-setter calls when changing this TU.

## Useful unsuccessful controls

Difficulty locals/getters/enums, separate difficulty aliases, expanded record
addresses, record getters/receivers and a shared root for the two default-value
tables retain the old allocation. Signed-byte bitfields, a 32-bit score
bitfield, const record pointers and a genuine difficulty/record aggregate
also retain 1,292 bytes, 122 fields and 75 differences. Their logs are
`.analysis/runtime-scene-record-bitfields-20261201.log` and
`.analysis/runtime-scene-selection-lifetime-20261201.log`.

An observed volatile score read restores initial EAX but loses difficulty
before the table reads, adding a reload (1,295 bytes/123 fields). Observing the
whole record adds a separate signed-byte extension (1,296/123). Capturing
score/lives before their stores leaves 74 differences with the wrong load
order. A ternary assignment emits 1,300 bytes and caches four in EDI. `/Os`
loses native call/field structure (1,193/118); `/O1` introduces an absent memcpy
call. Keep the maintained `/O2` context. Earlier evidence is in
`.analysis/runtime-game-scene-init-value-locals-strict-20261130.json`,
`.analysis/runtime-scene-{observed-record,captured-index}-trials-20261201.py`,
`.analysis/runtime-scene-dataflow-trials-20261201.py` and
`.analysis/runtime-scene-size-controls-20261201.py`.

## Complete owner and cold evidence

Direct Ghidra and independent PE review cover 0x41F8F0..0x41FDFB, both returns,
the sole incoming tail jump at 0x41FE00 and four following CC bytes:
`.analysis/runtime-game-scene-boundaries-review-20261130.txt` and
`.analysis/runtime-game-scene-initialization-extents-20261130.txt`.

The canonical affected replay passes three units in one cold context:
`.analysis/runtime-scene-direct-fields-canonical-cold-20261201.log`.
Strict complete-owner proof:
`.analysis/initialize-runtime-game-scene-strict-20261201.json`.
