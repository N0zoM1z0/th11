// Independent VM, actor and output inputs retain both integer destination owners.
// Diagnostic context only; not an original caller.
#include "SecondaryActorInstructionControl.hpp"
extern "C" void __stdcall IntDestinationProbe(SecondaryVm *vm, SecondaryActorStateView *actor, int **out)
{
    out[0] = SecondaryIntDestination(vm);
    out[1] = SecondaryHostIntegerDestination(actor);
}
