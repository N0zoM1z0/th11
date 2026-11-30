# Game rewards and HUD notifications

`RuntimeGameRewards.cpp` has three linked exact award helpers under VC9 RTM
/O2 /Ob1 /EHsc /GL: life at 0x420950 (84 bytes), fragments at 0x4209B0 (77)
and power at 0x420A00 (98). Their complete 259 bytes and 28 fields pass one
cold context. The notification owner at 0x41F010 remains a frontier.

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
the status VM; case six replaces the message VM. The candidate is now 672
bytes: 644 bytes of code followed directly by the seven-entry table.
The target has 634 code bytes and two alignment bytes. The extra nine-byte
range guard remains. The Ascii-root load uses EDX rather than EAX and costs
one extra byte; first-case registers and score-copy ordering also differ.
Complete-owner comparison rejects the unequal extents.

An inline digit helper recovers the input-score copy to a local before the
incoming stack slot is reused for the digit index. A separate remainder
local, assigned back at the end of the iteration, recovers the target's
load/store pair at 0x41F0E8/0x41F0EC. VC9 coalesces the remaining-score and
remainder locals into one stack slot but retains the copy. A pointer-based
release-and-clear helper also restores clearing message/status IDs before
loading their animation file. The maintained source has 176 code instructions
versus the target's 174; the extra two are the range check.

An inline Ascii-document getter taking the owner pointer restores the
notification's native EBX receiver. This changes the life/power callers from
82/96 to exact 84/98 bytes and makes the separate 271-byte displayed-score
updater exact. Their APIs and caller sources are unchanged. All four exact
units pass two cold contexts in 26 seconds. The 335-byte spell finisher also
recovers its entry save and cached one, leaving only a table-load ordering
difference. The getter has the same field-read body as the separately exact
0x40CF10 accessor.

An integer visibility flag matches the native four-byte local. Earlier
changes to the kind/receiver parameter order and a member-function owner did not repair
the receiver allocation. A probe range guard and seven separate constant-kind
calls did not remove the dispatch check either. Removing the generic lives
display call specialized that callee and shrank the life award to 66 bytes;
keep that call. These context experiments were reverted.

Casting the integer selector to a local seven-value enum retains the range
guard and 672-byte body. A member getter on a private Ascii view produces
the same 162 diagnostic instruction keys as the retained free getter; its
root load still uses EDX. Both variants were reverted. Evidence:
`.analysis/runtime-game-rewards-enum-selector-diff-20261130.txt` and
`.analysis/runtime-game-rewards-ascii-member-diff-20261130.txt`.

Life awards at 0x420950 increment and cap lives at nine. A successful award
queues sound 0x2C and notification kind four, then refreshes the display.
Fragment collection clears fragments immediately when lives are already nine;
otherwise five fragments convert to one life before the final display update.
The complete caller now has the native separate EBX and EDI saves.

Power addition at 0x420A00 returns zero immediately if power is already capped.
It shows notification kind two only when the addition strictly exceeds the
cap. The result compares `(finalPower - amount) / unit` with
`finalPower / unit`; preserve that post-clamp subtraction. It uses
the existing g_SecondaryPatternPower, MaximumPower and PowerUnit globals.

Private evidence:
`.analysis/runtime-game-hud-notification-review-20261130.txt`,
`.analysis/runtime-game-hud-notification-table-20261130.txt`,
`.analysis/runtime-game-helpers-review-20261130.txt`,
`.analysis/runtime-game-rewards-extents-20261130.txt`,
`.analysis/runtime-game-rewards-ascii-getter-code-extents-20261130.json`,
`.analysis/runtime-game-rewards-ascii-getter-full-replay-20261130.json` and
`.analysis/runtime-game-rewards-ascii-getter-cold-20261130.log`.
