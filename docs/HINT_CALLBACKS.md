# Hint update, record processing and chain callbacks

`HintCallbacks.cpp` supplies the complete record/update path and both callbacks
registered by the Hint initializer. The two callbacks are exact in one VC9 RTM
`/O2 /Ob1 /EHsc /GL` context; their internal bodies remain frontiers.

| Owner | Native address | Native bytes | Source bytes | State |
| --- | --- | ---: | ---: | --- |
| `ProcessRuntimeHintRecords` | 0x421300 | 1,371 | 1,342 | Frontier |
| `UpdateRuntimeHintManager` | 0x421860 | 681 | 654 | Frontier |
| `HintManagerUpdateCallback` | 0x421B20 | 10 | 10 | Exact, one field |
| `HintManagerDrawCallback` | 0x421B30 | 6 | 6 | Exact, no fields |

The update callback saves EDI, moves its ECX receiver into EDI, calls the real
update body and restores EDI. The draw callback returns the chain continuation
value 1. Their initializer references are instructions 0x420FCE/0x42102B.
The 1,371-byte routine is record processing, not the callback entry. Complete
PE and direct Ghidra review covers every branch, return, incoming reference
and following padding; neither internal owner has an owned table or foreign
interior entry.

The physical manager view fills the existing unknown tail: ten positions at
+0x104, ten widths at +0x17C and the next slot at +0x1A4. Each record has an
embedded list node at +0x0C, text at +0x1C, countdown at +0x60, alignment/base
at +0x64/+0x68, duration at +0x6C, scale/width at +0x7C/+0x80 and packed color
at +0x84. Shared Hint/VM headers remain unchanged.

Record countdown decreases when its base is zero or matches the selection.
An expired record retires the old VM, adds scale*8 to Y, creates its replacement
and starts an eight-frame scale tween. Scale selects scripts slot+4 or slot+14
and font sizes 15, scale*15 or 30. Alignment 0/1/2 selects centered/left/right
text placement. Color and script duration/alpha variables are copied, the slot
advances modulo ten, and the record is unlinked and freed. A failed VM lookup
clears the ID but does not add a null-recovery branch before later VM writes.

The update body processes the current stage's first list bank. It resets the
selection-relative frame when the stored selection differs, then adjusts alpha
for ten active hints near the player's translated position. Manual alpha only
runs when the VM alpha tween's duration at +0x14C is zero. Inside the text box,
alpha is one quarter of the stored byte; two 32-pixel fringes interpolate using
signed integer 3*alpha/4. Both frame counters advance and the body returns 1.

Named pair objects and pair-constructor temporaries introduced an aligned
record frame. Two-float array storage passed through the same tween interface
removes that extra alignment, restores the stack owner argument, and recovers
the manager's EDI input and the full 10-byte callback. This is retained with the
ordinary generic/initializer/text producers. A member spelling for the manager
alone left the original allocation unchanged. Float fabs/abs overloads also
failed to reproduce the native rounding sequence; fabsf is retained.

The scale setup at0x423120 is now independently exact (138 bytes). Its
initial-first/target-second API and the Hint producer agree on native EDX
initial/ECX target inputs; see [ANIMATION_SCALE_TWEEN](ANIMATION_SCALE_TWEEN.md).
The record body still differs in VM lookup shape, pair-temporary placement,
stores and case scheduling. Its full replay resolves 27 fields and compares all 1,371
native bytes. The update body's 14 fields also resolve; its floating staging
and lookup/register differences remain. Field replay reports 970/549 differing
positions respectively, including extent/layout changes. Evidence:
`.analysis/hint-callbacks-review-20261201.txt`,
`.analysis/hint-callbacks-extents-20261201.txt`,
`.analysis/process-runtime-hint-records-full-replay-20261201.json`,
`.analysis/update-runtime-hint-manager-full-replay-20261201.json`,
`.analysis/hint-update-callback-strict-20261201.json`,
`.analysis/hint-draw-callback-strict-20261201.json` and
`.analysis/hint-callbacks-cold-20261201.log`.
