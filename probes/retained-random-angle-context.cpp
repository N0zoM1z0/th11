#include "Random.hpp"

float __stdcall RetainedRandomAngle(RandomStateView *);

extern "C" float __stdcall RetainedRandomAngleProbe(RandomStateView *random, RandomStateView *other)
{
    RandomNext32(other);
    return RetainedRandomAngle(random);
}
