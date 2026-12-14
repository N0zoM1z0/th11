#include "AnimationSpriteBinding.hpp"

int __stdcall ResetRetainedAnimationSprite(AnimationVmView *, AnimationDocumentView *, int);

extern "C" int __stdcall RetainedAnimationSpriteResetProbe(AnimationVmView *vm,
    AnimationDocumentView *document, int sprite)
{
    return ResetRetainedAnimationSprite(vm, document, sprite);
}
extern "C" int __stdcall RetainedAnimationSpriteBindProbe(AnimationVmView *vm,
    AnimationDocumentView *document, int sprite)
{
    ResetAnimationVm(vm);
    return vm->BindAnimationSprite(document, sprite);
}
