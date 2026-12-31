# VC9 linked-function Oracle

The first accepted linked unit is `poll-joystick-buttons`, a complete267-byte
TH11 function. Its pinned VC9 `/GL` cold build produced matching PE, linker
MAP and PDB evidence; all thirteen independently reviewed fields replayed
with zero byte differences. No earlier exact unit was rebuilt to validate it.

This lane compares complete public code contributions from the primary
maintained translation unit. It does not establish the original game's TU
partition, original normal-COFF/LTCG ownership, complete data ownership or a
native game build. Owner-qualified compiler-generated EH **address fields** now have
a narrowly authenticated acceptance path; arbitrary static owners,
split contributions and separately owned EH-handler **code** remain
outside this lane.

## Cold construction and provenance

`build-match-unit.py` dispatches by explicit artifact kind. A `linked-pe`
context requires exactly one `/GL` switch, one entry, a bounded build output
directory, and declared primary/support source profiles. Quoted local includes
are recursively hashed. Selected normal support sources remain normal COFF;
profile overrides cannot silently remove `/GL` from an LTCG source.

`ltcg_link.py` uses the pinned VC9 compiler/linker, existing Wine/Xvfb wrapper,
single CPU affinity, nice10 and shared serialization lock. It cold-removes
prior outputs and links with fixed nonincremental `/LTCG` options, no default
libraries, no identical-code folding, and explicit PE/MAP/PDB outputs. The
requested entry must resolve to real maintained executable code with matching
MAP/PDB ownership. An unresolved entry cannot acquire a data anchor.

Unresolved dependencies receive distinct0x1000-byte zero data anchors and an
explicit alias response file. These preserve symbolic address bindings in a
non-runnable diagnostic image; they do not implement the game dependencies.
The retained source declarations supply their calling conventions. No target
instructions are embedded or patched into generated code.

The receipt binds the target identity, compiler/linker component hashes, tool
lock, producer/wrapper scripts, complete source/header/profile context, every
compiled object, PE, MAP, PDB, and optional anchor artifact family. Inputs are
checked before and after compilation. A failed build leaves no current
receipt; changed sources, headers, profiles, tools, producers or output bytes
invalidate the receipt.

## Complete ownership and field replay

`compare-linked-function.py` requires the current receipt and pinned Capstone
decoder. It verifies the original executable's full SHA-256/size and the
reviewed target span/source row. Candidate PE, MAP and PDB timestamps, image
base, CodeView GUID and ages must agree.

The selected symbol must have one complete PDB contribution whose full size
equals the target owner. MAP and PDB must identify the primary source object
in its producer directory. Duplicate modules, overlapping contributions,
multiple same-start symbols, interior public entries and nonexecutable owners
are rejected. A shorter `compare_size` is not supported.

The decoder enumerates every PE HIGHLOW field and every decoded relative
control transfer leaving the contribution. All bytes must be decoded, covered
by authoritative PE fields, or belong to a bounded byte selector near the end
of the contribution. The selector requires the observed CMP/JA/MOVZX/JMP
sequence, matching bound and index registers, relocated selector/table
addresses, a complete adjacent relocated pointer table and no edge bypassing
the guard or remap. If other tables follow, they must account for the entire
suffix after NOP alignment, with a bounded indexed jump and relocated local
cells for each table. Decoded branch operands inside the selector are not
fields; its literal bytes still compare unchanged. No caller-supplied data
span is accepted.
The manifest must declare exactly that field set, with no overlap or
unsupported selectors. Ordinary external bindings resolve uniquely through
the real MAP symbol or its declared anchor alias. Two DIR32 cases have
separate ownership checks: `eh_static` and `private_data`.

`eh_static = true` requires the symbol `__ehhandler$` followed by the exact
selected C++ owner's decorated symbol. It must resolve uniquely to a
same-section compiler CIL static in the MAP's `Static symbols` section.
An arbitrary hidden symbol or an EH handler's separate machine-code body is
not accepted. Negative tests are in `scripts/test-linked-eh-static.py`.

`private_data = true` marks an unnamed DIR32 field without an addend that
addresses anonymous primary-TU storage, such as a function-local static and
its initialization guard. Under `/GL` these have neither a public nor a static
MAP symbol. The candidate destination must lie in exactly one non-code PDB
contribution of `source.ltcg.obj`, in a non-executable section, and no MAP
public or static may fall anywhere inside that contribution; a named global
therefore still needs its real symbol. Each declared target must lie in a
non-executable section of the original. All private fields of one unit must
share one candidate-to-target delta, so the whole private storage layout is
reproduced rather than one address at a time. Negative tests are in
`scripts/test-linked-private-data.py`; the first unit using it is
`runtime-game-screen-position`.

Local bindings must retain the same destination offset inside
both complete owners. Every declared field is replayed at its declared target
address; every remaining byte is compared directly. These are address
relocations, never a masked exactness score.

The comparator binds only the candidate side to the MAP symbol. The target
side is the manifest's `target` value, so a source call to the wrong function
would pass if its declared target were the original callee.
`validate-tracking.py` closes that gap for exact units: a symbol that is
itself an exact unit's owner must target that unit's address, and one symbol
may name only one target address across all exact units. Symbols resolved
through diagnostic anchors still depend on manual target review.

## Oracle maintenance and unit replay

Run the synthetic tests when changing Oracle/receipt/build infrastructure.
They are not per-function or per-documentation checkpoint requirements.
Public synthetic tests use generated PE32/MSF7/PDB fixtures,
without game bytes or the historical compiler. They cover complete positive
replay, final-byte corruption, cropped/overlapping contributions, wrong
owners, interior entries, MAP/PDB identity conflicts, undeclared fields, wrong
symbols and local offsets, malformed selectors, incomplete decoding,
incorrect aliases, stale source/header/producer/artifact receipts, tool
changes, and top-level target/source/boundary gates. Existing normal-COFF
negative controls remain separate and unchanged.

```bash
scripts/repo-python scripts/test-linked-oracle.py
scripts/repo-python scripts/replay-exact-units.py --unit poll-joystick-buttons
```

Public CI runs `scripts/ci.py`, which includes `validate-tracking.py` but not
the synthetic suites; run `scripts/ci.py --full` (with pinned Capstone 5.0.6)
for those. Only private target-bound cold builds provide actual game exactness
evidence.

The registration pair now also validates nonzero member addends: fields name
one runtime object base plus reviewed offsets. The comparator first binds the
candidate's real base symbol before replaying the target base/addend. A
synthetic control rejects a wrong addend despite a compensating target-base
change that would otherwise fit the final bytes. Both registrations share one
cold source/caller context and retain their complete147-byte PDB extents.
