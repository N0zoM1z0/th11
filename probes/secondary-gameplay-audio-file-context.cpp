#include "SoundQueue.hpp"

int __stdcall StartSecondaryGameplayAudioFile(const char *filename, int selection);
extern "C" int __stdcall SecondaryGameplayAudioFileProbe(
    const char *filename, int selection, SoundManagerQueueView *manager,
    int opcode, int value, const char *text)
{
    int result = StartSecondaryGameplayAudioFile(filename, selection);
    EnqueueSoundCommand(manager, opcode, value, text);
    return result;
}
