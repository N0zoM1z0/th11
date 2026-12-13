#include "StageTweenTypes.hpp"

StageFogView *__stdcall InitializeStageFog(StageFogView *self, float start, float end,
    float blue, float green, float red, float alpha);

extern "C" StageFogView *__stdcall StageFogInitializationProbe(StageFogView *self,
    float start, float end, float blue, float green, float red, float alpha)
{
    return InitializeStageFog(self, start, end, blue, green, red, alpha);
}
