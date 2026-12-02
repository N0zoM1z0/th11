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

One cold context passed in 12 seconds:
`.analysis/secondary-host-bullet-field-cold-20261202.log`.
The complete primary owner, PE/MAP/PDB identity and all eight field bindings
pass strict replay in
`.analysis/secondary-host-bullet-reversal-field-strict-20261202.json`.
Private source controls are recorded in
`.analysis/secondary-host-bullet-field-trials-20261202.log` and
`.analysis/secondary-host-bullet-field-trials2-20261202.log`.
