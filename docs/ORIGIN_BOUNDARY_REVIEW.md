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
