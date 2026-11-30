#include "RuntimeVmHelpers.hpp"

void __stdcall SignalSecondaryAnimationEvent(AnimationVmId id, short event);

// 0x41F4D0
unsigned int __stdcall ReadRuntimeVmColor(const AnimationVmView *vm)
{
    return vm->color;
}

// 0x41F5E0
CameraVector *__stdcall RuntimeVmPosition(AnimationVmView *vm)
{
    return &vm->translation;
}

// 0x41F5F0
int __stdcall RuntimeVmIdAssigned(const AnimationVmId &id)
{
    return id.value != 0;
}

// 0x41F600
void __stdcall SetRuntimeVmWidth(AnimationVmView *vm, float width)
{
    vm->flags.value |= 8;
    vm->width = width;
}

// 0x41F620 and0x41F630
void __stdcall SetRuntimeVmCornerU(int corner, AnimationVmView *vm, float value)
{
    vm->uv[corner].x = value;
}

float __stdcall ReadRuntimeVmFirstU(const AnimationVmView *vm)
{
    return vm->uv[0].x;
}

// 0x41F720,0x41F730 and0x41F740
void __stdcall HideRuntimeVm(AnimationVmView *vm)
{
    vm->flags.value &= ~2u;
}

void __stdcall SetRuntimeVmLifeFragmentEvent(AnimationVmView *vm, int fragments)
{
    vm->event = static_cast<unsigned short>(static_cast<unsigned int>(fragments) + 7);
}

void __stdcall ShowRuntimeVm(AnimationVmView *vm)
{
    vm->flags.value |= 2;
}

// 0x41F490: signal this ID and its related unowned VMs through the real owner.
void __stdcall SignalRuntimeVmEvent8(const AnimationVmId &id)
{
    SignalSecondaryAnimationEvent(id, 8);
}
