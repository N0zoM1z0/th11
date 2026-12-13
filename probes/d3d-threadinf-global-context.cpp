#include "D3DThreadInfLifecycle.hpp"

D3DThreadInfView *__cdecl ConstructGlobalD3DThreadInf();

extern "C" D3DThreadInfView *__cdecl D3DThreadInfGlobalProbe()
{
    return ConstructGlobalD3DThreadInf();
}
