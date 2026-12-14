# Direct animation child lookup

The omitted entries at 456810..456843 (52 bytes) and 456850..45686E
(31 bytes) traverse the list beginning at the address of the parent
VM's drawNode at +0x10. Both compare the signed 16-bit scriptId at
+0x3A2. The first returns the child's ID as the existing AnimationVmId
value object; the second returns the VM pointer. Both return zero on
exhaustion. No extra parent-null guard is introduced. The existing
FindSecondaryDialogueChild corroborates the physical traversal.

An ordinary dynamic caller obtains both results, recovering the
private ECX/EDX/EAX hidden-result interface and EAX/ECX pointer
interface. The complete linked contributions have no address fields
and compare exactly, including the compiler-generated loop alignment
in the first owner. Explicit Ghidra spans have distinct return paths
and CC boundaries, with no observed entry or foreign interior
references. Original source provenance remains unknown.

Evidence: .analysis/gpt-web-20261213p/child-{id,vm}-review.txt,
the two strict reports and child-lookup-cold.log.

### Retained parent-ID to child-VM query (2026-12-14)

The independent 4568C0 entry is the pointer-result counterpart of
FindSecondaryDialogueChild at 456870. It resolves and, on lookup failure,
clears the parent ID, then traverses the same draw-node list and compares
the signed script ID. It preserves the original continuation after a
missing parent rather than inserting an unobserved guard. The independent
dynamic lookup caller keeps the genuine renderer lookup contract live.
The complete 58-byte linked owner matches, including its two address
fields and compiler-generated loop alignment.
Evidence: `.analysis/gpt-web-20261214g/child-strict.json`.
