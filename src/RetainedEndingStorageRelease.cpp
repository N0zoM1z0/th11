#include "EndingSequence.hpp"
#include <new>

// Retained storage release after the real object destructor.

EndingTextPlayerView *__stdcall ReleaseRetainedEndingText(EndingTextPlayerView *self)
{
    self->~EndingTextPlayerView();
    ::operator delete(self);
    return self;
}

EndingSequenceView *__stdcall ReleaseRetainedEndingSequence(EndingSequenceView *self)
{
    self->~EndingSequenceView();
    ::operator delete(self);
    return self;
}
