#include "SoundQueue.hpp"

namespace
{
template<int Mode, int Scale, int Offset, bool Stop>
__forceinline void AdvanceRuntimeFadeMode(MusicControllerView *self)
{
    int &mode = self->fadeEnabled;
    if (mode == Mode)
    {
        int remaining = static_cast<int>(static_cast<unsigned int>(self->fadeRemaining) - 1);
        self->fadeRemaining = remaining;
        if (remaining <= 0)
        {
            SoundBufferView **buffers = self->buffers;
            mode = 0;
            if (Stop) buffers[0]->Stop();
        }
        else
        {
            int product = static_cast<int>(static_cast<unsigned int>(remaining) *
                static_cast<unsigned int>(Scale));
            int quotient = product / self->fadeInitial;
            int volume = static_cast<int>(static_cast<unsigned int>(quotient) +
                static_cast<unsigned int>(Offset));
            SetMusicBufferVolume(self, volume);
        }
    }
}
}

// 0x42B8E0: the frame callback advances all four fade modes in this order.
void __cdecl AdvanceRuntimeMusicFade()
{
    if (!g_MusicController) return;
    AdvanceRuntimeFadeMode<1, 5000, -5000, true>(g_MusicController);
    AdvanceRuntimeFadeMode<2, -5000, 0, false>(g_MusicController);
    AdvanceRuntimeFadeMode<4, 1000, -1000, false>(g_MusicController);
    AdvanceRuntimeFadeMode<3, -1000, 0, false>(g_MusicController);
}
