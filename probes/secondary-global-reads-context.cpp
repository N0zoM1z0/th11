#include "SecondaryActorState.hpp"

extern "C" float __stdcall SecondaryGlobalReadsProbe(SecondaryActorManagerView *actor,
    int reference, int floating)
{
    if (floating) return actor->SecondaryActorManagerView::ReadGlobalFloat(reference);
    return static_cast<float>(actor->SecondaryActorManagerView::ReadGlobalInt(reference));
}
