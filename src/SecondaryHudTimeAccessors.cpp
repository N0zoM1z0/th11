#include "SecondaryActorRuntime.hpp"
#include "SecondaryDebugHudLifetime.hpp"

AnimationVmView *__cdecl GetSecondaryHudPersistentVm()
{
    SecondaryDebugHudOwned *hud =
        reinterpret_cast<SecondaryDebugHudOwned *>(g_SecondaryActorHud);
    return reinterpret_cast<AnimationVmView *>(&hud->persistentVm);
}

void __stdcall SetSecondaryHudCountdown(int seconds, int hundredths)
{
    SecondaryActorHudView *hud = g_SecondaryActorHud;
    hud->seconds = seconds > 99 ? 99 : seconds;
    hud->hundredths = seconds > 99 ? 99 : hundredths;
}
