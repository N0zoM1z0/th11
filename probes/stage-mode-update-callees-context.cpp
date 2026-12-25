#include "StageAuxiliary.hpp"
#include "MeshEffects.hpp"
#include "SecondaryActorRuntime.hpp"
void __stdcall EndSecondarySpecialState(int value);
extern "C" __declspec(dllexport) void __stdcall StageModeUpdateCalleesProbe(int value, int sound, float x)
{
    EndSecondarySpecialState(value);
    g_SoundManagerQueue.QueueEffect(sound);
    QueueSecondaryActorSound(sound, x);
}
