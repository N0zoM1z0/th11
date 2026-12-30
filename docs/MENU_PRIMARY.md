# Complete primary menu page

`UpdateMenuPage01` at `0x43A0A0` is byte exact in `menu-primary`: all
1,608 bytes and 116 linked fields, including its three dispatch tables.
The maintained source is `src/MenuPrimary.cpp`. `SelectMenuItem` also has
[its own exact `/GL` unit](#2026-12-24-the-selector-is-a-gl-function-with-a-private-convention).
The caller, `UpdateMenuController` at `0x4399B0`, remains open: the configured
caller graph still passes the page argument on the stack instead of in EAX.
Earlier compiler measurements below describe their individual checkpoints.

## Exact preceding intro page

`UpdateMenuIntroPage` at `0x439F30..0x43A093` starts the intro animations, waits
for the opening timer and input, signals the closing animations, then selects
page 1. This owner was missing from the inventory; no known entry reference
identifies its original integration. Its five-entry switch table follows three
alignment bytes after the last return.

An explicit unsigned state range check before the switch lets VC9 defer saving
ESI until after the check. It also restores the immediate return value in the
closing branch. Without it the complete contribution is 352 instead of 356 bytes.
The cold linked comparison covers all 356 bytes and twenty fields with zero
differences, including all five table entries.

Private evidence: `.analysis/menu-controller-next-owner-gap-20261204.txt`,
`.analysis/menu-intro-page-pe-review-20261204.txt` and
`.analysis/menu-intro-page-final-strict-20261204.json`. Replay with
`scripts/repo-python scripts/replay-exact-units.py --unit menu-intro-page`.

## Complete target owner

Mapped-text-attested direct Ghidra body/reference/caller/neighbor review and an
independent original-PE CFG establish43A0A0..43A6E7/1608 bytes:1521 reachable code
bytes/441 instructions,3 alignment bytes and84 bytes in three tables. The tables
are5 cells at43A694,8 at43A6A8 and8 at43A6C8. All21 apparent foreign interior
entries are owned DATA references from these cells. Eight CC separate43A6F0.
The input is EAX, cached in EBX. Eight bytes of local storage hold the real VM-ID
factory results. There are13 plain RET/EAX1 paths. EBP is saved before the state
range test; ESI/EDI are saved after it. All70 physical calls to16 distinct targets
and every table/alignment byte remain in the comparison.

The maintained public function takes MenuControllerView through an ordinary
stdcall declaration; private register assignment is left to /GL. The existing
menu view remains partial. A typed ID accessor describes observed indexed
storage at2C4+script*4 without declaring an unknown array capacity. File18,
secondary root67C and saved difficulty58E8 are separately observed fields.
This root at2C4 is distinct from the audio page's root at2C8.

## Maintained operations

State0 configures eight entries, appends exclusion1 when none of the six extra
unlock flags is set, and consumes stage flag10 by selecting index2. It starts
the title animations, preserving the four actual start sites and cached-renderer
reload after the first conditional start. Depending on flag2 it either waits
from the reset timer or sets the real stage timer to70 and falls through.

State1 creates the two root IDs at frame70, marks the locked entry children,
and activates selection after frame80. State2 preserves previous selection,
checks press/repeat up/down independently, signals the changed selection and
plays movement sound12. Cancel first selects exit unless it is already selected;
confirm signals root event6 before dispatching the chosen entry. Selection5
actually queues confirmation sound10 twice; that observed behavior is retained.
The index6/index7 and cancel-exit paths share the sound/state close tail.

After a20-frame close, the delayed selection dispatch routes into pages5,11,10,
13,3 or2, preserving the real history pushes. Extra selection saves the previous
difficulty at58E8 and selects difficulty4. Normal/practice routes share the
preferred-difficulty path through global4A3824, with signed high-range clamp to1
and the observed difficulty writes around the general selector call. State3
and out-of-range state/selection exits remain complete return paths.

## Required shared source

| Operation | Reviewed bytes | Observed role/interface |
| --- | ---: | --- |
| StartMenuAnimation4391A0 |30|EBX menu/EDI script; factory ID store at2C4+script*4|
| StopMenuAnimation4391C0 |80|EDI menu/ESI script; event1 then indexed ID clear|
| SignalLockedMenuEntry439260 |83|ESI menu/EDI script; related draw-child event1D|
| IsMenuExtraUnlocked439350 |64|Six ordered statistics byte tests; EAX0/1|
| SelectMenuItem40DF10 |33|ECX value/EDX selection from a `/GL` `__stdcall (selection, value)`; signed clamp and result|

Every helper has complete fresh direct Ghidra flow/reference/neighbor review,
no foreign interior entry or table. Start/locked helpers retain the actual ID
value type and native unchecked missing-root/child accesses. Stop caches no new
lifetime guarantee: it signals the root and marker-zero related nodes before
clearing the ID unconditionally. The unlock query short-circuits bit10 across
statistics bytes2DDF0..2DDF5. The general selector stores the requested value
when count is zero; otherwise it clamps to zero/count-1 as observed. Most of these remain supporting source mappings rather than exact claims; the 33-byte general selector has a separate exact acceptance receipt.

## Compiler evidence and open claims

The all-/GL support experiment produces a complete1600-byte primary contribution
with440 instructions,1515 code bytes,1 alignment byte and all84 table bytes.
All70 calls agree;115 replayed fields leave728 full byte differences including
the8-byte size gap. Native has116 fields. The absent field is one difficulty
store: seeing the general selector body lets LTCG remove the redundant write
around that call. The same experiment changes its standard fastcall value
input from native ECX to private EAX.

The retained public context tests the general selector as ordinary normal-COFF
support, while the complete primary page and established /GL owners keep /GL.
The selector had no established LTCG ownership. Its standard interface and the
native caller's retained stores motivate this opacity hypothesis; they do not
prove original TU partition, code ownership or authorship. Exact acceptance,
original source partition, native-product closure and runtime behavior remain
separate claims.

The independent selector boundary restores the repeated difficulty write and
all116 fields, giving1608 bytes/441 instructions/1521 code+3 alignment+84 table.
It does not establish the selector's original compilation ownership; its own
complete32/native33-byte support contribution remains non-exact.

Named value-ID fields at2C4/67C and secondary file18 preserve the observed
physical types. Passing secondaryFile directly to the factory recovers PUSH EAX
for the known-zero script before loading the file. An extra local file variable
instead forced PUSH0 and shifted the following code by one byte. These source
corrections reduce the full comparison from483 to38 differing bytes. The field
changes preserve existing sizes/offsets and directly affect only the canonical
3836-byte audio apply unit, which receives a separate cold replay.

A shared Quit label before selecting sound11 recovers the native exit branch
without hoisting its sound load across the selection comparison, reducing the
remaining differences to30. The retained complete contribution matches target
size, instruction count, all70 calls,116 address fields and84 owned table bytes.
The30 full differences remain in three regions:9 bytes around EBP save/default
return placement,19 bytes scheduling the first root-ID store versus the secondary
root load, and2 bytes exchanging fastcall argument preparation order. No range
is cropped or normalized. Removing the explicit state guard instead gives a
complete1596/970-difference diagnostic and is discarded.

In this real page context the outer controller is1148/native1224, with1165 full
differences after96 fields; two page-set/update pairs merge again (32/native36
physical calls). This contradicts any claim that adding the real page alone
closes the parent. Its earlier1192-byte result belonged to an isolated context.
The audio apply is3836/110 fields/zero diagnostically and its992-byte caller
retains9 differences. Their canonical acceptance and receipts remain separate.

## Reproduction

The context is the unit `menu-primary` in `config/match-units.toml`. It includes
the actual menu controller and normal callback, the shared animation/sound bodies,
the real stage timer, and arbitrary-input support calls that preserve general
helper interfaces. Diagnostic unresolved-symbol data anchors are never executed.
Build it with:

```sh
scripts/repo-python scripts/build-match-unit.py --unit menu-primary
```

Complete PE/MAP/PDB contributions and the cold source/tool/producer/artifact
receipt define diagnostic extents. The shared field-type correction changes two existing headers. Only one
established exact unit is directly affected and receives a cold strict replay.
Canonical manifests and tool implementations are unchanged; no broad cohort
replay or runtime suite is used.

Later joystick reconstruction adds the real page04 and its2439-byte display
body. That graph changes the shared binding interface and primary-page output;
the isolated30-difference receipt is historical after the current menu header
and sprite-scale correction. See [MENU_JOYSTICK.md](MENU_JOYSTICK.md) for current
context and cold proof. None of the six follow-up pointer/reference/local/scalar/
address-/GS- probes improves the isolated baseline, and none is retained.

## Strict 33-byte shared selection clamp (2026-11-12)

The existing `SelectMenuItem` owner at `0x40DF10..0x40DF30` was not exact
despite complete original native review and source. It reads the selection's
count at `+8`, clamps the requested signed index to `[0,count-1]` when
nonzero, and otherwise publishes the input as-is. The original has three
plain return paths and a negative-value `SETL`/`DEC`/`AND` bit-mask.

Ten natural C++ source alternatives were compiled with pinned VC9 RTM.
An explicit high-limit return followed by `value & (value<0 ? 0 : -1)`
preserves the native `ECX` value / `EDX` selection receiver and restores
the exact signed-mask sequence. The maintained full body is now
**33/33 strict exact**, with a unique normal-COFF COMDAT, no relocation
fields and a cold replay of every byte. That checkpoint covered only the shared selector. The later `/GL` result
below supersedes it and closes the primary page in its own context. The
original nominal class and translation-unit partition remain unknown.

## 2026-12-22: 2-byte residual

`UpdateMenuPage01` now differs from `0x43A0A0` in two bytes (from 26). Two
source facts closed the rest:

- There is no separate range check. The `ja` and the early `push ebp` come from
  the switch itself: `case 3: default: break;` and every arm leaves through
  `break` to the single trailing `return 1`. With `return 1` inside the arms
  VC9 rewrites some returns as `lea eax,[reg-n]`.
- Title-animation creation reads `secondaryRootVmId` through a const reference;
  without it two argument loads and one store are scheduled differently.

The remaining bytes are the order of the two argument moves before
`SelectMenuItem`: the original emits `mov ecx,esi; mov edx,ebp`, the candidate
the reverse. Call-site spelling, clamp helpers and selection-pointer forms do
not change it. Compiling the selector itself with `/GL` in this context gives it
a private convention, so it stays a normal-COFF support object.

## 2026-12-24: the selector is a `/GL` function with a private convention

`SelectMenuItem` is declared `__stdcall (selection, value)` and compiled `/GL`.
The linker passes the value in ECX and the selection in EDX, the 33-byte body is
exact as a linked owner, and callers load ECX first as native does. This
replaces the normal-COFF `__fastcall` hypothesis above and made
`UpdatePauseMenu` exact.

The selector is defined in `MenuPrimary.hpp` as `__declspec(noinline) inline`.
From a `.cpp` definition the compiler learned that the selector preserves ECX
and kept the difficulty there across the call. With the header definition it
uses ESI and stores after the call, as native does, and `UpdateMenuPage01` is
exact (1,608 bytes).
