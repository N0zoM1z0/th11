# Native Pbg resource-session owner (2026-11-12)

The original TH11 v1.00a executable places a small Pbg file/resource-session
lifecycle at `0x4415A0..0x44172C`. The 0x10-byte session has four physical
DWORD fields (+0, +4, +8, +C). Its nominal original C++ class and translation
unit remain indeterminate; the concrete Pbg::File and Pbg::ResFile vtable
references in the adjacent functions do not establish that the session itself
uses either class name.

## Exact 16-byte constructor

Direct original Ghidra review establishes the **complete 16-byte** owner
`0x4415A0..0x4415AF`: `MOV EAX,ECX`, `XOR ECX,ECX`, four separate DWORD
zero stores and plain `RET`. The next function starts at `0x4415B0`; the
constructor also has an EH constructor-vector DATA reference and no foreign
interior entry. Natural C++ four-member initialization in
`src/PbgResourceSessionCtor.cpp` reproduces all **16/16 original bytes**
under the pinned VC9 RTM `/O2 /Ob1 /Gy /MT /Isrc` profile, without
relocations or any manually encoded instructions. The independent canonical
`pbg-resource-session-constructor` unit requires the exact entire body and
strict cold replay, not just matching size or semantics.

## Neighboring larger owners

The 10-byte destructor adapter (`0x4415B0`) forwards to the 109-byte
resource cleanup (`0x4416C0`), while 134-byte `0x4415C0` and 101-byte
`0x441650` open Pbg::File and Pbg::ResFile variants. They own memory,
stream state and failure cleanup and require their own reconstruction and
verification. This constructor's exactness does not imply theirs.

## Full 134-byte File and 101-byte ResFile opening owners

`OpenPbgFileSession` (`0x4415C0..0x441645`) is the entire native **134-byte**
File-mode owner. It first releases any prior session, traces the requested
name through the original `0x441C80` trace boundary, allocates the 12-byte
Pbg::File object (vtable `0x4964EC`), stores it in session `+0xC`, loads the
directory through the real `0x441910` helper, duplicates the name using
`0x441BD0` and calls the stream's virtual open method with mode at `0x496544`.
Failure traces again and tears down the session. It has eight native calls.
The initial source emitted 143 bytes in normal COFF and 136 in its scoped
`/GL` source family. The complete owner now has the primary exact proof below.

`OpenPbgResFileSession` (`0x441650..0x4416B4`) is the separate **101-byte**
ResFile-mode owner. It follows the same release/parse/name-copy sequence,
but allocates a 16-byte Pbg::ResFile object (vtable `0x496614`, remaining
fields initially zero) and returns success without a virtual file-open call.
Initial normal COFF emitted 106 bytes; the scoped `/GL` candidate had 99
bytes and all five native calls. The complete owner is now exact, as below. These two complete source owners
are maintained in `src/PbgResourceSessionOps.cpp` and independently bounded
rather than represented by stubs or fabricated register moves.

## Exact 109-byte session release and 26-byte directory destructor

The larger `ReleasePbgResourceSession` at `0x4416C0..0x44172C` performs the
actual cleanup: optionally logs and frees a temporary buffer, clears its
slot even on the empty path, conditionally destroys/free's a vector of
**16-byte Pbg directory entries** with the genuine C++ EH vector destructor
iterator, optionally calls the stream's virtual deleting destructor at vtable
`+0x1C`, and clears all session fields. The native function has **109 bytes,
44 instructions and five calls**. Its current natural C++ source compiles to
109/109 under a real dynamic session `/GL` caller. The only initial differences
were two final ordinary zero stores scheduled in reverse order by VC9;
sequencing the two independent source assignments in the other order restores
native `MOV [ESI+4],EDI` before `MOV [ESI+0xC],EDI`, without `volatile`,
dummy accesses or machine-byte patches. Canonical `pbg-resource-session-release`
checks the full 109-byte primary-TU owner and six actual fields: original
trace data and call, CRT free, directory-entry destructor, EH vector iterator,
and array delete. The original private ESI receiver and function behavior
are preserved by the linked context.

The `PbgResourceEntryView` destructor at `0x441C00..0x441C19` is a separate
**26-byte** owner, also reconstructed. It frees the entry's optional filename
and clears the name only when a free occurred; putting the clear outside the
null guard changes one byte of the native conditional jump. Its sole native
REL32 field calls CRT free at `0x45FC3B`. The natural C++ member destructor
matches all 26 bytes under pinned normal COFF and serves as the exact element
destructor callback used by the larger session.

The adjacent 10-byte session destructor at `0x4415B0` initially compiled
to a five-byte tail jump instead of the ESI-save/CALL/restore sequence. It
now has the complete primary proof below. Scoped proof is retained in
`.analysis/probe-pbg-resource-session-ltcg-20261112.log` and
`.analysis/probe-pbg-109-store-order-20261112.log`.

## Path duplication and original no-op trace hook

The path duplicator at 0x441BD0 is now complete linked exact. Standard
`malloc(strlen(source) + 1)` followed by guarded `strcpy` emits the native
47-byte, 24-instruction owner under VC9 RTM `/O2 /Ob1 /GL`. It preserves the
pathname in private EDI, uses the native scan/subtract/increment length
sequence and copies forward through a separate cursor. The prior manual
loops gave 44 bytes in their scoped linked context. The ordinary stdcall
source and corrected independent stdcall probe require no register annotation.
The sole REL32 field at +17 resolves to malloc at 0x460192. The strict cold primary
proof is `.analysis/pbg-path-standard-primary-strict-20261202.json`; its generic
string-copy role leaves origin indeterminate.

The traced `0x441C80..0x441C80` entry is independently reviewed as a genuine
**one-byte `RET`** with no reads/writes or side effects, not an imagined
printf-style logger. It has incoming calls from the File open/cleanup and
other Pbg resource paths. `src/PbgResourceTrace.cpp` defines this exact
no-op function with the original variadic call shape; pinned VC9 normal COFF
emits the identical single-byte owner without relocations. The canonical
`pbg-resource-trace-noop` unit cold-replays that byte and leaves the larger
134/101-byte owners' separate nonexactness intact.

Bounded experiments with the genuine newly sourced path copier and Pbg entry
destructor included in `/GL` are retained in
`.analysis/probe-pbg-real-file-helpers-20261112.log`. Those experiments did
not improve the 134-byte File or 101-byte ResFile owners, and linking the
trace no-op into their producer would remove native calls, so the canonical
109-byte cleanup continues to use its real opaque trace boundary.

## Narrowed path-copy ABI experiment (2026-11-13)

The original 47-byte `DuplicatePbgResourcePath` carries its input in a private
EDI register and exits with ordinary `RET`. Independent normal-COFF
`__cdecl`, `__stdcall` and `__fastcall` source views were tested with manual
length scanning, `strlen`, pointer-delta copying and indexed copying. The
fast-call/pointer-delta alternative can preserve the 47-byte *length* in
isolation but does not match the original receiver bytes. Linking it with
the actual File/ResFile session caller yields 44 bytes, still nonexact.
No non-native ABI is promoted into the maintained source. The bounded
experimental dynamic caller is preserved as
`probes/pbg-resource-path-context.cpp`, with supporting diagnostic evidence
in `.analysis/probe-pbg-path-private-abi-20261113.log` and
`.analysis/probe-pbg-path-real-caller-20261113.log`.

## Owned stream reload restores the version-loader boundary

OpenPbgFileSession must reread `self->stream` after directory loading and
pathname duplication before calling the virtual open method. The native
0x44161A load establishes this ownership behavior. Keeping the allocation
in a local across both calls instead holds a stream pointer in EDI, displaces
the pathname and changes the caller's private register boundary. The native
incoming session is ECX and pathname EAX, saved internally in ESI and EDI.

With this reload and the real standard path helper, the 174-byte archive/version
caller now passes complete cold primary replay of 15 fields. Its negative
missing-version branch preserves native error/return placement. A member-method
prototype alone leaves the old Pbg code size unchanged; retain the ordinary
source interface and correct its actual memory accesses. A shared error-pointer
form also retains different save/return placement. Failed controls are
`.analysis/runtime-version-data-member-trial-20261202.log` and
`.analysis/runtime-version-data-branch-trials-20261202.log`.

Before the directory fix, the complete release-family contribution was
132/134 bytes and 11 fields. The real path/directory/cipher context gave
135/134 bytes: extra directory-call argument setup shifted later branches. Complete comparisons are
`.analysis/pbg-open-owned-reload-canonical-20261202-full-replay-20261201.json`
and `.analysis/pbg-open-real-standard-path-20261202-full-replay-20261201.json`.
The path helper still agrees as a complete support contribution in that real
parent context: `.analysis/pbg-path-real-parent-20261202-full-replay-20261201.json`.

That owned-stream checkpoint passed seven affected exact owners in six cold
contexts, 163 seconds:
`.analysis/pbg-owned-stream-affected-cold-20261202.log`. The newly exact
version and path owners have their own cold primary proofs. The resource
callback's canonical context now includes its real version loader. See
[version loading](RUNTIME_APPLICATION.md#complete-archive-and-version-loading).

## Complete File opener with the real directory loader

OpenPbgFileSession at 0x4415C0..0x441645 is now complete primary exact:
134 bytes, 48 instructions, eight calls and eleven fields. The source remains
ordinary fastcall C++; the real directory loader restores its native ESI
session/EDX pathname input and removes the extra argument setup in this caller.
The opener's incoming ECX session/EAX pathname and saved ESI/EDI values now
also agree. Preserve its owned-stream reload before virtual open and the real
standard path duplicator. The directory, cipher, decoder and entry parser
are linked from their actual source, with the reviewed parser stack boundary.

Strict proof: `.analysis/pbg-file-directory-primary-strict-20261202.json`;
cold producer: `.analysis/pbg-file-directory-primary-cold-20261202.log`.
The directory's separate primary proof is
`.analysis/pbg-directory-owned-primary-strict-20261202.json`.
The 101-byte ResFile sibling now has its native size and six fields, with
only its constructor's vtable publication moved before three zero slots:
`.analysis/pbg-resfile-directory-support-20261202-full-replay-20261201.json`.
The constructor publication change below now closes those 18 bytes. The
entry parser remains a separate open owner.

## Complete ResFile opening and session destruction

OpenPbgResFileSession at 0x441650..0x4416B4 is now complete primary exact:
101 bytes, 36 instructions, five calls and six fields. Initialize its three
zero slots before publishing the vtable. Putting the pointer first produced
the same body size with an 18-byte store-order mismatch. The physical proxy
now reproduces the observed publication without assigning an original class
hierarchy. The real directory/path/cipher/parser context retains all other
native fields and private arguments.

DestroyPbgResourceSession at 0x4415B0..0x4415B9 is also complete primary exact:
ten bytes, five instructions and one release-call field. An ordinary-COFF
caller preserves the native ECX member input. The actual destructor remains
/GL and naturally saves ESI, calls its private-ESI release, restores ESI and
returns. Without that boundary its input could specialize to ESI and its body
tail-jump directly to release. This preserves observed ABI, not original TU
partition. Both probes call the maintained interfaces without register
annotations.

Strict current proofs are
`.analysis/open-pbg-resfile-session-resfile-publication-strict-20261202.json`
and `.analysis/pbg-resource-session-destructor-resfile-publication-strict-20261202.json`.
The unchanged exact File opener and directory loader pass in the same
checkpoint. All twelve affected exact units pass nine cold contexts in
209 seconds: `.analysis/pbg-resfile-publication-affected-cold-20261202.log`.
Their strict reports use `.analysis/UNIT-resfile-publication-strict-20261202.json`.
Private controls are `.analysis/pbg-resfile-publication-trial-20261202.log`
and `.analysis/pbg-session-destructor-boundary-20261202-full-replay-20261201.json`.
