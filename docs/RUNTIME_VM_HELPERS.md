# VM field helpers near the gameplay owner

Ten complete helpers in `RuntimeVmHelpers.cpp` reproduce 96 bytes under VC9
RTM `/O2 /Ob1 /EHsc /GL`. The sole address field calls the real related-VM
event owner at 0x456230. All ten public primary-TU contributions pass strict
comparison and one cold family; shared VM headers are unchanged.

The helpers read color, return the +0x3E8 vector, test an ID, set width with
flag eight, write/read U coordinates, clear/set visibility bit two, store the
life-fragment event and send event eight through an ID reference. All ten
were absent from the inventory; full Ghidra span and independent PE reviews
found no incoming or foreign interior reference, or owned table. Their original
nominal method and TU identities remain unknown.

The pointer helper at 0x41F5E0 must return `&vm->translation` in the current
view. `position` is at +0x3DC and differs in one immediate byte; the diagnostic
normalizer concealed it, and strict comparison rejected it. For the UV setter
at 0x41F620, ordinary corner-first source parameters recover EAX VM/ECX index.
VM-first parameters instead produce ECX VM/EAX index. The fragment-event setter
at 0x41F730 naturally uses ECX VM/EAX fragments and stores the low sixteen bits
of fragments plus seven.

Evidence: `.analysis/runtime-game-hud-followup-review-20261130.txt`,
`.analysis/runtime-vm-helpers-extents-20261130.txt`,
`.analysis/runtime-vm-helpers-corner-order-build-20261130.log` and
`.analysis/runtime-vm-helpers-cold-20261130.log`.
