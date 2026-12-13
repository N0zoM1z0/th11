#include "StageTweenTypes.hpp"

// Initialize the six scalar parameters and derive their packed color.
StageFogView *__stdcall InitializeStageFog(StageFogView *self, float start, float end,
    float blue, float green, float red, float alpha)
{
    self->start = start;
    self->end = end;
    self->channels[0] = blue;
    self->channels[1] = green;
    self->channels[2] = red;
    self->channels[3] = alpha;
    self->Pack();
    return self;
}
