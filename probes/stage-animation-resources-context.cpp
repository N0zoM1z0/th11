#include "StageResource.hpp"
#include "AnimationDocument.hpp"

int __cdecl LoadBulletAnimationResource();
int __cdecl ReleaseBulletAnimationResource();
int __cdecl LoadHudAnimationResource();
int __cdecl ReleaseHudAnimationResource();

extern "C" int __stdcall StageAnimationResourcesProbe(int slot, const char *filename, AnimationDocumentView *file)
{
    int result = LoadBulletAnimationResource();
    result += LoadHudAnimationResource();
    result += ReleaseBulletAnimationResource();
    result += ReleaseHudAnimationResource();
    AcquireAnimationDocument(slot, filename);
    DestroyAnimationDocument(file);
    return result;
}
