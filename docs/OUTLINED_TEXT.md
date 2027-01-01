# Outlined text drawing and placement

Direct read-only Ghidra review supplies three complete target functions and
their real call chain.

| Function | Native span | Native bytes | Linked bytes | Comparison |
| --- | --- | ---: | ---: | --- |
| `DrawOutlinedTextToTexture` | `0x00444610..0x00444886` | 631 | 637 | 520 masked differences |
| `DrawOutlinedSurfaceText` | `0x00443E00..0x0044400C` | 525 | 525 | Exact, six fields |
| `DrawPlacedTextureText` | `0x00454BB0..0x00454C5B` | 172 | 173 | 130 masked differences |

Full explicit-span decoding covers all native bytes, branches and returns,
with zero external interior references and no embedded table. The texture
entry follows an adjacent RET; the surface and placement entries follow
RET/CC. All three end before CC.

## Exact temporary-font constructor and drawing wrapper

The 111-byte constructor at `4433D0` initializes a 44-byte descriptor: null
font, width 0, height 16, weight 600 and the 13-byte Gothic face. The wrapper
at `443D20` sets the requested height, creates a temporary font with charset 1
and pitch/family `0x30`, calls `DrawOutlinedSurfaceText`, and returns its AL
result after destroying the font and string.

`src/TextFontSettings.cpp` constructs the descriptor directly rather than
returning a C++ value from a factory. An `extern template` declaration keeps
VC9 from inlining the length-taking `std::string::assign` into the constructor.
The normal-COFF support supplies the actual VC9 instantiation; its 214-byte
body also matched the native assignment in a four-field diagnostic. Direct
assignment without the declaration inlined the call and grew the constructor
to 248 bytes in the same generic link context.

One cold build passed the constructor (111 bytes/four fields, including the
compiler's owner-named EH address) and the wrapper (222 bytes/eight fields).
Reviews: `.analysis/text-font-state-review-20261203ju.txt` and
`.analysis/text-raster-neighbors-review-20261203js.txt`. Strict replay:
`.analysis/text-font-settings-strict-cold-20261204.log`.

The same primary TU emits the standalone destructor at `443440`, even though
it is inlined into the draw wrapper. Its private receiver is ESI. It deletes a
non-null GDI font, releases a heap-backed VC9 string, and resets the string's
inline buffer. Ghidra and PE decoding agree on all 16 instructions through
`443477`; padding separates both neighbors, and no entry reference is known.
`destroy-default-text-font-settings` matches all 56 bytes, binding the
`DeleteObject` IAT slot and the call to `operator delete`. Replay all three
owners together with `scripts/repo-python scripts/replay-exact-units.py
--source src/TextFontSettings.cpp`.

## Exact font descriptor operations

Three further entries are exact in `src/TextFontOperations.cpp`: `AssignFace`
(`443480`, 33 bytes), `CreateHandle` (`4434B0`, 75 bytes), and `ReleaseHandle`
(`443500`, 20 bytes). The setter passes the C-string length to the actual VC9
string assignment. Creation deletes an old handle before calling `CreateFontA`
with the stored face and dimensions. Release clears the handle without
changing the string.

The setter uses EDX for the name and a stack receiver. Both GDI operations
use ESI for the receiver. Ordinary C++ member calls through the shared probe
recover those private conventions. All eleven exact units that include
`TextFontSettings.hpp` passed cold replay in two contexts, including all four
address fields in the three new owners. Evidence:
`.analysis/text-font-operations-owners-20261204.txt` and
`.analysis/text-font-operations-affected-cold-20261204.log`.

## Exact VC9 string helpers emitted by the font TU

The pinned VC9 headers emit five more matching owners in `TextFontSettings`:

| Address | Owner | Bytes | Bound fields |
| --- | --- | ---: | ---: |
| `443290` | `std::char_traits<char>::assign` | 13 | 0 |
| `4432C0` | `std::char_traits<char>::_Copy_s` | 33 | 1 |
| `444A20` | `std::basic_string<char>` default constructor | 16 | 0 |
| `444BB0` | `std::basic_string<char>::_Tidy` | 74 | 2 |
| `444DA0` | `std::basic_string<char>::_Eos` | 31 | 0 |

The secure copy and tidy calls bind to the archive-identified `memcpy_s` at
`461510`; `_Tidy` also calls `operator delete` at `45FD49`. The similar helper at
`4432F0` calls `memmove_s`, not `memcpy_s`. The default string constructor ends
at `444A2F`, immediately before the independent destructor. The native CRT
calls `_Tidy` and `_Eos` at their entries.

All five are public primary-TU PDB contributions, not the normal-COFF string
assignment support. The same scoped font build passed all eight owners:
`.analysis/vc9-string-members-strict-cold-20261204.log`. The direct boundary
and caller reviews are `.analysis/vc9-string-traits-owners-20261204.txt`,
`.analysis/vc9-string-members-owners-20261204.txt` and
`.analysis/vc9-string-members-xrefs-20261204.txt`.

### Four additional header owners

`char_traits<char>::length` (`4432A0`, 17 bytes) and `_Move_s` (`4432F0`,
33 bytes) match when a table exposes the actual VC9 functions by address.
In the font-operation context VC9 instead gives `length` a private EAX input;
the resulting 13-byte body matches only the suffix of the native function.
`_Move_s` binds to the archive-identified `memmove_s` at `46158D`.

The native `basic_string<char>` destructor (`444A30`, 38 bytes) is called by
EH cleanup code. A normal-COFF caller referencing the actual destructor
keeps its ECX receiver and ESI prologue. The font operation TU also emits the
30-byte `assign(const char *)` at `444A60`, binding its call to the length-taking
assignment at `444C30`. Both match their complete extents. Cold replay of the
four new units and the three existing font operations passed in three contexts:
`.analysis/vc9-string-abi-strict-cold-20261204.log`.

### Exact counted assignments and erase

The 218-byte substring assignment (`444AA0`) and 214-byte pointer/count
assignment (`444C30`) now pass strict normal-COFF replay with all six and four
calls bound. In the matching `/GL` experiment VC9 keeps `_Grow` out of line,
producing 154 and 152 bytes; changing `/Ob1` to `/Ob2` did not alter this.
The 131-byte `erase` (`444D10`) matches as a primary-TU `/GL` contribution.

The exception bindings follow the native messages and thrown RTTI, not the
masked archive labels: `484987` throws `std::length_error` (“string too long”),
and `4849E6` throws `std::out_of_range` (“invalid string position”). The shared
growth branch calls `_Copy` at `444EC0`; the copy and erase operations bind
`memcpy_s` and `memmove_s`, respectively. The C++ source explicitly instantiates
the VC9 members. All three passed two scoped cold contexts in
`.analysis/vc9-string-member-family-strict-cold-20261204.log`.

## DIB surface outline

The surface routine receives the physical view in EAX, text in EDI and five
stack inputs: x, y, font, foreground and outline. It returns an AL boolean with
RET20. Null text returns false before reading the view. There is no bitmap/DC
availability test. Width/height/DC are captured from +104/+108/+114 before
SelectObject and SetBkMode(TRANSPARENT).

Outline color CLR_INVALID (`0xFFFFFFFF`) skips the outline passes. Otherwise
six DrawTextA calls use count-1 and flags0 with these rectangles in order,
where w/h are the captured dimensions:

1. `(x, y, x+w-2, y+h-2)`
2. `(x+2, y, x+w+2, y+h)`
3. `(x+1, y+2, x+w+1, y+h+2)`
4. `(x+2, y, x+w+2, y+h)`
5. `(x, y+2, x+w, y+h+2)`
6. `(x+2, y+2, x+w+2, y+h+2)`

The duplicate second/fourth positions are intentional source fidelity. Each
has its own RECT storage: a GDI write to one rectangle must not alter another.
Foreground then uses `(x+1,y+1,x+w+1,y+h+1)`. The previously selected object is
restored; background mode and text color are not restored. GDI results do not
change the true return for non-null text.

The seven native `RECT` slots put the first outline at `ESP+0x24`, the
foreground at `+0x34`, and the other outlines at `+0x44..+0x84` before
call arguments are pushed. One array restores the unaligned `0x88` frame
and the instruction schedule, leaving 11 scratch displacements. Pairing the
captured width and height leaves four; keeping the saved GDI object ahead of
the reused outline bottom in the local draw state restores the remaining
slots. The pinned cold primary contribution matches all 525 bytes after
replaying the six import fields. All 13 exact consumers passed, including
`DrawDefaultFontSurfaceText`.

Evidence: `.analysis/outlined-surface-next/{native-field-inventory-goal26.log,array-strict-scratch-homes-goal26.log,handle-and-bottom-scratch-goal26.log,canonical-exact-goal26.json,affected-cold-strict-goal26.log}`.

## Texture outline

Native inputs are text in ECX, x in EDX, font choice in EAX, followed by six
stack inputs: destination RECT, font-height, foreground, outline, texture and
spacing. It returns with RET24. The focused cold `draw-outlined-text-to-texture-backlog`
link keeps font choice in EAX but puts x in ECX and text on the stack, with
RET28. Its complete primary contribution is 637/631 bytes with 520 masked
differences. All 25 native fields are now declared: 20 absolute fields for the
font handles, workspace and GDI imports, and five direct calls.

A shared `2*x` origin restores the `0x24` frame and lowers the masked count
to 450, but passes eight arguments on the stack. Computing it before the
font selection reaches 630 bytes, still with RET28; a text cursor in the
glyph loop reaches 636 bytes with the same return. Reusing the row count or
changing the formal order in both the outline and its placement caller does
not change the baseline. Resolve the caller's argument transport before
chasing the frame size. Changing both the declaration and real caller to
`__stdcall` leaves LTCG's register choices unchanged. Biasing the glyph
cursor to the second byte improves the 637-byte body to 510 masked differences
but does not free the incoming text from the stack. The native three-byte
buffer occupies the old spacing argument slot; reusing that word explicitly
in C++ grows the body to 646 bytes under the same caller, so the slot alone
is not the fix.

Evidence: `.analysis/text-fill-next/` (`reviewed-outline-native-fields-goal21.log`,
`outlined-entry-and-glyph-goal21.log`, `outlined-formal-order-goal21.log`,
`outlined-text-positioned-goal27.log`, `outline-glyph-and-argument-storage-goal27.log`,
`outline-shared-call-conventions-goal27.log`).

Four font choices and the minimum font-height17 match the plain drawing path.
The entire workspace image byte count is cleared by memset. The routine
selects the font, inverts alpha over `height*2+6` rows, selects TRANSPARENT
background mode and counts the byte string.

Spacing zero draws the whole byte string four times in outline color at
`(2*x+2,4)`, `(2*x-2,4)`, `(2*x+2,0)`, `(2*x-2,0)`, then once in foreground
at `(2*x,2)`. These calls also occur for an empty string with count0.

Nonzero spacing processes fixed two-byte groups, without character decoding.
Each group has a third zero byte; TextOutA always receives count2, including
the final NUL when the original byte length is odd. Empty strings produce no
TextOutA calls in this branch. The same five positions advance horizontally
by `2*spacing` per group. Negative spacing remains negative. CLR_INVALID has
no sentinel meaning in this texture routine; it is passed as an ordinary
outline color.

Both branches restore the selected object, invert alpha, fill transparent
pixels and restore the object again. The source rectangle, upper right cap1024,
GetSurfaceLevel, D3DX filter4/color-key0 and conditional Release match the plain
path documented in `TEXT_DRAWING_COMPOSITE.md`. HRESULTs do not gate loading or
release. The surface output remains uninitialized if COM does not write it;
that case is indeterminate rather than a fabricated error path.

## Placement and real callers

The native placement function receives font-height in EAX, text in EBX and
font choice in EDI. Seven stack inputs supply texture, placement view, x,
foreground, outline, plain-mode selector and spacing. It ends in RET28.
Nonpositive font-height becomes17. Positive heights1 through8 return before
reading placement or calling any drawing path. Heights9 through16 reach the
selected drawing path, which separately clamps them to17.

Four observed floats at placement+0C/+10/+14/+18 are converted in order into a
local RECT using the native FTOL helper. Selector zero invokes the outlined
path; any nonzero value invokes the existing plain path. The 28-byte partial
view is not a recovered complete original class. Three real callers at
`0x00454C60`, `0x00454D00` and `0x00454DE0` reach this function. They now have
source, with direct/right-aligned exact proofs in `FORMATTED_TEXTURE_TEXT.md`;
their original data owner remains indeterminate.

## Focused evidence and remaining gaps

Swapping text/font-choice declaration order in the placement interface
changed diagnostic positions but did not close its 173-byte extent. The
plain drawing support remains non-exact at 403 bytes.

All three source origins remain indeterminate: text/GDI use and real callers
alone do not prove original game versus bundled library ownership.

### Conventional C-string assignment copy (2026-12-13)

The separate `0x444B80` owner is the conventional ECX-thiscall copy of
`std::basic_string<char>::assign(const char *)`, rather than the private
EDX/stack instance at `0x444A60`. The exception string constructor at
`0x4849DA` calls this entry. Both delegate to the counted assignment at
`0x444C30`. Explicitly instantiating the actual VC9 header member in an
isolated normal-COFF TU produces the complete 37-byte COMDAT, including
compiler-generated loop alignment and its sole REL32 at +28. No manual
alignment instructions are used. The original TU is unknown; this is a
header-template proof, not new authored-game logic. The target-attested
review and cold replay are in `.analysis/gpt-web-20261213u/leaf-review.txt`
and `cstr-{strict.json,cold.log}`.
