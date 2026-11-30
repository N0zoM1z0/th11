# Hint counter and timeline helpers

`HintRuntime.cpp` adds two exact owners in one small VC9 RTM
`/O2 /Ob1 /EHsc /GL` context. Their complete public primary-TU PE/MAP/PDB
contributions and all four address fields pass strict comparison and cold replay.

| Owner | Address | Bytes | Observed operation |
| --- | --- | ---: | --- |
| `HintRuntimeView::DecrementCurrentStageCounts` | 0x423000 | 39 | Select list 8+stage and decrement only positive remaining counts |
| `ReadHintTimelineFrame` | 0x423050 | 20 | Choose the secondary frame when selection is nonzero |

The counter helper receives its list owner in ECX. The physical view reuses
the existing HintList layout at owner+0x18; its original nominal class remains
unknown. It captures the next node before updating the record's counter at
+0x70. Zero and negative counts stay unchanged. The single field binds the
stage global at 0x4A5728. All 16 instructions match, followed by nine CC bytes
before the next entry at 0x423030.

The timeline helper reads selection at state+0x50, selecting frame+0x58 or
frame+0x54 from the existing g_SecondaryHostSelectionState root. A result local
initialized from the secondary frame and conditionally replaced by the primary
frame reproduces the native five-instruction sequence. Three fields bind that
root plus their independently reviewed offsets. Its RET is followed by twelve
CC bytes before 0x423070.

Direct Ghidra and independent PE review found no direct or raw absolute
incoming references for either entry, no foreign interior entry and no owned
table. These bodies were absent from the old inventory gap 0x423000..0x423120.
The shared Hint/state headers are unchanged. Only these two units need replay
for edits to this source (`--source src/HintRuntime.cpp`).

Evidence: `.analysis/hint-counter-review-20261201.txt`,
`.analysis/hint-clock-review-20261201.txt`,
`.analysis/hint-runtime-extents-20261201.txt`,
`.analysis/hint-runtime-registration-20261201.log` and
`.analysis/hint-runtime-cold-20261201.log`.
