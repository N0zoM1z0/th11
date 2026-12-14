#include "AnimationSpriteBinding.hpp"

int __stdcall ResetRetainedAnimationSprite(AnimationVmView *vm, AnimationDocumentView *document, int sprite)
{
    ResetAnimationVm(vm);
    vm->file = reinterpret_cast<AnimationFileView *>(document);
    return BindAnimationSprite(document, sprite, vm);
}
