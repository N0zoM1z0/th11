#include "AnimationRendererLifecycle.hpp"
#include "AnimationExecution.hpp"

// Independently retained renderer cleanup entry. Release the actual world
// vertex buffer and clear the captured renderer's field after the COM call.
void __cdecl ReleaseRetainedWorldBuffer()
{
    AnimationRenderer *renderer = reinterpret_cast<AnimationRenderer *>(g_RenderBatch);
    if (renderer->worldBuffer)
    {
        renderer->worldBuffer->Release();
        renderer->worldBuffer = 0;
    }
}

// The strip helper copies the live primary VM color into each vertex.
int __stdcall ColorRetainedAnimationVertices(int count,
    const AnimationVmView *vm, RenderVertex *vertices)
{
    if (count > 0) do
    {
        vertices->color = vm->color;
        ++vertices;
    } while (--count);
    return 0;
}

void __stdcall SetRetainedAnimationRotationX(AnimationVmView *vm, float value)
{
    vm->flags.value |= 4;
    vm->rotation.x = value;
}

void __stdcall SetRetainedAnimationColorTriple(AnimationColorTriple *color,
    unsigned char blue, unsigned char green, unsigned char red)
{
    color->blue = blue;
    color->green = green;
    color->red = red;
}
