#include "SecondaryEmitterMotion.hpp"
#include "StageMesh.hpp"
#include "VmBindings.hpp"

namespace
{
__forceinline void SignalEmitterFocusVm(AnimationVmId id, short event)
{
    AnimationVmView *animation = FindAnimationVmById(g_RenderBatch, id);
    if (animation)
    {
        BoundVmView *vm = reinterpret_cast<BoundVmView *>(animation);
        *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(vm) + 0x37c) = event;
        if (!vm->marker018)
            for (BoundVmNodeView *node = vm->related; node; node = node->next)
                *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(node->vm) + 0x37c) = event;
    }
}
}

// The last focus state and saved position occupy the existing emitter view.
void __stdcall UpdateSecondaryEmitterFocus(SecondaryEmitterObjectView *self)
{
    int focus = reinterpret_cast<SecondaryEmitterMotionOwnerView *>(g_SecondaryActorReferences)->focused;
    int &lastFocus = *reinterpret_cast<int *>(self->unknown0b8 + 0x14);
    if (!focus)
    {
        if (lastFocus)
            SignalEmitterFocusVm(*reinterpret_cast<const AnimationVmId *>(&self->idB0), 6);
        self->offsets[1] = self->position;
    }
    else
    {
        if (!lastFocus)
            SignalEmitterFocusVm(*reinterpret_cast<const AnimationVmId *>(&self->idB0), 3);
        self->pending = self->offsets[1];
    }
    lastFocus = focus;
}
