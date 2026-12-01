# Numeric popup lifetime (legacy ReplayFileBrowser names)

The singleton at **0x4A8EC0** is the numeric gameplay popup manager. Its
owning `NumericPopupStorage` has a VM at +18 and thirteen timer-bearing slots
from +44C. The original `SmollScoreInf` class association comes from source-tag
link order. Runtime and layout evidence is in [SMOLL_SCORE](SMOLL_SCORE.md).

The complete **273-byte destructor** at `0x437E40..0x437F50` is now reproduced
by `NumericPopupStorage::~NumericPopupStorage` in `ReplayFileBrowserLifetime.cpp`.
It independently unregisters both callback chains under the observed runtime
locks, clears the singleton and lets the VM member release its vertices.
The source uses the C allocator's nonthrowing release contract with `/EHs`:
chain calls retain exception cleanup while VM release does not clear the EH
state. All 23 address fields replay exactly, including the authenticated,
owner-qualified compiler EH-handler address. Separate handler-code exactness
remains outside this proof.

All native callers now invoke that member destructor directly. The complete
**28-byte singleton deletion** at `0x438000..0x43801B` still loads the global,
checks it, destroys the object and calls scalar `operator delete`. Canonical
`replay-file-browser-delete-singleton` now uses the coupled `/GL` family so
VC9 infers the member's native stack interface. Its three fields bind the
singleton, full member destructor and scalar delete. Earlier normal-COFF
artifacts are retained as historical evidence.

The factory moved from the manual placement model in `ReplayFileBrowserStartup.cpp`
to `SmollScoreStorage.cpp`. It creates the real owning object and deletes it
on initialization failure. The inline constructor still has its separate
58-byte exact owner at 0x437D00, with the seven-byte implicit slot constructor
at 0x437D40.

The **117-byte factory** at `0x437F60..0x437FD4` is exact with all seven
fields. Capturing the document before VM reset in initialization recovers
its EAX receiver and removes the factory's EDI detour. The **230-byte
initialization** at `0x437D50..0x437E35` is now exact with all nine fields.
It registers priorities 15/41, resets the VM, assigns its animation document
and binds sprite C4. File-owned sprite binding recovers the final VM/file
move order while preserving the complete 389-byte binding owner. The linked
context keeps a genuine sprite-binding caller with variable file, index and
VM arguments; otherwise LTCG specializes away the constant index.

Current strict evidence is
`.analysis/numeric-popup-member-destructor-registration-20261201.log` and
`.analysis/numeric-popup-delete-member-strict-20261201.json`. The affected
replay in `.analysis/numeric-popup-member-lifetime-affected-cold-20261201.log`
passed twelve of thirteen units. The debug-session caller and its related
filename helper pass the final two-context repair in
`.analysis/numeric-popup-session-consumer-repair-cold-20261201.log`.

The factory's registration and related replay are
`.analysis/numeric-popup-factory-registration-20261201.log` and
`.analysis/numeric-popup-pre-reset-affected-cold-20261201.log`: all eight
units pass across five contexts in 415 seconds.

Initialization registration is
`.analysis/numeric-popup-initialization-registration-20261201.log`;
the shared binding implementation's related replay is
`.analysis/numeric-popup-file-binding-affected-cold-20261201.log`: all 64
units in 39 contexts pass in 1,938 seconds.
