# Hint text parsing

`src/HintParsing.cpp` reproduces five complete native helpers in one small
VC9 RTM `/GL` context. Their public primary-TU PDB contributions pass strict
comparison across 519 bytes and all twelve linked address fields.

| Address | Function | Bytes | Fields | Native interface |
| --- | --- | ---: | ---: | --- |
| 0x421B40 | `LookupHintNameValue` | 83 | 0 | EDI table, EBX text, stack count; EAX result, RET4 |
| 0x421BA0 | `LookupHintValueName` | 35 | 0 | EDI table, EDX count, ESI value; EAX name or zero, RET |
| 0x4223B0 | `ReadHintTextLine` | 210 | 8 | EAX cursor, EBX remaining-count pointer, stack output; EAX cursor, RET4 |
| 0x422490 | `SplitHintTextLine` | 75 | 4 | EAX input, EDI key, EBX value; tail call to trim |
| 0x4224E0 | `TrimHintText` | 116 | 0 | EAX text; returns the same pointer in EAX |

The lookup scans name/value pairs with `strcmp`, returning zero for an absent
name or nonpositive count. Its reverse helper at 0x421BA0 searches values and
returns a name or null. This 35-byte owner was absent from the initial
inventory; direct Ghidra span review and independent PE decoding show two
returns, thirteen following INT3 bytes and no observed incoming or foreign
interior references. Evidence is
`.analysis/hint-reverse-lookup-review-20261201.txt` and
`.analysis/hint-reverse-lookup-extents-20261201.txt`. The line reader clears its 4,096-byte output once,
searches for LF before falling back to CR, and copies at most 4,095 bytes of
a terminated line. It subtracts the full consumed distance, skips consecutive
line endings, removes everything from `#` onward, trims, and skips empty lines.
The final unterminated path copies the remaining count without trimming or
comment removal, sets that count to zero, and returns its incoming cursor.
The source preserves that distinct path.

The splitter copies the input, divides at the first colon and trims both
halves. Without a colon, it trims only the key and leaves the value buffer
untouched. Trimming recognizes space, tab, LF and CR. Its leading removal uses
an ordinary forward character loop, including the shifted terminator; VC9
recognizes this as `REP MOVSB`. A `memcpy` version called the CRT and did not
reproduce the overlapping move.

Two source details close the compilation gaps:

- `TrimHintText` returns its original pointer. Native calls at 0x422216 and
  0x42225A pass its EAX result directly to `atoi`. Declaring it `void` changes
  its private input to EDX and changes its callers too. Returning the pointer
  restores all 116 bytes and the complete 75-byte splitter.
- The line reader's unterminated case breaks out to its shared return.
  Returning directly gave the same size and other instruction forms, but
  hoisted `PUSH EDI` before `memset`; the break restores the native conditional
  save after the first empty-output check.

Direct Ghidra reviewed the bodies, callers, references and following bytes in
`.analysis/hint-callbacks-review-20261201.txt`; the separate decompilation is
`.analysis/hint-parsing-decompile-20261201.c`. The trim extent includes its
three-byte alignment instruction at 0x42251D, outside Ghidra's sparse ranges.
Independent PE review is `.analysis/hint-parsing-extents-20261201.txt`.
Its apparent interior pointer at 0x498371 is an unaligned four-byte window
across the adjacent floats 41.0 and 214.0 at 0x498370/0x498374, not a code entry.
All five owners end in reviewed returns and are followed by INT3 padding;
there is no owned table or foreign interior entry.

Canonical units are `lookup-hint-name-value`, `read-hint-text-line`,
`split-hint-text-line`, `trim-hint-text` and `lookup-hint-value-name`. Only these
five units need replay
for changes to this source or its probe. The 2,002-byte `LoadHints` at
0x421BD0 now has complete source at 2,000 bytes, with real constructor/append
callees; see [HINT_LOADING](HINT_LOADING.md). Its observed calls establish
these helper interfaces; original source signatures and TU partition remain
unknown.
