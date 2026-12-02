# Secondary host bullet effects

`UpdateSecondaryBulletReversalField` at **0x418290..0x418451** is complete
primary exact: **450 bytes, eight fields, zero differences** under the pinned
VC9 RTM `/O2 /Ob1 /EHsc /GL` profile. Its natural source is in
[SecondaryHostBulletEffects.cpp](../src/SecondaryHostBulletEffects.cpp).
The canonical unit is `secondary-host-bullet-reversal-field`.

The native callback cell at 4A3D78 points to this ECX host-state interface.
Direct Ghidra review covers the contiguous body, four call targets, all branch
flows and neighbors. Independent PE decoding agrees with every one of its
119 exported instructions, including the owned three-byte loop alignment at
41837D. There are no foreign interior references or owned tables; fourteen
CC bytes separate the next owner. Evidence:
`.analysis/secondary-projectile-field-review-20261202.txt` and
`.analysis/secondary-bullet-field-native-review-20261202.json`.

The callback reads the existing host world's position at +34 and a parameter
view within +124..+143: movement mode at +124, diameter at +134 and speed at
+140. When mode is 1, it normalizes the planar displacement from the player to
the host, scales by a captured speed, adds that displacement to the player's
position and calls the existing XY quantizer at 410580.

It then scans 2,000 bullets at pool+64 with stride 910. Eligible records have
active flag 1, state 1 and a signed type whose definition selects script 0x22.
Each receives negative configured speed and a polar velocity using its existing
angle. It clears those whose float-rounded squared XY distance is strictly
below `diameter * diameter * 0.25`; unordered and equal comparisons skip the
clear. This specific player/bullet-script rule establishes its game-authored
role, independently of the exact-codegen proof.

## Source and compiler findings

A motion subview made VC9 retain a second induction pointer to the bullet's
angle field, adding an EBX loop counter. Direct speed assignment and polar
member invocation remove that pointer and recover the native 450-byte extent.
Reusing one displacement vector across player movement and the bullet loop
then recovers the 0x28-byte frame and native temporary slots, reducing the
complete comparison from 41 differences to four. Both the reference-returning
in-place scale helper and output-pointer addition helper are needed to restore
the remaining x87 stores and operand order. A value-returning scale helper
instead gives a 466-byte body.

The callback-address probe retains the observed fastcall interface. Its small
linked context supplies the actual quantizer, clear routine and VM producers;
the ECX/two-stack-float polar member at 4197B0 remains declaration-only here.
Its separate 30-byte body receives no exact credit from this caller proof.

The current affected cold context passes in 23 seconds:
`.analysis/secondary-host-bullet-beam-affected-cold-20261202.log`.
The complete primary owner, PE/MAP/PDB identity and all eight field bindings
pass strict replay in
`.analysis/secondary-host-bullet-reversal-field-strict-20261202.json`.
Private source controls are recorded in
`.analysis/secondary-host-bullet-field-trials-20261202.log` and
`.analysis/secondary-host-bullet-field-trials2-20261202.log`.

## Complete source for the 921-byte beam callback

`UpdateSecondaryBulletBeamField` at 418520..4188B8 now has complete natural
source in the same TU. Its current cold contribution is **875/921 bytes**,
with all **30 diagnostic fields resolved and 717 differing bytes**:
`.analysis/secondary-host-bullet-beam-cold-20261202-full-replay-20261201.json`.
The canonical frontier is `secondary-host-bullet-beam-field`; strict owner
checking rejects its size gap. The 450-byte reversal callback remains exact
in the changed cold context.

The reviewed native owner contains 244 instructions. Ghidra's two body ranges
cover 914 bytes; the full 921-byte span also owns the seven-byte loop alignment
at 418799. All ten calls to five callees, internal branch targets, callback
cell 4A3D80 and seven following CC bytes are reviewed. Evidence:
`.analysis/secondary-host-bullet-beam-review-20261202.txt`,
`.analysis/secondary-host-bullet-beam-full-span-20261202.txt` and
`.analysis/secondary-host-bullet-beam-native-review-20261202.json`.

This callback interprets +124 as a signed bullet subtype, +128 as an emission
period, +134 as angle and +138 as length. It forms a polar endpoint in host
record 0, tests X against ±184 and Y against 32/432, and selects a replacement
length through the observed cosine quotients. It emits record 0 whenever the
frame remainder is zero, and additionally at remainders 3/6 when the endpoint
is within 24 pixels of the player. The emission temporarily installs the host's
float at +1590 as the projectile scale, then resets that scale to zero.

Its 2,000-record scan selects active state-1 bullets by signed subtype. It
rotates host-minus-bullet XY displacement by the float-rounded negation of
`angle - double(3.1415927f)`, then rejects X >295, Y >8, X <0 or Y <-8 before clearing. These ordered rejection
tests accept unordered coordinates; the decompiler's positive inside-bounds
predicate would change that behavior. The earlier circular field instead uses
an ordered strict distance test.

The current source already has the native 0x30-byte frame. Naming only the
squared-distance result removes the earlier component spills and recovers that
frame size. Temporary locations still differ, as do the float 184 comparison
and per-branch length/trigonometric rounding stores. The tested math wrappers
do not recover those stores. `/fp:fast` gives
725 bytes and `/fp:strict` 895; neither closes the owner. Source controls:
`.analysis/secondary-host-bullet-beam-trials2-20261202.log` through
`.analysis/secondary-host-bullet-beam-trials5-20261202.log`.
