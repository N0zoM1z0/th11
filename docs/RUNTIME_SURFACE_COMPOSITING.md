# Runtime surface compositing

The three TH11 v1.00a callbacks at 0x4293D0, 0x429420 and 0x429470 draw the
runtime's primary, secondary and overlay VMs. They require the primary
offscreen surface, then return 1 on both paths. Registration assigns draw
priorities 13, 37 and 47 (stores at 0x429A01, 0x429A9B and 0x429B35).

The primary and secondary callbacks also draw layers 27 and 28, flush, and
invoke optional callbacks at 0x4A8EAC and 0x4A8EA8. The overlay callback
reloads its VM after drawing, resets color at +0x374 to white, then flushes.

`RuntimeSurfaceCompositing.cpp` links the real DrawByMode, renderer-layer
dispatch and batch-flush bodies. The two initial live VM/renderer reads are
explicitly ordered, without changing the ordinary primary-surface guard or
the overlay's subsequent reload. This restores the target's EAX VM load
before the ECX renderer load. The earlier all-volatile view altered the
surface guard and overlay tail; restricting the reads to the draw arguments
keeps those instructions intact.

The three canonical VC9 RTM `/O2 /Ob1 /EHsc /GL` units now pass strict
comparison of all 205 bytes (73, 73 and 59) and all 25 linked fields. The
initial VM field begins at +10, not +11, and the renderer field at +16.
The FlushRenderBatch field uses the recovered current cdecl producer,
without changing its native 0x44FD10 target. All three pass a single scoped
cold replay. No existing exact consumer requires this source. Evidence:
`.analysis/gpt-web-20261214t/composite-final-cold.log` and the three strict
reports in that directory.

Target review: `.analysis/runtime-surface-compositing-review-20261130.txt` and
`.analysis/runtime-surface-compositing-extents-20261130.txt`. All control flow,
registered entry references, adjacent entries and padding were reviewed;
there are no jump tables or foreign interior entries. Original TU partition
and nominal argument-free callback signatures remain open.
