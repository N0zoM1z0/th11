#include "D3DThreadInfLifecycle.hpp"
#include <new>

extern "C" void __stdcall D3DThreadInfLifecycleProbe(D3DThreadInfView *self, int action)
{
    if (action == 0)
        new (self) D3DThreadInfView;
    else if (action == 1)
        self->~D3DThreadInfView();
    else
        delete self;
}
