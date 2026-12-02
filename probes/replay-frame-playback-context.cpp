#include "ReplayFramePlayback.hpp"

typedef int (__fastcall *ReplayPlaybackCallback)(void *);

extern "C" ReplayPlaybackCallback __stdcall ReplayPlaybackProbe()
{
    return ReplayPlaybackUpdate;
}
