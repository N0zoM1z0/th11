# Runtime music fade update

TH11 v1.00a's 255-byte function at 0x42B8E0 advances the global music
controller's fade modes in order 1, 2, 4, 3. The runtime update calls it at
0x42905D. A null controller returns immediately. Each matching mode decrements
the remaining frame count, clears the mode on completion and otherwise calls
SetMusicBufferVolume. Only mode 1 stops the first sound buffer on completion.

The gain formulas are remaining / initial scaled by 5000, -5000, 1000 or
-1000; modes 1 and 4 then subtract 5000 or 1000. The global controller is
reloaded between modes, including after buffer/volume calls. No additional
null check, final-volume write or division guard is present.

`RuntimeMusicFade.cpp` retains the decremented count in a local and references
the mode field explicitly. With real SoundQueue/MusicStream producers and a
generic volume caller, pinned VC9 `/O2 /Ob1 /EHsc /GL` produces a complete
228-byte candidate against the 255-byte target. The target reloads through
ECX and addresses the mode through EDX; the candidate keeps the controller
in ESI and caches zero in EDI. The four signed divisions, multipliers,
volume-call conventions and final tail call are present. This is a
source-present frontier, without exact credit.

Useful failed attempts:

- A helper that rereads the remaining field produces 230 bytes and caches
  both zero and minus one in preserved registers.
- Calling the four existing StepMusicFadeMode functions gives a 30-byte
  wrapper: the compiler specializes their controller arguments away but does
  not inline them, even with `/Ob2` on the caller.
- Compiling the MusicStream producer with `/Ob2` inlines modes 2, 4 and 3,
  leaving mode 1 as a call and producing 176 bytes. It also uses memory
  decrements, unlike the target's load/decrement/store sequence.

Passing the mode field separately or using it as an inline helper's receiver
also leaves the 228-byte body unchanged. Hoisting the buffer-table read and
inverting the countdown branch do not change scheduling. See
`.analysis/runtime-music-fade-mode-pointer-20261204.log`.

Direct Ghidra review confirms a contiguous 0x42B8E0..0x42B9DE body, both
returns, the final tail call, no jump table or foreign interior reference,
and one INT3 byte before the next entry. The raw apparent pointer at 0x43C33B
crosses a short-branch displacement and `MOV ECX, 0x42`; the unaligned .rdata
match at 0x48E2F3 is not a recognized reference and points into an instruction.
Evidence: `.analysis/runtime-mode-and-music-review-20261130.txt` and
`.analysis/runtime-music-fade-extents-20261130.txt`.

The `advance-runtime-music-fade` frontier records the complete target extent
and the candidate's actual global/call fields. Strict comparison rejects
the 228-byte PDB contribution against the full 255-byte
requirement before byte replay. The next code-generation
question is how the original inline method context preserves each mode's
receiver and mode-field address without sharing a constant-zero register.

## Real stream-start context and buffer-table lifetime (2026-12-13)

The prepared-music start owner passes the address of g_MusicController
to CreateMemoryMusicStream. Retaining that real call path in the
focused link restores the native controller reloads between modes,
the mode-field pointer and the separate zero stores. The complete
cold contribution grows from 228 to the target's 255 bytes.
All eight native fields (four global reads and four volume calls,
including the tail jump) now replay at their reviewed offsets.

Capturing the buffer-table pointer before clearing the mode further
reduces the strict mismatch from eight to two bytes, +38 and +47:
VC9 reuses ESI for that table while native uses EAX. The target's
buffer load, mode store and virtual Stop call otherwise align.
The alternative buffer-value and reference forms do not improve this.
No existing exact unit consumes the changed fade source or probe.
Evidence: .analysis/gpt-web-20261213n/fade-strict.json,
fade-selected-diagnostic.log and fade-affected.log.

## Complete 255-byte exact owner (2026-12-14)

Use the direct `self->fadeEnabled = 0` member store in the completed
mode and then stop `self->buffers[0]` for mode 1. Although the comparison
still uses the local mode reference, the direct member assignment gives
VC9 enough alias information to schedule the buffer table into EAX
before the clear and dereference it afterward. Writing through the
local mode reference with the same direct Stop expression leaves eight
differences; taking the table snapshot leaves two. The final natural
C++ source matches all 255 bytes, including every one of the eight
reviewed address fields. No other exact unit consumes this source.
Evidence: `.analysis/gpt-web-20261214b/fade-direct-stop-self-strict.json`.
