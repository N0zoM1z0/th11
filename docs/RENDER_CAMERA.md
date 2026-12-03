# Camera setup and batch submission

Direct Ghidra12.1.3 review covers the complete bodies below in the attested
original Japanese TH11 v1.00a. All have complete cold exact proofs.
All are contiguous, have reviewed entry/return paths, no embedded tables or
external interior references, and adjacent CC padding.

| Function | Complete target extent | Bytes | State |
| --- | --- | ---: | --- |
| `ApplyCamera` | 0x0042A810..0x0042A967 | 344 | Exact |
| `ApplyPerspectiveCamera` | 0x0042A970..0x0042AAD8 | 361 | Exact |
| `FlushRenderBatch` | 0x0044FD10..0x0044FD9E | 143 | Exact |
| `InitializeRuntimeCameras` | 0x0042AAE0..0x0042AE06 | 807 | Exact |
| `SetRuntimeCameraDefaults` | 0x0042AE10..0x0042B0D0 | 705 | Exact |

Camera setup has four caller functions, including three frame paths and
camera selection at0x00405E80. The complete 62-byte camera selector now has
maintained source in `src/RuntimeCameraSelection.cpp` (2026-11-17),
recovering the native 0x118 stride, active camera pointer, ApplyCamera,
device viewport operation, and published index. It is source-present and
non-exact; native private ESI/EBX allocation remains open. That selector computes a camera address using
stride0x118, publishes it at runtime+0x54C and passes it in EDI. The batch
submitter has25 caller functions across ASCII, animation and frame rendering;
its receiver arrives in ESI. Ordinary stdcall source naturally generates
these private conventions under VC9 /GL. No register ABI declaration is used.
The shared game data layout and custom batching/camera orchestration support
authored-game origin independently of codegen equality.

## Camera setup

The routine flushes a non-null current renderer before changing transforms.
It converts unsigned viewport dimensions to float, derives half-width and
half-height, and computes width/height aspect. The eye is at the viewport
center with depth half-height divided by the angle helper's result for
0.15707963705062866f. The look-at point is the center at depth zero; up is
(0,-1,0). It calls the observed D3DXMatrixLookAtLH thunk, then the perspective
thunk with field of view0.3141592741012573f, near1 and far10000. Finally it
sets D3D view/projection transforms and, after reloading the renderer cell,
copies the camera's two offset floats into that renderer.

`CameraView` retains unknown storage before view+0x4C, projection+0x8C,
viewport+0xCC and offsets+0xE8/+0xEC. This partial view is not a complete
camera class; the selector's0x118 stride exceeds it. The float-return helper
at0x0042B6D0 takes its float on the stack and returns with RET4; its31-byte
wrapper was reviewed. The helper's implementation has no new source credit.
D3DX calls resolve through the observed0x0045F9D4/0x0045F9DA import thunks.

Keeping viewport conversions directly in the center/aspect expressions
allows VC9 to retain/reuse their x87 values and compute aspect before the
angle-helper call. Separate long-lived width/height locals delayed the
division and produced342 bytes with a0x3C frame. The final natural source
reproduces the target's0x38 frame and full344-byte control flow. No padding,
volatility, forced register declaration or executable bytes were introduced.

## Perspective camera

The361-byte routine flushes pending batches, constructs its eye and target
relative to the camera position, and uses the stored up vector for LookAtLH.
It sets a perspective projection with stored field of view, unsigned viewport
aspect, near30 and far1800, then publishes both D3D transforms. It computes
and normalizes the target-direction/up cross product into camera+0x30 and
propagates both renderer offsets. Ten native call sites include the exact
`BeginRuntimeDrawing` call at 0x4291E6, in addition to the six callers listed by
Ghidra's default function inventory.

The eye offset is+0x3C; target direction is+0x0C. The target is evaluated
before the eye but passed as LookAtLH's second vector. Matching complete
native argument/temporary stores resolved the initially reversed hypothesis.
`PerspectiveCameraView` separately describes these formerly opaque fields
without changing the already-proven screen-camera header.

The complete 361-byte owner is now exact. Its output-vector helper computes
all three components in a temporary before copying them to the camera. VC9
otherwise commutes one multiplication in the final component: it loads target
X before up Y, where native loads up Y and multiplies by target X. A local
const volatile reference to that target X preserves the native reload and
closes all four differing operand bytes. An equivalent read-only up-Y view
also matches; the maintained source uses only the X reference. Scalar and
value-return helpers previously changed the extent or other scheduling.

The pinned `/O2 /Ob1 /EHsc /GL` family retains the real runtime-render-target
caller, with this camera function in its primary TU. Every one of its 113
instructions and all 12 fields agree. The complete direct Ghidra review,
independent PE decode and native-field list are respectively
`.analysis/perspective-camera-complete-review-20261201.txt`,
`.analysis/perspective-camera-independent-extents-20261201.txt` and
`.analysis/perspective-camera-target-fields-20261201.txt`.
The private baseline and three local-read variants are retained in
`.analysis/perspective-camera-operand-trials-20261201.{py,log}` and per-case
full-replay JSON files. Only the baseline has four differences; all three
local-read forms match the complete owner. These compiler observations do not
identify the original source qualifiers or TU partition.

The canonical unit is `apply-perspective-camera`. Strict proof is
`.analysis/apply-perspective-camera-strict-20261201.json`; the affected cold log
is `.analysis/perspective-camera-canonical-cold-20261201.log`: all 10 selected
exact units passed five cold contexts in 51 seconds.

## Batch submission

A zero quad count returns immediately. Otherwise the function sets stage0
ALPHAARG2 and COLORARG2 to DIFFUSE, selects FVF0x144, and calls DrawPrimitiveUP
with TRIANGLELIST, twice the current quad count, the batch-start pointer and
28-byte stride. It then increments the draw-call counter, moves batch start
to the next-vertex pointer and clears the quad count. D3D return values are
ignored as observed.

`RenderBatchView` describes only observed positions: draw-call count+0xAC,
camera offsets+0xB0/+0xB4, quad count+0x435620, vertex storage+0x435624,
next-vertex pointer+0x7B5624 and batch start+0x7B5628. The frame dispatcher
resets both pointers to the vertex-storage start. The vertex format is four
position floats, diffuse color and two UV floats. Unknown preceding storage
and the complete renderer owner remain open; this view is never instantiated
by the non-runnable proof family.

## Independent bindings and strict proof

The canonical manifest declares 15 fields for camera setup, 12 for the
perspective camera and four for batch submission. Global bindings are the renderer-pointer cell at
0x004C3268 and MainRuntime root0x004C3280 plus device offset8. The independently
read literal cells are2^32 as float at0x00497F98,0.5 as double at0x00497E60,
the helper angle at0x00497FAC, negative-one float at0x00497F20, far plane at
0x00497FA8 and field of view at0x00497FA4. Function bindings cover the batch
submitter, angle helper and the two D3DX thunks.

The initial camera/batch cold VC9 RTM families use `/TP /O2 /Ob1 /Gy /MT /Isrc /GL`,
each placing the accepted function in its primary source TU. The caller
context retains independent camera/batch inputs and both paths. Full
receipt-bound PE/MAP/PDB ownership, exhaustive binding replay and byte equality
are required separately for each function. A support-TU diagnostic alone has
no exact acceptance authority.

```bash
scripts/repo-python scripts/replay-exact-units.py \
  --unit apply-camera --unit flush-render-batch
```

The initial camera/batch checkpoint changed no shared exact inputs. The later
perspective-camera source change selects nine existing exact consumers in four
contexts, plus the new primary camera context. Its affected cold replay uses
`--file src/PerspectiveCamera.cpp`. Existing MainRuntime and D3D headers remain
intact.
Full frame dispatch, presentation/recovery, native renderer ownership and
complete-game runtime validation remain open.

Canonical families are `build/match-linked/Camera` and
`build/match-linked/RenderBatch`; the perspective owner uses
`build/match-linked/PerspectiveCamera`.

## Standalone vector cross product

`CrossCameraVectors` (`42B680`, 75 bytes) computes a cross product into a
three-float temporary before writing the output, so either input may alias
it. The native entry takes output in EAX, left in EDX, and right in ECX.
Using the right operand first in the two Z multiplications preserves native
x87 operand order. The only return and the full body match with no address
fields. No incoming reference is known. Cold comparison:
`.analysis/runtime-late-helpers-strict-cold-20261204.log`.

## Complete runtime camera startup

InitializeRuntimeCameras at 0x42AAE0..0x42AE06 is complete linked exact:
807 bytes, 173 instructions and 69 address fields under pinned VC9 RTM
`/O2 /Ob1 /GL`. Its sole caller is the resource initializer at 0x429560.
Direct Ghidra and independent PE review cover both viewport branches, both
returns, all global/constant operands and following padding; there are no
foreign interior entries or owned tables.

The routine configures cameras at MainRuntime+0x204/+0x31C/+0x434, using the
already observed 0x118 stride. It initializes camera one first, then zero,
then two. All three get target offset and eye offset zero, up (0,1,0), field
of view 0.5235987901687622f and viewport depth [0,1]. Camera one starts at
(0,0,0), uses 640x480 and mode one. Cameras zero and two start at (0,0,1000)
and use mode zero. With runtime flag0x4000, camera zero gets (32,16,384,448)
and camera two gets (13,0,422,480); otherwise their viewports are (0,0,640,480)
and (0,0,512,512). Matrices, the right-vector scratch and other unknown fields
retain their previous contents.

Natural three-float value constructors preserve the native temporary copies
and three local float slots. Put eye-offset assignment after the camera's
viewport depth and mode fields. Placing it before field of view instead gives
808 bytes and different x87 scheduling. Separate X/Y and width/height stores
preserve native ordering; chained assignment reverses equal-valued stores.
Camera two's Y assignment belongs in both complete viewport branches. VC9
merges that common store into the native position after the flag test; an
assignment outside the branches remains earlier. The complete final owner
agrees after replay of every field. The physical view and local value type
make no claim about original class names or TU partition.

Evidence: `.analysis/runtime-resource-helpers-next-20261202.txt`,
`.analysis/runtime-resource-helpers-decompile-next-20261202.c`,
`.analysis/runtime-camera-startup-order-trials-20261202.log`,
`.analysis/runtime-camera-startup-complete-viewports-20261202-full-replay-20261201.json`,
`.analysis/runtime-camera-startup-primary-cold-20261202.log` and
`.analysis/runtime-camera-startup-primary-strict-20261202.json`.
The new isolated owner changes no existing exact compilation inputs.

## Standalone full-screen camera defaults

`SetRuntimeCameraDefaults` (`42AE10`) initializes the same three cameras as
startup, but always uses a 640×480 viewport at (0,0). Camera one has depth
position zero and mode one; cameras zero and two have depth position 1000
and mode zero. All three receive the same field of view, up direction and
zero eye/target offsets seen at startup. This routine does not read the
configuration flags or touch the matrices. No caller is known.

Using the existing three-float value constructor with eye-offset assignment
after viewport and mode reproduces the 158-instruction body. In the first
trial, moving viewport coordinate/size stores after eye offset for cameras
zero and two produced 706 bytes and reordered the second half. Strict cold
replay passes all 705 bytes and 62 fields (20 per camera and two constants).
See `.analysis/pause-owner-42ae10-span-20261204.txt`,
`.analysis/runtime-camera-defaults-order-20261204.log`, and
`.analysis/runtime-camera-defaults-strict-cold-20261204.log`.
