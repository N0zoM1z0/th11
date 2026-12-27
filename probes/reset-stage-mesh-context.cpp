// Compile-only context: one caller with independent inputs.
#include "StageMesh.hpp"
#include "MainRuntime.hpp"

void __stdcall ResetStageMesh(StageMeshView *self, float x, float y, float width, float height);

extern "C" void __stdcall ResetStageMeshProbe(StageMeshView *self, float x, float y, float width, float height)
{
    ResetStageMesh(self, x, y, width, height);
}
