#include "BulletCommands.hpp"
#include "AnimationDocument.hpp"
#include "SecondaryGameplay.hpp"
#include <time.h>
#include <string.h>

// Independently retained physical entries, including distinct CRT adapters.

int __stdcall ReadRetainedBulletScript(int index)
{
    return g_BulletTypes[index].script;
}

float __stdcall ReadRetainedBulletCollisionSize(int index)
{
    return g_BulletTypes[index].collisionSize;
}

int __stdcall MoveRetainedSelectionPrevious(SecondaryDebugSelectionView *selection)
{
    return MoveSecondaryDebugSelection(selection, -1);
}

int __stdcall MoveRetainedSelectionNext(SecondaryDebugSelectionView *selection)
{
    return MoveSecondaryDebugSelection(selection, 1);
}

SecondaryHostBasicPacket *__stdcall InitializeRetainedHostBasicPacket(SecondaryHostBasicPacket *self)
{
    memset(self, 0, sizeof(*self));
    return self;
}

AnimationDocumentView *__stdcall InitializeRetainedAnimationDocument(AnimationDocumentView *self)
{
    memset(self, 0, sizeof(*self));
    return self;
}

tm *__stdcall RetainedLocalTimeA(const __time64_t *value)
{
    return _localtime64(value);
}

__time64_t __stdcall RetainedSystemTimeA(__time64_t *value)
{
    return _time64(value);
}

tm *__stdcall RetainedLocalTimeB(const __time64_t *value)
{
    return _localtime64(value);
}

__time64_t __stdcall RetainedSystemTimeB(__time64_t *value)
{
    return _time64(value);
}

tm *__stdcall RetainedLocalTimeC(const __time64_t *value)
{
    return _localtime64(value);
}

__time64_t __stdcall RetainedSystemTimeC(__time64_t *value)
{
    return _time64(value);
}
