# Runtime three-VM prompts

Four complete neighbouring entries now reproduce their original TH11 v1.00a
bytes under VC9 RTM `/O2 /Ob1 /EHsc /GL` in `RuntimePrompts.cpp`.

| Address | Function | Bytes | Address fields |
| --- | --- | ---: | ---: |
| 0x42A5A0 | BeginRuntimePrompt | 148 | 12 |
| 0x42A640 | DismissRuntimePrompt | 93 | 11 |
| 0x42A6A0 | BeginRuntimePromptAlternate | 148 | 12 |
| 0x42A740 | CompleteRuntimePrompt | 92 | 11 |

Both creation entries act only when the receiver's state at +0x93C is zero.
They use its animation file at +0x58C to create scripts 0/1/2 on layer 22,
store the returned IDs in the global array at 0x4A8E9C/+4/+8, set state to
one, then position all three with the same supplied vector. Their bodies are
identical, but they occupy distinct complete target entries. These two
unreferenced entries were missing from the initial inventory.

Dismissal acts on state one, sends event 1 to every ID, clears the three IDs
and writes state zero. Completion instead sends event 2 and writes state
two. Both independently clear the global integer at 0x4C323C when nonzero,
even if the receiver is in another state. The animation IDs and flag remain
global while the file and state come from the supplied runtime receiver.

The small context links the real VM factory, event, positioning and VM lookup
bodies. Its ordinary generic callers preserve all of their arguments. LTCG
naturally assigns EDI runtime/EBX position to both creation entries, EBX
runtime to dismissal and EDI runtime to completion. The source uses the
existing AnimationVmId value type and its hidden-result convention.

An initial shared inline creation helper did not expand under `/Ob1`; both
public owners became five-byte jumps. Maintaining the two complete function
bodies instead recovers their separate 148-byte contributions. The first
source already reproduced both ending functions completely.

Direct Ghidra and independent PE reviews cover every branch, return, incoming
call and adjacent padding; no foreign interior entry or owned table exists.
Calls at 0x41FDB9/0x41FD08 enter the two ending owners. Strict linked replay
authenticates four complete public primary-TU PDB contributions, PE/MAP/PDB
identity, all 46 fields and all 481 bytes. Evidence:
`.analysis/runtime-prompts-review-20261130.txt`,
`.analysis/runtime-prompts-extents-20261130.txt`,
`.analysis/runtime-prompts-owned-bodies-build-20261130.log` and
`.analysis/runtime-prompts-cold-20261130.log`.
