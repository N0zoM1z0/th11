#include "Random.hpp"

// The retained angle generator scales the raw unsigned draw directly
// by the native float-rounded radians divisor, then subtracts pi.
float __stdcall RetainedRandomAngle(RandomStateView *random)
{
    return static_cast<float>(static_cast<float>(RandomNext32(random)) /
        683565248.0 - static_cast<double>(3.1415927f));
}
