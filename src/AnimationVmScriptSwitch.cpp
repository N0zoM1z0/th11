#include "AnimationVm.hpp"
#include "RenderBatch.hpp"

// 0x44AE60: switch an existing VM to a script without resetting its storage.
void __stdcall SwitchAnimationVmScript(AnimationFileView *file, int scriptId, AnimationVmView *vm)
{
    unsigned char *script = file->scripts[scriptId];
    if (!script || file->bindingDisabled)
        return;

    vm->scriptId = static_cast<unsigned short>(scriptId);
    vm->file = file;
    if (vm->flags.value & 0x200)
    {
        vm->flags.value = (vm->flags.value | 8u) ^ 0x200u;
        const double scale = vm->scale.x;
        vm->scale.x = static_cast<float>(scale * -1.0);
    }
    vm->flags.halves.low = 7;
    vm->spriteIndex = -1;
    vm->time.ResetFields();
    vm->positionTween.duration = 0;
    vm->colorTween.duration = 0;
    vm->alphaTween.duration = 0;
    vm->rotationTween.duration = 0;
    vm->scaleTween.duration = 0;
    vm->color2Tween.duration = 0;
    vm->alpha2Tween.duration = 0;

    const unsigned short fileId = file->id;
    vm->flags.value &= ~0x600u;
    vm->fileId = fileId;
    vm->file = file;
    vm->scriptStart = script;
    vm->instruction = reinterpret_cast<AnimationInstruction *>(script);
    vm->time.SetFrame(-1);
    vm->flags.value &= ~1u;
    ExecuteAnimationVm(vm);
    ++*reinterpret_cast<unsigned int *>(g_RenderBatch->unknown000 + 0xa0);
}
