# Hint update, record processing and chain callbacks

`HintCallbacks.cpp` supplies the complete record/update path and both callbacks
registered by the Hint initializer. The callbacks and record processor are
exact under VC9 RTM `/O2 /Ob1 /EHsc /GL`; the update body remains a frontier.

| Owner | Native address | Native bytes | Source bytes | State |
| --- | --- | ---: | ---: | --- |
| `ProcessRuntimeHintRecords` | 0x421300 | 1,371 | 1,371 | Exact, 27 fields |
| `UpdateRuntimeHintManager` | 0x421860 | 681 | 681 | Frontier, 58 differences |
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

## Record creation result lifetime (2026-12-13)

Capture the animation file and returned AnimationVmId in each of the
three scale branches before publishing the ID. The file is the existing
RuntimeSurfaceOwnerView animation field at MainRuntime+0x588, rather
than an independent global object. The complete record contribution grows
from 1342 to 1359 bytes (1371 native), and operand-sensitive instruction
alignment improves from 264 to 315 of 360. All ten direct transfers
remain, including the three factories, both explicit lookup calls,
the scale tween, all three text formatting calls and the release.
The independent native field inventory has 28 fields; the candidate
has 26 because its file read is hoisted across the mutually exclusive
creation branches. Retaining separate reads with named IDs in just
two branches gives 1360 bytes but only 260 aligned keys. The selected
source has a much better full instruction alignment and remains
nonexact. The 654-byte update owner retains its previous comparison,
and both existing exact callbacks pass cold replay. Evidence:
.analysis/gpt-web-20261213p/hint-selected-fields.log,
hint-final-strict.log and hint-affected-cold.log.

## Update lookup and float rounding (2026-12-13)

Round the height/scale product to float before applying the double half-width
factor, as in the native x87 stores at 0x42199B, 0x4219DF and 0x421A60.
Read the ID by value, perform the conditional two-list lookup, then clear the
slot on failure. This recovers the native ECX ID / EDX node payload allocation
and retains the same 14 address-field roles. The update body is 672/681 bytes
with 152/202 operand-sensitive instruction keys aligned; the record body stays
1359/1371 with 315/360 aligned keys and 26 fields. An explicit double fabs
and aligned local improved the update to 172 keys but regressed the record
body to 265 keys, so that combination is not retained. Both exact callbacks
pass the scoped cold replay. Strict comparison of the two frontier bodies
still rejects their sizes. Evidence: `.analysis/gpt-web-20261213t/`,
`hint-checkpoint-{cold,update,records}.log`.

### Reuse the loaded hint record type (2026-12-14)

The processing owner now operates on the same HintTextRecord created by
LoadHints, rather than a second nominal record and link layout. Its time
and alpha fields use the loader's existing declarations, and font height
uses FormattedTextVmView::fontHeight. The intrusive unlink still updates
both neighbors before clearing the record's links and releasing it.
The cold processor retains 1359 bytes, 315/360 operand-sensitive
instruction keys and 26 address fields; the update retains 672 bytes,
152/202 keys and 14 fields. Both existing exact callbacks pass the
affected cold replay. The original two missing processor field reads and
the frame/scheduling differences remain unresolved.
Evidence: `.analysis/gpt-web-20261214f/process-runtime-hint-records-typed-diag.log`,
`update-runtime-hint-manager-typed-diag.log` and `hint-affected-cold.log`.

### Branch-local animation-file capture (2026-12-14)

Preserve the live runtime animation-file read in the scale branches. The
cold record processor now emits 1364/1371 bytes with 921 masked residuals
(previously 1359 and 939). One formerly merged file read reappears; the
remaining two scale arms still share a load, leaving 27 of 28 reviewed
native fields. Named-result assignment and slot/scale capture controls
were tested but did not improve both the extent and comparison. The
update owner remains 672/681 bytes with its previous 518 residuals. Both
existing exact callbacks pass scoped cold replay. Evidence:
`.analysis/gpt-web-20261214-next15/hint-selected-cold.log`,
`hint-fields.txt`, `hint-new-residuals.txt`, and `hint-affected-cold.log`.

### Current cold comparison

The processing, update and callback graphs use separate outputs. The cold
processor matches all 1,371 bytes and 27 fields. In the update, binding the
first fringe's signed decay quotient to a const reference makes VC9 emit
`FIMUL` instead of `FILD` plus `FMULP`. That removes the two-byte extent
mismatch and aligns all 14 fields. Strict replay leaves 58 differences,
down from 237 masked differences in the 683-byte cold baseline. In the
candidate the integer multiply runs before the control-word load, and the
conversion scratch occupies different stack words. Both callbacks and the
processor still pass their complete cold comparisons.
Evidence: `.analysis/hint-next/goal13-fringe-reference-cold-strict.json`,
`goal13-fringe-reference-cold.log` and `goal13-reference-stack-homes.log` in
that directory. Naming the deltas or the second decay quotient ties 58;
explicit array cursors and a countdown-derived index change the loop's
allocation and grow the owner. See `loop-and-conversion-scratch-goal13.log`.

### Explicit zero-ID lookup branch (2026-12-14)

The update owner at 421860 now expresses the zero-ID path separately from
its two-list lookup. This preserves the subsequent alpha calculation's
native entry offset and the rounded distance/fringe instruction sequence
much more closely. The cold primary candidate is 683/681 bytes with 315
masked residuals, replacing 672 bytes and 518 residuals (221 cleared,
18 new positions). All 14 native field identities pair, nine at their
native offsets. Stack slot placement, the null-lookup join and first-fringe
integer multiplication remain different; strict extent replay rejects it.
The record processor remains at 1364/1371 bytes and 921 residuals, and both
exact callbacks pass scoped cold replay. Evidence:
`.analysis/gpt-web-20261214-next17/hint-update-final-cold.log`,
`hint-update-fields.txt`, `hint-update-new-residuals.txt`.
