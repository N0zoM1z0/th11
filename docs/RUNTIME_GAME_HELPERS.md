# Game draw counters, clock and shared filename

Five complete helpers in `RuntimeGameHelpers.cpp` reproduce 187 bytes under
VC9 RTM `/O2 /Ob1 /EHsc /GL`: renderer-counter reset at0x420810 (35 bytes),
game draw callback at0x420850 (43), direct counter clear at0x420B50 (32),
two-word clock advancement at0x420B70 (12) and filename replacement at0x420900
(65). Their six address fields and full primary-TU PDB contributions pass
strict comparison and a five-unit cold replay in one small context.

The draw callback skips all stores when GameInf flag2 is set. Otherwise the
three reset entries clear renderer offsetsA4/A8/A0/AC in that order. Taking
the callback address in a chain node preserves its native ECX interface;
calling it only directly lets LTCG choose EAX. The filename helper clears
g_SecondaryProgramFilename, appends its input and returns the shared buffer.
Returning `strcat` directly changes the compiler's pointer bookkeeping;
an explicit buffer return restores all 65 bytes.

The adjacent position conversion at0x4208B0 has complete natural source:
a persistent vector with a no-op constructor, x+32+192, y+16 and unchanged z.
All 69 bytes and 15 instructions are exact (2026-12-14). The object and its
initialization guard have no MAP symbol under `/GL`, so their six address
fields use the `private_data` lane from [LINKED_ORACLE](LINKED_ORACLE.md):
both live in primary-object `.bss` contributions (12 and 4 bytes) and keep one
delta to the original `0x4C9AB0..0x4C9ABF`. The three `__real@` constants
bind by name.

Direct Ghidra reviewed the complete0x420810..0x420B7B span; independent PE
scans reviewed each body's returns, adjacent bytes and references. No foreign
interior entry or owned table was found. Only the draw callback and position
conversion have incoming references; the original nominal roles of the other
helpers remain unknown. Private evidence is in
`.analysis/runtime-game-helpers-review-20261130.txt`,
`.analysis/runtime-game-helpers-extents-20261130.txt`,
`.analysis/runtime-game-helpers-callback-build-20261130.log` and
`.analysis/runtime-game-helpers-cold-20261130.log`.
