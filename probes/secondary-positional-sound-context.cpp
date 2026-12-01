#include "SecondaryActorRuntime.hpp"

extern "C" void __stdcall SecondaryPositionalSoundProbe(int sound, float x)
{
    QueueSecondaryActorSound(sound, x);
}
