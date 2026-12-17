# TH11 reconstruction handoff

Follow [AGENTS](../AGENTS.md), the [workflow](RE_WORKFLOW.md), and the
[Oracles](ORACLES.md). Use the original Japanese 1.00a `resources/th11.exe`,
VC9 RTM 21022, and direct `scripts/ghidra.py`. Serialize compiler and analyzer
jobs. Use [generated progress](PROGRESS.md) and `config/{functions,matches}.csv`
for exact status, not byte-window counts in these notes. Private caches and
selective restoration are documented in [ARTIFACTS](ARTIFACTS.md).

The dirty `src/SecondaryScript.cpp` is a separate reader experiment. Keep it
intact. Exact comparisons that compile that reader must use the committed
version. Private probe scripts and logs cited as `resume/...` below are under
`.analysis/gpt-6.2-sol-boss190/`; they are not in Git.

## Animation VM (`0x44B4B0`)

The cold primary is **11,976 bytes vs. 12,056 native**. The X scale update
matches all 32 bytes after field replay. Each UV tween arm (93/94) now has just
two operands left: the candidate spills at `+0x14`, native at `+0x10`. Opcode 56
still has 37 differences in 315 bytes; opcode 59 has ten stack-operand
differences in 279 bytes.

- The UV store-order checkpoint preserves all code and field roles outside
  93/94 in the cold primary and three sampled cold wide links. All 42 affected
  exact units passed; both interpreter frontiers still fail the native extent
  check. See `resume/anm-uv-schedule-{cold,canonical,frontiers,cold-primary-delta,cold-wide-audit}.log`.
- The VM-first `BuildModeQuad` signature restores native argument preparation
  in both primary call sites without changing the 108-byte helper. All 42
  affected exact units passed. See `resume/anm-quad-schedule-{canonical,cold,maintained-owner-delta}.log`.
- The ring countdown now spills only after the positive-count guard. All
  42 affected exact units passed. The complete cold primary and wide VM
  comparisons show only the expected 12/11 changed bytes at the guard;
  all 104 selectors and 415 field roles are unchanged in both. See
  `resume/anm-ring-guard-{canonical,cold,cold-owner-audit}.log`.
- The private 12,004-byte [constructed-return graph](ANIMATION_EXECUTION.md#the-native-frame-and-cursor-spill-can-coexist-in-the-primary-graph)
  combines frame `0xCC`, cursor `[esp+0x18]`, and 20/104 native selector offsets.
  The constructed stage tween now passes all 883 bytes and all nine cold
  StageTween units in `$HOME/th11-stage-constructed-cold`. Its target-first
  helper uses velocity first for X only; the other caller contexts have not
  adopted the changed return type. The private [opcode 41 arm](ANIMATION_EXECUTION.md#the-opcode-41-text-branch-needs-the-same-float-home-as-the-scene-branch)
  still has two text-rounding operands left. The pause block is still misplaced.
  For the frame work, compare actual homes after removing outgoing argument
  space; `resume/anm-strip-frame-slots-verified.txt` shows native `v`, not
  `angle`, reusing the cursor's `+0x18` slot.
- Keep `pre-tween-quad-receiver-first` as the native-size offset control.
  `pre-tween-position56-read-ref-strip-scale-y` matches the [1,212-byte
  joined update](ANIMATION_EXECUTION.md#naming-the-opcode-56-source-position-joins-1212-update-bytes)
  at native offsets, along with 139 bytes of rewind/pause/X update and
  6/40/91/93/94/100/101/102. It is 12 bytes long and worsens the strip
  loops from 51/66 to 61/76 differences. The maintained source doesn't
  reproduce the Y scale schedule. Keep the real tween callees bound.
- `event-restore-publish-th10-order-phase-once-render` combines exact
  63/81 arms, the 139-byte rewind/pause/X window and the 1,333-byte
  joined update through ring setup. The 12,068-byte owner still exceeds
  native by 12 bytes at the seam, arc entry and table alignment.
  `event-restore-event-flags-hide-bit-event-published` preserves exact
  63/81 and matches those render spans at native offsets in 12,056 bytes.
  Its earlier update still has 41 differences. Compare these two controls
  when changing global expression order; see the
  [stop-hide bitfield](ANIMATION_EXECUTION.md#the-stop-hide-bitfield-joins-both-event-arms-with-the-native-render-layout).
  `strip-u-receiver-shared-uv` keeps the native-sized render graph and
  exact 63/67/81/83/84/93/94/101. Only 34/32 strip bytes remain, from six/four
  operand reversals. The C2 watch shows where the first U in each loop
  reverses in `FactCanonSort`; both second U adds match. The shared receiver
  regresses the maintained primary, so keep the probe private. Compare
  `fan-render-word-reset-stop-mask` for the 139-byte pause/X window and the
  joined update (eight Y-translation add differences, but a 12-byte-long
  owner). Both UV-wrap products match in that control.
- Binding the mode bitfield once in 67 and clearing translation X/Y/Z in
  order in 83 reproduces 321 bytes across 67/83/84/101 in the cold primary.
  The wide link matches 83/84/101 but still uses a one-byte-short cursor
  reload in 67. All 42 affected exact units passed. Both cold VM owners
  reproduce their warm controls, including all 415 field roles and 104
  selectors. See `resume/anm-fan-reset-{cold,canonical,cold-owner-audit,cold-windows}.log`.
- Copying the flags aggregate and changing its named word reproduces both
  49-byte axis-flip arms (61/62) in cold primary and wide. All 42 affected
  exact units passed; both complete cold VM owners reproduce their warm
  controls with 415 field roles and 104 selectors. Relative to the fan/reset
  checkpoint, the two shorter arms shift later selectors and change x87
  operand order in 9/13 and alignment in the update. See
  `resume/anm-axis-aggregate-{cold,canonical,cold-owner-audit,cold-windows}.log`.
  The private `axis-independent-aggregate-masked-reference` graph is 12,056
  bytes with 89 native selectors. Its otherwise matching render setup/tail
  spans are two bytes early; the math exit pair causes that drift.
- The [math edge control](ANIMATION_EXECUTION.md#separate-the-encoded-operand-from-the-result-of-the-atan-lookup)
  restores the local variable exit in opcode 17 (112/114 bytes) and the
  extent of opcode 46 (93 bytes, six differences). In the quad graph C2
  moves both variable exits into 41. Giving 41 separate stores restores
  46's own call field but expands 41 from 138 to 142 bytes. Use that as
  an edge-ownership control.
- The [front-copy probe](ANIMATION_EXECUTION.md#opcode-92-keeps-only-the-layer-register-difference)
  leaves just the layer's ECX/EDX load and push in opcode 92 (two bytes)
  while keeping 91 exact. It reverses the X angular product, so use it as a
  separate control.
- `render-finish-ring-guard-before-spill-refs1212` extends the joined
  update to **1,333 consecutive bytes** through the ring setup. It keeps
  native EBX/ESI in both loops (67/59 residuals) and matches the 143-byte
  callback/timer tail. The extra 12 bytes are ring seam (+4), arc entry
  (+5), and alignment (+3). `event-restore-restore-by-value-1333` fixes
  those spans at native offsets, but loses the exact preceding update.
  [Evidence](ANIMATION_EXECUTION.md#moving-the-ring-vertex-read-changes-the-arc-register-assignment).
- `flip-axis-axis-word-post-integer` reaches 87/104 native selector offsets
  and matches both scale flips, but changes the post-update region and loses
  the X angular update match. Keep it as a layout control, not the main seed.
  [Evidence](ANIMATION_EXECUTION.md#preserve-the-random-callback-and-integer-store-joins).

## Actor dispatcher (`0x412E30`)

Maintained: **133 masked / 156 strict differences**, 16,556 bytes. The
relative-Y change repairs `+0x346C` and `+0x3472` without moving any of the 195
selectors or 770 fields. All 27 affected exact units passed in 23 contexts.
Use `DISPATCH_SUPPORT_BASE=$HOME/th11-dispatch-beam-y-cold/build/match-linked/ExecuteSecondaryActorInstructionFrontier`.
See `resume/dispatch-beam-y-cold.log`.

- **`0x133`:** Native keeps the offset in ESI across the 27-byte vector reset.
  An EAX-clobbering copy loop restores the caller lifetime but breaks the exact
  reset. Keep the exact leaf and investigate the caller's lifetime or compiler
  scratch-mask inference. [Register trace](KNOWLEDGE_BASE.md#case-133-keeps-its-reset-argument-in-eax-instead-of-preserving-it-in-esi).
- **`0x114`/`0x128`:** Keep the file-first snapshot in `0x114` until the script
  register is resolved. C2's factor keys control the Y-add in `0x128`; recheck
  the complete owner after changing nearby reader or field expressions.
- The `0x1AD`/`0x1B2` install probe replays a 510-byte, 15-field window. The
  private 195-selector composition regresses to 217 strict differences.
  Don't promote it from the selector count alone.
  [Install and branch-head evidence](KNOWLEDGE_BASE.md#unflagged-beam-get-the-same-leading-x-load-in-both-branches).

## Other open owners

| Owner | Next useful work |
| --- | --- |
| `UpdateSecondaryActorState` (`0x411750`) | 4,151/4,230 bytes. The 4,208-byte mesh probe recovers falloff homes and guarded radius square. Resolve damage reloads and mesh scheduling before adopting the flash or word-ID changes. [Notes](SECONDARY_ACTOR_STATE.md#put-the-zero-flash-count-first). |
| `InitializeSecondarySpellStage` (`0x40C650`) | 1,808 bytes, 308 strict differences after 101 fields. The private member-binder graph reaches 252 strict but changes callers. Keep the free binder and recover the early publication schedule first. [Evidence](SECONDARY_SPELL_STAGE.md#discard-the-late-animation-result); cold base `$HOME/th11-spell-scalar-cold`. |
| `ReadGlobalInt` (`0x416EE0`) | 1,204-byte candidate, 135 paired field roles. The first remote-X master load still uses EAX instead of EDX. [Notes](SECONDARY_GLOBALS.md). |
| `ReadSecondaryIntArgument` (`0x45D4B0`) | 146-byte draft, two differences at the stack decrement (`add esi,-4` vs. native `sub esi,4`). Keep the exact float reader and the underflow behavior. [Script notes](SECONDARY_SCRIPT.md). |
