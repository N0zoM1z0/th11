# Runtime presentation and frame timing

VC9 RTM `/O2 /Ob1 /EHsc /GL` reproduces the complete presentation helper
at 0x4465D0 (119 bytes, 34 instructions, 15 address fields) and frame-timing
update at 0x419D90 (257 bytes, 77 instructions, eight fields). Both live in
`src/RuntimePresent.cpp`; the small linked context uses the real frame clock.

Presentation first handles the screenshot hotkey. A failed D3D Present
releases the runtime surfaces, prepares the renderer, resets the device with
the presentation parameters at runtime +0xF4, restores the renderer and
surfaces, resets render states and publishes presentationState = 2 at +0x574.
It then updates the record timing and secondary spell timing when their
global pointers are present, in that order.

The record timing view contains the last sample time at +0x14, consecutive
fast windows at +0x1C, unsigned frame count at +0x20, elapsed/limit counters
at +0x24/+0x2C and float FPS at +0x34. Clock rollback resets the sample origin.
After at least one second it computes FPS and resets the frame count. FPS
above 65 increments the fast-window count; otherwise that count is cleared.
When GameInf exists and both flag2 and flag4 are clear, the limit increases
by 60, and elapsed increases by 60 for FPS above 57 or by FPS otherwise.
GameInf flag7 is cleared whenever GameInf exists in this sampling block.
Every call finally adds the runtime frameSkip + 1 to the frame count and
returns 1.

## Compiler context and reviewed extents

An initial normal-COFF probe produced 117/119 presentation bytes and 261/257
timing bytes. Its external call boundary caused dynamic eight-byte stack
alignment in the timing callee; presentation also lacked the target's stack
slot and ended in a tail jump. Compiling the ordinary probe with `/GL`
restores both complete instruction streams without changing the source.
Keep this caller in the LTCG context when reproducing the two owners.

Direct Ghidra and independent PE reviews cover the complete bodies, all
incoming calls and nine/fifteen bytes of following INT3 padding. No foreign
interior entry or owned table was found. Strict comparisons authenticate the
complete public primary-TU PDB contributions, PE/MAP/PDB identity and all 23
fields. Evidence is in `.analysis/runtime-present-review-20261130.txt`,
`.analysis/runtime-frame-timing-review-20261130.txt`,
`.analysis/runtime-present-extents-20261130.txt` and
`.analysis/runtime-present-cold-20261130.log`.
