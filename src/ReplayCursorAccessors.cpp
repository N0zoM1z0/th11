#include "ReplayRecordStageLink.hpp"
#include "ReplayInputRepeat.hpp"

void __stdcall ResetReplayStageLinkCursors(ReplayRecordStageLink *self)
{
    unsigned char *events = self->eventsBegin;
    unsigned char *samples = self->eventsEnd;
    self->eventsBeginCopy = events;
    self->eventsEndCopy = samples;
    self->unknown014 = 0;
}

unsigned int __stdcall ReadReplayInputHeldFrames(const ReplayInputRepeatView *self, int key)
{
    if (self->current & (1u << key))
        return self->heldFrames[key];
    return 999;
}
