#include "SecondaryActorInstructionControl.hpp"
// Independent actor and operand inputs preserve the four reader boundaries.
extern "C" void __stdcall SecondaryHostReaderProbe(SecondaryActorStateView *actor, int index, int *intResult, float *realResult, int **intDest, float **realDest)
{
    *intResult = ReadSecondaryHostInteger(actor, index);
    *realResult = ReadSecondaryHostReal(actor, index);
    *intDest = SecondaryHostIntegerDestination(actor);
    *realDest = SecondaryHostFloatDestination(actor);
}
