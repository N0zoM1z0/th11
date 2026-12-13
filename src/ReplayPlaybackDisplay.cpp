#include "GameInf.hpp"
#include "SecondaryReplayState.hpp"
#include "AsciiLifecycle.hpp"
#include "AsciiFormatting.hpp"

// Replay playback draws the recorded byte using the game's threshold colors.
int __stdcall DrawReplayPlaybackValue(ReplayStateView *self)
{
    if (g_Game && self->mode && self->mode == 1)
    {
        CameraVector position = {383.0f, 450.0f, 0.0f};
        double value = *reinterpret_cast<unsigned char *>(&self->unknown1c8);
        unsigned int color;
        if (value < 30.0) color = 0xff5050ff;
        else if (value < 50.0) color = 0xffa0a0ff;
        else color = 0xffffffff;
        g_AsciiManager->color = color;
        AsciiManagerPrint(reinterpret_cast<AsciiManagerView *>(g_AsciiManager),
            &position.x, "%3d", *reinterpret_cast<unsigned char *>(&self->unknown1c8));
        g_AsciiManager->color = 0xffffffff;
    }
    return 1;
}
