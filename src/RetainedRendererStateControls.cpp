#include "AnimationRendererLifecycle.hpp"
#include "SecondaryActorRuntime.hpp"

// Independently retained cache setters use the existing physical renderer fields.
// Cache bytes with unknown state semantics keep their offset-derived names.

void __cdecl SetRetainedRendererCacheC4()
{
    reinterpret_cast<AnimationRenderer *>(g_RenderBatch)->cachedC4 = 1;
}

void __cdecl InvalidateRetainedRendererGeometry()
{
    reinterpret_cast<AnimationRenderer *>(g_RenderBatch)->geometry = 0xff;
}

void __cdecl InvalidateRetainedRendererPointFilter()
{
    reinterpret_cast<AnimationRenderer *>(g_RenderBatch)->pointFilter = 0xff;
}

void __cdecl InvalidateRetainedRendererCacheC4()
{
    reinterpret_cast<AnimationRenderer *>(g_RenderBatch)->cachedC4 = 0xff;
}

void __cdecl InvalidateRetainedRendererCacheC3()
{
    reinterpret_cast<AnimationRenderer *>(g_RenderBatch)->cachedC3 = 0xff;
}

void __cdecl SetRetainedRendererBlendSeven()
{
    reinterpret_cast<AnimationRenderer *>(g_RenderBatch)->blend = 7;
}

void __cdecl InvalidateRetainedRendererCacheC1()
{
    reinterpret_cast<AnimationRenderer *>(g_RenderBatch)->cachedC1 = 0xff;
}

void __stdcall SetRetainedAnimationTimeScale(float scale)
{
    g_AnimationTimeScale = scale;
}

int __cdecl ReadRetainedSpellPhase()
{
    return SecondaryActorSpell()->phase;
}

void __cdecl SetRetainedSpellFlag3()
{
    SecondaryActorSpell()->flags |= 8u;
}
