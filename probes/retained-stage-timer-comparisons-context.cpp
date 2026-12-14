#include "RetainedStageTimerComparisons.hpp"
extern "C" int __stdcall RetainedStageTimerComparisonsProbe(const RetainedStageTimerComparisonView *timer, int frame, int op)
{
    switch (op)
    {
    case 0: return timer->AtOrAfter(frame);
    case 1: return timer->After(frame);
    case 2: return timer->Before(frame);
    case 3: return timer->At(frame);
    }
    return 0;
}
