#include "SecondaryScript.hpp"
#include <new>

// The two retained entries have the same physical release operation.
// Their distinct original nominal ownership is not established.
SecondaryProgramView *__stdcall ReleaseRetainedSecondaryProgram(SecondaryProgramView *self)
{
    self->~SecondaryProgramView();
    ::operator delete(self);
    return self;
}

SecondaryProgramView *__stdcall ReleaseRetainedSecondaryProgramCopy(SecondaryProgramView *self)
{
    self->~SecondaryProgramView();
    ::operator delete(self);
    return self;
}
