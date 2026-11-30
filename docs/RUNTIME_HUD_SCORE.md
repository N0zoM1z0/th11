# Displayed score and threshold lives

The complete 271-byte owner at 0x41EF00 is now linked exact as
`UpdateSecondaryGameplayHud` in `RuntimeHudScore.cpp` under VC9 RTM
/O2 /Ob1 /EHsc /GL. All 69 instructions and 18 address fields agree. An inline
Ascii-document getter in the real reward-notification callee restores its
EBX receiver, resolving the updater's previous 23 byte differences. The
updater and three award helpers pass two cold contexts in 26 seconds.

The HUD retains displayed score and step at +0x43E4/+0x43E8. When displayed
and real scores differ, the desired signed step is their difference divided
by 32, capped at 578910 and replaced by one when zero. The stored step grows
to that value, is capped by the remaining difference, and advances displayed
score. Reaching the real score clears the step. This is signed arithmetic;
negative differences are not clamped to zero.

A new displayed high score updates the game-state score at root +0x00,
copies its tag from +0x5C to +0x60 and sets bit two at +0x78. VC9 retains
the native bit-two OR/test sequence before the kind-three notification call.
HUD bit 0x20 suppresses threshold lives. Difficulty four selects the table at
0x4A3D60; other difficulties use 0x4A3B1C. The index at root +0x70 selects one
threshold. Meeting it awards one life and advances the index once per call.
The tables remain external target data.

An earlier diagnostic context linking all five visible notification call
sites removed the HUD parameter by specializing it to the global singleton. This grew the
notification to 684 bytes and shrank this updater to 267. Passing a cached
HUD instead preserved the notification parameter but selected EDI for the
updater's receiver. Both context experiments were reverted; the maintained
small context retains the generic notification probe.

Direct Ghidra and independent PE review cover the sole caller at 0x420769,
all returns and the following CC byte. Two raw .rdata interior hits span
30.0f constants and adjacent data; Ghidra finds no foreign interior entry.
Evidence: `.analysis/runtime-hud-score-update-review-20261130.txt`,
`.analysis/runtime-reward-callers-extents-20261130.txt`,
`.analysis/runtime-reward-callers-reference-refinement-20261130.txt`,
`.analysis/runtime-hud-score-ascii-getter-strict-20261130.json` and
`.analysis/runtime-game-rewards-ascii-getter-cold-20261130.log`.
