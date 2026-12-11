// Independent operand inputs keep both reference and argument readers live.
// Diagnostic context only; not an original game caller.
#include "SecondaryActorInstructionControl.hpp"
extern "C" void __stdcall VmReaderProbe(SecondaryActorStateView *state, int index, int ref, float real, int *i, float *f)
{
    *i = ReadSecondaryHostInteger(state, index);
    *f = ReadSecondaryHostReal(state, index);
    *i = ReadSecondaryHostIntegerValue(state, index, ref);
    *f = ReadSecondaryHostRealValue(state, index, real);
    *SecondaryHostFloatDestination(state) = real;
}
