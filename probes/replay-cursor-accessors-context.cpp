#include "ReplayRecordStageLink.hpp"
#include "ReplayInputRepeat.hpp"

void __stdcall ResetReplayStageLinkCursors(ReplayRecordStageLink *);
unsigned int __stdcall ReadReplayInputHeldFrames(const ReplayInputRepeatView *, int);

extern "C" unsigned int __stdcall ReplayCursorAccessorsProbe(
    ReplayRecordStageLink *link, const ReplayInputRepeatView *input, int key)
{
    ResetReplayStageLinkCursors(link);
    return ReadReplayInputHeldFrames(input, key);
}
