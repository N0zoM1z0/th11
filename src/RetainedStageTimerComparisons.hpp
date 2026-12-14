#pragma once
#include "StageTimerComparison.hpp"

struct RetainedStageTimerComparisonView : StageTimerComparisonView
{
    int AtOrAfter(int frame) const;
    int After(int frame) const;
    int Before(int frame) const;
    int At(int frame) const;
};
