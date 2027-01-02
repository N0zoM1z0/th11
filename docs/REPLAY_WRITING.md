# Replay writing and stream-chunk allocation

The original Japanese TH11 v1.00a replay writer at `00436420..00436B5F`
has complete C++ in `src/ReplayWriter.cpp`, but is not exact. The cold VC9
RTM `/GL` candidate has 1,860 bytes against the target's 1,856. Both have
46 calls. Ordered replay of all 93 address fields leaves 555 differing
positions over the complete extents, down from 1,184 in the 1,877-byte
candidate. The field manifest uses current VC9 symbols, including the
three offsets in `g_MainRuntime`, rather than the former assembly aliases.
Its separate 150-byte stream allocator
at `00437300..00437395` has an exact proof.

The shared state view is maintained in `src/SecondaryReplayState.hpp`.
`WritePauseMenuReplay` reads the replay-state pointer at `0x4A8EB8`
(`g_SecondaryReplayCurrent`); the adjacent `0x4A8EB4` pointer is the secondary
controller and is not the writer root. The prior source used that adjacent
controller pointer, which confused the state prefix with the controller
object. The writer, loader, frame recorder and initializer now share the same
physical state layout and typed playback stage-link table.

## Boundaries and dependencies

Hash-pinned direct Ghidra review covers the writer's 1850 body bytes,
with a six-byte alignment LEA at `43652A..43652F` completing the
1856-byte span. Independent original-PE Capstone disassembly decodes
all 1856 bytes into 564 instructions. The next owner begins at
`436B60`, with no foreign interior entry or owned jump table.
Four callers originate at `42D2AE`, `42E21B`,
`42EF4B` and `4403C5`; 15 native callee identities were
reviewed. The writer receives a filename in ECX, name in EDX and mode
on the stack, returning with RET4.

The segment allocator is a separate full 150-byte owner. The native
passes recorder in EBX and stage index in EDI under an optimized private
ABI, returning the embedded node in EAX. Maintained C++ uses ordinary
typed parameters rather than misdeclaring the native ABI. Independent
full PE decode contains 40 instructions and one RET; Ghidra shows four
callers, no foreign interior reference and following CC padding.

The writer calls the source-open compressor at `4423A0` (795
bytes), the source-present but non-exact `GatherXorBlocks` at
`4582E0`, and the exact `OpenSharedFileForWrite` at
`4587A0`. The compressor dictionary-reset leaf at `4428D0` now reproduces all
52 native bytes including four exact field bindings via a cold pinned VC9
normal-COFF proof (unit `replay-compression-tree-reset`). Its 8-KiB
window and 8193 three-word tree nodes occupy adjacent mapped storage;
a three-byte compiler alignment LEA remains in the proven extent.
The original source/TU owner is not established by this COFF match.
The main compressor now has maintained source in `src/ReplayCompressionEncoder.cpp`;
its writer dependency is no longer source-open. The compiler does not yet
reproduce its complete native body, and its original TU/ABI remains unknown.

## Recovered behavior and layout

Recording state holds a 0x70-byte header, 0x24-byte file header,
eight optional 0x90-byte stage headers and intrusive segment lists.
A segment occupies 0x18B0 bytes, with event cursor +0x1518,
secondary-data cursor +0x18A0 and linked node +0x18A4.
Events are six bytes. Before saving in the relevant mode, the
writer emits a triple-FFFF end event and allocates another segment
at the 900-record threshold.

The writer first counts every stage's two data areas and updates the
stage record counts, then serializes stage headers, event data and
secondary data. It records the current score, stage count and slowdown
percentage based on doubles at +0x24/+0x2C of the timing object.
There are no added null, index or overflow guards on the main path.

After compression the native uses **two** byte gathers. Assembly
loads AL=0x3D with step 0x7A/block 0x40 for the first, and AL=0xAA
with step 0xE1/block 0x800 for the second, each with packed length
as the limit. These keys are omitted from default Ghidra decompiler
argument lists; they were recovered from the call instructions.
The writer outputs the 0x24-byte file header, encrypted compressed
payload and two four-byte-aligned USER metadata sections: Shift-JIS
replay summary and Japanese comment prompt. It closes the file and
marks the recorder finalized.

## Status after the 2026-11-14 asm withdrawal

The writer (436420), segment allocator (437300) and compressor (4423A0) had
been credited exact from naked `__asm` copies of the target. That is not a
reconstruction and the credit is withdrawn. All three are natural C++ again.

Native re-reads `state->header`, `state->stages[i]` and `node->segment` in the
sizing loop, but keeps `chunk` locals in the copy loops.
The end marker uses the recorder's three-store event helper. The timing doubles
sit at +0x24/+0x2C (4-byte packing), the write check is `size != written`, and
the function returns 0. The allocator gets native's EBX/EDI convention only when
no inline-asm caller remains in the link; in the writer unit it is 38/40
aligned instructions, differing only in the segment constructor's store
schedule.

## LZSS compressor (004423A0..004426BA)

The compressor is Okumura-style LZSS: an 8-KiB ring, an 18-byte lookahead and
an 8193-node binary tree `{parent, left, right}`. Natural C++ now reproduces
the tree code exactly; each function is a cold `/GL` primary-TU proof with all
relocated fields reviewed:

| Owner | Bytes | Unit | Source shape that matters |
| --- | ---: | --- | --- |
| `FindReplayCompressionMatch` 442910 | 416 | `replay-compression-match-search` | plain `for (length < 18)` loop, which VC9 unrolls by six; `bestLength = length` before `*matchPosition = candidate` |
| `DeleteReplayCompressionNode` 442AB0 | 79 | `replay-compression-delete-private` | `__fastcall` (native ECX, plain RET); recursive |
| `SpliceReplayCompressionNode` 442B00 | 80 | `replay-compression-splice-private` | ordinary function; LTCG picks ESI/EDX |
| `ReplaceReplayCompressionNode` 442B50 | 134 | `replay-compression-replace-private` | whole-node copy `nodes[new] = nodes[old]` |
| `FindReplayCompressionPredecessor` 442BE0 | 49 | `replay-compression-predecessor` | rightmost node of the left subtree |

All of them index `g_ReplayCompressionNodes[...]` directly. Going through a
local `tree` pointer, as the earlier C++ did, changes the addressing and
register choice in every helper. Separate field-wise copies in Replace give
23/30 aligned instructions instead of the struct copy's 30/30.

The encoder remains non-exact. The cold candidate has the complete 795-byte
extent and all five calls, with 243 instructions against native 240. Replay
of all 27 fields now leaves **169 differing positions, down from 404**. Keep
the search result for the next token distinct from the
current token's clamped length and initialize the search state after the
root stores. VC9 keeps the current length in a register instead of spilling
it throughout token emission. It still chooses EDI instead of native ESI,
uses different stack slots, and updates the slide loop counter with a
load/decrement/store rather than a shared constant-one subtraction.
Evidence: `.analysis/replay-compression-clamped-{cold,full}-20261204.log`.
All seven affected exact units passed: five tree operators and the two wide
links for joystick binding and scene clearing.

Native code shows how the source is shaped:

- Input is read through a `getc`-style expression,
  `cursor - input < size ? *cursor++ : -1`, followed by a test against -1.
  VC9 rebuilds the consumed count as `cursor - input` before the inner loop.
- The tree unlink is written out in the encoder, Okumura style: pick the
  replacement with `if (!right) ... else if (!left) ... else`, where the
  two-child branch walks to the predecessor, calls `Delete` and `Replace`,
  and skips the shared splice. Native `Delete`, `Splice` and `Predecessor` use
  custom register conventions, so they are not `inline` functions.
- The bit buffer is an `int` in EBX and the mask an `unsigned char` on the
  stack. The bit selectors are unsigned (`shr`).
- The preload loop has its own counter that is copied into `length`
  (native copies EAX into ECX and a stack slot); this gives 150/240. The inner
  loop counts down from `matchLength` (`for (i = matchLength; i > 0; --i)`)
  rather than through an `advance` copy, which reaches the native size.
- Changing declaration order or the outer loop alone does not recover the
  native registers. In the split-length form, moving match-state setup after
  the root stores restores their position without changing the body size.

## Historical VC9 /GL compressor diagnostic (2026-11-11)

The earlier high-level C++ encoder produced 760 bytes and five call sites,
but did not match. Its 414-byte match-finder and 90-byte delete contributions
were superseded by the exact 416-byte and 79-byte owners above. The
`replay-compression-main` frontier retains the original five call bindings;
the current complete diagnostic also replays 22 data references.

## Replay writer codegen corrections (2026-11-11)

Direct original-PE review revealed three source-level gaps, corrected in
`src/ReplayWriter.cpp`:

- The segment allocator at 437300 calls the throwing C++ `operator new` at
  45FCE4 rather than `malloc`. Its 18B0-byte object's constructor clears
  the buffer, sets the 1518/18A0 cursors and explicitly resets both intrusive
  links. The final generic doubly linked-list splice has no extra caller-side
  allocation guard, matching the native 437379..43738C path.
- The native writer emits **five distinct stage-label sprintf calls**. Keeping
  their return lengths separate until the common cursor update recovers two
  lost call sites after VC9 optimization.
- Original eight-character name padding uses an indexed, conditional
  `do/while` loop. The earlier `for` form optimized to an extra
  `memset` call; the revised loop retains only the two native memset sites.

## The stage return changes the serialization loop layout

At `436699` the old candidate reloaded the raw buffer address at the
outer loop header and jumped around it on the first pass. Native reloads
it at the bottom. Post-test loops, typed stage copies, and references for
the individual copy lengths alone did not change that layout. Both now
pass all three compressor arguments on the stack.

Returning the new byte position from an inline per-stage copy removes both
entry jumps. Its two segment copy fields land one and two bytes late instead
of 13 and 18. It retains all 93 ordered field roles, but gives EDI to the
position within the copy and EBX to the segment node, opposite to native; the
first difference moves back to `+0xF0`. Binding the event destination and the
secondary-data increment by reference recovers EBX for the byte position and
EDI for the node. The event `memcpy` is at its native offset; the second copy
and compressor fields are one byte late. Cold and warm builds of the
maintained form agree after field replay. Next, recover the two stack homes
for the stream cursor and raw buffer and the two-byte secondary destination
addition; the current `LEA` uses an extra byte there.
Evidence: `.analysis/replay-writer-next/{native-serialization.txt,stage-payload-cold-warm.log,extra-direct-destination-side.log,serialization-extra-roles.log}`.

Binding the allocation or compressor input by reference does not move either
stack home. Binding the secondary destination restores `ADD`, but puts the
byte count in ECX, lengthening the subtraction from the cursor. Rounding the
final comment length instead of its cursor shrinks the complete link to 1,855
bytes and 548 positioned differences. It changes the final write's size and
handle registers without helping either copy. See
`.analysis/replay-writer-next/{stage-payload-home-and-secondary-roles,stage-payload-signed-comment-length-side,stage-payload-user-roles}.log`.

Explicit sizing cursors recover EAX for the initial stream address, but VC9
moves that `LEA` ahead of stack cleanup and still uses EAX for the stage index.
Extracting an inline size helper ties the 1,860-byte baseline. Computing the
post-copy increment from the segment base plus the secondary-field offset
leaves the second `memcpy` one byte late and moves the compressor another two
bytes. See `.analysis/replay-writer-next/{sizing-explicit-cursors-side,sizing-stage-stream-cursors-fields,secondary-copy-end-displacement-fields}.log`.

The secondary-copy destination as an advancing local ties the maintained
writer. Taking the source pointer difference first gives 1,855 bytes but
moves the secondary copy and compressor fields farther from native. A handle
reference at the final USER write gives 1,858 bytes, but moves the shared-file
reload after `free` and increases the positioned residual to 570 with all
93 roles paired. Keep the current writer. Evidence:
`.analysis/replay-writer-next/{secondary-destination-and-span-fields-goal44,user-reordered-field-check-goal44}.log`.

The serialization loop's extra byte is gone by the second replay-data write:
a five-byte shared-handle load replaces the native six-byte load there. The
final four-byte excess instead comes from the two USER write checks. Each
reloads the shared handle in six bytes rather than five, and the comment
write copies its computed size from ECX to ESI before the call. Fix those
three encodings separately from the stage-copy loop. Evidence:
`.analysis/replay-writer-next/{replay-writer-current-role-control,writer-field-shift-budget}-goal92.log`.

Binding the comment length to its published USER header field before
calling `WriteReplaySection` keeps the length in ESI and restores the
five-byte EAX handle reload in the failed-write path. It recovers three
bytes without changing the first USER block. The final 205 bytes from
native `+0x673` match at candidate `+0x674` after replaying 16 fields;
all seven branches in that window stay within it. The complete warm
contribution is 1,857/1,856 bytes with all 93 roles paired and 549
positioned differences, down from 555. The remaining excess is the first
USER block's six-byte EDX handle reload; snapshotting that handle in a
local or passing it in by value leaves the reload unchanged. Keep the
comment-only probe while investigating that reload and the independent
stage-copy discrepancies. Evidence:
`.analysis/replay-writer-next/{user-write-check-goal102.fields,user-comment-tail-rebase-goal102,info-handle-reload-goal103.fields}.log`.

Capture the slow-rate percentage in a `double` before formatting it.
Together with the comment header's length reference, this restores the
writer's full 1,856-byte extent and all 376 bytes from `+0x5C8` to the end,
including 29 address fields and 12 direct branches. The cold comparison
pairs all 93 roles and drops from 555 to 262 positioned differences (427
to 231 masked), with no new positioned differences. All 12 affected
exact units passed in 11 cold contexts. Naming the alignment
remainder instead gets the five-byte EAX handle reload but adds a two-byte
copy before it; moving the written count into the caller grows the frame.
The one-byte serialization drift and the earlier information-formatting
register order are still open. The native stream cursor reuses its sizing
home at `esp+0x14` during copying, while the raw buffer takes the old stage
count's home at `+0x1C`. The current link instead spills the raw buffer
at `+0x14` and creates a new stream home at `+0x1C`. Compare reusing the
sizing cursor itself, not just renaming the second pointer. Evidence:
`.analysis/replay-writer-next/{slow-rate-value-cold-goal157.fields,slow-rate-value-cold-tail-goal159,slow-rate-value-affected-goal157,info-alignment-signed-remainder-budget-goal156,sizing-and-copy-stack-epochs-goal159,serialization-stack-home-uses-goal159}.log`.

Naming the Rank string before formatting restores 11 bytes at
`+0x520..+0x52F` without new differences. The cold `ReplayWriterMain`
link matches all 1,856 rebased bytes of the warm Rank control: 93 roles
pair, 85 at native sites, and 251 positioned differences remain. The
last 376 bytes still match. All 12 affected exact units passed across
11 cold contexts. Naming the Date, Name, or stage arguments
or the file-header size fields did not improve it further. Reusing the
sizing loop's stream variable keeps the same physical stack homes and
adds 28 positioned differences. Evidence:
`.analysis/replay-writer-next/{rank-and-stream-byte-audit-goal159,rank-position-cold-byte-audit-goal218,rank-position-affected-goal218,rank-position-cold-window-budget-goal219,info-format-receiver-epochs-goal160.fields,file-header-size-publication-goal161.fields}.log`.

Passing the copy stage and stream separately, without changing sizing,
reproduces every rebased byte of the Rank control. In the secondary-copy
advance, adding the end offset before subtracting the header size restores
the native seven-instruction sequence after the existing one-byte shift
and a register-role swap. The swap spreads beyond that loop and leaves a
1,859-byte body, so keep only the local advance as a control. The copy's
original one-byte drift is earlier: native adds the offset to EDX, while
the candidate uses `LEA` into EAX. Evidence:
`.analysis/replay-writer-next/{rank-copy-position-lifetime-goal202,rank-copy-position-advance-audit-goal202}.log`.

The event-copy body and back edge (`+0x2A4..+0x2F5`) match except for
one raw-buffer stack displacement. The native missing-stage and
missing-secondary branches both reach the same stage advance; VC9 emits
separate targets, letting the missing-stage edge skip a raw-buffer reload.
Naming the secondary source and length restores the second `memcpy` site,
but the instruction is still preceded by a `LEA` rather than `ADD`, and
reusing the source adds a spill. Keep that control separate. Evidence:
`.analysis/replay-writer-next/{serialization-copy-exit-edges-goal218,secondary-span-windows-goal218}.log`.

Passing the position by reference and testing the stage inside the
copy restores the first 646 bytes and their 11 fields, including the
sizing register order. Both empty paths rejoin at `+0x33D`, one byte
later than native. The raw-buffer reload now follows the stream advance,
as in native. The writer grows to 1,857 bytes, so keep the in-place
version as a control. Combining a destination reference and explicit
end-offset arithmetic preserves its prefix and shared join and restores
the post-copy `LEA`. The destination adds in EAX, but the length moves
to ECX, making its subtraction one byte longer and leaving `memcpy` late.
A separate stage header read after Rank also grows the body and leaves
the cursor add first. Evidence:
`.analysis/replay-writer-next/{serialization-stage-join-goal219,stage-payload-inplace-audit-goal220,inplace-secondary-copy-budget-audit-goal221}.log`.

In the in-place copy, bind the secondary byte count by reference before
binding the destination. This puts the count in EAX, so VC9 can use the
five-byte subtraction and put `memcpy` back at its native site. Advancing
the write position from the reloaded segment-relative end keeps the native
post-copy `LEA`. The cold link matches the warm candidate across all 1,856
rebased bytes. All 93 fields, 46 calls and 48 branch sites and targets
match. The 35 differences are down from 251 (219 recovered, three new
bytes from the secondary copy's register choice and argument order):
seven in the two copy sites, six in Name formatting, nine in Date and
13 in Stage. The final 502 bytes match.

Do not adopt the 35-difference control yet. In the affected cold replay,
`PauseMenuOwner` was the only failure. In that link VC9 passed the writer's
filename on the stack instead of in ECX, growing `UpdatePauseMenu` from
3,212 to 3,224 bytes. Adding the real fourth caller, `UpdateMenuPage0F`, did
not restore the register argument. The previous writer gives all 164 pause
fields and zero differences. The maintained writer and the pause owner
were restored with a two-context cold replay. Evidence:
`.analysis/replay-writer-next/{count-reference-strict-audit-goal222,inplace-secondary-count-cold-audit-goal223,inplace-secondary-count-control-edges-goal224,inplace-secondary-count-affected-goal223,pause-writer-real-menu-caller-goal225,pause-and-writer-baseline-restore-goal225}.log`.

Capturing the Version length and the stored Name pointer restores all six
Name bytes. The next change is in the comment block: VC9 keeps its cursor
in EBX instead of ESI and inserts a two-byte copy before the handle read.
Keep this variant to test the comment cursor separately. Evidence:
`.analysis/replay-writer-next/version-name-instruction-order-goal224.log`.

Using a typed stage pointer for the test and first write, with explicit
first/last assignments on both edges, restores ECX for the sizing index
and EAX for the stage record. It exchanges the first/last stack homes and
moves their stores around the flag test. The extent stays at 1,860 bytes
with all 93 fields paired, but the positioned gap rises from 555 to 567.
A typed stage pointer with the original assignments ties the baseline.
Evidence: `.analysis/replay-writer-next/stage-sizing-{typed-loop-window,index-boundaries}-goal56*.log`.

## Segment allocator (`0x437300`)

`AppendReplayWriteSegment(state, stage)` allocates a segment, finds the stage
list's tail, and links the embedded node. Bind both payload cursor fields by
reference before assigning their starts. This schedules the first store, the
secondary address `LEA`, and the second store before the `memset` stack
cleanup, as in native. Naming either array base alone does not fix that order.

The real writer link reproduces all 150 bytes with the native EBX state and
EDI stage input, EAX result, and plain `RET`. Strict cold replay binds
`operator new` and `memset` with zero differences. The writer retains its
1,860-byte, 555-difference baseline. All eleven affected exact consumers
pass scoped cold replay. The replay initializer still matches outside its
cursor window; the stage lifecycle and recording-factory frontiers retain
their baselines. Evidence:
`.analysis/replay-writer-next/{append-canonical-cold-goal44.log,append-canonical-strict-goal44.json,append-canonical-writer-goal44.log,append-canonical-consumers-goal44.log,append-related-frontiers-cold-goal44.log}`.

## Independent compression root initialization (2026-12-13)

The omitted 33-byte owner at 0x4428A0..0x4428C0 initializes the root at
0x4C0EE0 to one and node 1's parent at 0x4A8EE4 to the 0x2000 sentinel,
then clears right and left at 0x4A8EEC and 0x4A8EE8. The same operations
already occur inline in the compressor. The new independent natural
C++ source uses the existing node-array and root declarations, and
pinned VC9 normal COFF reproduces the entire owner with four DIR32
relocations and zero differences. The target has no observed entry
references or foreign interior entries; original provenance remains
unknown. Evidence: `.analysis/gpt-web-20261213f/compression-reset-review.txt`
and scoped `compression-root-cold.log`. The existing compressor contexts
are unchanged.

## Standalone segment unlink and release (2026-12-13)

The omitted 55-byte owner at 0x4373A0..0x4373D6 and 64-byte owner
at 0x4373E0..0x43741F unlink the embedded node of a physical
0x18B0 replay segment. Both repair adjacent links if present and
clear the segment's +18A8/+18AC links. The first clears +18AC
before +18A8 and does not release storage; the second clears
+18A8 before +18AC, invokes scalar operator delete and returns
the previous address. The existing writer and stage cleanup
corroborate the layout. The first ordinary separate assignments
compiled in the opposite order; a chained null assignment
recovers the native stores. The dynamic caller preserves EAX
for unlink and ESI for release. Both complete cold linked owners
pass strict replay, including the latter's sole operator-delete
field. Explicit Ghidra span reviews found distinct RET/CC boundaries
and no observed entry or foreign interior references.
Evidence: `.analysis/gpt-web-20261213j/segment-{unlink,release}-review.txt`
and the two strict JSON reports in that directory.

## Independent replay segment payload operations (2026-12-13)

Five omitted entries at 4370A0, 4370B0, 4370D0, 4370F0 and 437130
query the two payload lengths, the event count, their combined byte
count, and append an input event. The existing writer corroborates
the event cursor at +1518, secondary base +151C and secondary cursor
+18A0. Counts use signed division by six, not unsigned arithmetic;
the combined count discards partial event bytes. Append writes three
16-bit words, reloads the cursor for each store, advances six bytes
and returns whether the count is at least 900. No added bounds checks.

The two ECX member entries compile exactly as ordinary COFF. The three
private-register entries use one ordinary dynamic /GL caller and
reproduce EAX receivers, DX first event word and RET8 for append.
The complete 14/28/23/42/83-byte owners have no linked address fields.
All five pass strict comparison and cold replay. Ghidra explicit
span reviews show separate RET/CC boundaries and no foreign interior
references. Original nominal class and TU remain unknown. Evidence:
`.analysis/gpt-web-20261213l/replay-*-review.txt` and
the corresponding strict reports and `replay-payload-cold.log`.

## Standalone header and segment initialization (2026-12-13)

The omitted 46-byte file-header owner at 437290 clears the 0x24-byte
header and sets t11r, version 4 and flags 0x100. The independent 63-byte
segment owner at 4372C0 clears the complete 0x18B0 allocation, initializes
both cursors and publishes its embedded node. The existing registry and
writer corroborate these layouts. The header matches the complete native
EAX entry with no address fields. The segment has its complete extent,
private ESI argument, return address and sole memset field, but nine
bytes differ because the stack cleanup precedes the event-cursor store
rather than following it. Local pointer and genuine constructor trials
retain the difference. Both spans have distinct RET/CC boundaries and
no observed entry or interior references. Evidence:
.analysis/gpt-web-20261213o/replay-*-constructor-review.txt,
header-strict.json, segment-strict.json and storage-*-build.log.

### Encoder cursor capture and complete target fields (2026-12-13)

Capture the input cursor before the dictionary-reset call, as observed at
`4423D2` before `4423DA`. Express the token-length minimum with a positive
clamp comparison. The 795-byte cold owner retains all 27 address fields;
the reset call now occupies the native offset +59 (previously +55).
Operand-sensitive instruction alignment improves from 194 to 195 of 240;
masking candidate address-field positions for a same-offset diagnostic
reduces the differing positions from 157 to 150. The candidate still
uses different preserved registers and the final window write/search
fields are displaced. Strict comparison rejects the field offsets, so
this is not an exact result. The manifest now declares every native field:
22 tree/window/root addresses and five calls, independently decoded from
the target. Explicit consumed-byte counters and alternate slide-loop
conditions did not improve the selected complete extent.
All seven affected exact units pass, including the two wide consumers;
the first combined replay hit its time limit during scene clearing, which
passed on a separate cold retry. Evidence: `.analysis/gpt-web-20261213v/`
`compress-{native-fields,selected-diag,selected-strict,affected-cold,wide-clearing-cold}.log`.

### Independent preload and sliding input cursor (2026-12-14)

The preload cursor is now copied to the sliding input cursor at the phase
boundary. This restores the initial size/cursor allocation to ESI/EDI and
preserves the native input read order. The full 795-byte encoder has 142
masked residual bytes instead of 150. Three newly differing stack-home
bytes (+44, +E7, +1A3) are explicitly recorded in the rebaselined frontier;
strict replay still rejects the displaced field inventory. Five related
compression tree exact units pass scoped cold replay. The two wide
215-support-source consumers remain pending. Evidence:
`.analysis/gpt-web-20261214x/compress-final.log`, `compress-strict.log`,
and `compress-tree-cold.log`.

In the current encoder graph, inlining a shared bit-writer step or making its
accumulator unsigned leaves the 795-byte body and 142 masked differences
unchanged. A positive-token guard with a separate slide countdown shortens
the body to 784–793 bytes and still displaces the byte-read and search fields.
Keep the maintained structure and compare the slide cursor and match-length
register lifetimes separately. Evidence:
`.analysis/replay-compression-next/{bit-writer-and-token-lifetime-goal14,slide-countdown-and-byte-boundary-goal14}.log`.
