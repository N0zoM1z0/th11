# Runtime surface compositing

The three TH11 v1.00a callbacks at 0x4293D0, 0x429420 and 0x429470 draw the
runtime's primary, secondary and overlay VMs. They require the primary
offscreen surface, then return 1 on both paths. Registration assigns draw
priorities 13, 37 and 47 (stores at 0x429A01, 0x429A9B and 0x429B35).

The primary and secondary callbacks also draw layers 27 and 28, flush, and
invoke optional callbacks at 0x4A8EAC and 0x4A8EA8. The overlay callback
reloads its VM after drawing, resets color at +0x374 to white, then flushes.

`RuntimeSurfaceCompositing.cpp` and its diagnostic family link the real
DrawByMode, renderer-layer dispatch and batch-flush bodies. VC9 RTM
`/O2 /Ob1 /EHsc /GL` gives the complete native lengths (73, 73 and 59 bytes),
but loads the renderer into ECX before the VM into EAX. The target performs
these two loads in the opposite order. Explicit VM locals and a renderer-first
inline helper both retain the same difference. All remaining instructions,
including both private callee conventions, agree. These are source-present
frontiers, with no exact credit.

The canonical frontier units declare every address field. Complete strict
comparisons, including all 205 bytes and linked-field replay, report nine
differing bytes per owner from the load-order change. The VM and renderer
field offsets consequently differ as well; bindings retain their actual
symbol meanings. No shared source or header was changed.

Target review: `.analysis/runtime-surface-compositing-review-20261130.txt` and
`.analysis/runtime-surface-compositing-extents-20261130.txt`. All control flow,
registered entry references, adjacent entries and padding were reviewed;
there are no jump tables or foreign interior entries. Original TU partition
and nominal argument-free callback signatures remain open. The next useful
question is which natural call context or original method interface selects
the target load order.
