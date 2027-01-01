# Stage mesh code and exact publication

Seven complete functions now have source in `src/StageMesh.cpp`.

| Function | Address | Target | Source | State |
| --- | --- | ---: | ---: | --- |
| StageMeshVmCallback | 40E520 | 16 | 16 | Exact |
| StageScriptMeshConstructor | 40E530 | 389 | 389 | Non-exact; 12 residual bytes |
| ResetStageMesh | 40E6C0 | 325 | 325 | Exact |
| PublishStageMesh | 40E890 | 123 | 123 | Exact |
| CreateStageMeshRow | 42B3D0 | 168 | 168 | Exact |
| CreateAlternateStageMeshRow | 42B480 | 170 | 170 | Exact |
| FindAnimationVmById | 4561E0 | 79 | 79 | Exact |

Direct local, hash-attested Ghidra reviews cover full bodies, references,
neighbors and external call contracts. Constructor389 includes7 internal
alignment bytes and publisher123 includes3. No embedded tables or external
interior references occur. Callback40E520 was absent from the initial inventory;
explicit16-byte span review adds one candidate. Original provenance remains
indeterminate; role/layout alone does not establish authorship.

## Recovered layout and operations

The24-byte mesh stores signed rows/columns, row IDs, row VM pointers,28-byte
vertices and12-byte positions. The old `indices` label at+0C was incorrect;
`StageMeshView::rowVms` now expresses the reviewed pointer array.

Construction checks runtime+1AC. Disabled construction clears all six fields.
Enabled construction allocates4*rows-1 bytes for each row array, then
rows*columns*28 and rows*columns*12 bytes for the grid. Preserve these observed
sizes. It creates rows-1 strip VMs, looks them up, installs callback40E520 and
mesh owner+418, and clears VM flags mask70. Normal and alternate creation use
runtime file+588 with script/layer51/1B and52/1C respectively. Row helpers allocate
2*columns vertices; normal small-column handling retains the previous point
count, while alternate handling records columns. Their flag/store ordering is
distinct. Lookup returns null for zero ID and searches both renderer lists in
order. Scene creation now has source in [ANIMATION_VM_FACTORY.md](ANIMATION_VM_FACTORY.md).
Allocation remains external.

Reset uses X+192+32 and Y+16 origins. Width divides by rows-1 and height by
columns-1, with float stores at the observed boundaries. Outer rows advance X;
inner columns advance Y. Vertices copy the position tuple, receive white color
and rhw1, and use X/640 and Y/480 texture coordinates clamped only below zero.
It then publishes the grid. Publication copies alternating vertices from each
pair of adjacent rows into that row VM's buffer. The callback republishes via
VM+418 and returns zero.

## Exact proofs and open differences

`publish-stage-mesh` and `stage-mesh-vm-callback` are complete non-EH public
primary-TU PDB contributions. Publisher has no fields; callback has one REL32
at+8 to40E890. Cold pinned VC9 /GL receipts, PE/MAP/PDB identity and ownership,
full extents, exhaustive field replay and all bytes agree.

```bash
scripts/repo-python scripts/replay-exact-units.py \
  --unit publish-stage-mesh --unit stage-mesh-vm-callback \
  --unit find-animation-vm-by-id --unit create-stage-mesh-row \
  --unit create-alternate-stage-mesh-row
```

The mesh family uses primary `src/StageMesh.cpp`, support
`probes/stage-mesh-context.cpp` and `src/AnimationVmFactory.cpp`, entry
`StageMeshProbe@40`, output `build/match-linked/StageMesh`, and
`/TP /O2 /Ob1 /Gy /MT /Isrc /EHsc /GL`. The reset graph uses a different
entry, `ResetStageMeshProbe@20`, and now writes to `build/match-linked/StageMeshReset`.
The two outputs coexist, and all six exact units passed two scoped cold builds.
Evidence: `.analysis/emitter-next/goal9-stage-mesh-output-split-cold.log`.

The complete79-byte lookup now has
a strict primary-TU cold proof with no address fields. Both row helpers now
also have full168/170-byte primary-TU cold proofs with five fields each. All
five mesh exact units total556 bytes. The current checkpoint cold-replays
only three new and ten affected exact units across five families; all pass.
Totals are126 mappings and64 exact functions /12,675 bytes.

The four-byte AnimationVmId value object recovers the native stack ID argument
and genuine hidden-result factory returns. Raw unsigned IDs and explicit
output-pointer declarations did not recover that context. The current constructor remains non-exact against389. Precomputing
`MeshRowLimit(rows)` and sharing one row index across the normal/alternate
branches changes the compiler allocation to EBX for columns and EBP for the
row index, matching the native register roles. The constructor is now366 bytes
with82 normalized instruction-key alignments; it is still23 bytes short and
not exact. Row initialization still assigns Z, rhw and color, then increments
the vertex pointer. VC9 schedules color/Z/rhw and anchors the induction pointer
at rhw, exactly as native. This gives full168/170-byte exact rows; five fields
each bind runtime+588, ID creation, renderer, ID lookup and malloc.

Earlier experiments that kept the row ID as a reference, or inlined a
resolver taking that reference, produced a 389-byte constructor but changed
its private ABI to RET12 and retained232 diagnostic differences. Using the
columns member produced381 bytes/277 differences. Those are historical
experiments, not the current source.

The current constructor precomputes `MeshRowLimit(rows)` and shares one row
index across the normal/alternate branches. VC9 then assigns EBX to columns
and EBP to the row index, matching the native register roles. The current
primary-TU contribution is366 bytes with82 normalized instruction-key
alignments, 23 bytes shorter than the389-byte target; it remains non-exact.
The dynamic constructor probe keeps the generic call context, but does not
make the constructor body exact. Two complete real callers now have source in
[MESH_EFFECTS.md](MESH_EFFECTS.md), including the998-byte column initializer.
No register ABI or padding is imposed.

A wide dispatcher probe now matches the constructor's 389-byte extent,
ESI receiver, EAX row count and `RET 8`. Bulk zeroing restores the disabled
entry; loading the first row limit before publishing the position buffer
restores the allocation tail's instruction order. A by-value inline row
helper stores the new ID, then resolves its typed slot for lookup. The
loops now reload `rows`, keep the index in EBP and use EDI for the byte
offset. The hidden result in each loop reuses the dead flags slot. No
volatile qualification is needed.

After pairing all 13 address fields, 12 bytes differ: the first row limit
uses ECX rather than EDX, and both ID stores use EAX/EDX for the value/base
rather than EDX/ECX. The rest of the constructor, including loop branches
and internal alignment, agrees. Copying the ID through a reference or
`memcpy` does not recover the native pair. Adding the real stage-script and
auxiliary callers leaves the same 12 differences. The candidate preserves
the `1B8` constructor call shape but has not been adopted in `src/StageMesh.cpp`.
See `stage-mesh23-canonical-shape.log` and `stage-mesh23-fill-variants.log`
in `.analysis/gpt-6.2-sol-dispatch/` for the full field comparison.

In the current `StageMesh` family, making the ID word and array evaluations
explicit or reordering the inlined installer parameters leaves the same 12
bytes. Publishing `positions` before the initial limit load grows the
residual to 21 without changing the extent. Keep the existing source.
Evidence: `.analysis/stage-script-mesh-goal11-first-limit-and-id.log`.

## The auxiliary 16×16 mesh caller and its table callback

`AuxiliaryEffectOwnerView::CreateEffect` (`40E320`, 288 bytes) uses the
two 16-byte descriptors at `4A3DDC`. A nonnegative script creates a
layer-22 VM and invokes the descriptor callback before storing its two
VM words. Script `-1` appends a zero-initialized 32-byte node through the
real list helper at `40EA30`, then constructs a 16×16 mesh. The callback
at `40E450` copies 0x34 bytes into owned VM storage and copies the first
three floats to the VM position.

Both descriptor rows point to the same callback. Binding the actual
table in C++ restores ECX/EDX and a plain `RET`; leaving the table external
lets VC9 move the arguments to EBX and the stack. The canonical
`create-auxiliary-effect` and `install-auxiliary-effect-setup` units in
`src/SecondaryAuxiliaryEffects.cpp` match 288 bytes with 10 fields and
64 bytes with one field. The creator's EH handler address is bound
through the owner-qualified MAP static symbol. See the Ghidra reviews
and `auxiliary-effects-canonical-affected.log` in
`.analysis/gpt-6.2-sol-dispatch/`. Adding the real stage script and this
caller to the wide dispatcher link does not recover the mesh constructor.

Reset's scalar coordinate writes produced358 bytes; tuple-prefix copying
restores325. Separating rounded originY and the two axis-step values reduces
address-normalized diagnostic differences from75 to11 at+243..248 and+279..283.
The dedicated `reset-stage-mesh` frontier builds the complete 325-byte natural
C++ owner with100/104 normalized instruction keys aligned. The remaining four
keys are the two x87 axis-advance pairs: native loads each cached step before
adding the position held in the FPU stack, while VC9 loads the position first
and adds the cached step from memory. The source retains ordinary compound
assignments; volatile references and explicit temporary accumulators were
experimented with and regressed to324/315 bytes and49/88 aligned instructions.
The current owner remains non-exact; no register annotations or instruction
bytes are embedded. The pinned VC9 primary-TU contribution is exactly325 bytes
and aligns100/104 instruction keys. Four target keys remain unmatched across
two x87 load/add pairs: native reloads each current axis from its stack slot
before adding the step held in the FPU stack, while the candidate uses an x87
register for the current axis and reloads the step from memory. The remaining
address-normalized difference is11 bytes across those two short regions.
Volatile-axis references, scalar coordinate locals and explicit do/while
counter rewrites were tested and regressed to306–335 bytes with22–55 aligned
keys; those experiments were discarded. The default natural C++ loop remains
the best candidate. Rebuild the bounded leaf frontier with
`scripts/repo-python scripts/build-match-unit.py --unit reset-stage-mesh`.

## Standalone mesh vertex refresh and row flags (2026-12-13)

The omitted 124-byte owner at 0x40E810..0x40E88B copies each current
position into its render vertex, computes U=X/640 and V=Y/480 and
clamps negative UV values to zero. It does not change color or RHW.
The 53-byte owner at 0x40E910..0x40E944 replaces bits 4..6 of
each row VM's flags with the three input bits, visiting rows-1 VMs.
Both use the existing StageMeshView. The dynamic shared caller naturally
recovers the private EDI and EDX/EAX interfaces respectively.
The complete VC9 /GL contributions pass strict replay, including the
refresh owner's two independently reviewed double-constant fields.
Both explicit Ghidra spans have separate RET/CC boundaries and no
observed entry or foreign interior references. Original nominal class
and TU attribution remain unknown. Evidence:
`.analysis/gpt-web-20261213k/mesh-{project,flags}-review.txt` and
the two strict reports in that directory.

## Independent point-to-UV calculation (2026-12-13)

The omitted 49-byte owner at 0x40E950..0x40E980 computes U=X/640
and V=Y/480, stores both float outputs, and then clamps negative
values to zero. The native order matters if the output pointers
alias. The dynamic caller recovers EAX point, ECX U and EDX V.
The complete linked owner retains both x87 return paths and
both reviewed double-constant fields with zero differences.
The explicit Ghidra span has distinct RET/CC neighbors and
no observed entry or foreign interior references. Evidence:
`.analysis/gpt-web-20261213m/stage-uv-review.txt` and
`calculate-stage-mesh-uv-strict.json`.

### Canonical mesh constructor source checkpoint (2026-12-14)

The ordinary C++ constructor now uses the original bulk zeroing, delayed
position-buffer publication, by-value row installation and live row-limit
reloads. The focused StageMesh cold link restores the complete 389-byte
extent, ESI receiver, EAX row count and RET8. All 13 independently reviewed
fields replay; only 12 register-operand bytes differ (previously 313 masked
residuals in the 366-byte owner). Three offsets newly differ in the alternate
row ID store; the residual baseline explicitly records them. The initial
row-limit register and both ID-store value/base register choices remain open.
All five existing StageMesh exact units and the complete UpdateStage exact
owner pass scoped cold replay. The other 179 exact consumers in 80 linked
contexts have not been revalidated. No new exact credit is claimed for the
constructor. Evidence: `.analysis/gpt-web-20261214v/mesh-ctor-strict.json`,
`mesh-ctor-final.log` and `mesh-ctor-affected-cold.log`.

### Retained vector operations (2026-12-14)

Five independent three-component float helpers now match their complete
native owners at 406010, 405F40, 406080, 405A90 and 4060A0 (23, 25, 25,
31 and 31 bytes). The natural argument order recovers the EDX/ECX/EAX
subtraction interface and ECX source/EAX output scaling interface. The
in-place addition observes the source before the destination; the in-place
scale retains the scalar in x87. No linked fields occur. The original
nominal class and TU remain unknown. All five pass the scoped cold proof
in `.analysis/gpt-web-20261214ab/vector-cold.log`.

The independently retained scaling copy at 428830 now passes its complete
31-byte cold replay with the same physical vector layout and private source/
output ABI as 405A90. Two separately retained polar-mode clear entries at
4021F0 and 4104C0 also match the five-byte motion flag operation. Nominal
ownership remains unknown; all three have zero linked fields. Evidence:
`.analysis/gpt-web-20261214ad/motion-copies-cold.log`.
