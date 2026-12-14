#include "StageAuxiliary.hpp"
#include <new>

// Retained storage release after the real object destructor.

StageAuxiliaryView *__stdcall ReleaseRetainedStageAuxiliary(StageAuxiliaryView *self)
{
    self->~StageAuxiliaryView();
    ::operator delete(self);
    return self;
}
