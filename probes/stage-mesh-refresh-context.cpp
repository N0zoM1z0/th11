#include "StageMesh.hpp"

void __stdcall RefreshStageMeshVertices(StageMeshView *self);
void __stdcall SetStageMeshRowFlags(StageMeshView *self, unsigned int flags);

extern "C" void __stdcall StageMeshRefreshProbe(StageMeshView *self, unsigned int flags)
{
    RefreshStageMeshVertices(self);
    SetStageMeshRowFlags(self, flags);
}
