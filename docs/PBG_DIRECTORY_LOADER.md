# TH11 Pbg THA1 directory loading (2026-11-13)

The native `0x441910..0x441A5F` is a substantial **336-byte** resource
directory loading owner shared by the File and ResFile session open paths at
`0x4415C0` and `0x441650`. Its complete original boundary, 15 calls,
returns, success/failure control flow and absence of foreign interior
references were reviewed in the hash-pinned Japanese TH11 1.00a mapped PE
using Ghidra.

## Maintained natural C++ owner

`src/PbgDirectoryLoader.cpp/.hpp` now implements the complete resource
lifetime. The session is the four-DWORD `PbgResourceSessionView`; its stream
pointer is at +0xC. The loader calls the real stream vtable Open at slot 0,
reads a 16-byte `THA1` header via slot 2, applies the first byte transform
with original key `0x1B`, step `0x37`, block 16 and limit 16, and checks
magic `0x31414854`. The encoded directory offset, packed length and entry
count are adjusted by their original constants (`0x075BCD15`,
`0x3ADE68B1` and `0xF7E7F8AC`).

It then uses the virtual size and seek operations at slots 5 and 6 to read
the packed directory from the end of the physical file. That buffer is
allocated with the real CRT allocator, transformed with the second native
key/step/block (`0x3E`, `0x9B`, `0x80`), decoded through the existing full
472-byte `DecompressArchiveData` owner, and handed to the separately bounded
363-byte directory-entry constructor `0x441A60`. On success both temporary
buffers are freed and the session owns the returned 16-byte entry array.
On failure the original stream's virtual deleting destructor at slot 7 is
called with flag 1 and the session stream pointer is cleared. The original
caller does not add defensive checks for archive filename or header bounds;
the maintained source preserves those boundaries rather than replacing the
path with an invented no-op.

## Initial compiler gaps

The natural VC9 RTM normal-COFF candidate is **370/336 bytes**. Five scoped
`/GL` producers (`opaque`, real File/ResFile parent, cipher, decoder, and
all real child owners) generate a complete **380-byte primary code function**
with all **15 original calls** but different register, header stack-frame
and private cipher-key AL arrangements. These were non-exact candidates; the complete owner now passes the cold
primary proof described below.
The reproducer is `.analysis/probe-pbg-directory-loader-ltcg-20261113.py`
with a checked-in dynamic producer
`probes/pbg-directory-loader-context.cpp`.

The next substantial downstream owner is the 363-byte `0x441A60` heap
constructor/decoder for directory entry arrays. Reconstructing that owner
remains a separate non-exact owner after the parent's complete proof.

## Strict exact 9-byte entry constructor (2026-11-13)

The large directory array parser's VC9 EH vector constructor references a
previously omitted **9-byte** member at `0x441C70..0x441C78`. Direct original
Ghidra review finds `MOV EAX,ECX`, a DWORD zero store to `this+0`, and `RET`,
with genuine CC padding on both sides. The source
`PbgResourceEntryView::PbgResourceEntryView()` in
`src/PbgResourceEntryCtor.cpp` resets **only** the filename pointer, leaving
the three metadata words for the parser. Pinned normal-COFF VC9 produces the
complete **9/9 original bytes** and no relocations; canonical
`pbg-resource-entry-constructor` strictly replays the whole function. The
paired 26-byte entry destructor remains independently exact.

## Complete 363-byte directory entry construction and parsing owner

The downstream **363-byte** function `0x441A60..0x441BCA` is now represented
by complete natural C++ in `src/PbgDirectoryEntries.cpp/.hpp`. It allocates
`count + 1` physical 16-byte `PbgResourceEntryView` elements using real
`new[]` array cookies, native overflow handling and C++ EH member
construction. The two actual member callbacks are separately reconstructed:
`0x441C70` is an independently strict **9/9-byte** constructor which clears
only the name pointer, and `0x441C00` is the existing strict **26/26-byte**
destructor which frees a non-null name. The parent consumes these real member
lifetimes rather than synthesizing an exception-frame stub.

Each record in the unpacked directory begins with a NUL-terminated name.
The parser scans its length, allocates/copies it when possible (a failed name
allocation leaves the name null but does not abandon the record), scans the
length a **second time** and computes the original **signed modulo-4** name
alignment. Three following DWORD metadata values are copied into the record
at offsets +4/+8/+C, then the cursor advances to the next source record.
The extra sentinel at `entries[count]` stores the physical trailing offset
in field +4 and clears the uncompressed-size field at +8. The array is
returned to the 336-byte loader, which takes ownership of it.

A first isolated VC9 RTM source had **295/363 bytes**; restoring the two
literal name scans, signed alignment, source-pointer countdown loop and
16-byte entry stride produces **341/363 bytes, 126/130 native instructions
and three native calls** in ordinary COFF and genuine `/GL` variants.
Several more arithmetic and metadata-pointer refactorings produced 343–346
bytes but moved more native register bytes away from equality, so the
341-byte source is retained. The remaining mismatch is mainly the private
EH stack slot and name-copy register scheduling. The parent 336-byte loader is now exact; this parser and both member
functions retain their separate evidence scopes.
Scoped diagnostics: `.analysis/probe-pbg-directory-entries-loops-20261113.log`,
`.analysis/probe-pbg-directory-entries-refine-20261113.log`, and
`.analysis/probe-pbg-directory-entries-final-20261113.log`.

## Complete 336-byte directory loader

LoadPbgSessionDirectory at 0x441910..0x441A5F now passes complete cold
primary replay under VC9 RTM `/O2 /Ob1 /EHsc /GL`: 336 bytes, 126 instructions,
15 calls and ten address fields. Retain a fresh read of session+0xC for each
virtual stream operation. The first local pointer only supports the initial
null test. Leave the 16-byte header uninitialized until Read and initialize
the decoded pointer at function entry. After Seek, snapshot the compressed
length into a scalar for allocation, Read, the second cipher and decompression.
That immutable buffer-length snapshot restores EBX, the decoded stack slot
and the complete native 0x14-byte local frame.

The isolated changes explain the earlier gap: header/decoded lifetime alone
gives 353 bytes; stream rereads alone give 358; both give 345. The packed-length
snapshot gives 337 bytes, with only the parser call's data argument different:
MOV ECX,EBX instead of PUSH EBX. The target visibly pushes tail offset, count
and data at 0x441A00..0x441A02; its parser returns with RET12. An ordinary-COFF
caller of the existing stdcall parser preserves that three-stack-argument
boundary. The real parser remains /GL; this producer makes no assignment of
an original TU partition. Independent cipher/decompress inputs also retain
the native downstream arguments. All remaining bytes and fields then agree.

Evidence: `.analysis/pbg-load-directory-review-20261113.txt`,
`.analysis/pbg-directory-owned-trials-20261202.log`,
`.analysis/pbg-directory-packed-length-20261202-full-replay-20261201.json`,
`.analysis/pbg-directory-parser-boundary-20261202-full-replay-20261201.json`,
`.analysis/pbg-directory-owned-primary-cold-20261202.log` and
`.analysis/pbg-directory-owned-primary-strict-20261202.json`.
The unchanged File-mode opener also becomes complete primary exact with this
real directory body: [File proof](PBG_RESOURCE_SESSION.md#complete-file-opener-with-the-real-directory-loader).
Only these new owners' contexts changed; no existing exact context previously
compiled PbgDirectoryLoader.cpp.
