#include "AnimationVm.hpp"
#include "AnimationDocument.hpp"
#include "AnimationImmediateDrawViews.hpp"

namespace
{
__forceinline int HasSpriteDocument(AnimationDocumentSlotsView *renderer, AnimationSpriteView *sprite)
{
    if (!sprite || sprite->fileIndex < 0 || !renderer->files[sprite->fileIndex]) return 0;
    return renderer->files[sprite->fileIndex]->textures != 0;
}
}

// 0x44E3D0: send an event only to VMs with a loaded sprite document.
void __stdcall SignalAnimationVmArray(AnimationVmView *vm, int count, short event)
{
    if (count)
    {
        AnimationDocumentSlotsView *renderer = reinterpret_cast<AnimationDocumentSlotsView *>(g_RenderBatch);
        AnimationSpriteView **slot = &reinterpret_cast<ImmediateVmView *>(vm)->sprite;
        do
        {
            AnimationSpriteView *sprite = *slot;
            if (HasSpriteDocument(renderer, sprite))
            {
                // The native loop walks sprite slots; the event is in the same VM.
                unsigned char *address = reinterpret_cast<unsigned char *>(slot);
                *reinterpret_cast<unsigned short *>(address - offsetof(ImmediateVmView, sprite) +
                    offsetof(AnimationVmView, event)) = event;
            }
            slot = reinterpret_cast<AnimationSpriteView **>(reinterpret_cast<unsigned char *>(slot) + sizeof(AnimationVmView));
        } while (--count);
    }
}

// 0x44E430: execute each VM whose signed script ID is nonnegative.
void __stdcall ExecuteAnimationVmArray(AnimationVmView *vm, int count)
{
    if (count)
    {
        do
        {
            if (static_cast<short>(vm->scriptId) >= 0)
                ExecuteAnimationVm(vm);
            ++vm;
        } while (--count);
    }
}

// 0x44E460: reset, bind consecutive scripts and retain the bound marker.
void __stdcall InitializeAnimationVmArray(AnimationFileView *file, AnimationVmView *vm,
    int script, int count)
{
    if (count)
    {
        do
        {
            ResetAnimationVm(vm);
            reinterpret_cast<unsigned char *>(vm)[0x41d] = 16;
            reinterpret_cast<unsigned char *>(vm)[0x41c] = 16;
            BindAnimationScript(file, vm, script);
            vm->unknown3a0 = static_cast<unsigned short>(vm->marker);
            ++script;
            ++vm;
        } while (--count);
    }
}
