# Runtime multibyte line copy

The omitted 98-byte owner at 4592E0..459341 clears the supplied
destination for capacity bytes, then copies until LF, CR or exhaustion.
It treats bytes 81..9F and E0..FC as Shift-JIS lead bytes, copying the
following byte and consuming two units of capacity. The return cursor
skips all immediately following LF/CR bytes. No additional NUL test
or incomplete-pair guard exists in the native loop.

The independent source captures the writable cursor separately from
the original destination. Its cold /GL contribution reaches 98 bytes
and its sole memset transfer replays, with 18 remaining differing
bytes. Native uses private ECX source, EBX destination, EAX capacity.
The candidate's allocation differs. Reordering formals and dynamic
successive-line callers did not recover it. The complete extent
remains nonexact. The explicit Ghidra span has no observed entry
or foreign interior reference. Evidence:
.analysis/gpt-web-20261213r/text-line-copy-review.txt and
text-line-final-strict.json.
