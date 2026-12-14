#include "SecondaryActorState.hpp"
void __stdcall SetRetainedActorEffectSize(SecondaryActorEffectView *, float, float);
void __stdcall InitializeRetainedActorEffect(SecondaryActorEffectView *);
void __stdcall ClearRetainedActorEffectCounts(SecondaryActorEffectView *);
extern "C" void __stdcall RetainedActorEffectControlsProbe(SecondaryActorEffectView *effect, float width, float height, int operation)
{
    switch (operation)
    {
    case 0: SetRetainedActorEffectSize(effect, width, height); break;
    case 1: InitializeRetainedActorEffect(effect); break;
    case 2: ClearRetainedActorEffectCounts(effect); break;
    }
}
