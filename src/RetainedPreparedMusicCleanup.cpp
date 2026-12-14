#include "SoundQueue.hpp"
#include <stdlib.h>

// The prepared-music loader publishes the compressed buffer in this array.
void __stdcall ClearRetainedPreparedMusicSlot(SoundManagerQueueView *self, int index)
{
    unsigned char **loaded = reinterpret_cast<unsigned char **>(
        reinterpret_cast<unsigned char *>(self) + 0x1ec0);
    if (loaded[index])
    {
        free(loaded[index]);
        loaded[index] = 0;
    }
}
