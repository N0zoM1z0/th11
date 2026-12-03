#include "SecondaryPlayerDeath.hpp"
#include "SecondaryPlayerController.hpp"

void __cdecl ResetSecondaryPlayerControllerState();

extern "C" void __stdcall ResetPlayerDynamicProbe(SecondaryActorHudView *hud,
    int lives, int fragments, SecondaryDamageReferencesView *controller)
{
    ResetSecondaryPlayerControllerState();
    if (hud)
        UpdateSecondaryLivesDisplay(hud, lives, fragments);
    if (controller)
        ResetSecondaryPlayerEmitters(controller);
    else
        ResetSecondaryPatternSlot();
}
