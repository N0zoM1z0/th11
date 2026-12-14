#include "RuntimeSoundInitialization.hpp"

void __stdcall StartRetainedMusicFade(MusicControllerView *, float);
void __stdcall StartRetainedPreparedMusicFade(RuntimeSoundOwnerView *, float);

extern "C" void __stdcall RetainedMusicFadeStartProbe(
    MusicControllerView *music, RuntimeSoundOwnerView *owner, float seconds, int prepared)
{
    if (prepared) StartRetainedPreparedMusicFade(owner, seconds);
    else StartRetainedMusicFade(music, seconds);
}
