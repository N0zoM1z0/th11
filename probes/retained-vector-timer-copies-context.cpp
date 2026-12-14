#include "SecondaryScript.hpp"
#include "StageResource.hpp"

void __stdcall SetRetainedVectorComponents4231B0(SecondaryVector2 *, float, float);
int __stdcall RetainedTimerChanged42F3D0(const StageTimerView *);

extern "C" int __stdcall RetainedVectorTimerCopiesProbe(SecondaryVector2 *vector,
    float x, float y, const StageTimerView *timer)
{
    SetRetainedVectorComponents4231B0(vector, x, y);
    return RetainedTimerChanged42F3D0(timer);
}
