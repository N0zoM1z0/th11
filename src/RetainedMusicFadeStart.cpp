#include "RuntimeSoundInitialization.hpp"

void __stdcall StartRetainedMusicFade(MusicControllerView *self, float seconds)
{
    self->fadeEnabled = 1;
    self->fadeInitial = self->fadeRemaining = static_cast<int>(seconds * 60.0);
}

void __stdcall StartRetainedPreparedMusicFade(RuntimeSoundOwnerView *self, float seconds)
{
    MusicControllerView *music = self->music;
    if (music)
    {
        music->fadeEnabled = 1;
        music->fadeInitial = music->fadeRemaining = static_cast<int>(seconds * 60.0);
    }
}
