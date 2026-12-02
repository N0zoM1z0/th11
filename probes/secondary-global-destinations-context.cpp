#include "SecondaryActorState.hpp"

extern "C" void *__stdcall SecondaryGlobalDestinationsProbe(
    SecondaryActorManagerView *actor, int reference, int floating)
{
    if (floating) return actor->SecondaryActorManagerView::GlobalFloatPointer(reference);
    return actor->SecondaryActorManagerView::GlobalIntPointer(reference);
}
