# Stage-spell and presentation accessors

Eleven inventory gaps at 0x40CEF0..0x40CF93 are now linked exact in
`RuntimeSpellAccessors.cpp`: 99 complete code bytes and seven address fields
under VC9 RTM /O2 /Ob1 /EHsc /GL. All eleven pass one six-second cold context.

| Address | Bytes | Observed operation |
| --- | ---: | --- |
| 0x40CEF0 | 6 | Read progress at 0x4A5730 |
| 0x40CF00 | 6 | Read the overlay file at 0x4C3808 |
| 0x40CF10 | 7 | Read the Ascii animation document at +0x184AC |
| 0x40CF20 | 16 | Return whether replay mode at +0x10 is one |
| 0x40CF30 | 6 | Return the VM primary-color address at +0x374 |
| 0x40CF40 | 12 | Store Ascii alpha at +0x18483 |
| 0x40CF50 | 12 | Store the style word at +0x1849C |
| 0x40CF60 | 12 | Store the variant word at +0x18498 |
| 0x40CF70 | 8 | Read a 32-bit value at owner +0xB4 + index*0x24 |
| 0x40CF80 | 10 | Read a recording-stage pointer at replay +0x1C + index*4 |
| 0x40CF90 | 4 | Read GameInf mode at +0x74 |

The table accessor's owner type and capacity remain unknown; its source uses
the observed word addressing without inventing a record count. Other entries
reuse existing Ascii, VM, replay and GameInf views. Alpha is the high byte of
the packed color. No shared header was changed.

Direct hash-attested Ghidra and independent PE review cover every complete
return body and adjacent bytes. There are no owned tables or foreign interior
entries. Original nominal classes and TU ownership remain indeterminate.
Evidence: `.analysis/runtime-spell-accessors-review-20261130.txt`,
`.analysis/runtime-spell-accessors-extents-20261130.txt`,
`.analysis/runtime-spell-accessors-field-review-20261130.txt` and
`.analysis/runtime-spell-accessors-cold-20261130.log`.
