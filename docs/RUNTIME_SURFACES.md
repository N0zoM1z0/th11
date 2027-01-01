# Runtime surfaces and animation VM lifecycle

Direct Ghidra review covers four complete bodies in the attested original
Japanese TH11 v1.00a. They have no jump tables or external interior references.
Entry/return paths, callers, callees and neighboring code were reviewed.

| Function | Complete target extent | Bytes | State |
| --- | --- | ---: | --- |
| `ResetAnimationVm` | 0x00401FD0..0x004020FE | 303 | Exact |
| `EnsureRuntimeSurfaces` | 0x0042B530..0x0042B5FD | 206 | Exact |
| `ReleaseRuntimeSurfaces` | 0x0042B600..0x0042B64F | 80 | Exact |
| `BindAnimationScript` | 0x0044ACD0..0x0044AD9B | 204 | Source present, non-exact |

The three exact functions have cold public primary-TU proofs. The custom
game VM, renderer/runtime fields and script integration establish game code
independently of byte equality.

## Surface initialization and release

Initialization takes a stack runtime pointer and returns with RET4. A non-null
primary cached surface skips the entire routine, even if other cells are null.
Otherwise it gets level0 of texture slot2, binds animation script81 to the
primary VM, and checks the surface pointer again after script execution. If
it remains null, it copies the full280-byte camera0 record to camera2.
It then gets texture slot3's level0, binds script82 to the secondary VM and
81 to the overlay VM, and gets swap-chain0/back-buffer0 of type MONO.
HRESULTs are ignored; there are no added null-texture or script-range guards.

The source preserves MainRuntime-relative surface cells+0x1AC/+0x1B0/+0x1B4,
VM pointers+0x1BC/+0x1C0/+0x1C4, camera base+0x204 with0x118 stride and
animation-file pointer+0x588. Texture records are20 bytes, with the COM texture
at+0. The file's texture table is+0x120. The 13-byte getter immediately after
surface release independently corroborates that stride. It has no mapping or
credit and is missing from the provisional inventory; no database mutation
or artificial padding was used to separate these adjacent bodies.

The actor updater's scene displacement lives at `runtime+0x2F4`, or
`camera[0]+0xF0`. Its three float reads at `0x4C3574/78/7C` fall inside
`EnsureRuntimeSurfaces`'s full camera-zero copy; `SelectRuntimeCamera`
independently confirms the base and stride. The displacement is separate
from the viewport X/Y offsets at `camera[0]+0xE8/EC`. This identifies the
storage to use in place of `g_SecondaryActorSceneOffset`; no direct writer
for the vector has been found. See `.analysis/gpt-6.2-sol-dispatch/state69-scene-offset-owner.txt`.

Release conditionally calls COM Release and clears each of the three global
surface cells, then unconditionally clears the first again. Later COM calls
can affect shared runtime state, so the final clear is preserved. Its80-byte
body ends at RET immediately before the getter at0x0042B650, without CC padding.

## VM reset and script binding

Reset preserves DWORD+0x20 and the12-byte block at+0x3E8 across a0x434-byte
clear. It restores unit X/Y scale, identity transform, packed primary color
FFFFFFFF, low flags word7, timer fields and all nine tween durations. The
interpreter's RGB/alpha writes prove374 is color; the old spriteIndex field name
in the physical view is a legacy label. Each of two list
nodes receives a VM-owner self pointer and null next/previous links.
The preserved block's original semantic type remains unknown; source uses
an opaque three-word aggregate. The view covers the observed reset span,
not a proven complete original class size.

Aggregate preservation reproduces the native16-byte temporary frame. Scalar
preservation kept only an8-byte frame and changed scheduling. Inline timer/
node operations and restoring the separate word before the aggregate retain
the target's store order. The final complete303-byte contribution has one
REL32 at45 bound independently to CRT memset0x0046A720 and otherwise matches
without normalization. A64-bit-head alternative left four differences and
was discarded; no dummy stack space or register ABI was introduced.

The reset claim was withdrawn on 2026-11-28 when its maintained source emitted
249 rather than 303 bytes. Nine explicit duration resets had been lost:
position, color, alpha, rotation, scale, second color/alpha and U/V velocity.
Restoring those assignments after the main timer reset recovers all 69 native
instructions and all 303 bytes with the same single memset field. Their native
offsets are 0xD4/0x120/0x14C/0x198/0x1D4/0x220/0x24C/0x278/0x2A4. The existing
memset does not replace these stores in the target's code-generation contract.
The shared header and established `/GL` profile stay unchanged.

Binding checks the selected script pointer before the file's nonzero disable
guard. Valid binding resets the VM, writes truncated16-bit script/file IDs,
clears mode bits0x600, publishes file/start/current pointers, lazily initializes
the timer scale pointer and sets its frame to-1. It clears VM flag1, executes
one VM update and increments renderer+0xA0. Invalid/disabled binding instead
clears all0x434 bytes, including the otherwise preserved state; it does not
use normal reset defaults.

File fields are ID+0, script table+0x11C, texture table+0x120 and disable guard
+0x124. VM script/file fields occupy+0x39E/+0x3A2/+0x3A4/+0x3A8/+0x3B0;
timer is+0x5C and flags+0x404. The scale pointer targets float0x004A7948,
also read by the VM interpreter. Its entry review confirms a stack VM input;
the caller's PUSH and callee entry agree. The complete interpreter at
0x0044B4B0 is exact across 12,056 bytes, including its 104-cell table, in
[ANIMATION_EXECUTION](ANIMATION_EXECUTION.md).

## Remaining codegen differences

`EnsureRuntimeSurfaces` now matches all 206 bytes and its three script-binding
fields in `build/match-linked/RuntimeSurfacesEnsure`. Its script calls use
file in EDI, script in EBX and VM in EAX. The 80-byte release stays exact in
`build/match-linked/RuntimeSurfaces`; rebuilding either graph no longer
overwrites the other.

`BindAnimationScript` is 191 bytes in the cold dispatcher link versus
204 native. All five address fields and three branches pair. The entire
size gap is the seven-byte aligned prologue and the three-byte frame
restore on each return. The rest of the instruction sequence agrees
except that the candidate clears the VM mask before the script ID store
and file ID load, rather than after them. The native body never addresses
the word reserved by `PUSH ECX`; adding an unused local would not recover
its original alignment decision. Evidence:
`.analysis/gpt-6.2-sol-dispatch/binder27-field-and-frame.txt`.

Direct Ghidra and independent PE decode bind all five native fields. The
current verified executor and the real `ResetAndBindStageAnimationVm` caller
still leave the binder at 191 bytes; co-locating the executor and binder
also ties that extent. Moving the file-ID assignment before the mask clear
emits the native field-read and store order. After rebasing calls and
branches, that warm control has no instruction differences apart from the
13 missing frame bytes. Keep it private until the alignment decision is
understood. Evidence: `.analysis/binder-next/`, including
`binder-field-and-frame-delta-goal20.log` and
`co-located-current-executor-goal20.log`.

A private item-update context independently exposes the interpreter's stdcall
address through a probe getter. This restores its stack VM argument and the
binder's native EBX script argument, but leaves binding at 191/204 bytes.
All five address fields replay; `/Oy-` and early file-ID capture still leave
the aligned frame absent. These are separate ABI and frame gaps, not evidence
that the original program took the interpreter's address. Evidence:
`.analysis/item-update-executor-address-*` and
`.analysis/item-script-binding-trials-repaired-20261201.log`.

A timer-assignment helper taking float or double and separating integer and
fractional parts folds to the same 191-byte binder, with all five fields
replayed. It does not retain the native aligned frame. These bounded trials
are `.analysis/item-binder-fractional-frame-trials-20261201.*`.

Moving that float/double timer assignment into a separate `/GL` TU does not
recover the frame either. An ordinary helper remains a call; making its
definition force-inline and exposing its address through a getter lets LTCG
inline it, but constant folding again produces the same 191-byte binder.
The complete five-field replay has 183 differing byte positions against the
204-byte target. Keep the ABI and aligned-frame questions separate rather
than repeating this late-inlining hypothesis. Recipes and cold diagnostics:
`.analysis/binder-late-timer-trials-20261201.*` and
`.analysis/binder-late-timer-address-trials-20261201.*`.

## Strict proof and focused reproduction

Pinned VC9 RTM profile: `/TP /O2 /Ob1 /Gy /MT /Isrc /GL`. One family places
VM reset in primary AnimationVm.cpp; the other places release in primary
RuntimeSurfaces.cpp. Full receipts bind source/headers, historical tools,
producers and PE/MAP/PDB identities. Separate complete contributions match
all383 bytes and all eight independently reviewed fields: one CRT call and
seven MainRuntime root-plus-member bindings. No support-TU bytes are accepted.

```bash
scripts/repo-python scripts/replay-exact-units.py \
  --unit reset-animation-vm --unit release-runtime-surfaces
```

The original two-unit proof is supplemented by the 2026-11-30 duration-reset
restoration. Its shared `AnimationVm.cpp` change selects 56 existing exact
consumers in 15 contexts, plus the restored reset's own context. Evidence is
`.analysis/animation-reset-affected-cold-20261130.log` and
`.analysis/animation-reset-restored-cold-20261130.log`. Full resource,
animation-interpreter and game-product/runtime ownership remain open.

Canonical families are `build/match-linked/AnimationVm` and
`build/match-linked/RuntimeSurfaces`.
