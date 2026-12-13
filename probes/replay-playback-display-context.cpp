#include "SecondaryReplayState.hpp"
#include "AsciiFormatting.hpp"

int __stdcall DrawReplayPlaybackValue(ReplayStateView *self);
extern "C" int __stdcall ReplayPlaybackDisplayProbe(ReplayStateView *state,
    AsciiManagerView *ascii, const float *position, const char *format, int value)
{
    AsciiManagerPrint(ascii, position, format, value);
    return DrawReplayPlaybackValue(state);
}
