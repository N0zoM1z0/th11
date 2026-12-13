# Independent locked chain removal

The omitted owner at 457030..45707B ignores a null element. For a
non-null element it conditionally enters runtime critical section zero
and increments depth, calls the actual UnregisterChainElement at
457080, then rechecks runtime flags before leaving and decrementing.
The dynamic caller preserves the private ESI element and stacked
manager arguments; the real unlink producer retains its native
114-byte extent. The complete 76-byte wrapper matches all nine
reviewed fields. The explicit Ghidra span has separate RET4/CC
boundaries and no observed entry or foreign interior references.

Evidence: .analysis/gpt-web-20261213r/chain-locked-remove-review.txt,
chain-locked-remove-strict.json and chain-locked-remove-cold.log.
