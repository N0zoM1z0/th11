#include "SoundQueue.hpp"

int __stdcall EnqueueMenuMusicFade(float duration);

extern "C" int __stdcall MenuTransitionAudioProbe(float duration,
    SoundManagerQueueView *manager, int opcode, int value, const char *text)
{
    EnqueueSoundCommand(manager, opcode, value, text);
    return EnqueueMenuMusicFade(duration);
}
