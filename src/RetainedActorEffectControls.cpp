#include "SecondaryActorState.hpp"
#include <string.h>

void __stdcall SetRetainedActorEffectSize(SecondaryActorEffectView *effect, float width, float height)
{
    effect->width = width;
    effect->height = height;
}

void __stdcall InitializeRetainedActorEffect(SecondaryActorEffectView *effect)
{
    memset(effect, 0, sizeof(*effect));
    effect->width = effect->height = 32.0f;
}

void __stdcall ClearRetainedActorEffectCounts(SecondaryActorEffectView *effect)
{
    memset(effect->unknown004, 0, sizeof(effect->unknown004));
}
