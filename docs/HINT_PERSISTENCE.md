# Hint list persistence

`HintPersistence.cpp` supplies the complete save operation at 0x422650. Its
reviewed 2,470-byte extent includes the two lookup-success tails after the
main RET4; ten CC bytes separate it from the next entry at 0x423000. It accepts
a stack HintInf pointer and returns zero. The VC9 RTM `/O2 /Ob1 /EHsc /GL`
context reproduces all 2,470 bytes, 772 instructions and 200 address fields.
`save-runtime-hint-lists` passes the complete public primary-TU PE/MAP/PDB
comparison and its affected cold replay.

The function allocates a 4 KiB format buffer, creates the hint directory and
opens `hint/hint_auto.txt`. After a fixed header, local timestamp and version
`0.0`, it traverses lists 8..15. A stage section appears only when at least one
record has nonzero remaining count; at most 255 records are written per stage.
Each record emits text, integer XY position, count, base/alignment names, time,
alpha, RGB color and float scale. The 61-entry base table starts at 0x4A3B78;
the three-entry alignment table starts at 0x4A3B60. A failed lookup supplies a
null string pointer. Closing and buffer release also happen after open failure.

Several details need preservation. The original TH11 bytes contain the older
Japanese wind-god title in this header; it is encoded directly from this
verified target, with no TH10 input. A negative remaining count skips its
`sprintf` but still writes the previous `Tips` buffer again. The Tips and End
varargs calls both receive the stage argument despite having no conversion in
the format. Native calls at 0x42295F/0x422E91 establish those extra arguments.

Header writes call the existing shared-file writer; record writes expand its
write/short-write close/unlock path. A small private inline record writer
preserves this split. Using only the external writer emits 1,459 bytes. Compiling
the shared-file TU with `/Ob2` expands header writes too, producing 3,046 bytes.
The retained source needs no explicit stack alignment: its natural 64-bit
timestamp and write locals produce the native 64-byte-aligned frame.

The saved-next for-loop emitted 2,454 bytes. Guarding the empty list and using
a do/while whose condition tests the captured next pointer restores the native
skip branch, register allocation and all 772 instruction forms. Complete field
replay then finds 46 byte differences, all stack offsets. Ending the timestamp
formatting block before the record traversal removes those final differences.
The target reuses the timestamp slot at ESP+0x78 for the final stage write's
byte count; the broader lifetime had shifted loop locals down by four bytes.
The scoped source reproduces that reuse and passes strict comparison.

Calling the standard `time`/`localtime` wrappers instead of their 64-bit CRT
entries leaves the same 46 offsets. Returning the shared writer's real
-1/-2/0 statuses from the inline helper also leaves the earlier 2,454-byte
result. These isolated controls are in
`.analysis/hint-persistence-public-time-full-replay-20261201.json` and
`.analysis/hint-persistence-status-writer-diff-20261201.txt`.

The sole native incoming call is Hint destruction at 0x4211EB. The real save and
shared-file bodies now participate in the HintLifetime context, with generic
file-operation consumers. This retains the exact 28-byte singleton deletion;
destruction stays 362/362 with its early register-restoration difference, and
creation stays 69/73. The save declaration now reflects its observed zero
return. The shared Hint and file headers are unchanged.

Evidence: `.analysis/hint-persistence-review-20261130.txt`,
`.analysis/hint-persistence-extents-20261130.txt`,
`.analysis/hint-persistence-native-fields-20261201.json`,
`.analysis/hint-persistence-scoped-source-strict-20261201.json` and
`.analysis/hint-persistence-scoped-source-cold-20261201.log`.
The final replay covers the new save unit and the existing exact deletion
wrapper in their two affected compilation contexts.
