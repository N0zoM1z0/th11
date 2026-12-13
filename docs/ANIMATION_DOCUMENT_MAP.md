# Animation document companion map loader

The omitted owner at 0x44AF90..0x44B071 (226 bytes) copies the supplied
filename into a 260-byte path with sprintf("%s"), then replaces its last
three characters with "map". If FileExists succeeds, LoadResourceFile
loads the companion file in disk mode and publishes its address at
document+130. Each of the scriptCount+spriteCount DWORD entries receives
the map base; the count and base are read from the document on each
iteration. Otherwise the map pointer is cleared. The original has no
extra length, null or allocation guards.

The complete reviewed span has two RET4 paths, CC neighbors and no observed
incoming or external interior references. The actual ResourceFile and
FileSystem producers in the independent /GL context recover the private
ESI document and stacked filename, 0x10c stack frame and both GS returns.
All seven fields (cookie, format string, sprintf, FileExists,
LoadResourceFile, two cookie checks) replay with zero differences.
Original source provenance is indeterminate. Evidence:
`.analysis/gpt-web-20261213h/animation-map-review.txt` and
`animation-map-strict.json` in that directory.
