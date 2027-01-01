# Numeric popup manager

The singleton at 0x4A8EC0 manages numeric gameplay popups. Its existing
`ReplayFileBrowser*` source names are legacy view labels; the earlier replay
browser interpretation is withdrawn. Link order associates this owner with
`.\src\game\smollscore.cpp:59 SmollScoreInf` at 0x495908. That association is
an inference; no original C++ symbol table is available.

The 0x78C-byte object holds its animation document at +10, ring cursor at +14,
an embedded 0x434-byte VM from +18, and thirteen 0x40-byte popup records from
+44C. Startup's thirteen flag clears from +478 address those records' timer
flags. The legacy allocation at +418 is the embedded VM's vertex pointer at
VM+400. This layout explains the existing lifetime source without replay-file
storage.

| Address | Complete bytes | Observed operation |
| --- | ---: | --- |
| 0x437D00 | 58 | Standalone storage constructor; six following INT3 bytes |
| 0x437D40 | 7 | Implicit slot timer constructor; nine following INT3 bytes |
| 0x438020 | 162 | Update thirteen popup slots; fourteen following INT3 bytes |
| 0x4380D0 | 845 | Draw numeric glyphs; three following INT3 bytes |
| 0x438420 | 7 | ECX-to-EAX update adapter, tail jump |
| 0x438430 | 7 | Push ECX and call the stack-owner draw, RET |
| 0x438440 | 225 | Publish numeric popup; includes negative-value tail after RET |

Publication wraps cursor values >=10 to zero and selects slot +44C+cursor*40.
It stores decimal digits least-significant first, with one zero digit for zero
and glyph ten for any negative value. It sets active +38 and digit count +39,
copies color +18, resets the timer +1C with `SetFrame(-1)`, copies position +C,
and advances the cursor. All nine observed calls come from gameplay code,
including eight pickup paths in the item updater.

Update scans all thirteen slots. Active slots move upward by
`g_AnimationTimeScale * 0.5`, advance their own timer through the usual
0.99/1.01 scale window, and become inactive strictly after frame 60. Draw uses
spacing `8.0 / timer.fraction` before frame 8 and 8.0 afterward. Its distance
alpha is 48 within squared distance 4096, 208 above 16384, and a signed integer
interpolation in between. Digits use sprite base C4, then CF from frame 52 and
D9 from frame 56; glyph ten keeps C4. It emits digits most-significant first,
sets their UVs and width, builds the real VM quad and draws it. Fog disable
uses the existing cached state and D3D9 render-state path.

Direct Ghidra span/reference review is
`.analysis/smollscore-runtime-span-review-20261201.txt`; complete decompilation
hypotheses for publication/draw are
`.analysis/smollscore-runtime-decompile-20261201.c`. Independent per-owner
review is `.analysis/smollscore-runtime-extents-20261201.txt`. Combined-span
outside references all target the listed entries. Raw apparent interior
pointers in other code are ModRM/offset byte windows; the data window at
0x49839D crosses floats 265.0/2.0. They are not foreign entries.

The update and both adapters now have complete exact linked proofs in
`src/SmollScoreRuntime.cpp`, with five/one/one reviewed fields. The family
links the real registration producer, VM reset, sprite binding, render batch
and renderer owner. The physical runtime view preserves the legacy global
pointer and callback types without changing existing lifetime sources.

The update needs an ascending thirteen-iteration loop: VC9 naturally emits
the target's descending register counter. Explicit descending loops instead
add a separate TEST or change the return sequence. In the scaled timer path,
assign `time.fraction` before converting that field to integer. A temporary
`advanced` value emits the same length but reverses the x87 load/add operands.
The lower scale bound is the double conversion of `0.99f`, not the double
literal `0.99`.

Publication is now exact across all 225 bytes and both fields; see the
loop-layout finding below. The complete draw remains a frontier. Its
current 838-byte cold candidate has 572 positioned differences against all
845 native bytes. It retains all 22 field roles and aligns 13 of them. The
standalone renderer graph restores the compact frame and leaves player,
alpha and digit-loop register decisions open. See the renderer finding below.

Exact registration is recorded in
`.analysis/smoll-score-runtime-registration-20261201.log`; affected cold replay
is `.analysis/smoll-score-runtime-cold-20261201.log`: all three units in one
context pass in eight seconds. Complete frontier field
replays use `.analysis/draw-small-score-popups-full-replay-20261201.json` and
`.analysis/show-small-score-popup-full-replay-20261201.json`. Existing lifetime
bodies and their exact singleton delete remain under the legacy names in
[REPLAY_FILE_BROWSER](REPLAY_FILE_BROWSER.md).

## Owning lifetime and EH cleanup

The original destructor's state-zero unwind action is 0x48A2D0. It retrieves
the owner, adds 0x18 and tail-calls the independently exact VM destructor at
0x402170. Handler 0x48A2DB uses FuncInfo 0x49F868 and unwind map 0x49F860;
there is one cleanup state. Direct evidence is
`.analysis/smoll-score-eh-unwind-review-20261201.txt` and
`.analysis/smoll-score-eh-metadata-20261201.txt`.

The owning member destructor now reproduces the complete 273-byte public
primary-TU contribution in `ReplayFileBrowserLifetime.cpp`. All 23 fields
replay with zero differences; the EH field authenticates the owner-named
compiler handler, without claiming its separate code. `free` releases storage
without throwing C++ exceptions. Making that contract explicit removes the
extra eight-byte write of -1 seen under `/EHs`, while preserving cleanup for
the chain calls. The `/EHsc` private model had dropped the frame entirely.

The former free-function facade could not inline the EH-bearing destructor,
even with `__forceinline`; it remained a seven-byte adapter. Maintained native
callers now invoke `NumericPopupStorage`'s destructor directly. The existing
28-byte singleton deletion stays exact in the real linked lifetime family,
with three fields; the old normal-COFF artifacts remain historical evidence.

The factory now constructs `NumericPopupStorage` in `SmollScoreStorage.cpp`,
with its constructor defined inline in `SmollScoreStorage.hpp`. It retains the
standalone constructor contribution and avoids the manual placement guard.
The factory is now exact across all 117 bytes and seven fields. Source
captures the document before VM reset, making it live in EDI across that call
and recovering the initialization receiver in EAX. The complete 230-byte
initializer is also exact after sprite binding becomes a file-owned member.
The context keeps an independent sprite-index caller so LTCG retains the
real index parameter.

Exact registration is
`.analysis/numeric-popup-member-destructor-registration-20261201.log`;
the direct deletion proof is `.analysis/numeric-popup-delete-member-strict-20261201.json`.
Related caller replay is
`.analysis/numeric-popup-member-lifetime-affected-cold-20261201.log`: twelve
of thirteen units pass there. The remaining debug-session owner initially
loses one PUSH because its popup callee drops EH and switches to EBX. Keeping
that primary TU under `/EHs` with the same allocator contract restores the
full 462-byte caller and all 47 fields; every support profile stays fixed.
Both it and the related filename helper pass the final two-context repair in
`.analysis/numeric-popup-session-consumer-repair-cold-20261201.log` (18 seconds).

A separate digit-formatting helper returning the count emits 212/225 bytes
and changes the count/owner/position registers. Passing the count by reference
restores the 221-byte frontier but keeps the same negative-block placement.
Both failed trials are in `.analysis/SmollScoreRuntime-format-*-20261201.cpp`.
The local sprite-alias helper also remains nonexact at 837/845 bytes; its
private diagnostic is `.analysis/smoll-score-sprite-alias-diagnostic-20261201.txt`.

## Standalone constructors are exact

`SmollScoreStorage.cpp` adds the previously unlisted constructor at
0x437D00. VC9 `/Ob1 /EHsc /GL` emits the complete 58-byte public primary-TU
contribution of the inline constructor. Real VM construction and the thirteen
slot constructors precede the whole-object clear, flag-2 update and singleton
publication. All three fields bind the VM constructor at 0x402270, `memset` at 0x46A720 and singleton at 0x4A8EC0.

The same compilation emits the implicit `NumericPopupSlotView` constructor
as a complete seven-byte primary-TU owner matching 0x437D40. It returns the
slot pointer and clears bit zero of its timer flags at +2C. No new slot body
or shared-header edit is needed. The original slot class identity remains
unknown; its origin classification is kept indeterminate.

Both native owners have no observed incoming or foreign interior references,
no tables and separate INT3 padding. Direct Ghidra and PE extent evidence is
`.analysis/smoll-score-constructor-gap-review-20261201.txt` and
`.analysis/smoll-score-constructor-gap-extents-20261201.txt`. Exact registration
and initial cold replay are `.analysis/smoll-score-storage-registration-20261201.log`
and `.analysis/smoll-score-storage-cold-20261201.log`. After moving the
constructor inline, both units pass again in the affected lifetime replay
referenced above.

Compiling the real chain-removal support with `/EHs` while keeping the private
owner under `/EHsc` still emits a 209-byte destructor without EH. That support
profile alone does not explain the 273-byte target. The private diagnostic is
`.analysis/smoll-score-lifetime-callee-ehs-diagnostic-20261201.txt`.

The scene-cleanup frontier remains 1201/1203 bytes with all 120 candidate
fields replayed and 975 differing positions. Its full diagnostic is
`.analysis/destroy-runtime-game-scene-full-replay-20261201.json`.

## Pre-reset document capture closes the factory

Native initialization captures the document at 0x437E13, before VM reset at
0x437E16. Moving the source snapshot before reset preserves that pointer in
EDI across the call. The initializer now naturally receives its owner in EAX;
the factory no longer saves EDI around that call and reproduces the entire
117-byte primary owner with all seven fields. Registration is
`.analysis/numeric-popup-factory-registration-20261201.log`; affected cold
replay passes all eight units in five contexts (415 seconds), recorded in
`.analysis/numeric-popup-pre-reset-affected-cold-20261201.log`.

The snapshot alone reached 230 bytes but swapped two operand bytes in the
final VM/file moves, at offsets 209/211. Direct VM member syntax and binding
`/Ob1` did not close that gap; the private diagnostic is
`.analysis/numeric-popup-pre-reset-complete-diagnostic-20261201.json`.

## File-owned sprite binding closes initialization

Moving the existing binding implementation onto `SpriteBindingFileView`
reproduces both its complete 389-byte body at 0x44AB40 and the initializer's
complete 230-byte body at 0x437D50. The native final moves are now emitted in
order: sprite ECX, VM EAX, file EDX. All nine initializer fields and the
binder's 1/256 coefficient field replay exactly. The earlier VM-owned body
also matched by itself; the caller distinguishes these source interfaces.

The file view already existed in `AnimationSpriteBinding.cpp`; its layout
and standard `__fastcall` convention are unchanged. The VM-member and
stdcall interfaces now forward to the file member. No shared header changed.
A private file-derived-class trial first established the same paired result;
using the existing view preserves the smaller source change.

Strict evidence is
`.analysis/numeric-popup-file-binding-body-strict-20261201.json` and
`.analysis/numeric-popup-initialization-registration-20261201.log`. Related
cold replay passes all 64 units in 39 contexts (1,938 seconds), recorded in
`.analysis/numeric-popup-file-binding-affected-cold-20261201.log`.

Reproduce the affected scope with
`scripts/repo-python scripts/replay-exact-units.py --file src/AnimationSpriteBinding.cpp --keep-going`.

Earlier sharing of the negative/zero digit-count assignment in source retained the
221/225-byte publication frontier and the same misplaced negative block.
The complete two-field private diagnostic is
`.analysis/smoll-score-shared-digit-count-full-replay-20261201.json`.

## Decimal-loop structure closes publication

An outer `do` loop checks negative input before the inner decimal loop and
breaks after storing glyph ten. The inner loop consumes positive input; the
outer condition retains the remaining-value test. Zero digits are handled
afterward. Under unchanged VC9 `/O2 /Ob1 /EHsc /GL`, this emits the native
negative test before the zero guard, the positive loop's original backedge
and the five-byte negative-glyph tail after RET. All 225 bytes match.

Checking the sign inside a single `while (value)` moves the negative tail
correctly but repeats the sign check on each digit, leaving eight differing
bytes. Nesting the decimal loop inside that while removes the repeated check
but tests zero before negative, leaving seven. A fixed one-iteration outer
loop returns to the old 221-byte layout. Both tested live-condition `do`
forms match the complete owner; the maintained form keeps the simpler inner
while. Recipes are `.analysis/popup-sign-{layout,loop,live-do}-trials-20261201.*`.

The fields are singleton `g_ReplayFileBrowser` at offset 10, bound to
0x4A8EC0, and timer scale `g_AnimationTimeScale` at offset 168, bound to
0x4A7948. Strict public proof is
`.analysis/numeric-popup-publication-strict-20261201.json`. The affected cold
replay passes all four units in the shared runtime context in 16 seconds:
`.analysis/numeric-popup-publication-affected-cold-20261201.log`.

## Popup draw calls the renderer body directly

The target call at 0x4383C8 enters the complete renderer member at 0x44F880,
with renderer ECX, VM EAX and flag 1 on the stack. The earlier free-function
call reached a separate thirteen-byte stdcall facade in the candidate link.
Rebinding that facade's call field to the native member address did not
supply the native argument convention.

The maintained source now calls the existing `AnimationVmDrawRendererView`
member directly. Its four call-setup instructions match the target after
field replay. The complete caller becomes 843/845 bytes, with all 22 fields
replayed and 737 differing positions; its new aligned EBP frame remains
unlike native's frameless stack allocation. The generic probe stays unchanged:
a direct-member probe trial produces the same caller. Current evidence is
`.analysis/draw-small-score-renderer-body-full-replay-20261201.json` and
`.analysis/popup-draw-member-call-trials-20261201.log`.

The shared source's four exact units pass the affected cold replay in eight
seconds: `.analysis/popup-renderer-body-affected-cold-20261201.log`.
Publication's fresh complete proof is
`.analysis/numeric-popup-publication-renderer-body-strict-20261201.json`.
The item updater is also cold-built and fully compared after this dependency
change; it remains 2,512/2,544 bytes with 111 fields and 2,271 differing
positions. See [ITEM](ITEM.md) for those receipts.

## Draw alignment is imposed during final frame initialization

In the pinned VC9 RTM popup family, `StkSetStackAlignment` leaves
`DrawSmallScorePopups` with four-byte alignment and no dynamic-alignment flag.
The subsequent stack-packing trace contains eight colors, each with a
four-byte payload; every one of the 22 elements has alignment code 3
(four bytes). Twelve UV spill temporaries share one color. There is no
eight-byte local color explaining the maintained aligned prologue.

A hardware watchpoint identifies the later four-to-eight change at
`MdmInitFrameInfo+0x43`, C2 RVA 0x1F7703. Its function flags at +0xB4 are
0x181. The preceding instructions test bits 0x100 and 0x80, enforce a minimum
alignment of eight and set the dynamic-alignment flag at +0x52. The next
useful investigation is the origin of those function flags, including the
LTCG call graph; changing a local's nominal alignment does not address this
observed write. Each successful traced link and its ordinary control have
identical complete 12,460-byte `.text` sections.

Evidence is in `.analysis/compiler-vc9/popup-stack-complete-20261201.txt`,
`popup-alignment-20261201.txt`, `popup-alignment-write-20261201.txt` and the
corresponding `trace-*.log` files. The direct Ghidra review is
`.analysis/numeric-popup-draw-complete-review-20261201.txt`; its sparse ranges
exclude two internal alignment bytes, which remain included in the complete
845-byte comparison.

Private incremental controls retain the 843-byte/737-difference baseline
after grouping XY distance components, hoisting locals, adding either direct
draw caller, explicitly selecting `/Oy`, `/EHs` or `/fp:precise`. A byte alpha
produces 828 bytes/807 differences; reading the player per active slot gives
844/763. Changing only the sprite support TU to `/fp:fast` or `/fp:strict`
prevents the expected UV inlining and gives 575/767. Primary `/fp:strict`
requires `__ftol2_sse_excpt`, unlike the native conversion; primary
`/fp:fast` changes constant precision. None is adopted.

Reading the bound sprite through the VM, as the existing index-binding path
does, changes the draw to 843 bytes/720 differences with all 22 fields
replayed. The aligned frame remains. This support-source trial stays private:
`.analysis/popup-draw-uv-alias-trial-20261201.log` and
`.analysis/popup-frame-sprite-bound-alias-full-replay-20261201.json`.
Other recipes and logs are `.analysis/popup-draw-{frame,frame-followup,caller,fp,fp-followup}-trials-20261201.*`.

The upstream flag writes are now observed in `CgNewDoubleAlignDecision`:
RVA 0x2916E sets popup draw's node bit 0x80000, and RVA 0x291DD propagates
bit 0x100000 from the renderer decision to that caller. The later
`CgFinalDoubleAlignDecision` is a separate pass; following only its writes
misses these decisions. The renderer still has four real `_frnd` calls where
the target inlines FRNDINT. A pinned `/Oi /fp:fast` compiler probe rejects
`#pragma intrinsic(_frnd)` with C4163 and retains the external call. This does
not yet supply a natural source correction for the caller's frame.
See `.analysis/compiler-vc9/popup-new-graph-20261201.txt` and its successful
12,460-byte debugger/ordinary control, plus
`.analysis/frnd-intrinsics-fast-20261201.log`.

### The maintained renderer recovers the compact popup frame

All 22 native popup fields are now declared: 18 absolute operands and four
calls. The attested listing and independent PE decode also identify the four
quad operands as addends on one base. The 843-byte cold popup pairs every role
but aligns no field sites. Its four exact neighbors pass the same cold build.

Using the maintained `AnimationVmDraw.cpp` member, which already rounds with
`FRNDINT`, recovers the native prologue without dynamic stack alignment. A
separate cold link in `build/match-linked/DrawSmallScorePopups` with the
standalone member and quad sources reproduces the 838-byte warm control:
all 22 field roles, 13 at native sites, and 572 positioned differences
(down from 737). The compact graph does not reproduce the renderer's full
extent; the renderer and all four exact popup neighbors still pass in their
existing graphs. Evidence: `.analysis/popup-draw-next/`, especially
`modular-renderer-cold-fields-goal19.log` and
`modular-renderer-preserved-receipts-goal19.log`.

The compact graph still passes the draw flag in BL, rather than pushing it.
Reusing the verified renderer's broader caller graph and the popup's `/Ob2`
sprite-binding object restores the stack argument. The renderer's full
1,112-byte contribution matches after masking, but the popup shrinks to 819
bytes and moves the digit count from its stack home into EBX. Paired cursor
storage saves seven masked differences without restoring the stack home.
Adding individual ASCII, stage or overlay callers to the compact graph does
not change its ABI. Keep the broader warm control for the call boundary, not
as a replacement cold graph. Evidence:
`popup-call-carriage-goal19.log` and `exact-renderer-digit-count-goal19.log`.

A word-sized member flag restores the stack argument in the *compact* graph
without enlarging the caller or changing its 22 field roles. The popup still
has 838 bytes and 572 positioned differences, but now pushes `1` before
passing the VM in EAX. With the renderer as the primary object in that same
warm graph, its complete 1,112-byte contribution replays all 71 fields with
zero differences. The public free adapter's byte parameter is unchanged.
The four maintained member declarations are unchanged too: changing them
would affect 179 exact units across 110 outputs, and the popup still needs
its player, alpha, and digit-loop register allocation recovered.

Evidence: `.analysis/popup-draw-next/{popup-renderer-flag-form-goal32,popup-word-flag-positioned-goal32,popup-word-flag-renderer-replay-goal32}.log`.
