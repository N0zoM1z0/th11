#include "EndingSequence.hpp"
unsigned int __cdecl ReadEndingSeenFlag();
unsigned int __stdcall ReadEndingCompletionFlag(EndingSequenceView *);
unsigned char *__stdcall EndingStatisticsTrailer(unsigned char *);
EndingSequenceView *__stdcall ConstructEndingSequence(EndingSequenceView *);
extern "C" unsigned int __stdcall EndingSequenceAccessProbe(EndingSequenceView *self, unsigned char *statistics)
{
    EndingSequenceView *owner = ConstructEndingSequence(self);
    return ReadEndingSeenFlag() + ReadEndingCompletionFlag(owner) + *EndingStatisticsTrailer(statistics);
}
