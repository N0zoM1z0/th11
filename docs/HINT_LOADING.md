# Hint loading and record construction

`HintLoading.cpp` supplies the complete 2,002-byte loader at 0x421BD0 and its
real record-construction/list-append callees. All three reproduce their complete
public primary-TU PDB owners in the VC9 RTM `/GL` loading context. The loader
passes strict comparison across all 2,002 bytes and 72 linked address fields:

| Address | Owner | Bytes | Fields | Native interface |
| --- | --- | ---: | ---: | --- |
| 0x421BD0 | `LoadHints` | 2,002 | 72 | Three stack parameters; EAX status, RET12 |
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

## Exact code-generation findings

An explicit forward copy in the first header split restores the native
opposite traversal directions of the two copies. The stage guard
`stage <= 0 || stage >= 8` restores its native comparisons. These reduce the
first 2,016-byte/704-instruction build to 2,000 bytes/697 instructions, leaving
only Color allocation/scheduling and the resulting tail displacement.

In Color, assigning the trim result back to the component pointer recovers
the native EDI green pointer and ESI second comma. The second `strchr` must
use the advancing comma cursor itself, even though the component pointer has
the same value. This retains the early ESI increment and the copy to EDI
instead of combining both as `LEA EDI,[ESI+1]`. Green trimming keeps its
original pointer for `atoi`; consuming its trim return had instead pushed EAX.
Together these choices recover all 698 native instructions and all bytes.

The first same-size result still had 27 strict byte differences; it was not
accepted until all 72 fields and the full owner compared identically. Shared
token locals, an inline color helper, channel fields and separate trim/atoi
statements alone did not close the gap. A cursor-reference token helper gave
1,998 bytes/695 instructions. A private void-return trim experiment selected
EDX and a 112-byte body, breaking the existing 116-byte EAX trim interface;
it was discarded. Existing parser source and compiler profiles are unchanged.

Evidence: direct Ghidra review in `.analysis/hint-loading-review-20261201.txt`
and `.analysis/hint-link-append-review-20261201.txt`; complete native decode in
`.analysis/hint-loading-native-disassembly-20261201.txt`; independent extents
in `.analysis/hint-loading-extents-20261201.txt`; full field replay in
`.analysis/load-hints-full-replay-20261201.json`; canonical strict comparison
is `.analysis/hint-loading-complete-strict-20261201.json` and the three-unit
cold replay is `.analysis/hint-loading-full-cold-20261201.log`. The
loader includes the five internal alignment bytes at 0x421C5B..0x421C5F.
The apparent 0x422000 pointer at unaligned 0x4981A1 crosses adjacent floats
40.0/3.0 and supplies no code reference. The owners have no foreign interior
entries or owned tables and end before reviewed INT3 padding.

Canonical units are `load-hints`, `hint-text-record-constructor` and
`append-hint-record-link`. Replay these three units after changes to the
loading source/header/probe; all share one twelve-support-TU
context with real parser, list-release, file and archive callees. The five
existing parser units use their independent unchanged context.
