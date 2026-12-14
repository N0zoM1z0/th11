# Stage drawing

`src/StageDrawing.cpp` supplies the complete main stage draw and overlay
callbacks. Only the original Japanese v1.00a target is evidence. Direct local
Ghidra queries attest the entire mapped text section. The decompiler's overlay
fastcall hypothesis is wrong: both functions consume one stack argument and
return with `RET4`; incoming ECX/EDX are not parameters.

| Entry | Reviewed owner | Source contribution | State |
| --- | ---: | ---: | --- |
| DrawStage,0x00403130 | 1,128 bytes through0x00403597 | 1,128 bytes | Exact, 80 fields |
| DrawStageOverlay,0x004035A0 | 854 bytes through0x004038F5 | 854 bytes | Non-exact, 25 strict residuals |

Both owners are contiguous, include their internal alignment, have no embedded
tables and have no external interior references. They are separated from the
preceding/following entries by CC padding. Their only reviewed entry references
are the lifecycle callback adapters. Origin is authored game logic; original
TU partition remains unknown. The main draw now has a canonical exact proof. The overlay remains a
frontier; displaced instructions make its masked count unsuitable as a
progress percentage.

## Adjacent exact 26-byte renderer tint reset (2026-11-16)

A previously uninventoried `0x405E60..0x405E79` helper resets the same
renderer tail already represented by `StageRenderTintView`: `enabled` at
`+0x7BD890` becomes zero and `tint` at `+0x7BD88C` becomes `0x80808080`.
The complete function reads `g_RenderBatch` (`0x004C3268`), performs both
DWORD stores, then returns; `CC` bytes follow its end. No original source
name or independent caller is asserted.

`src/StageRenderTintReset.cpp` reuses the existing typed renderer view. Pinned
VC9 `/O2` normal-COFF emits **exactly 26 bytes** without ASM or padding.
The single native DIR32 field at `+1` is reviewed and replayed by the scoped
unit `reset-stage-render-tint`; strict cold replay reports zero differences.

## Fields and behavior

Stage+2324 is an unsigned draw counter, incremented only when nonzero and the
main layer path runs. Stage+2328 is a packed tint, with alpha at+232B. Stage+232C
selects the accent tint. The vector+2FE4 is cleared before main layer drawing.
These replace unknown storage without changing any offsets or the0x3158-byte
class size. Camera+FC/+100 contain fog-start/end float bits; camera+114 contains
fog color. All stage camera0x118 bytes are copied into runtime+434, including
unknown storage. Before copying, stage camera offsets are replaced with the
current runtime offsets. Fog state cache lives at runtime+990; active camera
and index live at+54C/+550.

Both functions return1 immediately for flags2FF0 mask0x08. Otherwise, camera and
initial device setup run unless mask0x04 is set and the signed timer current is at
least60. Stage setup flushes, copies the camera, applies perspective, sets the
viewport and publishes camera index2. Each render-state update has its own
preceding flush, even when the requested state already holds. Fog-enable uses
the separately observed cache comparison. HRESULTs are ignored.

The main callback enables Z writes, selects LESSEQUAL and sets fog parameters.
It clears target and Z within the runtime viewport rectangle. Clear color is
zero when mask0x04 is set and signed stage age+300C is below34; otherwise it uses
camera fog color. Unsigned viewport additions retain wraparound. With mask0x04 set,
timer values below30 create a transition `(3,30,0,0,10)`, set mask0x01 and reset the
timer to1 on every invocation. Values at least30 zero tint alpha and clear mask0x01.
Do not turn this into a one-time transition.

If tint alpha is nonzero, the main callback publishes tint and enables it in
the renderer tail+7BD88C/+7BD890. With mask0x01 set, a nonzero first embedded
VM+3AC enables the background VM pass: select runtime camera2, disable fog,
flush, disable Z writes, visit all eight VMs and draw each nonzero+3AC entry,
restore Z writes and reapply stage perspective. If the first VM is inactive,
the whole embedded pass is skipped even if later VMs are active. Fog is enabled
for explicit layers0..7; the unsigned draw counter then increments if nonzero.

The overlay sets fog off, disables Z writes, draws animation group25 with
ALWAYS and group26 with LESSEQUAL, then reapplies LESSEQUAL and fog parameters.
Mask0x04 with timer at least30 zeros tint alpha without clearing mask0x01 here.
Mask0x01 enables fog and explicit layers8..11. Both functions restore renderer
tint to disabled/80808080, or enabled/FF404040 when accent is nonzero.

Only the overlay decrements a positive timer, through the reviewed add-timer
boundary with amount-1. When its reloaded signed current becomes nonpositive,
it first writes alpha FF, conditionally sets mask0x08 when mask0x02 was set, clears masks0x02
and0x04, and finally overwrites the entire tint with00FFFFFF. Preserve the final
zero alpha and the write order. The overlay retains its captured renderer
pointer across timer adjustment for the following flush. The main callback
similarly preserves or reloads its renderer at the observed call boundaries.
Both tails disable Z writes and select ALWAYS; overlay finally disables cached
fog.

Fog-start/end are copied by reference into DWORD arguments. Passing a float
by value allowed VC9 to emit an x87 load/store that quieted a signaling NaN;
the original transfers these bits with integer loads. The by-reference memcpy
retains the original bits without aliasing violations or instruction tricks.

## Reproduction and limits

The canonical configuration cold-builds the maintained public
primary TU with pinned VC9, `/O2 /Ob1 /Gy /MT /EHsc /GL`, and the two-stage
caller `probes/stage-drawing-context.cpp`. Existing render-batch, perspective
camera and runtime-fog source supply their real compiled call contracts.
Remaining functions are unresolved diagnostic data anchors; the executable
is not runnable as a product.

`StageDrawing.hpp` declares the reviewed external boundaries at405E80,
406100,4489E0,459210,455660,451EF0 and404190. They are not source coverage.
Some timer, animation-group and stage-layer boundaries remain external. Update
402AA0 and object traversal4040F0 have complete non-exact source; see
[STAGE_UPDATE.md](STAGE_UPDATE.md). Prioritize their complete codegen gaps.

## Recovered stage-layer renderer and culler (2026-11-17)

Both formerly source-less native owners are now maintained: a **1,643-byte**
twelve-point D3DX screen-space object culler at 403950 and its **727-byte**
layer renderer at 404190. The renderer implements the complete
signed-stride primitive stream, VM position/scale bindings, conditional
fog/Z render-state changes, and stage draw counters. These are natural
C++ source coverage, not linked-byte exactness. See
[STAGE_CULLING.md](STAGE_CULLING.md) for the new object/record layouts,
native calling graph, numerical behavior and remaining codegen work.

## Exact main stage draw (2026-12-14)

The complete 1,128-byte DrawStage now calls the maintained screen-effect
creator, ImmediateVmView::DrawByMode, camera and renderer functions, layer
drawer and stage timer setter. The overlay similarly calls the real renderer
layer dispatcher and timer offset. Independent inputs in the diagnostic
probe preserve the native screen-effect, camera and timer call contracts.
Reading the tint alpha byte, capturing its DWORD before publishing renderer
state, and clearing the three integer draw counters in each conditional
branch recover the original test/store scheduling. The embedded-VM path
recaptures the renderer after the viewport call, before setting camera index
2; its fog transition uses that captured renderer. The final VC9 RTM /GL
owner passes strict replay of all 80 linked fields and all 1,128 bytes.
Canonical unit `draw-stage-backlog`; evidence: `.analysis/gpt-web-20261214y/`
`draw-strict.json` and `draw-final-cold.log`.

The real-callee overlay context improves from 914 to 882 bytes (native
854), with 574 masked residuals versus 616. The new residual positions are
explicitly recorded, and the overlay has no exact credit. Five existing exact consumers of the shared source pass scoped cold replay:
ASCII overlay, color scaling, VM quad construction, HUD front draw and
DrawWorld. The last initially rejected the stale stdcall FlushRenderBatch
symbol at +0x3D. The actual cdecl-decorated producer at the same native
0x44FD10 now passes the full 1,036-byte owner. The two 215-support-source
consumers (joystick display and scene clearing) remain pending. Evidence:
`.analysis/gpt-web-20261214y/draw-consumers-cold.log`,
`world-draw-strict.json` and `world-draw-cold.log`.

### Overlay caller visibility (2026-12-14)

The overlay needs the same stage caller's LTCG visibility rather than the
normal-COFF caller used by the exact main draw. Its separate diagnostic
context now emits all 854 bytes without the extra aligned frame and replays
all 69 independently checked fields, leaving 25 bytes in the entry/exit
register save sequence. Three newly differing offsets (0, 1, 352) are
explicitly recorded. Neither the standalone TU nor changing the outer
conditional or local zero spelling improved that prologue. The canonical
DrawStage context is unchanged. Evidence: `.analysis/gpt-web-20261214z/`
`overlay-gl-selected.log` and `overlay-strict.json`.

Five retained render controls now have independent cold exact owners: tint
activation (405EC0, 22 bytes), pair scale (401EE0, 24 bytes), Y/X scale
(405D00/405D20, 17 bytes each) and Z rotation (40BA60, 17 bytes). The latter
four use the existing VM scale/rotation fields and dirty bits. All five
pass the focused cold proof in `.analysis/gpt-web-20261214aa/render-cold.log`.
Original nominal ownership is open.
