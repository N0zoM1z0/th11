# Pbg resource lookup and file loading (2026-11-13)

The Pbg::ResFile object and resource lookup family lie immediately after
`ResolvePbgDiskPath` in the original Japanese TH11 v1.00a binary. The Pbg
resource object is 16 bytes, with a vtable plus three additional DWORDs.
The table at `0x4C3C48` stores 16-byte resource descriptors, and the resource
count is held at `0x4A8ED0`. Original class names and translation-unit
ownership remain indeterminate.

## Exact 31-byte ResFile deleting destructor

The complete native `0x442090..0x4420AE` publishes the base IFile vtable
`0x496514`, conditionally deletes storage when the stack deletion flag has
bit 0 set, returns `this` in EAX and exits with `RET 4`. A natural C++ member
method in `src/PbgResFileDeleting.cpp` compiles under pinned VC9 RTM to
**all 31 original bytes** without register directives or byte patches.
Canonical `pbg-resfile-deleting-destructor` verifies two independently
reviewed fields: DIR32 at +0xA to the IFile vtable and REL32 at +0x12 to
scalar `operator delete` `0x45FD49`; there are no mismatches.

The neighboring full resource lookup (`0x4420E0`, 203-byte span), resource
read (`0x4421E0`, 218 bytes), and size lookup (`0x4422C0`, 202 bytes) have
separate native bodies; the complete read and size APIs are now exact, as below.

## Exact 203-byte resource-name normalization and record lookup boss

The full original `0x4420E0..0x4421AA` takes the requested pathname in ECX,
locates the first `/`, makes an unchecked local 260-byte NUL-terminated copy,
and substitutes the literal five-byte `.dat\0` suffix at the slash if one
was present. It then walks the 16-byte directory entries rooted at
`0x4C3C48`, stopping at count `0x4A8ED0`, and performs an inline strcmp-like
byte comparison of every entry's name against the normalized path. It
returns the physical entry pointer, or null when no match exists.

The natural C++ function in `src/PbgResourceLookup.cpp` has now reached
**203/203 native bytes** under pinned VC9 normal COFF. Two details were
important: the suffix offset is computed as `(slash ? slash+1 : filename) -
filename - 1`, and the buffer copy uses a source cursor and destination
index instead of two unrelated object pointers. The 4-byte suffix word and
last byte are loaded into ordinary locals before calculating the destination
pointer, which restores native ECX/EDX/EAX allocation without any custom
register directives or code injection.

The original Ghidra function reports 200 instruction bytes plus a native
**three-byte `LEA ECX,[ECX]` alignment NOP at 0x44215D..0x44215F**, which
has been independently decoded and is included in the exact 203-byte
comparison. The only incoming code references to the interior loop target
are from within this same function. The canonical strict COFF unit
`pbg-resource-record-lookup` binds all **seven independently reviewed
fields**: security cookie `0x4A2088`, `strchr` `0x4604A0`, `.dat` suffix
`0x496534` plus +4, count `0x4A8ED0`, entry table `0x4C3C48`, and
`__security_check_cookie` `0x45FC2C`. The full cold replay reports zero
byte differences. This is exact code generation for this 203-byte boss,
without claiming the complete Pbg archive manager has been reconstructed.

## Exact 51-byte per-archive decompressed size owner

At `0x441890..0x4418C2`, a separate native member walks a selected archive's
16-byte entries and compares the requested basename using `_stricmp`. It
returns the matching entry's uncompressed size at +8 or zero when no entry
matches. The full 51-byte body includes the original one-byte alignment NOP
at `0x44189F` and a single `_stricmp` call at `0x4418A4`.

The maintainable `GetPbgArchivedResourceSize` in
`src/PbgArchivedResourceSize.cpp` uses a real `ArchiveStateView` and ordinary
C++ loop. Standalone compilation did not recover the original private EAX
archive / EBX filename convention. When `src/ArchiveLookup.cpp` participates
in the genuine dynamic VC9 `/GL` producer, the compiler emits **51/51 native
bytes**, 28 native instructions and exactly one independently bound REL32 at
+0x15 to `_stricmp` `0x4616F8`. Canonical `pbg-archive-resource-size` verifies
the complete public PDB/MAP primary-TU contribution and all bytes without
masked differences. The larger 202-byte resource-size API that calls this
function now also has its complete primary proof below.

## Complete 218-byte resource read and 202-byte size APIs

The two real outward-facing Pbg resource APIs now have maintainable natural
C++ source in `src/PbgResourceApis.cpp`; neither is a placeholder or an
isolated wrapper disconnected from the already reconstructed lower layers.

**ReadPbgResourceByName** (`0x4421E0..0x4422B9`) is now complete primary exact:
**218 bytes, 70 instructions, seven calls and eleven address fields**.
It resolves mounted archives first, then passes the basename to the real
300-byte ReadArchivedFile. The disk branch constructs a real local 12-byte
Pbg::File, opens it in mode `"r"`, obtains its Win32 size, invokes the 145-byte
ReadWhole and closes the handle through C++ destruction.

**GetPbgResourceSizeByName** (`0x4422C0..0x442389`) is independently complete
primary exact: **202 bytes, 71 instructions, six calls and ten fields**.
Its mounted branch calls the 51-byte GetPbgArchivedResourceSize with private
EAX archive/EBX basename. Its disk branch constructs, opens, sizes and destroys
the same local File object.

A real inline constructor places the three initial field stores before EH
state zero is registered. The old trivial object plus initialization helper
registered cleanup before those stores. Making the actual destructor available
inline restores the normal-path derived-vtable store and conditional CloseHandle.
The shared body retains its handle/access clear and base-vtable transition;
VC9 removes those final dead stores for the local object. Its independent
46-byte destructor and 66-byte deleting entry remain exact.

The common inline PbgFileSizeFromHandle operation supplies each API's observed
inlined GetFileSize test/call and the separate Size method's 21-byte body.
Moving an unused Size member definition into the header alone stopped its
standalone COFF symbol from being emitted. Sharing the small operation keeps
both the inlined paths and the existing complete owner available.

The original dynamic context plus the now-exact Open boundary gave 189/218
and 179/202 bytes. Inline construction/destruction and size recovery gave
218 bytes with one differing byte, and 202 with none. That last byte was
ReadWhole's input: private ESI instead of native ECX. The ordinary-COFF caller
in `probes/pbg-lowlevel-readwhole-boundary.cpp` preserves the reviewed virtual
ECX this/stack limit/RET4 interface; the real ReadWhole and both APIs remain
`/GL`. All remaining bytes then agree. Complete diagnostics:
`.analysis/pbg-resource-read-shared-size-20261202-full-replay-20261201.json` and
`.analysis/pbg-resource-size-shared-size-20261202-full-replay-20261201.json`.

The read unit's eleven fields bind its owner-named EH handler at 0x48A2A8,
security cookie, FindPbgResourceRecord, strchr, ReadArchivedFile, File vtable,
read mode, Open, GetFileSize, ReadWhole and CloseHandle. The size unit's ten
fields use its own handler at 0x48A278 and GetPbgArchivedResourceSize, omitting
ReadWhole. The `eh_static` bindings authenticate the owner-qualified handler
addresses; separate handler-code exactness remains open.

Canonical units are `read-pbg-resource-by-name` and
`get-pbg-resource-size-by-name`. Strict cold reports use
`.analysis/UNIT-local-file-inline-strict-20261202.json`.
All eighteen affected exact units pass eight cold contexts:
`.analysis/pbg-resource-inline-affected-cold-20261202.log`.
The shared header is the reason for that affected scope; no unrelated cohort
was rebuilt.

Direct hash-attested Ghidra review confirms both full contiguous owners,
callers, six following CC bytes and no foreign interior entry:
`.analysis/pbg-resource-apis-review-20261202.txt`.
Independent complete PE decode: `.analysis/pbg-resource-apis-native-20261202.txt`.
Earlier isolated and five-scope producer trials remain in
`.analysis/probe-pbg-resource-apis-ltcg-20261113.py` and its log.
