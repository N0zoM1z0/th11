// Compile-only context: one self-recursive caller with independent inputs.
#include "SecondaryPlayerController.hpp"
#include "AnimationVmFactory.hpp"
#include "MeshEffects.hpp"
#include "MainRuntime.hpp"

void __stdcall BeginSecondaryCollision(SecondaryCollisionReferencesView *self);

extern "C" int __stdcall BeginSecondaryCollisionProbe(SecondaryCollisionReferencesView *self, int ctxDepth)
{
    BeginSecondaryCollision(self);
    int s = 0;
    if (ctxDepth) s += BeginSecondaryCollisionProbe(self, ctxDepth - 1) * 3;
    return s + 1;
}
