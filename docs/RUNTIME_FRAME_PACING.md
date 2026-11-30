# Adaptive frame presentation and system settings

Four complete owners reproduce their original Japanese TH11 v1.00a bytes
under VC9 RTM `/O2 /Ob1 /EHsc /GL` in `RuntimeFramePacing.cpp`.

| Address | Function | Bytes | Address fields |
| --- | --- | ---: | ---: |
| 0x445FB0 | SuspendRuntimePowerSaving | 100 | 8 |
| 0x446020 | RestoreRuntimePowerSaving | 62 | 5 |
| 0x446060 | SettleRuntimeFrameTiming | 31 | 4 |
| 0x4461F0 | RuntimeFramePacingView::PresentAdaptive | 554 | 34 |

The small linked context uses the real frame clock and record-timing bodies.
The three no-argument helpers retain ordinary cdecl declarations; LTCG places
the adaptive presentation receiver in ESI. All four bodies fit their complete
public primary-TU PDB contributions, including the adaptive loop's internal
alignment instruction. The restore and timing-only helpers were missing from
the initial function inventory and now have separate reviewed ledger rows.

## Adaptive waiting

The frame view contains frameStart at +0x40, lastPresent at +0x60 and
beforePresent at +0x68. It stores a requested wait at +0x74 and selects one
of four delay records with the index at +0x78. Each record at +0x7C has an
integer maximum, current milliseconds and growth counter. Window initialization
sets the four maxima/current delays to 15/12/12/8 and clears their counters,
matching the existing WindowInitializationView at the shared runtime root.

The requested wait is the truncated integer value of
`(lastPresent + 1/60 - frameStart) * 1000 - 2.5`. When the current delay is
at least that request, presentation lowers it to the nonnegative request
and clears the counter. Otherwise it increments the counter; after fifteen
such frames it raises the delay by one up to its maximum and clears the
counter. The stored request is then clamped to zero separately.

The raster wait first handles clock rollback. If less than 1/57 second has
passed since beforePresent, it sleeps in one-millisecond steps until 13 ms,
then polls GetRasterStatus while scan lines remain nonzero, nondecreasing
and outside vertical blank. Exceeding 1/57 second decreases a positive delay
and exits the poll. Entering after that interval also decreases a positive
delay. Raster HRESULTs are ignored as in the target.

Presentation records beforePresent, handles screenshots, presents the device
and performs the established failure-reset sequence. It settles record timing
and secondary spell timing, calls the clock once with its return discarded,
sleeps for a positive selected delay, then records lastPresent. The discarded
clock call is present in the original; GetFrameClockSeconds also maintains its
origin and synchronization state.

## Settings helpers

The save helper reads screen-saver, low-power and power-off activation through
SystemParametersInfoA into runtime +0xB34/+0xB38/+0xB3C, then disables all
three with SPIF_SENDCHANGE. It initializes the canonical performance frequency
and counter-base cells at 0x4C3DA0/0x4C3DA8. Restoration writes back the three
saved values with the same notification flag and calls WINNLSEnableIME with
a null window and TRUE. The separate 31-byte helper only settles the two
guarded timing owners.

## Code generation and evidence

The first source matched all three helpers and 163 of 165 adaptive instructions
at the correct 554-byte length. Assigning the delay with a ternary or `max`
made VC9 emit `and eax,ecx; mov [edx],eax`. Explicit if/else assignments recover
the target's `and ecx,eax; mov [edx],ecx` while retaining every other instruction.

Direct Ghidra and independent PE reviews cover every branch, call, return,
reference and following INT3 padding. No foreign interior entry or owned table
was found. The original constants were read independently: 1/60, 1000, 2.5,
0.013 and 1/57. Strict linked replay covers all 747 bytes and 51 fields, with
PE/MAP/PDB identity and complete primary-owner agreement. Private evidence:
`.analysis/adaptive-present-review-20261130.txt`,
`.analysis/adaptive-present-decompile-20261130.txt`,
`.analysis/runtime-system-settings-review-20261130.txt`,
`.analysis/adaptive-present-extents-20261130.txt` and
`.analysis/runtime-frame-pacing-registered-cold-20261130.log`.
