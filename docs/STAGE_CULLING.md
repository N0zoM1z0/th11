# Stage object culling and layer drawing

| Native owner | Full extent | Cold VC9 RTM `/GL` comparison |
| --- | ---: | --- |
| `CullStageObject` (`0x403950`) | 1,643 bytes | 11 fields replay, 46 byte differences |
| `DrawStageLayer` (`0x404190`) | 727 bytes | 29 fields replay, zero byte differences |

The reviewed ranges end at `0x403FBA` and `0x404466`, respectively (inclusive).
Neither body has an incoming reference to its interior. Direct Ghidra reviews:
`.analysis/cull-stage-complete-span-20261204.txt` and
`.analysis/draw-stage-layer-complete-span-20261205.txt`.

## CullStageObject: current code generation

The culler takes an object in ECX, the layer offset in EDX and a squared
distance limit on the stack. Its only caller also passes the perspective
camera in EAX at `0x404241`; the callee moves it to ESI. The fourth source
argument models that private LTCG live-in, not another stack argument.

The culler adds the layer offset to the object position and the eye offset to
the camera position. The native distance calculation loads the difference
components in Y, X, Z order, sums X² + Y² before adding Z², and rounds through
a float local. Only a strictly larger distance rejects; unordered distances
survive. Reusing `corners[0]` for the by-value difference recovers the native
integer copy into `esp+0x78`. A separate vector local lost that copy after
optimization. Direct layer-offset reads eliminate the extra snapshot.

The projection uses eight cuboid corners and four middle-X samples, with
three individually float-rounded half-extents. `D3DXMatrixTranslation`
receives a matrix initialized to identity, and `D3DXVec3ProjectArray` uses
12-byte strides. A sample participates at `0 <= z <= 1`: the lower x87 test
compares zero to Z and uses `test ah,0x41; jp`, so equality does not jump.
Unordered X or Y values update neither bound. The final intersection accepts
all four edges (X 32..416, Y 16..464). VC9 unrolls the simple 12-iteration
bounds loop into the native two groups of six.

The remaining differences are confined to `0x403A5A..0x403A91`. Native folds
the center Z read into `fadd` and computes lower Z after storing the second
corner's X and Y, reusing the upper calculation's rounding slot. The retained
candidate reads center Z early and spills the lower value into another slot.
Moving the lower expression to its first use recovers its schedule but
leaves four extra bytes in the upper calculation. Relinking the same culler
object with the exact layer's full renderer closure leaves the same 46-byte
gap; the abbreviated link was not the cause. See
`.analysis/cull-stage-real-renderer-20261205-full-replay-20261201.json`,
`.analysis/cull-stage-z-lifetimes-20261204.log` and
`.analysis/cull-stage-after-layer-strict-20261205.json`.

Read-only VC9 traces of the baseline and the late-lower control show a
separate load for the center-Z operand feeding the first corner's add at
`Lower` exit, before x87 stack mapping. Moving lower Z later does not remove
that load. Constructors for the first two corners enlarge the owner to 1,723
bytes. Keep the direct stores and investigate why the center-Z operand is
materialized separately. Each traced link matches its ordinary link across
all 2,629 `.text` bytes. See `.analysis/cull-stage-corner-lowering-20261206.log`
and `.analysis/cull-stage-corner-context-20261206.log`.

The next trace identifies the earlier decision. Once C2 has assigned
local and based-operand keys, `FactCanonSort` orders the upper Y sum
half-first (`0x201FD` over `0x20025`), so the center can be an `FADD`
memory operand. It leaves the upper Z sum center-first (`0x28025` over
`0x2023D`), which accounts for the extra load and exchange. The cold
1,643-byte baseline and the late-lower 1,647-byte control agree on both
key pairs, and their debugger links reproduce their complete bodies.
Changing when the lower result is stored cannot fix the upper add by
itself. The field bases have IDs `0x40C` and `0x416`; the latter is
allocated for `object + 0xC` by `HshBuildTable`. The preceding hash entries
are an FP conversion, addition and conversion from the distance setup,
and both links create them in the same order. Look for a genuine change in
that setup or the field-base lifetime rather than swapping the operands
again. See `.analysis/stage-cull-dec20/corner-{factors-base-ids,hash-origin}.log`
and the `c2-cull-{factors-target-ids,hash-0x416}-*.trace` files under
`.analysis/gpt-6.2-sol-boss190/`.

## DrawStageLayer: exact linked owner

The dispatcher publishes the embedded perspective camera and applies it, then
reloads the published active camera for the viewport. It sets the renderer's
stage-mode flag and scans 16-byte records until a negative signed object
index. A matching record supplies a copy of its three offsets to the culler.
Rejections clear the record's active bit and increment a counter. Accepted
objects are marked visible, and the loop advances by each primitive's signed
size until a negative type.

The routine draws only type-zero primitives. In VM modes at least 4, they
also update position and apply optional X/Y scale ratios. The first scale update uses the cached flags; the
second ORs the memory field. Each sprite pointer is read only in its nonzero
scale branch. Keeping each quotient in `double` until the float store lets
x87 hold it across the flag update. Fog and Z transitions flush the batch
before setting D3D state. The enabling branch reads the VM's depth bit again
before testing the cached bit against the current state; reusing the first
test alone collapses the native `test`/`cmp` pair. The routine restores Z
writes after the record stream if they were disabled.

The previous link had a data anchor for `ImmediateVmView::DrawByMode` after
that implementation moved into `AnimationVmRendererOwner.cpp`. Including the
real owner gives it the VM in EAX, but with only `DrawStageLayer` calling it,
VC9 specializes the renderer to `g_RenderBatch`. Keeping the original
`DrawAnimationRendererLayer` caller live restores its ECX renderer input.
The same link passes the camera in EDI to `ApplyPerspectiveCamera` and the
renderer in ESI to `FlushRenderBatch`.

`draw-stage-layer` is exact across 727 bytes and 29 fields, including eight
direct calls. The cold PE/MAP/PDB proof is
`.analysis/stage-layer-exact-strict-20261205.json`; the four affected exact
consumers also passed (`.analysis/stage-layer-exact-consumers-20261205.log`).

## Focused build and comparison

    scripts/repo-python scripts/replay-exact-units.py --unit draw-stage-layer
    scripts/repo-python scripts/build-match-unit.py --unit cull-stage-object-frontier
    scripts/repo-python scripts/compare-linked-function.py --unit cull-stage-object-frontier
