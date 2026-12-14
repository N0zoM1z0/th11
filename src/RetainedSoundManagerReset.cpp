#include "RuntimeSoundInitialization.hpp"
#include <string.h>

RuntimeSoundOwnerView *__cdecl ResetRetainedSoundManager()
{
    RuntimeSoundOwnerView *self = reinterpret_cast<RuntimeSoundOwnerView *>(&g_SoundManagerQueue);
    memset(self, 0, sizeof(*self));
    int *bufferValues = reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(self) + 0x408);
    for (int i = 0; i < 128; ++i)
        bufferValues[i] = -1;
    return self;
}
