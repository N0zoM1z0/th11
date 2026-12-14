#include "BulletCommands.hpp"
#include "AnimationDocument.hpp"
#include "SecondaryGameplay.hpp"
#include <time.h>
#include <string.h>

int __stdcall ReadRetainedBulletScript(int index);
float __stdcall ReadRetainedBulletCollisionSize(int index);
int __stdcall MoveRetainedSelectionPrevious(SecondaryDebugSelectionView *selection);
int __stdcall MoveRetainedSelectionNext(SecondaryDebugSelectionView *selection);
SecondaryHostBasicPacket *__stdcall InitializeRetainedHostBasicPacket(SecondaryHostBasicPacket *self);
AnimationDocumentView *__stdcall InitializeRetainedAnimationDocument(AnimationDocumentView *self);
tm *__stdcall RetainedLocalTimeA(const __time64_t *value);
__time64_t __stdcall RetainedSystemTimeA(__time64_t *value);
tm *__stdcall RetainedLocalTimeB(const __time64_t *value);
__time64_t __stdcall RetainedSystemTimeB(__time64_t *value);
tm *__stdcall RetainedLocalTimeC(const __time64_t *value);
__time64_t __stdcall RetainedSystemTimeC(__time64_t *value);

extern "C" unsigned int __stdcall RetainedRecordTimeProbe(SecondaryDebugSelectionView *selection, SecondaryHostBasicPacket *packet, AnimationDocumentView *document, int index, int operation)
{
    switch (operation)
    {
        case 0: return ReadRetainedBulletScript(index);
        case 1: return MoveRetainedSelectionPrevious(selection);
        case 2: return MoveRetainedSelectionNext(selection);
        case 3: return reinterpret_cast<unsigned int>(InitializeRetainedHostBasicPacket(packet));
        case 4: return reinterpret_cast<unsigned int>(InitializeRetainedAnimationDocument(document));
    }
    return 0;
}
extern "C" __declspec(dllexport) float __stdcall RetainedBulletSizeProbe(int index)
{
    return ReadRetainedBulletCollisionSize(index);
}
extern "C" __declspec(dllexport) tm *__stdcall RetainedLocalTimeProbe(__time64_t *time, int operation)
{
    switch (operation)
    {
        case 0: return RetainedLocalTimeA(time);
        case 1: return RetainedLocalTimeB(time);
        default: return RetainedLocalTimeC(time);
    }
}
extern "C" __declspec(dllexport) __time64_t __stdcall RetainedSystemTimeProbe(__time64_t *time, int operation)
{
    switch (operation)
    {
        case 0: return RetainedSystemTimeA(time);
        case 1: return RetainedSystemTimeB(time);
        default: return RetainedSystemTimeC(time);
    }
}
