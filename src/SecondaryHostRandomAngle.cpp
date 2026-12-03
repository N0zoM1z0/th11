#include "SecondaryActorInstructions.hpp"
#include "Random.hpp"
extern RandomStateView g_TextRandomState;

float __stdcall SecondaryHostRandomAngle()
{
    float unit = static_cast<float>(static_cast<float>(RandomNext32(&g_TextRandomState)) *
        (1.0 / 2147483648.0) - 1.0);
    float angle = static_cast<float>(unit * static_cast<double>(3.1415927f));
    return angle;
}
