# Runtime sound initialization

Three complete TH11 v1.00a sound-manager owners are reconstructed in
`RuntimeSoundInitialization.cpp`:

| Address | Function | Bytes |
| --- | --- | ---: |
| 0x449050 | StopRuntimeSoundThreads | 173 |
| 0x449B30 | PrepareRuntimeMusicArchive | 226 |
| 0x44A0A0 | InitializeRuntimeSoundEffects | 308 |

The first requests shutdown through the manager's +0x5224 field, waits for
handles at +0x5218/+0x521C while the result is WAIT_TIMEOUT, closes both, and
zeros them. It does nothing if the first handle is null. Callers are
0x445BA4 and the effect initializer at 0x44A0EC. Its reached six-byte loop
alignment instruction belongs to the complete owner.

The effects initializer clears all twelve effect IDs, stops those workers,
and checks the music-device field at +0x610. If the effects device at +0 is
present, it duplicates 56 buffers according to the eight-byte table records
at 0x4A34F0, resets their positions and sets their per-record signed volumes.
The COM slot at +0x3C is SetVolume, not SetPan. Configuration bytes at runtime
+0x1E8/+0x1E9 populate manager +0x52E8/+0x52EC. The attenuation calculation
uses the first field when the second is nonzero, preserving the target's
actual operand choice and intermediate float roundings.

The music initializer copies `thbgm.dat` to +0x5108, checks +0x610 and +0
separately, closes the previous stream, creates its event and thread, then
calls the real CreateFileMusicStream with the first format record. Duration
bytes use a wrapped product, two doublings, a shift by four and alignment
down to the record's block size. Directly evaluating the device receiver at
the call avoids an extra stack slot; a named receiver local had hoisted its
load and spilled it. Separate failure checks also preserve the target's
early shared return. The initial combined-check/masked-duration version was
247 bytes, direct evaluation and explicit doublings gave 234, and separating
the checks recovered all 226.

`RuntimeSoundInitialization.hpp` extends the existing physical queue view
without changing shared sound headers. Its diagnostic family links the real
prepared-music destructor and music-stream producer, with generic callers for
their private conventions. VC9 RTM `/O2 /Ob1 /EHsc /GL` reproduces all three
complete public primary-TU PDB contributions. The original TU partition and
origin attribution remain indeterminate.

Direct Ghidra and independent PE reviews cover every branch, loop, return,
callee, incoming reference and adjacent INT3 padding; no jump table or foreign
interior entry exists in these owners. Front's resource worker calls the two
initializers at 0x428AF1 and 0x428AD3. Evidence:
`.analysis/runtime-sound-initialization-review-20261130.txt` and
`.analysis/runtime-sound-initialization-extents-20261130.txt`.
