# Stage-clear bonus and chain control

All six helpers in `RuntimeGameStageBonus.cpp` are linked exact under VC9 RTM
`/O2 /Ob1 /EHsc /GL`: stage-clear finish at 0x41F380 (118 bytes), reward-message
signal at 0x41F770 (15), pending-transition query at 0x41F780 (35), and the two
chain-pause helpers at 0x41F7B0/0x41F860 (23 each), plus stage-clear start at
0x41F2B0 (200). The complete 414 bytes and 17 address fields pass strict comparison and a six-unit cold family.

Finishing signals the retained banner and label VMs, clears HUD bit 0x200 and
resets the timer at +0x4424. The pending query requires that bit and a signed
current frame below 120. The message helper forwards the ID at +0x4370. The
pause helpers set flag two on each owner's update and draw chain elements.

The start creates script 0x48 at layer 22 and computes `(stage + lives) *
1000000` with 32-bit wrap. Its signed quotient by ten increases score, capped
at 999999999; the HUD retains the full bonus, sets bit 0x200 and resets its
timer. Accessing stage, lives and score through g_SecondaryHostSelectionState
at +0x48/+0x38/+0x04 recovers both native store positions. Separate global
aliases had allowed the banner store to move past the input loads and the
bonus store to move past the score load. Primitive ID assignment and a local
bonus did not fix these differences. The root-based view reproduces all
200 bytes and eight fields without changing the five existing exact bodies.

Direct Ghidra reviewed the complete surrounding span; independent PE scans
reviewed every extent, return, reference and CC boundary. No foreign interior
entry or owned table was found. Evidence:
`.analysis/runtime-game-hud-followup-review-20261130.txt`,
`.analysis/runtime-game-stage-bonus-extents-20261130.txt`,
`.analysis/runtime-game-stage-bonus-scalar-build-20261130.log`,
`.analysis/runtime-game-stage-bonus-cold-20261130.log`,
`.analysis/runtime-game-stage-bonus-state-root-diff-20261130.txt` and
`.analysis/runtime-game-stage-bonus-state-root-cold-20261130.log`.
