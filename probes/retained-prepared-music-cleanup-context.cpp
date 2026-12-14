#include "SoundQueue.hpp"

void __stdcall ClearRetainedPreparedMusicSlot(SoundManagerQueueView *, int);

extern "C" void __stdcall RetainedPreparedMusicCleanupProbe(SoundManagerQueueView *self, int index)
{
    ClearRetainedPreparedMusicSlot(self, index);
}
