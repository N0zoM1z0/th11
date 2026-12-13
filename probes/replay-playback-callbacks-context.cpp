#include "SecondaryReplayState.hpp"
#include "AsciiFormatting.hpp"

int __fastcall ReplayPlaybackPacing(void *context);
int __fastcall ReplayPlaybackDraw(void *context);

ChainCallback g_ReplayPlaybackCallbacks[] = {
    ReplayPlaybackPacing, ReplayPlaybackDraw
};

extern "C" int __stdcall ReplayPlaybackCallbacksProbe(
    ReplayStateView *state, int kind, AsciiManagerView *ascii,
    const float *position, const char *format, int value)
{
    AsciiManagerPrint(ascii, position, format, value);
    return g_ReplayPlaybackCallbacks[kind](state);
}
