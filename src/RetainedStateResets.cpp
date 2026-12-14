#include "SecondaryActorInstructionAnimation.hpp"
#include "AnimationRendererLifecycle.hpp"
#include "RetainedInputState.hpp"
#include <string.h>

SecondaryHostSpawnArguments *__stdcall ClearRetainedSpawnArguments(SecondaryHostSpawnArguments *self)
{
    memset(self, 0, sizeof(*self));
    return self;
}

int RetainedInputStateView::PressedOrRepeated(unsigned int mask) const
{
    if ((pressed & mask) || (repeat & mask)) return 1;
    return 0;
}

void __cdecl ClearRetainedRendererTexture()
{
    reinterpret_cast<AnimationRenderer *>(g_RenderBatch)->texture = 0;
}

void __cdecl ClearRetainedRendererSprite()
{
    reinterpret_cast<AnimationRenderer *>(g_RenderBatch)->sprite = 0;
}
