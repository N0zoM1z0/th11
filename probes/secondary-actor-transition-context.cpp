#include "SecondaryActorState.hpp"
extern "C" const char *__stdcall SecondaryActorTransitionProbe(SecondaryActorManagerView *self)
{
    return SelectSecondaryActorTransition(self);
}
