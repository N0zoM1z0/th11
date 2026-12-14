#include "StageResource.hpp"
void __stdcall InvalidateRetainedStageTimer(StageTimerView *);
float __stdcall ReadRetainedStageTimerScale(const StageTimerView *);

extern "C" float __stdcall RetainedTimerQueriesProbe(StageTimerView *self, int invalidate)
{
    if (invalidate) InvalidateRetainedStageTimer(self);
    return ReadRetainedStageTimerScale(self);
}
