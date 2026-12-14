#include "SecondaryGameplay.hpp"
#include "SecondaryHud.hpp"
void __stdcall PrepareSecondaryMasterDestruction(SecondaryMasterView *self);

// Keep the native nonconstant call contracts visible to LTCG.
extern "C" __declspec(dllexport) void __stdcall SecondaryGameplayRealCalleesProbe(
    SecondaryMasterView *master, const char *name, SecondaryHostSpawnArguments *args,
    int value, int selection, MainRuntimeView *runtime, int mode,
    SecondaryHostSelectionState *settings, int effect, int duration, int color0, int color1, int priority)
{
    PrepareSecondaryMasterDestruction(master);
    CreateSecondaryHostActor(name, args);
    StartSecondaryGameplayAudio(value, selection);
    SetSecondaryGameplayRuntimeMode(runtime, mode);
    UpdateSecondaryGameplayGauges(settings);
    CreateSecondaryHudScreenEffect(effect, duration, color0, color1, priority);
}
