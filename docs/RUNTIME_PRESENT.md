# Runtime presentation and frame timing

VC9 RTM `/O2 /Ob1 /EHsc /GL` reproduces the complete presentation helper
at 0x4465D0 (119 bytes, 34 instructions, 15 address fields) and frame-timing
update at 0x419D90 (257 bytes, 77 instructions, eight fields). Both live in
`src/RuntimePresent.cpp`; the small linked context uses the real frame clock.

Presentation first handles the screenshot hotkey. A failed D3D Present
releases the runtime surfaces, prepares the renderer, resets the device with
the presentation parameters at runtime +0xF4, restores the renderer and
surfaces, resets render states and publishes presentationState = 2 at +0x574.
It then updates the record timing and secondary spell timing when their
global pointers are present, in that order.

The record timing view contains the last sample time at +0x14, consecutive
fast windows at +0x1C, unsigned frame count at +0x20, elapsed/limit counters
at +0x24/+0x2C and float FPS at +0x34. Clock rollback resets the sample origin.
After at least one second it computes FPS and resets the frame count. FPS
above 65 increments the fast-window count; otherwise that count is cleared.
When GameInf exists and both flag2 and flag4 are clear, the limit increases
by 60, and elapsed increases by 60 for FPS above 57 or by FPS otherwise.
GameInf flag7 is cleared whenever GameInf exists in this sampling block.
Every call finally adds the runtime frameSkip + 1 to the frame count and
returns 1.

## Compiler context and reviewed extents

An initial normal-COFF probe produced 117/119 presentation bytes and 261/257
timing bytes. Its external call boundary caused dynamic eight-byte stack
alignment in the timing callee; presentation also lacked the target's stack
slot and ended in a tail jump. Compiling the ordinary probe with `/GL`
restores both complete instruction streams without changing the source.
Keep this caller in the LTCG context when reproducing the two owners.

Direct Ghidra and independent PE reviews cover the complete bodies, all
incoming calls and nine/fifteen bytes of following INT3 padding. No foreign
interior entry or owned table was found. Strict comparisons authenticate the
complete public primary-TU PDB contributions, PE/MAP/PDB identity and all 23
fields. Evidence is in `.analysis/runtime-present-review-20261130.txt`,
`.analysis/runtime-frame-timing-review-20261130.txt`,
`.analysis/runtime-present-extents-20261130.txt` and
`.analysis/runtime-present-cold-20261130.log`.

## Complete frame-rate display (2026-12-03)

`DrawRuntimeFrameRate` at `419EA0..419F47` is now exact over all 168 bytes
and ten address fields under pinned VC9 RTM `/GL`. The complete owner has
44 instructions, six local branches and one plain return. Its registered
adapter at `419F50` bridges ECX to the private EAX receiver; Ghidra's initial
no-argument prototype misses that input. There are no tables or foreign
interior entries, and eight following CC bytes separate the adapter.

The display is suppressed in runtime mode 15 or without the ASCII manager.
It samples float FPS at timing offset `34`, chooses `FF5050FF` below double
30, `FFA0A0FF` below float 40 and white otherwise, then prints at `(588,470,0)`
through the existing small ASCII formatter. The format is `%2.1ffps`, with
the double argument `fps + 0.05`. Unordered FPS falls through to white.
After printing it reloads the manager and restores white, then returns 1.
The bias is a named read-only view of `498190`; the spell-state owner uses a
distinct `0.05` pool entry at `4982F8`. Binding both through the same compiler
literal name would conflate those two native storage locations.
The isolated source uses the existing physical runtime and ASCII layouts;
its timing view describes only the prefix consumed here.

The small context includes the real formatting/append bodies, an independent
formatting input and a forwarding tail boundary. The first natural candidate
already matches the complete instruction stream. No existing exact unit
consumes the new source/header/probe, so no other cold family was needed.
Direct full Ghidra review:
`.analysis/runtime-timing-neighbors-review-20261203iu.txt`.
Independent instruction, branch, field, constant and format inventory:
`.analysis/runtime-frame-rate-native-review-20261203ix.json`.
Cold build: `.analysis/runtime-frame-rate-final-cold-20261203iy.log`.
Strict proof: `.analysis/runtime-frame-rate-final-strict-20261203iy.json`.

## Exact timing factory, chain registration and adapter (2026-12-03)

All three complete owners now pass one cold linked family in
`RuntimeFrameTimingLifecycle.cpp`:

| Owner | Address | Bytes | Instructions | Fields |
| --- | --- | ---: | ---: | ---: |
| `RegisterRuntimeFrameTiming` | `419C30` | 86 | 31 | 3 |
| `CreateRuntimeFrameTiming` | `419CF0` | 90 | 35 | 6 |
| `RuntimeFrameTimingDrawCallback` | `419F50` | 7 | 2 | 1 |

Registration constructs a 0x24-byte chain element, sets flags 3,
installs the draw callback and owner context, calls the real draw-chain
registration at priority 59 and stores the element at owner `0C`. Its ordinary
source declaration naturally receives the owner in EDI. The factory allocates
`8C` bytes, zeroes them, sets flag 2 and publishes the singleton before
registration. A nonzero registration result destroys/deletes the object and
returns null; otherwise it returns the allocation. An empty derived physical
state extends the existing destructor's consumed prefix to the observed full
allocation size. Ordinary construction and deletion reproduce the complete
factory without extra exception machinery.

The callback's fastcall context arrives in ECX and the display's private
receiver is EAX, producing the complete MOV/JMP adapter from natural forwarding
source. This registered entry was a Ghidra label rather than a function;
explicit span review plus independent decoding establishes its seven-byte
extent. All local branches, returns and following CC runs are reviewed, with
no owned tables or foreign interior references.

Direct body review remains `.analysis/runtime-timing-neighbors-review-20261203iu.txt`;
the explicit adapter review is
`.analysis/runtime-frame-rate-adapter-review-20261203iz.txt`.
Independent complete PE inventory:
`.analysis/runtime-frame-timing-lifecycle-native-review-20261203ja.json`.
Cold build: `.analysis/runtime-frame-timing-lifecycle-final-cold-20261203ja.log`.
Strict proofs: `.analysis/UNIT-final-strict-20261203ja.json`, using the three
canonical names `register-runtime-frame-timing`, `create-runtime-frame-timing`
and `runtime-frame-timing-draw-callback`. Only these new owners select the new
source/header/probe; existing exact contexts need no replay. The actual chain,
timing destructor and display bodies are included in this linked context.
