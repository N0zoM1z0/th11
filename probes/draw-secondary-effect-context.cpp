// Compile-only context: one caller with independent inputs.
#include "MeshEffects.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryPlayerController.hpp"
#include "AnimationVmFactory.hpp"
#include "StageMesh.hpp"

int __stdcall DrawSecondaryEffect(MeshEffectControllerView *self);

extern "C" int __stdcall DrawSecondaryEffectProbe(MeshEffectControllerView *self)
{
    return (int)(DrawSecondaryEffect(self));
}
