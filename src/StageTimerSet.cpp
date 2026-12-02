#include "StageResource.hpp"

// Complete native 0x406100..0x40613A. This standalone /GL definition keeps
// the out-of-line boundary used by the ending message-reset path.
void __stdcall SetStageTimer(StageTimerView *self, int frame)
{
    if (!(self->flags & 1))
    {
        self->fraction = 0.0f;
        self->current = 0;
        self->previous = -999999;
        self->scale = &g_AnimationTimeScale;
        self->flags |= 1;
    }
    self->current = frame;
    self->previous = static_cast<int>(static_cast<unsigned int>(frame) - 1);
    self->fraction = static_cast<float>(frame);
}
