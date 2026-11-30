#include "RuntimeGameHelpers.hpp"
#include "Chain.hpp"

extern "C" int __stdcall RuntimeGameHelpersProbe(GameInf *game,
    RuntimeGameClockView *clock, const char *filename, const CameraVector *position,
    ChainElement *element)
{
    element->callback = reinterpret_cast<ChainCallback>(RuntimeGameDrawCallback);
    ClearRuntimeGameDrawCounters();
    AdvanceRuntimeGameClock(clock);
    SetRuntimeGameProgramFilename(filename);
    RuntimeGameScreenPosition(position);
    return ResetRuntimeGameDrawCounters() + RuntimeGameDrawCallback(game);
}
