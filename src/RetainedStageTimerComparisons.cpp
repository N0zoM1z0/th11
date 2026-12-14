#include "RetainedStageTimerComparisons.hpp"

// Independent retained entries use the same signed current-frame field.

int RetainedStageTimerComparisonView::AtOrAfter(int frame) const
{
    return current >= frame;
}

int RetainedStageTimerComparisonView::After(int frame) const
{
    return current > frame;
}

int RetainedStageTimerComparisonView::Before(int frame) const
{
    return current < frame;
}

int RetainedStageTimerComparisonView::At(int frame) const
{
    return current == frame;
}
