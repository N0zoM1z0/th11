#include "SecondaryScript.hpp"

// Standalone non-deleting entry. The real program destructor releases the
// subroutine table and restores the base virtual table.
void __stdcall DestroyRetainedSecondaryProgram(SecondaryProgramView *self)
{
    self->~SecondaryProgramView();
}
