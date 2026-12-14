#include "StageResource.hpp"

void __stdcall InvalidateRetainedStageTimer(StageTimerView *self)
{
    self->flags &= ~1u;
}

float __stdcall ReadRetainedStageTimerScale(const StageTimerView *self)
{
    return *self->scale;
}
