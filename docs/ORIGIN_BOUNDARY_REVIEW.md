# Origin and boundary closure

This pass resolves the outstanding TH11 1.00a inventory reviews independently
of exact code generation. A completed origin review may be indeterminate;
only affirmative library/compiler or authored-game evidence changes the
corresponding classification. Reviewed boundaries include separate compiler
funclets, not just callable game functions. A provisional inventory count is
not a proof that the entire executable code region has been discovered.

## PE import thunks (2026-12-13)

Fourteen remaining imported functions are complete six-byte `FF 25` indirect
jumps. The IAT operands were resolved against the original PE import directory
(including DSOUND ordinal 11), independently of the Ghidra names. Ghidra
reports each as a six-byte thunk with zero foreign interior references. The
D3D/D3DX, USER32 and KERNEL32 entries are imports, not authored game code.
The per-address IAT and symbol identities are recorded in the ledgers. Private
review: `.analysis/gpt-web-origin-20261213/imports-{review.txt,verified.tsv}`.

## C++ unwind actions and static lifetime callbacks

Fifty-nine unresolved unwind entries in `48A0D0..48AB0A` were each matched
to an actual action cell in a VC9 FuncInfo (`19930522` family) unwind map.
The map state transitions, action pointers, Ghidra DATA references, complete
PE instruction sequences and terminal returns/tail jumps agree. They are
compiler-generated cleanup funclets. Individual metadata cells and state
indices are recorded in the origin/boundary ledgers; the already classified
library and secondary-lifetime unwind entries were left unchanged.

The cold `SecondaryDialogueLifetimeActorCaller` link emits one 38-byte
primary-TU PDB contribution for `StartSecondaryDialogue`'s 11-byte cleanup
funclet and 27-byte frame handler. A separate 44-byte contribution holds
its one-entry unwind map and VC9 FuncInfo. Replaying all four code fields
and both metadata pointers leaves zero differences against the native
blocks at `0x48AA60` and `0x49FE24`. The call bindings independently identify
`operator delete`, the cookie check and the frame handler; a swapped call
binding is rejected. The original Load Configuration registers the handler
at SafeSEH cell `0x49EA30`. The diagnostic link does not emit that table.
Evidence: `.analysis/dialogue-next/{start-dialogue-eh-native-goal67.txt,replay-start-dialogue-eh-goal67.py,start-dialogue-eh-replay-goal67.json}`.

The `_cinit` call at `465D5B` invokes `_initterm` over `48B300..48B330`.
Its eleven non-null callbacks are independently bounded and were missing
from the initial inventory. Nine register shutdown callbacks via `_atexit`
(`460D32`); the nine shutdown entries are separately reviewed. Explicit
object/array construction and destruction wrappers are classified as
compiler-generated; trivial forwarding/empty shutdown entries and ambiguous
initializer bodies remain origin-indeterminate, not presumed authored or
excluded simply because of their location. The static initializer table's
pointer cells prove the lifecycle role even for the two store-only bodies.
Evidence: `.analysis/gpt-web-origin-20261213/eh-{review.txt,verified.tsv}`,
`static-init-*-review.txt`, `static-init-refs.txt` and the original PE decode.

## Archive-backed CRT physical boundaries

The second-stage CRT review used the pinned VC9 archive placements together
with target-attested Ghidra bodies, independent PE instruction decoding and
control-flow references. All 116 previously excluded library entries with
pending boundaries in the CRT batch were reviewed. Nine owners now include
their actual in-section switch tables (and, for the demangler, selector
bytes), not just the initial Ghidra body. Every table cell was checked against
an instruction start, and archive-section ends establish the physical bounds.
The apparent extra pointer in the positional-output routine is the string
`ESF` followed by NUL, not proof of an independent entry.

Corrected the erroneous 7363-byte bounding envelope at 486D48 to the
145-byte sine fallback body and separately registered the 13-byte archive
symbol `__fast_exit` at 4889FE. The latter is a shared x87 restoration path,
not an independent source reconstruction target. Other shared-entry math
paths, `strchr`'s pre-entry return, ftol2's alternate entry points, and
SEH filters/handlers are documented as physical fragments. Three previously
unlisted cleanup prefixes (480577, 48541B, 485ACC) have original SEH table
pointer cells and independently decoded fallthroughs. `flsall` retains an
explicitly documented bounding envelope containing its nested cleanup
fragment; overlapping bytes must not be counted as additional authored
code. No exact mappings or compiled code changed.

Evidence: `.analysis/gpt-web-origin-20261213/crt-review.txt`,
`archive-placements.json`, `crt-boundary-decisions.json`,
`sin-primary-review.txt`, `math-shared-tail-review.txt`, and
`crt-split-prefixes.txt`.

## Repeated archive sections

The unique-placement scanner deliberately leaves repeated archive sections
unassigned. Re-examined the remaining 69 CRT-area candidates using their
complete target bodies and every equal-size masked archive candidate.
Rejected candidates whose REL32 fields contradict established placements;
used the actual PE entrypoint, runtime call sites, data-cell roles and
standard runtime helper bodies to distinguish the remaining families.
Fifty-three are supported library exclusions; sixteen remain explicitly
origin-indeterminate (including empty callbacks, ambiguous generic getters,
setters and header-instantiated char_traits forwarding templates). All 69
physical boundaries are now reviewed. Candidate/member alternatives and
resolved field observations are retained in the ledgers and private
`crt-repeated-sections.json`, `crt-summary.json` and
`close-repeated-crt.py` evidence. This is origin evidence, not a new exact
compiled-source claim.

## Game-area physical boundaries and SafeSEH inventory

Resolved all 14 remaining game-area boundary reviews with complete Ghidra
ranges and independent decode. This includes the explicit four-byte internal
stage-startup alignment, the called one-byte HUD no-op, and the physical
split of the string growth function. The latter's FuncInfo 49F72C and two
TryBlockMap/HandlerType records establish 444F41 and 444FD7 as catch funclets.
The missing six-byte continuation 444F68 reloads saved parent-frame registers
and joins 444F6E. RTTI COL 49E82C identifies the vtable 491140 as std::bad_alloc;
the 443260 vtable slot is its compiler-generated scalar deleting destructor.

An independent gap scan of the compiler EH tail region found 50 previously
unlisted frame-handler stubs. Each has complete decoded instructions, a
valid FuncInfo pointer, one or two cookie checks, and a tail jump to the
archive-identified frame handler. Their RVAs are individually present in the
original PE Load Configuration SafeSEH table (49E960, 56 entries) and have
Ghidra data references. Also added its two missing archive-backed local
unwind handlers at 46E808 and 47FBA8. All 56 SafeSEH table entries now have
physical inventory rows. This closes the observed EH gaps, not a general
proof that every code/data gap in the full executable has been discovered.
Evidence: private `game-review.txt`, `string-catch-continuation-review.txt`,
`eh-frame-stubs.json`, `eh-frame-stubs-refs.txt`,
`remaining-safeseh-review.txt` and `close-final-boundaries.py`.

## Remaining game-area origin decisions

Reviewed the remaining 86 origin candidates individually against original
entry references, native state/format semantics and the existing detailed
source/target evidence. Seventeen have affirmative TH11 game-logic evidence
(stage bytecode, projectile/actor cleanup, HUD, controller setup, game-over
state machine, replay and score-file serialization). The other 69 retain an
explicit individual indeterminate reason: generic helpers, uncertain
header/template instantiation, lifecycle wrappers, LZSS/XOR and RNG/math
implementations. In particular, the exact vector constructor iterator is
not counted as authored game code; its original library-versus-local
compiler-emission provenance is unresolved despite its valid exact proof.
No original nominal class or TU identity is inferred from these findings.

All current tracked rows now have reviewed physical boundaries and a
completed origin disposition. This includes indeterminate decisions, not
universal proof of original authorship. The denominator remains provisional
until residual executable gaps and overlapping/shared physical fragments
are independently reconciled. Exact codegen and maintained source ledgers
were not modified by this review-only pass.

## Residual executable gaps: import stubs

The next pass scans the complement of the maintained physical intervals,
not merely the pending rows. The original PE import directory contains
183 IAT slots. Five uncovered thunk runs contain 164 complete six-byte
indirect jumps whose operands resolve to actual import slots. Each was
explicitly decoded with target-attested Ghidra and independently checked
against the PE; none has a foreign interior reference. All are now tracked
as import exclusions. The batched `review_span START END ...` query reuses
the existing read-only explicit-span operation; odd argument counts are
rejected. Evidence: `.analysis/gpt-web-gap-20261213/import-candidates.json`
and `import-span-review.txt`.

## Residual game-area code and DirectInput data

Reviewed the gaps in the game-area physical interval map with explicit
Ghidra span queries and independent instruction decoding. Of 578 candidate
spans, 562 have aligned, CC-separated or adjacent-reviewed boundaries,
complete control flow (including internal alignment instructions), terminal
returns/tail transfers, and no foreign interior references. The remainder
require split-entry or table review. Most of these short bodies have no
established incoming entry reference; their physical boundary confidence is
medium rather than high. The ledger records the individual observed
operation and remaining source-origin ambiguity instead of assigning them
all to game-authored code. Two constant-result callbacks at 40E300/40E310
have actual registration references from 40E0A0. The maintained ASCII
factory at 4013F0 now has its previously missing source mapping; no new
exact claim was made. Private evidence: `game-gap-span-review.txt`,
`game-gap-reviewed-candidates.json`, and `record-game-gap-owners.py` in
`.analysis/gpt-web-gap-20261213/`.

The large non-code interval 45DF70..45F9AF is 6,720 bytes of DirectInput
object-format records, not an undiscovered giant function. The 24-byte
DIDATAFORMAT descriptors at 48B55C and 48B764 specify 16-byte object
records and respectively 256 and 164 objects. Their object-array pointers
at 48B570/48B778 point to 45DF70 and 45EF70; the record GUIDs resolve to
DirectInput GUID data. Both arrays exactly fill this interval. They remain
outside the function denominator. Private evidence: original PE decode and
`directinput-format-pointers.json`.

The sixteen initially rejected game spans resolve to thirty complete owners:
fourteen adjacent entries were separated at aligned terminal boundaries,
while two spans retained their independently decoded loop alignment LEAs.
The missed 4067A0 six-way effect dispatch owns 96 code bytes and 24 table
bytes. All table cells resolve to actual case instructions, and its game
character/partner dispatch establishes game origin. The existing debug
overlay at 40DAC0 also owns its three alignment bytes and four-entry table;
its physical ledger extent is now 780 bytes, with the 761-byte code extent
still documented for code-only diagnostics. No compiled matching unit was
changed. Evidence: `game-split-review.txt` and `game-split-hypotheses.json`.

## Remaining uniquely placed VC9 archive sections

The complement of the function inventory also contains 108 complete,
uniquely identified VC9 archive sections (6,632 bytes). Each has an original
archive symbol, complete independently decoded extent, and explicit
hash-attested Ghidra span. Direct transfers to other library owners were
checked. Twenty sections contain secondary SEH entry paths: the scope-table
pointer in each prologue and the actual scope entries account for the
embedded handlers. The isolated dead jump at 46841A belongs to the matched
_setlocale section and is not a new function. The floor fallback at
4870E4 is independently bounded despite Ghidra's stale association with
486590. These are library exclusions, not new exact C++ credit. Private
evidence: `archive-gap-reviewed.json`, `archive-gap-span-review.txt` and
`record-archive-gap-owners.py` in `.analysis/gpt-web-gap-20261213/`.

The nine repeated-section gaps also have complete physical boundaries.
Seven resolve to CRT/STL families through their original callees, PE startup
role or exception message; the two ambiguous constructor/destructor copies
remain origin-indeterminate. Evidence for the repeated sections is in
`archive-gap-repeated-review.txt` and `archive-gap-repeated.json`.

### Complete memcmp archive member

The six code sections in VC9 RTM `libcmt.lib(memcmp.obj)` match 11,254 bytes
at `0x004794F2..0x0047C0E7`. The four scalar routines have no relocations.
`_unaligned_memcmp` (5,268 bytes) and `_memcmp` (5,760 bytes) each have one
absolute dispatch operand and 32 absolute table cells. All 66 fields replay
from the original COFF section-relative labels, not from the observed PE
operand values. The dispatch operands point to their own tables at
`0x0047A9E8` and `0x0047C068`; every cell lands on an instruction start in
its owner. Four attested Ghidra code slices show no interior reference from
outside either owner.

Evidence: `.analysis/crt-memcmp-next/{complete-memcmp-spans.txt,replay-memcmp.py,strict-memcmp-goal32.jsonl}`.

### Complete memcpy and memmove sections

The 869-byte `_memcpy` and `_memmove` bodies have the same instruction
layout. Their checked `_s` wrappers distinguish the two placements:
`_memcpy_s` names the call to `0x0046D630`, and `_memmove_s` names the call
to `0x0046D9A0`. The old masked scan mislabeled the latter as `_memcpy`.
Each body replays all 48 fields, including the indexed-table addends
(`LeadUpVec - 4`, `TrailUpVec + 16`) and the shared SSE2 availability word.
The pinned initializer writes that word at `0x004C9CCC`; the attested target
shows the write and both copy routines' reads.

The two complete bodies, checked wrappers, `memset`, and their reviewed
SSE2 helpers account for 2,781 bytes across 11 vendor contributions. All
114 fields replay with zero differences. The copy bodies interleave code
and tables, so the Ghidra code reviews use slices ending before the table
cells; the archive replay covers the full physical sections.

Evidence: `.analysis/crt-memcopy-next/{memmove-caller-and-sse-flag.txt,memcopy-complete-owners.txt,replay-memcopy-family.py,strict-memcopy-goal33.jsonl}`.

### Complete CRT output formatters

The pinned `output.obj`, `outputp.obj`, and `outputs.obj` account for the
complete `__output_l`, `__output_p_l`, and `__output_s_l` sections. Each
formatter has eight jump cells; replay derives their destinations from the
archive's local symbols. The ordinary and secure character tables are
separate 89-byte objects; the positional formatter uses the secure table.
The `(null)` fallback pointers, common file-descriptor array, and initial
floating conversion table also bind to their archive storage.

The three formatters' calls distinguish the repeated private writer bodies
and place each `_write_char`, `_write_multi_char`, and `_write_string` with
its own archive member. Together with the positional argument validator,
13 contributions match all 11,589 bytes after 158 relocation fields.
Ghidra's extra data reference into positional output comes from the locale
string `ESF\0`, not a control-flow entry. The adjacent indistinguishable
argument-reader copies remain outside this proof.

Evidence: `.analysis/crt-output-next/{complete-format-spans.txt,positional-validation-span.txt,data-and-format-callers.txt,replay-format-family.py,strict-format-goal36.jsonl}`.

### Complete CRT input scanners

The ordinary and secure `sscanf` wrappers have identical instruction bodies
until their scanner pointer is linked. At `0x0046102D` and `0x0046104F`, the
archive pointer binds to `__input_l`; these are `_sscanf` and `__sscanf_l`,
not the secure variants assigned by the masked scan. The two later wrappers
bind to `__input_s_l`. Both families call the same `_vscan_fn` adapter.

The 4,029-byte ordinary scanner and 4,388-byte secure scanner use their own
copies of the format buffer check, hex digit conversion, stream read and
pushback, and whitespace reader. Their calls select the copies from
`input.obj` and `inputs.obj`, respectively. The full scanner bodies, five
readers per scanner, and the five entry/adapter contributions account for
9,065 bytes and 166 replayed fields with zero differences. The scanners
reuse the checked descriptor storage and floating conversion table from the
output proof.

Evidence: `.analysis/crt-input-next/{input-and-private-readers.txt,sscanf-wrappers.txt,scanner-caller-xrefs.txt,replay-scan-family.py,strict-scanner-goal37.jsonl}`.

### Complete heap allocation sections

All thirteen linked `sbheap.obj` sections now match the pinned VC9 archive
with their address fields replayed. The small-block code binds the heap and
header-list storage through initialization and uses the Win32 IAT for the
heap and virtual-memory calls. The region release and heap-minimize sections
use the separately verified `_memmove` at `0x0046D9A0`.

The `malloc.obj` contribution for `_V6_HeapAlloc` includes its nine-byte
cleanup. The scope table names that cleanup through an archive-local label,
so the cleanup is counted only once. `new.obj` contributes the complete
`operator new` section, including the trailing INT3 beyond the 100-byte
function, plus the `bad_alloc` constructor and its registered static
destructor. The throw descriptor and both catchable type records agree
with the pinned archive after relocation.

These sections and the heap startup, shutdown, and new-handler helpers
account for 4,888 bytes in 23 archive code contributions and 172 replayed
code fields, with zero differences. Evidence:
`.analysis/crt-heap-next/{heap-owner-spans.txt,heap-storage-and-throw-xrefs.txt,replay-heap-family.py,strict-heap-goal38.jsonl}`.

### Complete CRT file read and write paths

The wrapper at `0x0046F19C` belongs to `write.obj`, not `locking.obj`.
Both archive sections match with relocations masked, but the call at
`0x0046F236` reaches the complete `__write_nolock` body. The alternate
archive names `__locking_nolock` at that field. The actual call settles the
identity of the wrapper and its ten-byte cleanup.

The two read and two write sections match 3,790 bytes after replaying all
101 code fields. Each locked wrapper's scope record points to its own
archive-local cleanup; those cleanup bytes are counted only once. The
unlocked paths bind the Win32 calls by IAT name and the descriptor globals
through the CRT initialization evidence. The read path also uses the
256-byte `__lookuptrailbytes` table from `read.obj`.

Evidence: `.analysis/crt-fileio-next/{io-complete-spans.txt,io-storage-and-entry-refs.txt,replay-io-family.py,strict-io-goal39.jsonl}`.

### Complete CRT demangler sections

`UnDecorator::composeDeclaration` (2,971 bytes) and `getOperatorName`
(1,437 bytes) match the pinned VC9 `libcmt.lib(undname.obj)` after replaying
106 and 76 fields respectively. `composeDeclaration`'s call at `0x00473B85`
names `getCallIndex`, correcting the old `getGuardNumber` label at
`0x00472677`. Its call at `0x00474099` reaches the actual `getGuardNumber`
at `0x0047268D`. Their 22-byte bodies are otherwise indistinguishable.
The single-character `DName` constructor and assignment likewise have
identical archive bytes and relocation, but share one target body.

The two indirect-type parsers, `getTypeEncoding`, `getBasicDataType`,
and the related entries bring the comparison to 8,916 bytes in 11 complete
code contributions, with 380 replayed fields and zero differences. The
type parsers include 15 in-section jump cells and the 11 selector bytes
in `getBasicDataType`. The constructor stores bind the shared 58-byte
zero-initialized state at `0x004A8C98`. The operator and RTTI tables share
one 384-byte archive contribution at `0x00492070`, with all 96 pointers
checked against their archive literals.

Evidence: `.analysis/crt-undname-next/{demangler-code-spans.txt,demangler-indirect-spans.txt,replay-demangler.py,strict-demangler-goal45.jsonl}`.

### Complete narrow-string floating conversion

The 91-byte wrapper at `0x00469A6F` is `___STRINGTOLD_L`, not the wide
wrapper. Their archive bytes are identical before linking, but the call
at `0x00469A9E` binds `___strgtold12_l`. That 1,784-byte parser in
`_strgtold_.obj` includes a 12-cell jump table. Its cells resolve from
archive-local labels to the same instruction starts reported by Ghidra.
The parser and multiplier both use the 700-byte power-of-ten block from
`_constpow_.obj`; the negative-power array starts 352 bytes into the block.

The parser, entry wrappers and conversion helpers match 4,204 bytes in
11 code contributions after 36 relocations. The five shared arithmetic
helpers also match `_x10fout_.obj` before linking, so the bytes do not
identify which archive member supplied their retained copy.

Evidence: `.analysis/crt-long-double-next/{conversion-spans.txt,replay-conversion.py,strict-conversion-goal46.jsonl}`.

### C++ exception dispatch and its metadata

The 839-byte `FindHandler` and its foreign-exception path match the pinned
VC9 `frame.obj`. In the throw path, the `bad_exception` constructors bind the
vtable at `0x00493838`, not the vtable for the former masked `bad_alloc`
match. The full vtable, RTTI hierarchy, throw descriptor, and both catchable
types agree after relocation. The exception-object destructor dispatch
also matches its two archive-local SEH fragments and trailing INT3 as part
of a single 85-byte contribution. The scope table points to the starts of
those fragments.

The three 54-byte frame-handler entries bind the same
`___InternalCxxFrameHandler`. The archive sections and relocation roles
are identical, so a byte comparison does not assign their exported names.
In all, 1,985 code bytes match after 68 fields, and 320 bytes of metadata
match after 26 fields.

Evidence: `.analysis/crt-exception-dispatch-next/{dispatch-spans.txt,replay-dispatch.py,strict-dispatch-goal51.jsonl}`.

### CRT mantissa conversion and decimal output

The two 1,348-byte `_intrncvt_.obj` wrappers differ only in their format
references. All twelve fields in `__ld12tod` bind `_DoubleFormat` at
`0x004A2F00`; all twelve in `__ld12tof` bind `_FloatFormat` at `0x004A2F18`.
The two descriptors make one 48-byte COFF contribution immediately before
the verified power-of-ten block. This settles both names where the masked
comparison could not.

The 2,340-byte `_$I10_OUTPUT` also matches after replay of its four
special-value strings, the power-of-ten tables, the security cookie and
its calls. With `__ld12cvt` and the seven mantissa helpers, the complete
comparison covers 7,014 code bytes in 11 contributions and 36 fields.

Evidence: `.analysis/crt-decimal-output-next/{output-spans.txt,replay-output.py,strict-output-goal53.jsonl}`.

### CRT time locale initialization and formatting

The three `inittime.obj` entries and the fifteen time-formatting and name
entries from VC9 `strftime.obj` match 5,816 code bytes after replay of all
192 fields. `_expandtime` calls the `___tzname` accessor at `0x0046A713`,
not the timezone-name array. `_store_winword` binds the separate date and
time IAT slots at `0x0048B040` and `0x0048B044`.

The default locale record at `0x004A2DF8` and its current pointer immediately
after it match all 188 data bytes and 44 DIR32 fields. The 44 literal
sections match 269 bytes; the day and month abbreviations that also occur
as unaligned suffixes resolve to the aligned CRT strings. The replay uses
the archive literal bytes and the native IAT, not addresses copied from
the code fields under comparison.

Evidence: `.analysis/crt-time-format-next/{replay-time-format-goal61.py,strict-time-format-goal61.jsonl}`.

### CRT floating conversion dispatch and wrappers

The 96-byte `__cfltcvt_init` at `0x00468CD6` matches `_fpinit_.obj` after
all 19 relocations and fills the ten slots of `__cfltcvt_tab`. The call from
`__fpmath` independently identifies the initializer. The full `cvt.obj`
conversion path, the six `atodbl.obj` conversion entries and the two
output-format accessors bring the comparison to 3,608 bytes in 29 code
sections with 115 fields and no differences.

The 168-byte entry at `0x00480F40` is `__atodbl_l`, not `__atoflt_l`:
it calls `__ld12tod`, whereas `0x004810BF` calls `__ld12tof`. Replaying
those callee bindings also distinguishes their 23-byte wrappers at
`0x00480FE8` and `0x00481167`.

Evidence: `.analysis/crt-cvt-next/{replay-cvt-goal61.py,strict-cvt-goal61.jsonl}`.

## Shared x87 archive entry ranges

Fifty-seven remaining physical intervals (3,754 bytes) are bounded by
original archive symbols, existing reviewed owners or the matched archive
section ends. This includes the FDIV fallback and its indexed selector:
all 64 cells at 4A7FEE point to decoded case starts. Many x87 return-path
symbols intentionally share tails or fall through; they are documented as
physical entry prefixes, not independent authored routines. The conditional
entry into 487600 and the two atan2 descriptor cells pointing to 489288 are
explicitly reviewed interior entries. Trailing alignment is left outside
these entries. Evidence: `math-gap-selected.json`, `math-gap-span-review.txt`
and the pinned archive placements.

The complete `_adj_fdiv_.obj` member's loaded sections now replay exactly
from pinned VC9 `libcmt.lib`. The 3,467-byte code section at `0x487610`
contains 22 public entry intervals and 21 DIR32 fields into one 352-byte
data section at `0x4A7F90`. The data prefix uniquely identifies that section's
placement. All 64 dispatch cells at `0x4A7FEE` replay to their corresponding
instruction boundaries in the same code section. The separate incoming
call from `0x4866E3` targets the public `__adj_fprem` entry at `0x48801C`.
The archive reproduces both loaded sections without adding authored exact
credit. Evidence: `.analysis/crt-fdiv-next/{section-span.attestation.log,strict-fdiv-fprem.jsonl}`.

## Final residual non-CC intervals

The last 661 bytes of unclassified non-CC spans resolve into 64 physical
code intervals (626 bytes) and ten alignment intervals (35 bytes). All
74 spans were decoded independently and reviewed with the attested
Ghidra explicit-span query. The alignment consists of NOP/LEA/register
identity sequences between the established library entries, with no
recovered entry or interior references. Seventeen newly inventoried
SEH fragments have actual scope-table cells in their archive-matched
parent functions. Other entries were compared to equal-sized vendor
sections; the runtime data, call targets, RTTI and initializer/shutdown
registration distinguish the supported exclusions. For generic tiny
bodies and unresolved C++ header copies, retain indeterminate origin.
The 48AE01 shutdown callback is explicitly registered by operator new
at 45FD26 and destroys the static bad_alloc object. See
`.analysis/gpt-web-close-20261213/residual-span-review.txt`,
`residual-split.json`, `residual-archive-candidates.json`,
`alignment-intervals.json` and `record-residual.py`.

## RTTI and nested SEH identity corrections

Masked archive templates cannot determine the vtable symbol by the
unrelocated bytes alone. The actual installed vptrs, original Complete
Object Locators and TypeDescriptor strings correct 25 library member
labels, including bad_cast, bad_typeid, __non_rtti_object, logic_error,
invalid_argument, length_error, out_of_range, bad_exception and type_info.
For deleting destructors use the original vtable entry itself: the
__non_rtti_object deleting destructor installs its base bad_typeid vptr.
The original library exclusions remain intact.

All nine overlapping physical intervals (97 bytes) are SEH cleanup
ranges contained in eight library envelopes. The original scope-table
cells establish their entries, including prefixes that were outside the
auto-analysis child span. Both ledger rows explicitly identify the
containment and scope reference; keep the parent extent and the separate
cleanup identity, but compute physical coverage as the union of intervals,
not the sum. No source mapping or exact owner overlaps these rows.
Private evidence: `.analysis/gpt-web-close-20261213/overlap-scope-review.txt`
and `reconcile-rtti-and-overlap.py`.

## Large game-specific origin confirmations

Separate nominal C++ ownership from game authorship. The 23 gameplay
owners re-reviewed here implement identifiable TH11 rules, not merely
general engine arithmetic: the 154-opcode actor host layer, dialogue and
stage-clear interpreter, boss/player HUD, player movement/controller and
emitters, damage sampling, line/infinite laser update and clearing,
game-specific ECL variable readers, replay startup and scene lifecycle.
The actual call sites and virtual slots are confirmed through the original
Ghidra entry-reference query, and the existing complete-span evidence
supplies the code/table boundaries. Each ledger row records its specific
native game-state operations and callees. The original class spelling and
TU partition remain open, but do not negate the game-specific origin.
Do not apply this criterion to the generic animation interpreter, RNG,
math or compression routines without distinct affirmative evidence.
Private evidence: `.analysis/gpt-web-close-20261213/large-game-origin-refs.txt`,
`game-origin-native-summary.txt` and `gameplay-origin-decisions.tsv`.

The menu and hint pass confirms another 23 owners. The real menu dispatcher
and registered pause draw/update callbacks tie the individual page state
machines to TH11's difficulty/Extra locks, character and partner choices,
practice/replay selection, name editing, music-room comments and title
transitions. The two hint persistence owners implement the game's stage/Tips
record format and the runtime hint updater consumes those records. The audio
and joystick refresh bodies are the game-specific animated option displays,
not general mixer or device libraries. Individual native caller addresses,
state fields and key callees are recorded in the origin ledger and in
`menu-origin-decisions.tsv`, `menu-origin-native-summary.txt` and the
entry-reference report in the same private directory. Existing exact
proofs are unchanged; newly confirmed origins change the authored denominator.

## SCPT/ECL format-specific origin review

The native interpreter is tied to the TH11 script format rather than
an assumed generic VM: the original SCPT/version check, ANIM/ECLI
extension parser, program vtable slots and the 16-byte instruction
header with difficulty gating, operand-reference mask and host dispatch
establish that relationship. The scheduler, format-specific argument,
reference and frame helpers, and ECL debug browser now have individual
authored-game dispositions. Medium confidence is retained for the
reusable-looking format-specific helpers; generic push/pop arithmetic
and unrelated math wrappers remain indeterminate. The browser update's
otherwise missed incoming JMP is independently verified from callback
4390A0 and registration cell 4386A2. Seventeen decisions are recorded
with their native references in `.analysis/gpt-web-origin2-20261213/
script-origin.tsv` and `script-refs.txt`. Original class/TU identity is
still distinct from game origin.

## Player, projectile, actor and laser origin refinement

Thirty-two independently selected owners have direct native caller or
registered vtable/callback evidence and game-specific operations. The
review covers the actual projectile/drop allocators, player death and
horizontal wrap, actor creation/lifetime/transition, life display and
special activation, projectile-pool clearing, and line/infinite laser
initialization, command, draw, graze and clear paths. The actual vtable
and callback pointer cells are also checked against the PE. Generic
geometry-only overlap and unregistered homing copies remain open;
medium confidence is used where a specialized draw or helper is a
plausible shared implementation. The owner-specific findings are in
`.analysis/gpt-web-origin2-20261213/player-laser-origin.tsv`,
`player-laser-refs.txt` and `player-laser-summary.txt`.

## Replay, ending, reward and menu origin refinement

Thirty-four more complete owners have native entry evidence and
specific TH11 logic: t11r replay recording/validation and stage streams;
CR/ST score archives and their initialization; ending scene scheduling
and explicit ending animation/lifetime policy; item/life/power rewards,
spell and gauge state; pause/continue/game-over transitions; and game
statistics, practice, joystick, replay selection and hint presentation.
Each decision names the actual format fields, gameplay state or table
and its native caller or callback registration. Generic compression,
file I/O, simple unreferenced constructors and general text formatting
remain indeterminate. Evidence: `.analysis/gpt-web-origin2-20261213/
replay-menu-origin.tsv`, `replay-menu-refs.txt` and
`replay-menu-summary.txt`.

## Virtual deleting destructors: origin and exactness

The original slots 49406C, 494088, 497CB4 and 497CBC identify
40FF40, 410420, 45A4D0 and 45AD90 as virtual deleting destructors.
Each has the native stack flag-bit-zero deletion gate, returns the
receiver and ends in RET4. The latter two already have exact proofs
from compiler-emitted ordinary C++ deleting-destructor symbols.
Classify all four as compiler-generated exclusions from the authored
denominator without dropping their maintained source or exact proofs.

Tracking formerly allowed excluded exact owners only for archive
matches. The narrow additional exception requires an exact canonical
linked-PE deleting-destructor symbol (??_G or ??_E) and a reviewed
compiler_generated exclusion. Other exact-owner exclusions remain
rejected; all existing full source/extent/match validation still
applies. Focused controls checked the real valid ledger and rejected
both an arbitrary authored exact function and a library exclusion
on a generated exact owner. The unreferenced short delete adapters
remain indeterminate because their original provenance is ambiguous.
Evidence: `.analysis/gpt-web-origin2-20261213/deleting-refs.txt`.

## ANM execution and archive-format adaptation

The 12,056-byte ANM interpreter and four operand/destination decoders
are identifiable format-specific code: all 104 original jump cells
resolve into its code, and the native 10000..10022 variable convention
accesses particular VM fields and game runtime/RNG state. The actual
script binder and game stage callers establish the integration. The
review also confirms the specific ANM sprite/scene factory, renderer
startup and layer scheduling, document update and randomized fan
implementation, using the original entry and callback references.

THA1 directory loading and entry decoding have affirmative proprietary
format evidence (magic, header adjustment, cipher parameters and
aligned name/metadata records). Treat these two specific adapters as
medium-confidence game code, not evidence that the original Pbg
framework, underlying compression/cipher algorithms or generic file
wrappers were authored by the game developer. Generic renderer/D3D
operations remain indeterminate. Seventeen individual decisions and
native entry evidence: `.analysis/gpt-web-origin3-20261213/
anm-pbg-origin.tsv`, `anm-pbg-refs.txt` and `anm-pbg-summary.txt`.

## Standard header implementation versus instantiation origin

Nineteen standard-library entries now have individual library-source
identity evidence from the pinned VC9 headers, native string member
calls, standard exception RTTI or the string growth/EH layout.
Eleven already have exact proofs from actual std::string/char_traits
header instances: ten selected units cold-replayed successfully, and
the conventional c-string assignment's current receipt/full comparison
also passed. A header instantiation's original TU or archive location
remains unknown; this does not turn the vendor implementation into
authored game code. The two generic, unreferenced byte assignment and
length leaves remain indeterminate.

The actual throw strings distinguish 484987 (_Xlen, "string too long")
and 4849E6 (_Xran, "invalid string position") from 484A1E (_Xinvarg).
Correct the old ambiguous masked-archive labels, without changing their
boundaries or any canonical fields. Tracking permits library exclusion
alongside exact proof only for the existing canonical VC9 character
and string template families with matching standard decorated symbols.
The full source/extent/relocation/match checks remain in effect.
Positive ledger validation and three negative controls passed.
Evidence: `.analysis/gpt-web-origin3-20261213/stl-origin.tsv`,
`stl-refs.txt`, `stl-cold-1.log` and `stl-cold-2.log`.

## Game debug, lifetime, shot and spell-state origin refinement

The original debug chain registration and missed update tail jump
establish the ECL debug browser's actual entry. The player, dialogue,
actor/master and replay lifecycle bodies with explicit game-state
operations are distinguished from compiler-generated destruction
wrappers. The shot-pattern file loader, periodic emission, damage
regions, mode-specific spell shapes and mesh callbacks, collision
gauge, runtime scene state machine and th11.cfg loader have specific
native format/state/caller evidence. The original owner TU and nominal
class identity remain separate. Two duplicate families also preserve
game-specific behavior: the ending animation-load copy has the same
two actual call destinations as the registered worker; the stage
effect worker matches the two established mode-specific clears with
both original spell-state reads. Generic vector/timer copies and
unreferenced allocation adapters are not assigned authored origin.
Evidence: `.analysis/gpt-web-origin3-20261213/game-lifetime-origin.tsv`,
`game-lifetime-refs.txt`, `game-lifetime-summary.txt` and
`complete-body-duplicates.json`.

## Runtime and registered game-state callbacks

Twenty-one more physical owners have specific native game-state evidence
and original call or registration references. This includes the nine-mode
screen-effect factory and two camera-shake callbacks, ECL destination
virtuals, title/front/auxiliary lifetimes, replay input and stage restore,
the pause keyboard, gameplay HUD, and WinMain's game startup dialog.
The original callback operands and vtable pointer cells were independently
read from the PE. The review deliberately leaves geometry-only overlap
queries, unregistered homing code and generic input polling unresolved.
Individual evidence: `.analysis/gpt-web-origin4-20261213/runtime-origin.tsv`,
`runtime-refs.txt` and `runtime-summary.txt`.

The subsequent registered-effect pass identifies nineteen specific game
callbacks and lifecycle bodies. The original screen-effect initializer's
address operands distinguish its mode-specific opacity, viewport and
repeat policies from generic rectangle/timer primitives. Special-mode
initialization, 180-frame spell damage scheduling and game cooldown,
Front loading-state transitions and the title loader/thread lifecycle
have their own native entry evidence. The original header/TU history
of generic wrappers is still unknown; cleanup-only adapters and bare
constant-success callbacks are not promoted merely by association.
Evidence: `.analysis/gpt-web-origin4-20261213/effect-origin.tsv`,
`effect-refs.txt`, `effect-summary.txt`.

## Retained plane arithmetic copies

Seven 27-byte distance-squared entries (407070, 407540, 408200,
4196C0, 428810, 433D40 and 435530) reproduce every byte of the
independently reviewed 40B9B0 body. The two 22-byte length-squared
entries (405F20 and 408250) likewise equal 40B810. These are distinct
original addresses in the reviewed inventory, not new source-only
candidates. Their natural floating-point expressions share an inline
arithmetic implementation; address-suffixed public names distinguish
the original physical copies without inventing class identities.
All nine complete primary-TU contributions pass cold strict comparison
with no relocation fields. Original header, engine or TU ownership
remains indeterminate. Evidence: `.analysis/gpt-web-origin4-20261213/
plane-cold.log` and the nine strict reports.

## Shot callback tables and replay storage counterparts

The original shot loader at 431CC3/431CD0 indexes the spawn/update tables
at 4A3A28/4A3A3C. Their actual cells identify the angle, acceleration,
gravity and emitter-position callbacks; the replay stage restore calls
the integer player-position helper. Replay storage entries at
437290/4372C0/437130/437190 have independent game-format evidence:
the t11r header constants, 18B0h segment layout, and the matching inline
initialization/event/sample operations in the actual recording and
segment allocation bodies. The 24h stage-link lifetime callbacks have
real array-iterator registration operands. The unreferenced format
helpers retain medium confidence; their nominal source class and TU
remain open. See `.analysis/gpt-web-origin5-20261213/shot-replay-origin.tsv`
and `menu-shot-refs.txt`.

The menu protocol review adds eight owners with independent native direct
calls. The shared transition VM, time-scale-aware fade, explicit page/state
changes, menu script-ID registry, locked-entry event 1Dh and four-frame
music-room scrolling use specific game state and event conventions.
Medium confidence is retained for the shared timer/fade/tween adapters.
Generic string-line scanners, geometry and selection arithmetic remain
indeterminate. Original call destinations were independently decoded in
`.analysis/gpt-web-origin5-20261213/menu-format-origin.tsv` and
`menu-shot-refs.txt`.

## Retained stage/ANM vector operations

Seven additional original physical entries agree with previously reviewed
vector bodies. The stage vector setters at 405CA0/405CC0 copy three
words; +0C is represented as the neighboring tween's target rather than
assuming the class identity of the duplicate motion setter. Both
normalization copies at 405EF0/408220 independently call the original
D3DXVec3Normalize import at 45F9BC before scaling all three components.
The ANM pair operations at 44EE90/44EEA0/44EEC0 have ordinary source
implementations. The first six owners pass cold strict replay (150
bytes and two call fields). Addition still differs in four x87 source
operand bytes; reversing the expression did not help and returning a
pair by value instead generated a 31-byte contribution. Retain the
ordinary pointer-output frontier without fabricated reads. Original
class, header and TU ownership remain indeterminate.
Evidence: `.analysis/gpt-web-origin5-20261213/vector-cold.log`
and the corresponding strict comparisons.

## Stage bonus, spell time and scene lifetime

Eighteen additional game-state owners are identified from the actual
native callers and complete bodies: the stage-clear bonus pair, game and
ending scene factories, ending message and transition operations, dialogue
actor retirement and replacement, explicit game master cleanup and
creation, actor-effect reset and fixed-point position publication, score
addition, encoded spell-time validation, and the game prompt completion
protocol. Original direct-call destinations were checked independently.
Shared lifecycle implementations retain medium confidence where appropriate;
generic list, timer and thread helpers remain open. See
`.analysis/gpt-web-origin6-20261213/game-lifetime-origin.tsv` and
`lifetime-refs.txt`.

## Indirect metadata entry evidence

An independent aligned data-pointer scan of medium-confidence owners
found seven corroborated entry references not represented as ordinary
Ghidra calls. Five VC9 ThrowInfo unwind-function fields refer to complete
exception destructors: bad_alloc, length_error, out_of_range,
invalid_argument and bad_exception. The actual throw-site operands,
CatchableType TypeDescriptors, installed vtables and base-destructor
tail calls agree. The two short locale initializers at 467733/477C08
are actual LC_ALL/LC_COLLATE callbacks in the twelve-byte category
table indexed by the CRT call at 467F1E. These metadata-backed boundaries
are now high confidence; six previously indeterminate origins resolve
to standard-library implementations. The candidate pointer at 4A05A0
to 430000 is part of imported-name string storage, not a function pointer,
and supplies no new boundary evidence. Private evidence:
`.analysis/gpt-web-origin6-20261213/medium-metadata-refs.txt` and
`review-metadata-entries.py`.

## Retained stage controls and bullet layer loop

The independent entries at 404FA0/404FF0/405000 now have maintained
source. The original stage update and draw read the +232C accent flag
and +2324 draw counter. The first setter also copies two triples into
+2330/+233C; the stop operation clears the counter and releases the
actual two VM IDs at +302C/+3030. Both setters reproduce their entire
65/11-byte bodies. The stop operation reaches 35 bytes and both native
call fields, but retains two differing register operand bytes. Keep
the three original origins indeterminate: no standalone caller or
complete use of the two stored vectors has been established.

The independent 408E00 six-layer bullet draw has the same complete
loop as the one inlined at 408F02 in the already attributed and
actually registered bullet draw callback (408527). Both direct call
fields resolve to 408E20, with the same loop bound and success result.
This supplies medium-confidence game-origin evidence and the new
natural loop passes full 25-byte exact comparison. The three exact
units passed scoped cold replay. Evidence:
`.analysis/gpt-web-origin6-20261213/stage-bullet-cold.log` and the
four strict reports.

## Stage distortion meshes and game audio assets

The stage script's actual 17x25/17x17 constructor calls and game spell
callers identify the distortion mesh family. Both row creation paths use
the game ANM resource at 4C3808 with scripts 51/52 and layers 1B/1C,
register callback 40E520 and retain the mesh at VM+418. The reset and
publication bodies have the corresponding game playfield and VM-layout
evidence. The mesh adapter's original class/TU remains unresolved.

The 46-entry WAV name table and 56-entry sound duplication table identify
game-specific asset initialization. The Front loader and the retained
music-format loader both load ../../bgm/thbgm.fmt and publish manager+1F84.
The game archive preparation uses thbgm.dat. Generic DirectSound and RIFF
helpers remain indeterminate. Two further game-specific owners implement
the collision-counter cap and scene-mode flag protocol. Thirteen origin
decisions are recorded in
`.analysis/gpt-web-origin7-20261213/resource-origin.tsv` and the
resource/extra-resource entry-reference reports.

The static auxiliary-effect and retaliation projectile descriptors supply
additional native entry evidence. The 4A3DDC definition table is used by
40E320, which calls its callback from 40E39F. The 4A3A50 retaliation
descriptor contains 435030/435080 at its spawn/update fields and is passed
by the actual laser and actor clear paths to 433F90. The shot loader's
4A3A2C cell and the 4A3D7C host callback cell identify the target reset
and MBossCard2_at2 actor-spawning effects. Six game-origin decisions have
been recorded. Separately, both CRT floating-point hook cells 4919B8
and 4919BC point to the one-byte RET at 468CD5; four actual thread
startup/exit indirect calls confirm library use, but the precise duplicate
archive symbol is unresolved. Evidence: `.analysis/gpt-web-origin7-20261213/
descriptor-refs.txt` and `descriptor-origin.tsv`.

## ANM child creation and SCPT operand/frame support

The original ANM interpreter's adjacent child-spawn arms at
44BBBE/44BC1E/44BC45 distinguish primary prepend, secondary append and
secondary prepend creation. The ECL position-aware factories use layer8,
including the independently checked ordered 32+192/16 playfield offset.
The SCPT integer destination decoder uses the instruction's reference
bit and negative host virtual slot, while the actual frame opcodes use
the 1000h byte stack's distinct top/frame fields and raw saved-frame
word. The tagged value push and ECL browser manager factory belong
to this format-specific implementation. Ten owners receive new origin
decisions, mostly medium confidence; generic animation list publication,
unreferenced factories, generic stack accessors and the unreferenced
pop copy are not promoted merely because of adjacency. Evidence:
`.analysis/gpt-web-origin7-20261213/anm-vm-origin.tsv` and
`anm-vm-origin-refs.txt`.

## Repeated CRT bodies resolved by original data and callee identities

The repeated getters/setters at 468571, 468D36, 46AAB9, 4764FD,
47650C, 461E00 and 476B8E now have an independent data-symbol anchor:
the actual DIR32 operands agree with relocated references to flsindex,
fastflag, maxwait, app_type, crtheap and pwctype in other pinned,
placed archive sections. The program-path setter at 46DFE0 resolves
to the CRT family but retains narrow/wide ambiguity. The four narrow
_Traits_helper wrappers at 48479E..484816 resolve through their actual
copy/move callees and the VC9 iosfwd overload chain. The complete
_LocaleUpdate destructor has 146 identical vendor symbol candidates,
and three exception cleanup bodies have actual standard RTTI vptrs
and the base exception-destructor destination. These are implementation
origin findings; the precise original emission locations remain open.
No unsupported zero-return hooks or generic getters were promoted.
Evidence: `.analysis/gpt-web-origin7-20261213/resolve-crt-data-origins.py`
and `crt-remaining-refs.txt`.

The remaining game-area equal-size archive scan found 38 candidate
addresses, mostly unresolved generic leaf patterns. Only the three
14-byte buffer-pointer copies at 444A80/444C00/444E80 have a consistent
standard implementation identity across all 60 candidates per entry:
the narrow basic_string _Myptr/c_str family, also present in the pinned
xstring header and adjoining confirmed string owners. Their nominal
member and emission location remain ambiguous. The actual D3DThreadInf
and ThreadInf vtables and RTTI identify 4430C0/4593E0 as scalar deleting
destructors; both ordinary C++ generated-symbol exact proofs were
rechecked, one by a new scoped cold replay. They are compiler exclusions
without removing their exact proofs. The existing validator rule already
supports these generated symbols. Evidence:
`.analysis/gpt-web-origin7-20261213/remaining-header-scan.json`
and `thread-and-string-refs.txt`.

## Replay payload and pause-state protocols

The actual replay writer repeats the retained segment event-count and
total-payload arithmetic, including the 1518h/18A0h cursors and six-byte
events. Its two stream-copy loops corroborate the independent size helpers.
The spell record encoder and validator use the same +90Ch field and
complementary native checksum constants. Pause close state26 is the
complete state19 counterpart except for the state constant and rebased
calls to the same signal worker. The score commit, resume and spell
animation release have original game opcode/menu callers. Eleven origin
decisions distinguish these specific game contracts from generic list
and math helpers. See
`.analysis/gpt-web-origin8-20261213/replay-pause-origin.tsv` and
`state-refs.txt`.

Six related actor and game-frame operations have additional native
evidence: the SCPT main-context reset paired with named-script restart,
the actor tracking pointer/lock protocol, spell and dialogue status
queries, and the registered gameplay draw callback's flag-controlled
renderer-counter clear. Generic intrusive unlinking, deletion adapters
and unreferenced counter clears remain indeterminate. See
`.analysis/gpt-web-origin8-20261213/game-state-origin.tsv` and
`game-state-refs.txt`.

## Retained ECL browser factory call graph

The complete 68-byte owner at 438A30 allocates the 2E4h browser and directly
calls its constructor (438A44), registration (438A50) and failure cleanup
(438A5E). These direct native calls were missed by the initial Ghidra
analysis. The registration operands at 4386A2/4386EF bind the actual
game browser callbacks and priorities. Together with the explicit browser
storage/selection and cleanup of game ANM slots6/5, this resolves the
three lifecycle implementation origins. The original Front scene factory
and the common ending animation-load operation also have direct caller
or complete corresponding-body evidence. Five decisions are recorded in
`.analysis/gpt-web-origin9-20261213/browser-origin.tsv`; the original
call destinations and registration operands were checked independently.

The ANM channel adapters at 44F000/44F080/44F270/44F400/423120 are
called by the actual format interpreter with byte opacity/RGB or scale
operands, designated duration/mode fields and channel-specific timer
initialization. These are medium-confidence format-implementation
origins; the underlying tween evaluators and generic vector operations
remain open. The independent 44AF90 map loader has the original
map-suffix writes and relocates the scriptCount+spriteCount offsets at
document+130. This companion-format adaptation is distinct from generic
disk I/O. See `.analysis/gpt-web-origin9-20261213/anm-channel-origin.tsv`
and `resource-refs.txt`.

The retained synchronous ANM loader at 454140 now has a source mapping and
medium-confidence format origin from its actual creation/advance call
destinations and busy cursor protocol. The separate 4450E0 positive-count
allocation wrapper has the same unsigned overflow test, native bad_alloc
ThrowInfo/vtable and operator-new call as the adjacent verified narrow
string allocation implementation at 445050, consistent with the pinned
VC9 xmemory template. Classify the latter as library at medium confidence,
without claiming a unique original template emission site.

## Retained constructor bodies corroborated by actual game factories

The independent constructor entries at 406180, 408390, 40BCC0, 4288E0
and 4356B0 preserve the corresponding complete inlined construction
operations in the native stage-auxiliary, bullet-manager, spell-stage,
Front and replay factories. The comparison keeps all constructor
arguments, actual member-construction call destinations, array
strides/counts, explicit full-object clears and singleton stores.
Only the standalone save/return and the position of the real cdecl
cleanup differ where noted. Both replay factory copies independently
corroborate the 4356B0 operation. These are medium-confidence authored
game constructor bodies, not a claim that the automatic member-array
iterators are authored. The standalone entries still lack established
incoming references and independent exact source proofs. Evidence:
`.analysis/gpt-web-origin10-20261213/constructor-counterparts.py`.

The existing BulletInf, SecondarySpellStageOwned and FrontInf constructors
also produce the independent retained bodies at 408390, 40BCC0 and 4288E0
when their complete real member-construction contexts include independent
placement-new callers. Their full extents (54, 61 and 58 bytes) and all
14 native fields pass scoped cold strict comparison. No existing source
or factory recipe changed. These proofs concern the existing genuine
constructor bodies, including the automatic array construction in the
bullet and spell owners, not an authored replacement for the compiler's
array iterator. The replay constructor counterpart remains source-unmapped.
Evidence: `.analysis/gpt-web-origin10-20261213/retained-constructors-cold.log`
and the three constructor strict reports.

## Specific scene factories, input and dialogue protocol

Twelve further owners have independently checked native call destinations
and explicit game state operations. These include the player, popup,
leaderboard, hint and screen-effect factories; ordered game scene teardown;
the HUD slot27 cleanup and game actor-master reset; and the replay input
repeat and dialogue text contracts. The text decoder's byte key77h, step7
and increment10h and the input thresholds8/26 were checked in the original
instructions. Generic device polling, animation geometry, allocation
primitives and container helpers remain unresolved. Evidence:
`.analysis/gpt-web-origin10-20261213/game-factory-protocol-origin.tsv`
and `lifecycle-refs.txt`.

## Retained ending and SCPT program lifetime

The ending construction operation at 40EC60 exactly equals the 39-byte
inlined initialization at 40F08F. The SCPT program constructors at 40FFC0
and 410D20 share the 1098h clear and two tail fields with the actual
derived program allocation at 410C05. Both native program vtables use
the established format loader; the derived vtable also names the ANIM
extension and file-load operations. The 40FFF0 base destruction body
corresponds to the inline table cleanup at 410F65, with only the rebased
free call differing. The original replay selection page installs 43DD80
as its loader callback at 43DE8D. These five origin confirmations use
actual game-object/format context, not the presence of a compiler symbol
or a generic allocation pattern. The independent constructor entry
callers and precise original TU partition remain unknown. Evidence:
`.analysis/gpt-web-origin11-20261213/lifetime-counterpart-origin.tsv`.

The retained replay-record constructor at 4356B0 now has an independent
exact source proof. The actual ReplayRecordCompleteStorage class was
extracted from the factory's anonymous namespace into a shared header
without changing its construction operation. Two placement-new callers
retain the complete original ESI-receiver constructor: eight stage-link
members through the real EH array iterator, then the full 2DCh clear.
All 45 bytes and four native fields pass cold replay. All eight affected
pre-existing exact units in seven contexts also passed, including the
playback factory and both wide menu/game contexts. Evidence:
`.analysis/gpt-web-origin11-20261213/replay-ctor-final-strict.json`,
`replay-ctor-cold.log` and `replay-affected-*.log`.
