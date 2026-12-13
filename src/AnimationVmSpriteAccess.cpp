#include "AnimationImmediateDrawViews.hpp"

void __stdcall SetAnimationVmAlpha(unsigned char alpha, AnimationVmView *vm)
{
    reinterpret_cast<ImmediateVmView *>(vm)->color.bytes.alpha = alpha;
}

void __stdcall SetAnimationVmColor(unsigned int color, AnimationVmView *vm)
{
    vm->color = color;
}

AnimationSpriteView *__stdcall GetAnimationVmSprite(AnimationVmView *vm)
{
    return reinterpret_cast<ImmediateVmView *>(vm)->sprite;
}

void __stdcall SetAnimationVmDimensions(AnimationVmView *vm, float width, float height)
{
    vm->flags.value |= 8;
    vm->width = width;
    vm->height = height;
}

AnimationSpriteView *__stdcall GetAnimationDocumentSprite(AnimationDocumentView *file, int index)
{
    return &file->sprites[index];
}
