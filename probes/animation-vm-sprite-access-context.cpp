#include "AnimationImmediateDrawViews.hpp"
void __stdcall SetAnimationVmAlpha(unsigned char, AnimationVmView *);
void __stdcall SetAnimationVmColor(unsigned int, AnimationVmView *);
AnimationSpriteView *__stdcall GetAnimationVmSprite(AnimationVmView *);
void __stdcall SetAnimationVmDimensions(AnimationVmView *, float, float);
AnimationSpriteView *__stdcall GetAnimationDocumentSprite(AnimationDocumentView *, int);

extern "C" AnimationSpriteView *__stdcall AnimationVmSpriteAccessProbe(AnimationVmView *vm,
    AnimationDocumentView *file, int index, unsigned int color, unsigned char alpha,
    float width, float height)
{
    SetAnimationVmColor(color, vm);
    SetAnimationVmAlpha(alpha, vm);
    SetAnimationVmDimensions(vm, width, height);
    AnimationSpriteView *sprite = GetAnimationVmSprite(vm);
    return sprite ? sprite : GetAnimationDocumentSprite(file, index);
}
