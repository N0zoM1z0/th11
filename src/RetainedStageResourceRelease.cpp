#include "StageResource.hpp"
#include <new>

StageResourceView *__stdcall DeleteRetainedStageResource(StageResourceView *self)
{
    self->~StageResourceView();
    ::operator delete(self);
    return self;
}

void __stdcall DeleteRetainedStageResourceIfPresent(StageResourceView *self)
{
    if (self)
    {
        self->~StageResourceView();
        ::operator delete(self);
    }
}

void __stdcall DestroyRetainedEmbeddedVm(StageEmbeddedVm *self)
{
    self->~StageEmbeddedVm();
}
