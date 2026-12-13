// Independent caller context; the input state is unknown.
#include "../src/Random.hpp"

unsigned int __fastcall RandomNext32AdvanceFour(RandomStateView *self);

extern "C" unsigned int __stdcall RandomFourDrawProbe(RandomStateView *self)
{
    return RandomNext32AdvanceFour(self);
}

extern "C" __declspec(dllexport) unsigned int __fastcall RandomFourDrawTail(RandomStateView *self)
{
    return RandomNext32AdvanceFour(self);
}
