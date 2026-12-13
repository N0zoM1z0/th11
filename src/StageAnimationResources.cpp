#include "StageResource.hpp"
#include "AnimationDocument.hpp"
#include "ErrorLog.hpp"
#include <new>

extern const char g_BulletAnimationName[], g_BulletAnimationError[];
extern const char g_SecondaryHudFrontAnimationFilename[], g_SecondaryHudResourceErrorMessage[];

namespace
{
__forceinline int LoadStageAnimationResource(int slot, const char *filename, const char *error)
{
    if (!AcquireAnimationDocument(slot, filename))
    {
        AppendLog(&g_RuntimeLog.buffer, error);
        return -1;
    }
    return 0;
}

__forceinline int ReleaseStageAnimationResource(int index)
{
    AnimationDocumentView **slot = &reinterpret_cast<AnimationDocumentSlotsView *>(g_RenderBatch)->files[index];
    AnimationDocumentView *file = *slot;
    if (file)
    {
        DestroyAnimationDocument(file);
        ::operator delete(*slot);
        *slot = 0;
    }
    return 0;
}
}

int __cdecl LoadBulletAnimationResource()
{
    return LoadStageAnimationResource(6, g_BulletAnimationName, g_BulletAnimationError);
}

int __cdecl ReleaseBulletAnimationResource()
{
    return ReleaseStageAnimationResource(6);
}

int __cdecl LoadHudAnimationResource()
{
    return LoadStageAnimationResource(5, g_SecondaryHudFrontAnimationFilename, g_SecondaryHudResourceErrorMessage);
}

int __cdecl ReleaseHudAnimationResource()
{
    return ReleaseStageAnimationResource(5);
}
