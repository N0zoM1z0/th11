# Hint-adjacent tween helpers

`HintTweenHelpers.cpp` reproduces eight complete public primary-TU PDB owners
at 0x423070..0x423113 in one small VC9 RTM `/GL` context: 99 bytes and two
linked address fields. All eight were missing from the initial inventory.

| Address | Function | Bytes | Native inputs |
| --- | --- | ---: | --- |
| 0x423070 | `FindHintLastCharacter` | 5 | cdecl text/character on stack; tail jump to `strrchr` |
| 0x423080 | `ReadHintFloatPairTweenFrame` | 4 | EAX object; reads +24 |
| 0x423090 | `ReadHintVmAlphaTweenDuration` | 7 | EAX object; reads +14C |
| 0x4230A0 | `SetHintFloatPairTweenDuration` | 4 | EAX object, ECX value; writes +34 |
| 0x4230B0 | `SetHintFloatPairTweenMode` | 4 | ECX object, EAX value; writes +38 |
| 0x4230C0 | `SetHintFloatPairTweenInitial` | 11 | ECX object, EAX pair pointer; copies to +0/+4 |
| 0x4230D0 | `SetHintFloatPairTweenTarget` | 12 | ECX object, EAX pair pointer; copies to +8/+C |
| 0x4230E0 | `ResetHintFloatPairTweenTime` | 52 | EAX object; resets timer from +20 |

The views reuse `AnimationFloatPairTween`, `AnimationVmView` and
`StageTimerView` without changing their shared headers. Their offsets fit the
scale-tween layout and the VM's alpha-tween duration. No incoming reference
identifies the original class or template owner, so these remain physical
view names and origin is indeterminate.

The reset uses the existing timer's `SetFrame(-1)`. If its initialized bit is
clear, it first initializes the timer and binds `g_AnimationTimeScale`; every
call then writes fraction/current zero and previous -1. Full comparison keeps
both the lazy-initialization stores and their following overwrite. The scale
pointer's DIR32 field at offset31 resolves to 0x4A7948. The string wrapper's
REL32 field at offset1 resolves to `strrchr` at 0x460560. Other owners have no
linked fields.

A generic callback producer preserves the string wrapper's cdecl interface.
The duration setter uses ordinary value-first parameters, yielding native
EAX object/ECX duration under LTCG; owner-first parameters reversed those
registers. The mode setter retains owner-first parameters and native ECX
object/EAX mode. Pair assignments compile into the native two-word copies.
No explicit register convention or shared-source change is needed.

Direct Ghidra's read-only span review is
`.analysis/hint-tween-leaves-review-20261201.txt`; independent per-owner PE
flow/reference/padding review is
`.analysis/hint-tween-helper-extents-20261201.txt`. Each owner ends in RET or
the reviewed direct tail jump, followed by INT3 padding. There is no owned
table or observed foreign interior reference. Canonical unit names follow
the function names in `config/match-units.toml`. Replay only these eight units
for changes to this source/header/probe; their single context is
`build/match-linked/HintTweenHelpers`.
