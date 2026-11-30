# Runtime render target switches

The Japanese TH11 v1.00a draw-chain callbacks at 0x429220 and 0x4292B0 each
have a complete 141-byte body. They are registered at priorities 11 and 35,
respectively (function-pointer stores at 0x4299B4 and 0x429A4E).

Both return 1. When the primary offscreen surface at `g_MainRuntime + 0x1AC`
exists, they flush the render batch, bind render target 0, and clear a rectangle
with both `D3DCLEAR_TARGET` and `D3DCLEAR_ZBUFFER`, depth 1 and stencil 0.
The first binds the secondary surface at +0x1B0; the second binds the primary
surface at +0x1AC. The rectangle is `(x, y, x + width, y + height)` from
+0x500..+0x50C, and the color comes from +0x9C0.

`RuntimeRenderTargets.cpp` expresses the shared clear operation as an inline
helper with an ordinary `D3DRECT` aggregate. VC9 RTM `/O2 /Ob1 /EHsc /GL`
recovers all 43 instructions of each function, including the x87 depth load,
rectangle store order and COM virtual calls. The small diagnostic context
links the real `FlushRenderBatch` and gives it a generic renderer caller;
no existing shared source or header needs modification.

The direct Ghidra span review covers both bodies, their two null branches,
COM calls, returns and three-byte INT3 padding before the following entries.
The independent raw PE scan finds the registered function pointers and no
foreign interior entries or jump tables. Runtime addresses are replayed as
fields of `g_MainRuntime`, and the render-batch global and flush call have
their own bindings. The indirect COM operands contain no relocated addresses.

Private evidence: `.analysis/runtime-render-target-review-20261130.txt`,
`.analysis/runtime-render-target-extents-20261130.txt`. Canonical units are
`bind-runtime-secondary-surface` and `bind-runtime-primary-surface`; strict
comparison covers both complete public primary-TU PDB contributions and all
address fields. Original TU partition and nominal callback signature remain
open; the target bodies consume no callback argument.
