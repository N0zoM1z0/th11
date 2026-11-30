#include "SoundQueue.hpp"

void __cdecl AdvanceRuntimeMusicFade();

extern "C" void __stdcall RuntimeMusicFadeProbe(MusicControllerView *music, int volume)
{
    AdvanceRuntimeMusicFade();
    SetMusicBufferVolume(music, volume);
}
