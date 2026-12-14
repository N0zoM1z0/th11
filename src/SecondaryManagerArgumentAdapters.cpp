#include "SecondaryScript.hpp"

float __stdcall ReadSecondaryManagerRealArgument(SecondaryManager *self, int index)
{
    SecondaryVm *volatile &current = self->current;
    return ReadSecondaryFloatArgument(current, index);
}

float *__stdcall SecondaryManagerFloatDestination(SecondaryManager *self)
{
    SecondaryVm *volatile &current = self->current;
    return SecondaryFloatDestination(current, 0);
}
