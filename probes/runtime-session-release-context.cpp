// Independent owner and command arguments; diagnostic image is not runnable.
#include "RuntimeSessionRelease.hpp"
#include "SoundQueue.hpp"

extern "C" int __stdcall RuntimeSessionReleaseProbe(int kind,
    MainRuntimeView *runtime, RuntimeFrameTimingOwned *timing,
    SoundManagerQueueView *sound, int opcode, int value, const char *text)
{
    switch (kind)
    {
    case 0: return ReleaseRuntimeSession(runtime);
    case 1: delete timing; break;
    case 2: EnqueueSoundCommand(sound, opcode, value, text); break;
    }
    return 0;
}
