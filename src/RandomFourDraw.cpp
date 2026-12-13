#include "Random.hpp"

unsigned int __fastcall RandomNext32AdvanceFour(RandomStateView *self)
{
    union
    {
        unsigned __int64 value;
        unsigned short halves[4];
    } result;

    result.halves[0] = RandomNext16(self);
    result.halves[1] = RandomNext16(self);
    result.halves[2] = RandomNext16(self);
    result.halves[3] = RandomNext16(self);
    return static_cast<unsigned int>(result.value);
}
