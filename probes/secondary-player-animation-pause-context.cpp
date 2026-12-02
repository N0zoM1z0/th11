#include "SecondaryDialogue.hpp"

typedef void (__cdecl *PauseCallback)();
extern "C" PauseCallback __stdcall SecondaryPlayerAnimationPauseProbe()
{
    return MarkSecondaryDialoguePlayerClear;
}
