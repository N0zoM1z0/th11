#include "Random.hpp"

unsigned int __stdcall RandomNext32Copy(RandomStateView *self);
extern "C" unsigned int __stdcall RandomNext32CopyProbe(RandomStateView *a, RandomStateView *b)
{
    unsigned int first = RandomNext32Copy(a);
    return first ^ RandomNext32Copy(b);
}
