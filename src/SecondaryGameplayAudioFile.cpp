#include "SoundQueue.hpp"
#include <string.h>
#pragma intrinsic(strcpy)

extern unsigned char *g_SecondaryGameplayStatistics;

// The independent filename-based music path queues a WAV companion.
int __stdcall StartSecondaryGameplayAudioFile(const char *filename, int selection)
{
    char path[256];
    strcpy(path, filename);
    char *extension = strrchr(path, '.');
    extension[1] = 'w';
    extension[2] = 'a';
    extension[3] = 'v';
    g_SecondaryGameplayStatistics[selection + 0x2ddfa] = 1;
    EnqueueSoundCommand(&g_SoundManagerQueue, 2, -1, path);
    return 0;
}
