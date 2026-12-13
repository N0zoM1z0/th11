#include "StageResource.hpp"

void __stdcall ResetStageTimerFieldsCopy(StageTimerView *);
int __stdcall LoadStageResourceStatus(StageResourceView *, const char *);

extern "C" int __stdcall StageRetainedEntriesProbe(StageTimerView *timer,
    StageResourceView *stage, const char *filename, int operation)
{
    if (operation == 0)
    {
        ResetStageTimerFieldsCopy(timer);
        return 0;
    }
    return LoadStageResourceStatus(stage, filename);
}
