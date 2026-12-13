#include "EndingSequence.hpp"
#include <string.h>

// Independent entries next to the ending initializer.
unsigned int __cdecl ReadEndingSeenFlag()
{
    return g_EndingSequence->stateFlags & 1u;
}

unsigned int __stdcall ReadEndingCompletionFlag(EndingSequenceView *self)
{
    return (self->stateFlags >> 1) & 1u;
}

unsigned char *__stdcall EndingStatisticsTrailer(unsigned char *statistics)
{
    return statistics + 0x2ddd4;
}

EndingSequenceView *__stdcall ConstructEndingSequence(EndingSequenceView *self)
{
    memset(self, 0, sizeof(*self));
    self->flags |= 2;
    g_EndingSequence = self;
    return self;
}
