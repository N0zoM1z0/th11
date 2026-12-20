# Stage object culling and layer drawing

| Native owner | Full extent | Cold VC9 RTM `/GL` comparison |
| --- | ---: | --- |
| `CullStageObject` (`0x403950`) | 1,643 bytes | 11 fields replay, zero byte differences |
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

Bind the already rounded half-depth to a promoted reference for the
upper corner and compute lower Z at its first store. This keeps the half
extent on the x87 stack and folds center Z into `fadd`; lower Z then reuses
the upper corner's rounding slot. A `double` value local produced a
different schedule. The promoted reference restores all corner writes but
reverses eye X at `+0x26`: C2 loads the eye offset before the camera
position. Bind the camera-position X as a promoted reference in the eye
sum as well. That restores the native load order while preserving the
single float rounding of the result.

Before the fix, `FactCanonSort` left the upper Z center-first, with keys
`0x28025` and `0x2023D`; upper Y was already half-first. Delaying lower Z
alone left a 1,647-byte body. The byte-identical traces linked in
`.analysis/stage-cull-dec20/corner-{factors-base-ids,hash-origin}.log`
locate the separate center load before x87 stack mapping. The exact control
still uses center-Z base `0x416` and field key `0x28025`. The other operand
is now a local (`0x102A0`) fed by the promoted reference, so the fix does not
depend on moving that center base. Eye X likewise no longer presents two
based fields to the final sort. Both debugger relinks
reproduce all 1,643 bytes; see `cull-exact-key-summary.log` and
`half-depth-reference-eye-x.log` in the same directory.

The cold `cull-stage-object` build matches all 1,643 bytes and 11 fields.
Both exact consumers, `DrawStageLayer` and `DrawStage`, also pass their
full linked comparisons. The layer's five `FlushRenderBatch` bindings
now name the current producer symbol; their offsets, target address and
caller bytes are unchanged. See `cull-exact-primary.json`,
`cull-exact-layer.json`, and `cull-exact-stage-caller.json`.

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

    scripts/repo-python scripts/replay-exact-units.py --file src/StageCulling.cpp
    scripts/repo-python scripts/compare-linked-function.py --unit cull-stage-object
