#include "SoundQueue.hpp"

void __cdecl AdvanceRuntimeMusicFade();

extern "C" void __stdcall RuntimeMusicFadeProbe(MusicControllerView *music, int volume)
{
    AdvanceRuntimeMusicFade();
    SetMusicBufferVolume(music, volume);
}

int __stdcall StartPreparedMusic(SoundManagerQueueView *self, int index);
extern "C" __declspec(dllexport) int __stdcall RuntimeMusicStartProbe(SoundManagerQueueView *self, int index)
{
    return StartPreparedMusic(self, index);
}
