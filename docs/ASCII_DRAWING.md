# ASCII formatting and full glyph drawing

Five further owners have complete source, covering2,007 target bytes. Direct
local Ghidra reviews attest the full mapped TH11 text and inspect callers,
references, instructions and adjacent bytes. All origins were reviewed: the
four ASCII owners are authored-game code; the shared ANM UV setter remains
indeterminate. AsciiInf class/string evidence and its already reviewed
callbacks connect the formatting/drawing paths to the same game object.

| Function | Address | Complete target bytes | Source |
| --- | --- | ---: | --- |
| AsciiManagerPrint | 4015A0 | 83 | AsciiFormatting.cpp |
| AsciiManagerPrintSmall | 401600 | 106 | AsciiFormatting.cpp |
| DrawAsciiManager | 401670 | 1,636 | AsciiDrawing.cpp |
| DrawAsciiOverlay | 401CE0 | 101 | AsciiDrawing.cpp |
| SetAnimationSpriteUv | 401E40 | 81 | AnimationSpriteBinding.cpp |

## Current comparison

Bind the current string record by reference for its field reads. In the
space branch, VC9 now duplicates the carried advance and adds X from memory,
matching `+0x241..+0x248`. This removes seven differences without changing
any other byte after field replay. The complete cold candidate is 1,640 of
1,636 bytes with **720 positioned differences** after pairing all 53 native
fields (11 calls and 42 absolute fields). All 13 affected exact units pass;
strict comparison of the drawing owner still rejects its extent. Evidence:
`.analysis/ascii-next/{current-row-reference-cold-fields,current-row-reference-scoped-cold}.log`.

After binding the glyph, read its sprite from the manager's text VM rather
than from the drawing alias. The cold result fixes `+0x4AF..+0x4B0`, the
register and displacement of that load, without moving any field or changing
the 1,640-byte extent. **718 positioned differences** remain. Evidence:
`.analysis/ascii-next/{glyph-manager-sprite-goal10-cold-fields,glyph-manager-sprite-goal10-replayed-delta,glyph-manager-sprite-goal10-scoped}.log`.

Keeping the final draw in the caller changes the code only when the pen
step is committed before that draw; the owner then grows to 1,644 bytes.
Completing the draw before committing the step ties the 1,640-byte control,
as does declaring the pen step outside the row loop. Reading shadow opacity
before the X store changes the shadow schedule but increases the residual
from 718 to 741 with the same extent and 53 fields. None of these forms
recovers the final x87 carry.
Evidence: `.analysis/ascii-next/{nonspace-step-and-main-draw-boundary-fields,shadow-argb-publication-boundary-fields}.log`.

The final draw call already starts at native `+0x5A6`. The nonspace pen
update replaces the two-byte `FLD ST(0)` with a four-byte store and a
four-byte reload of the carried advance, making the executable tail six
bytes longer. The native final return has two bytes of table alignment;
the candidate needs none, so its table starts four bytes late at `+0x658`.
Recover the x87 carry rather than tuning the table padding. This would
restore the table's position, not the three incorrect style destinations
that precede the pen update. Evidence:
`.analysis/ascii-next/{current-row-reference-window,pen-update-and-table-budget-goal87}.log`.

Passing the advance or pen by reference does not recover the memory add.
Publishing X before assigning the next advance instead grows the candidate
to 1,648 bytes, as does moving the X update inside the glyph helper. Keep
the assignment order while changing the glyph tail. Evidence:
`.analysis/ascii-next/{tracked-advance-result-join,nonspace-pen-memory-operand}.log`.

Keep the row's Y scale and the glyph's sprite height live across the X and
width stores, respectively. The VM flag is set between each pair of stores,
and the character cursor is established before publishing Y scale. In the
default style, `scaleX != 1.0f` gives the native branch sense and places the
flag-set path first; this removes another 11 differences without moving the
following code. Reversing the whitespace addends or factors did not improve
those blocks (`whitespace-and-default-style.log`).

The record base still uses EDX where native uses ESI. Compare the glyph cursor
and saved record around the renderer flush next. A read-only C2 relink of the
1,636-byte baseline assigned the row pointer to EDX at priority 320, after the
VM in EBP and the manager in EBX. Replacing the pointer induction with
`strings[row]` shrinks the owner to 1,588 bytes. Keeping a byte-stride pointer
retains EDX and lands at 1,632 bytes; the same-size `record->text` spelling
is identical to the baseline. Keep the current induction while isolating
register interference at the draw calls (`row-induction-and-string-base.log`).
Rebinding the record on the camera flush edge changes the extent. Neither
sharing the renderer and record slot nor varying the published sprite's UV
reads improves the complete body.
See `.analysis/ascii-next/` for `current-row-register-priorities`,
`saved-row-camera-edge.log`, and `inline-uv-publish-inputs.log`.

An inline row helper returning no value emits the current code. Returning
the next row pointer grows the owner to 1,664 or 1,668 bytes. A manager-relative
view of the VM fields retains all 53 roles at the 1,636-byte extent only when
also used for inline UV writes, but loses all four native table destinations.
It does not solve the row register choice.

The prior return-value control aligned later style arms but left 824
positioned differences. Returning the spacing from the earlier sprite-binding
boundary grew the owner to 1,644 bytes. Separate output references for the
advance did not keep the improved glyph tail. See
`.analysis/ascii-next/{pen-update-live-through-glyph,glyph-advance-slot-and-color-base,glyph-color-shadow-owner}.log`.

All 12 affected exact units passed the earlier snapshot change's cold replay
in 11 contexts. Evidence is in `.analysis/ascii-next/{default-and-snapshot-cold-fields,snapshot-affected}.log`.

Changing the glyph helper to update the spacing by reference only in style 2
recovers the 1,636-byte extent, but leaves 1,023 positioned differences after
all 53 fields, and still aligns only one table destination. Separating UV
preparation from drawing grows the body to 1,644 bytes. Reading scales through
the typed row rather than a separate cursor keeps the 1,640-byte extent but
increases the residual from 727 to 735. Ghidra confirms that spaces advance X
in a separate block, not through the final glyph add. Evidence:
`.analysis/ascii-next/{goal-native-glyph-loop.txt,glyph-prepare-and-row-receiver.log}`.

Reading the carried nonspace advance through a volatile reference loads it
first, but stores and reloads it around the pen sum. An inline update taking
the rounded step by reference does get the native memory addend for X, yet
spills an extra copy of the step and grows the body to 1,648 bytes. The
maintained 1,640-byte candidate still compares better. Keep the carried step
live on the x87 stack instead of forcing a second stack read.
Evidence: `.analysis/ascii-next/glyph-advance-reload-goal.log`.

A three-way branch for newline, space and other glyphs ties the maintained
718 positioned differences after replaying all 53 fields. A post-tested
character loop changes the glyph switch's field roles; it is not equivalent
codegen. Returning the spacing from the pen update grows the owner from
1,640 to 1,648 bytes. Passing the row pointer to the glyph helper, by value
or by reference, leaves 726 differences. Returning the cursor from a typed
row-setup helper leaves 766. None brings the switch table back from `+0x658`
to the native `+0x654`. Evidence:
`.analysis/ascii-next/{glyph-case-next-cursor,row-start-published-cursor,glyph-record-pointer-epochs}-goal59-fields.log`.

A spacing object passed by reference places the table at native `+0x654`,
but still matches only one of its four destinations. The final draw moves
two bytes early. The pen sum no longer spills and reloads the advance;
instead it loads X before the advance and uses `FADDP` and `FXCH`, not the
native memory add. A local step snapshot reduces the residual to 1,016,
still worse than the maintained 718. Keep the reference form as a carry
control, not as the new source. Evidence:
`.analysis/ascii-next/{glyph-spacing-object-final-call-goal165,glyph-spacing-reference-pen-goal165.fields}.log`.

## Corrected complete owner

The old DrawAsciiManager inventory stopped at RET8 at401CC1: a1,618-byte
bounding code span with six skipped alignment bytes at4016BA..4016BF. Its
switch at4018D5 indexes a table at401CC4. All four table entries point back
into the body, to4018DC/401953/4019CA/401AB5. The complete owner therefore
includes two alignment bytes401CC2..401CC3 and all sixteen table bytes through
401CD3:1,636 bytes total. The next twelve bytes are CC padding, followed by the
separate401CE0 function. The four apparent external interior references in
the initial review originate inside this owned table; no other external
interior reference was found.

The complete1,618 code bytes were independently decoded with pinned Capstone,
and also reviewed by Ghidra's explicit code-span query. Table values and
adjacent bytes were independently read from the verified PE. The first attempt
to decode code and table together as instructions failed at the data tail;
it is not used as a successful extent proof. Do not crop the owned table or
repeat the old1,618-byte extent in an exact claim.

## Formatted append and a field correction

Both formatters use an unbounded `vsprintf` into a256-byte local buffer and
then call the maintained queue appender. Keep the original GS-cookie codegen;
no truncation or new capacity handling is introduced. The small-font wrapper
subsequently writes1 to the last record's style at+120. Native displacement
`count*130 + 86C` is `strings[count-1].unknown120`, not the+128 draw-channel
field. An initial overlay interpretation was disproved by that displacement.
It marks the existing last record even when an already-full320-record queue
rejects the append; no guard is invented.

## Drawing flow and physical views

The manager's text VM begins at+14. Drawing starts by replacing flag bits280000
and setting140001. It filters records by their+128 channel. Each selected
record supplies position, scale, color, font style+120, camera selector+11C
and shadow flag+124. Position is VM+3DC, scales+3C/+40, dimensions+4C/+50,
selected sprite+3AC, flags+404, and color+374. The latter is diffuse ARGB:
resetting it toFFFFFFFF means white. The default glyph advance reads drawMode184A4 as a signed integer, matching
the native FILD; the lifecycle view's unsigned storage label must not trigger
an unsigned-to-float correction. The drawing source explicitly reads its
signed value. The historical `AnimationVmView` name
`spriteIndex` for374 is misleading; the signed16 sprite marker is at39C.
The drawing source uses a separate accurately named partial view.

The runtime camera view uses alternate camera+204, normal camera+31C, current
pointer+54C and camera mode+550, rooted at the existing4C3280 runtime object.
Changing the record camera flushes the current renderer, applies the chosen
perspective camera and its viewport, then records normal/alternate state.
When the last logical camera selector is nonzero, the function flushes and
restores normal camera state. Empty/no-selected-record cases also follow this
restoration path. The overlay function deliberately flushes, draws channel1,
flushes again, and restores normal state again before returning1.

Both draw functions return1, not a glyph count. The renderer calls are not
ordinary external stack-ABI calls: target BuildAnimationVmQuad (44FE30) uses
the private LTCG assignment ESI=VM, EBX/EDI=third/fourth vertex, with the
first two vertex pointers on the stack; DrawAnimationVm (44F880) uses
ECX=renderer, EAX=VM, with flag1 on the stack. A controlled VC9 /GL
build that exposed only AnimationVmDraw.cpp still selected a different
private assignment (EAX=renderer, EDI=VM). Exposing the actual
AnimationVmRendererOwner.cpp owner graph and calling the member method
directly reproduced both target call-site assignments. The 632-byte
BuildAnimationVmQuad owner is already exact; the 1112-byte draw method
remains a non-exact support body, not an exactness claim.

## Fonts, whitespace and shadows

| Style | Initial advance | Line height | Sprite selection |
| --- | --- | --- | --- |
| 0 | manager drawMode times scale X | 14 | byte minus32 |
| 1 | 7 times scale X | 9 | byte plus66 |
| 2 | 7 times scale X | 10 | byte plus179, with substitutions below |
| 3 | 12 times scale X | 16 | byte plus195, with substitutions below |

Style2 substitutes `/ + - * % $` with237/238/239/240/241/260. A period uses242
and changes the current advance to4 times scale X; following spaces retain
that advance until another non-whitespace glyph resets it. Style3 maps
slash/period/lowercase-s to253/254/255. Newline advances Y by scale Y times
line height and resets X to the record's original X. Space advances X without
binding/drawing a sprite. Unrecognized styles preserve the previous sprite;
no fallback glyph or bounds behavior is added.

After binding, dimensions come from the selected sprite. Optional shadows use
black with half the record alpha, draw at X/Y+2, and then restore position by
subtracting2. The normal glyph uses the complete record color and advances X.
The UV setter updates only the sprite pointer and all four UV corners. It
does not change dimensions, matrices or the signed16 marker.

## Private reproduction evidence

Current exact contexts are declared in `config/match-units.toml`.

`probes/ascii-drawing-context.cpp` supplies independent manager/mode, sprite,
format/variadic, renderer and camera inputs. Real appender, UV setter, flush
and camera sources remain support code. The image is a diagnostic link
context, not a runnable game. Profiles stay VC9 RTM
`/TP /O2 /Ob1 /Gy /MT /Isrc /EHsc /GL`. Complete source and diagnostic byte
similarity grant no exact credit; only complete primary-TU cold proofs count.

## Exact formatting, overlay and UV owners

Four complete public primary-TU contributions cold-replay with zero byte
differences: Print83, PrintSmall106, Overlay101 and SetUv81, adding371 bytes.
The formatters each replay four reviewed fields: cookie4A2088,
vsprintf45FDD2, appender4014E0 and cookie check45FC2C. Overlay replays eleven
reviewed renderer/call/runtime-field bindings, including runtime+31C/+54C/
+8/+550. The UV setter has no relocation/control-transfer fields. Complete
extents, source/tool/artifact receipts and PE/MAP/PDB ownership all agree.

The canonical families are `AsciiFormatting`, `AsciiDrawing` and
`AnimationSpriteBinding`. Initial seven-unit cold proof also refreshes the
three directly affected lifecycle units; the final four-unit cold proof uses
the signed drawMode conversion. No full-cohort replay was run.

## Earlier allocator controls

The original uses ESI for the record cursor and temporarily reuses it for the
private `FlushRenderBatch` argument. Keep the real renderer owner in the link;
a graph that exposes only the renderer declaration can choose a different
private call convention. Declaring a variable `register`, reordering its
declaration, or adding an equivalent pointer alias does not recover ESI.

The historical `7155fcd` control got ESI by keeping an independent scale-view
pointer in EDX, but that pointer then stayed live through the glyph loop,
unlike the target. An explicit parallel scale cursor in the current source
grows the frame and also regresses the full comparison. A separate
`row` counter and one advance per record are the tracked traversal.

The older C2 traces, rejected source forms and their evidence paths are kept in
[the experiment history at `1698e5bc`](https://github.com/N0zoM1z0/th11/blob/1698e5bc6994acc2486752b2a3c0013715977c74/docs/ASCII_DRAWING.md#vc9-c2-register-allocation-trace).
Use those measurements as historical controls, not current source status.
