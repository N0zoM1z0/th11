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

## Draw-chain setup and completion

Three neighbouring callbacks use the same family:

| Address | Function | Complete bytes | Address fields |
| --- | --- | ---: | ---: |
| 0x4290E0 | BeginRuntimeDrawing | 315 | 13 |
| 0x429340 | BindRuntimeBackBuffer | 90 | 7 |
| 0x4293A0 | ResetRuntimeCameraOffset | 33 | 4 |

BeginRuntimeDrawing clears the current target to white before selecting the
primary offscreen surface and clearing its runtime rectangle. Without that
surface, it clears the current target to the configured color. It resets
renderer camera offsets, cached texture/sprite and render-state bytes, sets
tint to 0x80808080 with tinting disabled, selects the screen camera at receiver
+0x31C, applies that camera, reloads the active-camera pointer for SetViewport
and publishes camera index 1.

The source must remain an address-taken fastcall callback, as in the target's
chain registration. A direct-call-only probe lets VC9 specialize the receiver
into ESI and removes four bytes. Publishing the callback into a supplied
ChainElement preserves ECX entry and the complete 315-byte body. The context
also links the real ApplyPerspectiveCamera and calls it with a generic camera.

BindRuntimeBackBuffer flushes and binds +0x1B4 when the primary surface exists,
then clears the whole target rather than a rectangle. ResetRuntimeCameraOffset
always flushes and clears the first runtime camera's offsets at +0x2EC/+0x2F0.
The entry pointers are stored at 0x429967, 0x429AE8 and 0x429B82. All bodies
end before distinct INT3 padding, with no jump table or foreign interior
entries. Raw apparent pointers to 0x429383 at 0x41C4DB/0x41C512/0x41C542
cross instruction encodings for byte stores to `[ebx + 0x4293]`.

Evidence: `.analysis/runtime-frame-draw-review-20261130.txt` and
`.analysis/runtime-frame-draw-extents-20261130.txt`. Canonical unit names are
`begin-runtime-drawing`, `bind-runtime-backbuffer` and
`reset-runtime-camera-offset`. Only this five-unit family needs replay for
the source and probe changes.
