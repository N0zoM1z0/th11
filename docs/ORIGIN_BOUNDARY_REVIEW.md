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
