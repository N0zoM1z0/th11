# Game rewards and HUD notifications

`RuntimeGameRewards.cpp` supplies complete source for the notification owner
at 0x41F010 and three neighbouring reward helpers. Life-fragment collection
at 0x4209B0 is exact across all 77 bytes and ten address fields under VC9 RTM
`/O2 /Ob1 /EHsc /GL`. Its cold family links the real life award, lives display,
sound queue and VM producers. The other three owners remain frontiers.

The old inventory recorded only the notification's 11-byte dispatch prefix.
Its complete extent is 664 bytes: 634 bytes of code, two bytes of alignment
and a seven-entry table at 0x41F28C. All five incoming calls enter at 0x41F010;
there is no foreign interior entry. The six RET4 sites and eight trailing CC
bytes delimit the owner. Table cases 0/1/2/3/4/5/6 target 0x41F01B, 0x41F147,
0x41F1A6, 0x41F1DF, 0x41F218, 0x41F283 and 0x41F251 respectively. Case five
enters the shared return sequence.

Case zero displays a reward message, creates eight decimal-digit VMs from
the Ascii document and binds sprites starting at 0xF3. Leading zero digits
stay hidden. It then creates script 0x47 and sets HUD state one. Case one
creates another message and the same state VM. Cases two through four replace
the status VM; case six replaces the message VM. Source and target are both
664 bytes, but the candidate adds a range guard and passes the HUD in EDI
instead of native EBX. Digit temporaries and store scheduling also differ.
An integer visibility flag better matches the native four-byte local than a
bool. Reordering the kind/receiver parameters did not change the differences
and was reverted.

Life awards at 0x420950 increment and cap lives at nine. A successful award
queues sound 0x2C and notification kind four, then refreshes the display.
Fragment collection clears fragments immediately when lives are already nine;
otherwise five fragments convert to one life before the final display update.
The life award emits 82 rather than 84 bytes because the notification's EDI
receiver can share the display helper's register save. Native needs separate
EBX and EDI saves.

Power addition at 0x420A00 returns zero immediately if power is already capped.
It shows notification kind two only when the addition strictly exceeds the
cap. The result compares `(finalPower - amount) / unit` with
`finalPower / unit`; preserve that post-clamp subtraction. It emits 96 rather
than 98 bytes, with the same notification-receiver/save difference. It uses
the existing g_SecondaryPatternPower, MaximumPower and PowerUnit globals.

Private evidence:
`.analysis/runtime-game-hud-notification-review-20261130.txt`,
`.analysis/runtime-game-hud-notification-table-20261130.txt`,
`.analysis/runtime-game-helpers-review-20261130.txt`,
`.analysis/runtime-game-rewards-extents-20261130.txt`,
`.analysis/runtime-game-reward-notification-integer-diff-20261130.txt` and
`.analysis/runtime-game-rewards-fragment-cold-20261130.log`.
