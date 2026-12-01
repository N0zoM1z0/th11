# Hint loading and record construction

`HintLoading.cpp` supplies the complete 2,002-byte loader at 0x421BD0 and its
real record-construction/list-append callees. The loader currently compiles to
2,000 bytes and remains a frontier. The two callees reproduce their complete
public primary-TU PDB owners in the VC9 RTM `/GL` loading context:

| Address | Owner | Bytes | Fields | Native interface |
| --- | --- | ---: | ---: | --- |
| 0x420E50 | `HintTextRecord::HintTextRecord` | 60 | 1 | ESI object; EAX object, RET |
| 0x40EA30 | `HintRecordLink::Append` | 50 | 0 | EAX head, EDX node; RET |

The constructor clears the 0x88-byte record, resets its embedded link at +0xC,
and sets scale 1, color FFFFFFFF, remaining -1 and time 300. The append walks
to the tail and updates both link directions. The same native append also has
a caller at 0x40E3ED. These are source view names; the original class remains
unknown. Existing shared Hint and death-effect sources are unchanged.

## Loading flow

`LoadHints` reads the requested disk file through `LoadResourceFile`, returning
-1 if loading fails. It allocates three 4,096-byte buffers for line/key/value,
then repeatedly reads nonempty lines. The target splits each top-level header
twice. Version must be `0.0`; a mismatch frees the manager's records and leaves
through the normal zero-status cleanup. Stage accepts 1..7, resets its record
count, and is cleared by `StageEnd`. A stage accepts at most 255 `Tips` records.

Each record is constructed, has +0x18 cleared, and consumes fields until `End`,
end of input, or a missing closing text quote. Position uses two integer
conversions stored as floats. Text copies up to 65 bytes from inside its
quotes, matching the target even though the named text member is 64 bytes.
Count, time and remaining use `atoi`; base/alignment use the real name/value
lookup and existing tables at 0x4A3B78/0x4A3B60. Scale converts `atof` to float
and clamps to [-4, 4]. Color updates red after the first comma, then green/blue
only when a second comma exists; alpha is a separate byte assignment.

Width is unsigned `strlen(text) * scale * 15.0 * 0.5`. The record is appended
to the first bank's stage list. For automatic hints (`user == 0`), another
constructed record receives a complete 0x88-byte copy, resets its own link,
and is appended to the matching second-bank list. All four allocated buffers
are freed on normal exit; the loaded file is not separately NUL-extended.

## Current code-generation gap

An explicit forward copy in the first header split restores the native
opposite traversal directions of the two copies. Changing the stage guard
to `stage <= 0 || stage >= 8` restores its native comparisons. Together these
reduce the first 2,016-byte/704-instruction build to 2,000 bytes/697
instructions against the native 2,002/698. The first 568 diagnostic instruction
forms and final 107 agree. All 72 candidate address fields resolve and replay;
comparison of both complete extents leaves 409 differing byte positions,
including the shifted tail and its incoming branch displacements.

The remaining gap starts in `Color`: native advances the first comma in ESI
before trimming/converting red, copies the green pointer to EDI, and reuses
ESI for the second comma. The candidate delays that increment until after
red conversion and keeps green in ESI/second comma in EDI, saving one move.
Shared token locals, an inline color helper, explicit channel fields, and
separate trim/atoi statements produce the same gap. A cursor-by-reference
token helper instead emits 1,998 bytes/695 instructions and was reverted.
No shared parser or compiler-profile change was retained.

Evidence: direct Ghidra review in `.analysis/hint-loading-review-20261201.txt`
and `.analysis/hint-link-append-review-20261201.txt`; complete native decode in
`.analysis/hint-loading-native-disassembly-20261201.txt`; independent extents
in `.analysis/hint-loading-extents-20261201.txt`; full field replay in
`.analysis/load-hints-full-replay-20261201.json` and its semantic diff. The
loader includes the five internal alignment bytes at 0x421C5B..0x421C5F.
The apparent 0x422000 pointer at unaligned 0x4981A1 crosses adjacent floats
40.0/3.0 and supplies no code reference. The owners have no foreign interior
entries or owned tables and end before reviewed INT3 padding.

Canonical units are `load-hints` (frontier), `hint-text-record-constructor`
and `append-hint-record-link`. Replay only the latter two exact units after
changes to the loading source/header/probe; all share one twelve-support-TU
context with real parser, list-release, file and archive callees. The five
existing parser units use their independent unchanged context.
