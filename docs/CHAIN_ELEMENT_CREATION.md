# Independent chain element allocation

The omitted owner at 456FD0..457021 allocates a 0x24-byte chain
element, initializes its callback slots, priority and intrusive node,
then sets ownership bit 1 and the supplied callback. The actual
constructor expression with a layout-preserving derived view emits
the native two RET4 paths, including the unguarded continuation on
null allocation. A manually expanded allocation/initialization
merged those paths and emitted 60 bytes instead of 82.

The complete linked owner passes its sole operator-new field and
every byte. The explicit Ghidra span has distinct CC boundaries
and no observed entry or foreign interior reference.

Evidence: .analysis/gpt-web-20261213s/chain-create-review.txt,
chain-create-strict.json and chain-create-cold.log.
