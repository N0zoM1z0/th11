# Runtime frame and scene updates

UpdateRuntimeFrame at 0x429030 is complete linked exact: 169 bytes, 52
instructions and eleven reviewed address fields under VC9 RTM
`/O2 /Ob1 /EHsc /GL`. Its callback receives the runtime in ECX. The context
publishes the callback pointer and links the real scene-transition and
critical-section helper bodies. The release-build trace remains normal COFF
to retain its observed out-of-line call.

The frame callback handles the close flags, then calls sound dispatch, music
fade, keyboard polling and animation-document completion in that order.
Document completion failure returns 4. The global resize delay at runtime
+0xB44 suppresses F10 edge handling while positive after decrement. Otherwise
pressed bit 0x800000 sets pending bit 1 and increments the two-bit resize cycle
at +0xB40, wrapping modulo four. A nonzero +0x80C result returns 4 for value 2
and 1 otherwise. A zero value delegates to UpdateRuntimeScene. The final
comparison against 1 and its zero-distance JNE are reproduced naturally.

## Complete scene-transition extent

The old 636-byte inventory entry at 0x42B0E0 stopped at the last RET. Its full
owner is 739 bytes through 0x42B3C2:

| Part | Address | Bytes |
| --- | --- | ---: |
| Executable body | 0x42B0E0 | 636 |
| Eighteen primary jump cells | 0x42B35C | 72 |
| Four secondary jump cells | 0x42B3A4 | 16 |
| Fifteen byte selectors | 0x42B3B4 | 15 |

Thirteen following INT3 bytes are excluded. Both tables and the compressed
selector belong to the two switches in this owner. Direct Ghidra and PE
reviews find no foreign interior entry or external table reference.

The complete natural source handles requested scene 0 (front), 3/17 (cleanup
and return 4/5), 4 (title), 16 (return to title with entry mode 3), 7/13
(normal/alternate game creation), 12 (restart with current mode), 10/11
(restore variant and its 64-byte selection record), 14 (fresh game) and 15
(ending). Unhandled values still become the current scene. Transitions use
section 5 when runtime flag 0x8000 is set, preserve the previous scene,
trace the change and set the clear color to opaque black. Early cleanup
returns use LeaveRuntimeCriticalSection; successful transitions publish the
next scene and leave inline.

Grouping the adjacent current/previous variant words at 0x4A5728/+4 in one
physical view restores four scene-state stores that separate extern scalars
had moved after variant publication. All executable instructions now align
in the complete 739-byte candidate.

UpdateRuntimeScene remains source-present without exact credit. The current
linked Oracle's linear decoder stops in its final compressed selector and
rejects incomplete normalization, despite the complete PDB extent. The next
useful tool change is a bounded recognition of this compiler-emitted selector
with positive/negative cases; the full owner must stay intact.

Evidence: `.analysis/runtime-update-review-20261130.txt`,
`.analysis/runtime-transition-review-20261130.txt`,
`.analysis/runtime-update-extents-20261130.txt` and
`.analysis/runtime-update-cold-20261130.log`.
