#include "SecondaryScript.hpp"

int *__stdcall SecondaryManagerIntegerDestination(SecondaryManager *);
int __stdcall ReadSecondaryManagerIntegerValue(SecondaryManager *, int, int);
float __stdcall ReadSecondaryManagerRealValue(SecondaryManager *, int, float);

extern "C" void __stdcall SecondaryManagerOperandAdaptersProbe(SecondaryManager *self,
    int index, int value, float real, int **out, int *integer, float *floating)
{
    *out = SecondaryManagerIntegerDestination(self);
    *integer = ReadSecondaryManagerIntegerValue(self, index, value);
    *floating = ReadSecondaryManagerRealValue(self, index, real);
}
