#include "GameInf.hpp"
#include "SecondaryReplayState.hpp"
#include "InputBackend.hpp"

int __stdcall DrawReplayPlaybackValue(ReplayStateView *self);

// Return the replay pacing status used by the auxiliary chain callback.
int __fastcall ReplayAuxiliaryUpdate(void *context)
{
    ReplayStateView *self = static_cast<ReplayStateView *>(context);
    if (g_Game && !g_Game->flag2 && self->mode == 1 &&
        (g_InputState.current & 0x200))
    {
        int interval = 6;
        if (self->frame % interval)
            return interval;
    }
    return 1;
}

int __fastcall ReplayDrawCallback(void *context)
{
    if (g_Game && g_Game->flag2)
        return 1;
    return DrawReplayPlaybackValue(static_cast<ReplayStateView *>(context));
}
