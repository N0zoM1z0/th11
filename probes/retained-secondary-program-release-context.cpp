#include "SecondaryScript.hpp"

SecondaryProgramView *__stdcall ReleaseRetainedSecondaryProgram(SecondaryProgramView *);
SecondaryProgramView *__stdcall ReleaseRetainedSecondaryProgramCopy(SecondaryProgramView *);

extern "C" SecondaryProgramView *__stdcall RetainedSecondaryProgramReleaseProbe(SecondaryProgramView *self)
{
    return ReleaseRetainedSecondaryProgram(self);
}

extern "C" SecondaryProgramView *__stdcall RetainedSecondaryProgramReleaseCopyProbe(SecondaryProgramView *self)
{
    return ReleaseRetainedSecondaryProgramCopy(self);
}
