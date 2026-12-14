#include "AnimationRendererLifecycle.hpp"
#include "AnimationExecution.hpp"

void __cdecl ReleaseRetainedWorldBuffer();
int __stdcall ColorRetainedAnimationVertices(int, const AnimationVmView *, RenderVertex *);
void __stdcall SetRetainedAnimationRotationX(AnimationVmView *, float);
void __stdcall SetRetainedAnimationColorTriple(AnimationColorTriple *, unsigned char, unsigned char, unsigned char);

extern "C" int __stdcall RetainedAnimationRenderHelpersProbe(RenderVertex *vertices,
    AnimationVmView *vm, int count, float rotation, AnimationColorTriple *color,
    unsigned char blue, unsigned char green, unsigned char red, int operation)
{
    switch (operation)
    {
    case 0: ReleaseRetainedWorldBuffer(); break;
    case 1: return ColorRetainedAnimationVertices(count, vm, vertices);
    case 2: SetRetainedAnimationRotationX(vm, rotation); break;
    case 3: SetRetainedAnimationColorTriple(color, blue, green, red); break;
    }
    return 0;
}
