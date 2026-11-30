#pragma once

#include "AnimationVm.hpp"
#include "AnimationVmId.hpp"

unsigned int __stdcall ReadRuntimeVmColor(const AnimationVmView *vm);
CameraVector *__stdcall RuntimeVmPosition(AnimationVmView *vm);
int __stdcall RuntimeVmIdAssigned(const AnimationVmId &id);
void __stdcall SetRuntimeVmWidth(AnimationVmView *vm, float width);
void __stdcall SetRuntimeVmCornerU(int corner, AnimationVmView *vm, float value);
float __stdcall ReadRuntimeVmFirstU(const AnimationVmView *vm);
void __stdcall HideRuntimeVm(AnimationVmView *vm);
void __stdcall SetRuntimeVmLifeFragmentEvent(AnimationVmView *vm, int fragments);
void __stdcall ShowRuntimeVm(AnimationVmView *vm);
void __stdcall SignalRuntimeVmEvent8(const AnimationVmId &id);
