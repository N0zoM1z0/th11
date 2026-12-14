#include "SecondaryScript.hpp"
void __stdcall DestroyRetainedSecondaryProgram(SecondaryProgramView *);
extern "C" void __stdcall RetainedSecondaryProgramDestructorProbe(SecondaryProgramView *self)
{
    DestroyRetainedSecondaryProgram(self);
}
