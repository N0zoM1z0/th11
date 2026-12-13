#include "Random.hpp"

extern RandomStateView g_TextRandomState;

void __cdecl ResetTextRandomCallCount()
{
    g_TextRandomState.calls = 0;
}

unsigned short __cdecl ReadTextRandomSeed()
{
    return g_TextRandomState.seed;
}
