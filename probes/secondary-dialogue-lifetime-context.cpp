#include "SecondaryDialogueLifetime.hpp"

typedef void (__stdcall *SecondaryDialogueStarter)(int);

extern "C" SecondaryDialogueStarter __stdcall SecondaryDialogueLifetimeProbe()
{
    return StartSecondaryDialogue;
}
