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

The complete owner now matches all **363 bytes, 130 instructions and seven
address fields** under cold VC9 RTM `/O2 /Ob1 /EHsc /GL`, with the real entry
constructor/destructor and the ordinary-COFF caller preserving its three-stack-
argument/RET12 boundary. Canonical unit: `parse-pbg-directory-entries`.
The strict primary proof is
`.analysis/parse-pbg-directory-entries-standard-loop-strict-20261202.json`.
The owner-qualified `eh_static` binding authenticates the handler address at
offset +3; it does not separately compare the handler's machine-code body.

Four ordinary source choices recover the native layout. Use `strlen + 1` for
both scans and guarded `strcpy` for the copy. Advance the input by four after
each metadata word. Keep a local input cursor, letting the original data
argument die before the loop. Finally, use a signed ascending `for` index
bounded by `static_cast<int>(count)`. VC9 converts that loop to the native
stack countdown, reloading count through ECX before replacing EBP with the
record cursor. That reload also restores the compiler's two loop alignments.
The earlier literal scans emitted 341 bytes; standard scans alone gave 347,
stepwise metadata gave 351, and the local cursor fixed the array/EH stack
slots. A source countdown still emitted 351 bytes; the ascending loop closes
all remaining differences. The complete diagnostic is
`.analysis/pbg-entry-parser-count-ascending-20261202-full-replay-20261201.json`.

The seven fields are the compiler EH-handler address, security cookie,
allocation call, real entry destructor/constructor addresses, CRT EH vector
constructor call and malloc. The allocation binding names the default array
allocator and targets the common allocation implementation at 0x45FCE4.
Pinned `libcmt.lib`'s `new2.obj` preserves the cdecl argument and result and
only tail-forwards `operator new[]` to scalar `operator new`; its frame is
balanced before the jump and it adds no allocation behavior. The target
implementation is independently identified as `new.obj`. The archive SHA-256
is `bd8fe9fa475deb84014af41870182b447bb969c91661d7012ae8d1b26bb6a86c`.
The original linker layout remains unknown.

Cold replay of the changed parser and its four actual exact consumers passes
five units in three contexts:
`.analysis/pbg-entry-parser-affected-cold-20261202.log`. Current strict reports
use `.analysis/UNIT-standard-loop-strict-20261202.json`.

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
