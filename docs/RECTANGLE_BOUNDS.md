# Independent rectangle bounds helper

The omitted 47-byte owner at 4347C0..4347EE calculates the XY minimum
and maximum as center minus/plus size times 0.5, leaving the Z fields
untouched. The existing camera vector layout supplies the physical
coordinates. The center-first natural C++ argument order recovers ECX
center, EAX size, ESI minimum and EDX maximum. Size-first compilation
instead exchanged the two input registers. The full linked contribution
and its single double constant field pass strict replay with zero
differences. Explicit Ghidra span review found no foreign interior entry
or observed entry references. Original source provenance remains unknown.

Evidence: .analysis/gpt-web-20261213q/rectangle-bounds-review.txt,
rectangle-bounds-strict.json and rectangle-bounds-cold.log.
