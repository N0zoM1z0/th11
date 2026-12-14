#include "SecondaryScript.hpp"

float __stdcall ReadSecondaryManagerRealArgument(SecondaryManager *, int);
float *__stdcall SecondaryManagerFloatDestination(SecondaryManager *);

extern "C" float __stdcall SecondaryManagerArgumentAdaptersProbe(
    SecondaryManager *self, int index, SecondaryVm *vm, float value)
{
    *SecondaryManagerFloatDestination(self) = value;
    *SecondaryFloatDestination(vm, index) = value;
    return ReadSecondaryManagerRealArgument(self, index) + ReadSecondaryFloatArgument(vm, index);
}
