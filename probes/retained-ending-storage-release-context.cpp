#include "EndingSequence.hpp"
#include <new>

EndingTextPlayerView *__stdcall ReleaseRetainedEndingText(EndingTextPlayerView *self);
EndingSequenceView *__stdcall ReleaseRetainedEndingSequence(EndingSequenceView *self);

extern "C" void *__stdcall RetainedEndingStorageReleaseProbe(EndingTextPlayerView *value0, EndingSequenceView *value1, int operation)
{
    switch (operation)
    {
    case 0: return ReleaseRetainedEndingText(value0);
    case 1: return ReleaseRetainedEndingSequence(value1);
    }
    return 0;
}
