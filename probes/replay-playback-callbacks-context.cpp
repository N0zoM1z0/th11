#include "SecondaryReplayState.hpp"
#include "AsciiFormatting.hpp"

int __fastcall ReplayAuxiliaryUpdate(void *context);
int __fastcall ReplayDrawCallback(void *context);

ChainCallback g_ReplayPlaybackCallbacks[] = {
    ReplayAuxiliaryUpdate, ReplayDrawCallback
};

extern "C" int __stdcall ReplayPlaybackCallbacksProbe(
    ReplayStateView *state, int kind, AsciiManagerView *ascii,
    const float *position, const char *format, int value)
{
    AsciiManagerPrint(ascii, position, format, value);
    return g_ReplayPlaybackCallbacks[kind](state);
}
