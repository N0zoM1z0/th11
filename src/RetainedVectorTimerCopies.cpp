#include "SecondaryScript.hpp"
#include "StageResource.hpp"

// Separate retained entries with the same physical field layouts as the
// independently recovered vector setter and stage timer predicate.
void __stdcall SetRetainedVectorComponents4231B0(SecondaryVector2 *vector, float x, float y)
{
    vector->x = x;
    vector->y = y;
}

int __stdcall RetainedTimerChanged42F3D0(const StageTimerView *time)
{
    return time->current != time->previous;
}
