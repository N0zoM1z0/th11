# Animation VM factory and ID values

Four complete functions in `src/AnimationVmFactory.cpp` are canonical exact.
The pool allocator has its own exact primary owner in
`src/AnimationRendererDispatch.cpp`.

| Function | Address | Complete bytes | State |
| --- | --- | ---: | --- |
| PublishSceneAnimationVm | `0x4556E0` | 123 | Exact |
| CreateAnimationVmId | `0x455A00` | 112 | Exact |
| InitializeSceneAnimationVm | `0x456910` | 171 | Exact |
| BindAnimationFileScript | `0x44ADA0` | 191 | Exact |
| AllocateSceneAnimationVm | `0x4569C0` | 177 | Exact |

Direct hash-attested Ghidra reviews cover the complete bodies, calls, returns,
neighbors and references. None owns a table or has a foreign interior entry.
The reconstructed type names do not establish original TU ownership or authorship.

## ID representation and caller context

The ID is a four-byte C++ value object with an unsigned member and an
unsigned-value constructor. Natural VC9 `/GL` compilation reproduces both the
observed stack-by-value lookup argument and hidden-result return convention.
Raw unsigned IDs and explicit output-pointer prototypes did not recover that
caller context. No dummy parameter or forced register ABI is used.

The complete 79-byte `FindAnimationVmById` in `StageMesh.cpp` has a strict
primary-TU cold proof. Row factories return the same ID object, and the mesh
ID array contains these four-byte values. Runtime `+0x588` holds an
`AnimationFileView` pointer.

## Factory chain

Creation conditionally locks critical section 9 when runtime flags contain
`0x8000`, increments depth 9, allocates a VM, sets flag `0x40000000` and stores
the requested layer at `+0x20`. It initializes and publishes the VM, then rereads
the shared flag before leaving the critical section and decrementing depth 9.
The runtime base is `0x4C3280`; flags, section and depth are at offsets
`0x590`, `0x8E8` and `0x939` respectively.

Initialization preserves the full signed script argument for binding while
storing its low 16 bits at VM `+0x3A2`. It sets flag `0x40000000`, clears three
separate 12-byte vectors at `+0x3E8`, `+0x3DC` and `+0x3F4`, then sets bytes
`+0x41D` and `+0x41C` to `0x10`. Three fresh zero-vector return values recover
171 bytes; reusing one local produces 133.

Binding checks the selected file script and `bindingDisabled`. On the valid
path it writes script/file IDs, clears flags `0x600`, stores file and script
pointers, sets the timer to -1, clears flag 1, executes the VM and increments
renderer `+0xA0`. Unlike `BindAnimationScript` at `0x44ACD0`, it does not call
`ResetAnimationVm`. Assigning `fileId` before the flags expression recovers the
native load/store schedule. The invalid path clears all `0x434` bytes.

The member execution boundary at `0x405D60` is maintained in
`src/SceneVmExecution.cpp` (see below). The
allocator at `0x4569C0` is implemented and exact: it tries the current pool slot
and at most one next slot, using signed remainder 4096, then falls back to a
real `StageEmbeddedVm` allocation and reset if both are occupied. It advances
the slot again on every outcome, rather than scanning the entire pool.

Publication links VM `+4` into the renderer's first update list, updates its
tail, increments the ID counter while skipping zero, then writes and returns
the ID. Its complete 123-byte contribution is exact. The counter is an
`AnimationVmId` object with the operators in `AnimationVmIdCounter.hpp`.
This preserves the native add/compare/add wrap; the earlier unsigned counter
folded the second increment into a constant store. See
[the counter finding](KNOWLEDGE_BASE.md#the-renderer-next-id-counter-is-an-id-object-2026-11-27).

## In-place script switch

`SwitchAnimationVmScript` (`44AE60`) is distinct from both script binders.
Its sole caller changes the script of an existing animation ID. An invalid
or disabled script leaves the VM alone. A valid switch normalizes horizontal
mirroring, resets the main timer and seven tween durations, installs the
new instruction pointer, and runs one interpreter step. It keeps other VM
storage rather than calling the full reset.

Its caller `ChangeSecondaryAnimationScript` (`456770`) now targets this
in-place operation rather than the binder at `44ADA0`. Copying the typed
`AnimationVmId` from the observed slot restores ECX for the ID passed to
lookup. The complete 36-byte caller and its three fields match in
`.analysis/secondary-animation-script-switch-strict-cold-20261204.log`.

The switch's complete extent is 289 bytes. The current VC9 candidate has 280 bytes
and all four reviewed address fields, but lacks the native aligned frame
and uses different register and store scheduling. The flip constant is the
same double −1.0 at `4982A0`. Rounded scale snapshots, an external constant,
and alternate reset ordering do not close the frame. See
`.analysis/vm-binding-tail-44ae60-owner-20261204.txt` and
`.analysis/animation-vm-script-switch-frontier-cold-20261204.log`.

## Complete byte proofs

The four factory units share primary `src/AnimationVmFactory.cpp`, support
`probes/stage-mesh-context.cpp` and `src/StageMesh.cpp`, entry `StageMeshProbe@40`,
and output `build/match-linked/AnimationVmFactory`. Profile:
`/TP /O2 /Ob1 /Gy /MT /Isrc /EHsc /GL`.

Canonical units are `publish-scene-animation-vm`, `create-animation-vm-id`,
`initialize-scene-animation-vm` and `bind-animation-file-script`. Their reviewed
field counts are 1, 11, 1 and 5 respectively. Cold pinned compilation, current
receipts, complete primary-TU PDB ownership, PE/MAP/PDB identity and exhaustive
field replay establish zero differences for every complete owner.

The separate `allocate-scene-animation-vm` unit owns 177 bytes and five fields
in `build/match-linked/AnimationRendererAllocation`. The lookup proof belongs
to its own StageMesh primary context. Current exact claims are recorded in
`config/matches.csv`; aggregate progress is generated in [PROGRESS](PROGRESS.md).

## 2026-12-13: scene registry interpreter boundary

The binder's call at `44AE3B` passes the VM on the stack and the renderer
registry in ECX. The complete `405D60..405D74` member (21 bytes, nine
instructions) forwards to the actual `ExecuteAnimationVm` at `44B4B0`
and returns its result with RET4. Its receiver is not dereferenced.
The direct Ghidra review and native PE decode find no foreign interior
references or owned tables.

The natural C++ definition is a separate TU with the same class definition
as the existing factory view, avoiding changes to the many accepted factory
contexts. The scoped linked recipe includes the real binder and interpreter;
normal-COFF callers preserve their stack-argument interfaces. VC9 emits a
9-byte frame-pointer tail jump instead of the native aligned frame and call
return. An all-LTCG caller trial specialized the VM to ECX and emitted eight
bytes. The 21-byte target remains a frontier; neither alternative receives
exact credit. Existing accepted factory recipes remain unchanged.
Evidence: `.analysis/gpt-web-20261213u/leaf-review.txt` and
`wrapper-{build,normal-caller-build}.log`.

### Script-switch aligned frame (2026-12-14)

The in-place switch now links the genuine ExecuteAnimationVm interpreter
in its focused diagnostic. Keeping the mirrored scale in a double
temporary before narrowing restores the aligned frame and full 289-byte
extent, improving operand-sensitive alignment from 56/70 to 61/70.
All four address fields are present but shifted; strict field comparison
still rejects the candidate. The remaining gaps are callee saves, timer
sentinel register reuse and store scheduling. The affected exact
ChangeSecondaryAnimationScript caller passes cold replay.
Evidence: `.analysis/gpt-web-20261214n/switch-selected-diag.log`
and `switch-affected-cold.log`.

### Retained animation runtime controls (2026-12-14)

Ten independently bounded entries now cold-replay exactly in
`RetainedAnimationRuntimeControls.cpp`. The renderer pool predicate
checks the byte range from its embedded VM array to its used-byte array,
not merely whether a VM ID is nonzero. The ID comparison and postincrement
retain their own observed receiver/return contracts. The two timer fraction
entries remain distinct physical owners, and the chain-node linker updates
both adjacent links. The time-scale operations use the observed float and
adjacent reference count, release the old timer scale before rebinding the
default, and retain the float rounding boundary in the scale multiplication.
The default initializer uses the existing scale root plus its reviewed
four-byte addend. All ten complete contributions and four linked fields
pass scoped cold replay. Original nominal classes remain open. Evidence:
`.analysis/gpt-web-20261214-next9/leaves-cold.log`.

### Retained animation ID entry points (2026-12-14)

Eight independently bounded entries now cold-replay exactly in
`RetainedAnimationIdEntries.cpp`. The 40E010 owner resolves a document slot
and invokes the real renderer marker. The 4564A0 owner returns the VM's
observed position field, or null when the ID cannot be resolved. The
456540/456550 event adapters and 4566A0/4566B0 position adapters forward the
actual ID value, preserving the native private event/position interfaces.
The 456690 release entry invokes the maintained release body before clearing
the stored ID. The separate signed positive-word predicate at 4414E0
retains its ECX input. All eight complete contributions and eight linked
fields pass scoped cold replay; original nominal ownership remains open.
Evidence: `.analysis/gpt-web-20261214-next14/leaves-cold.log`.
