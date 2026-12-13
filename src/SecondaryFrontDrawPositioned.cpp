#include "SecondaryFrontDrawPositioned.hpp"
#include "MainRuntime.hpp"
#include "Camera.hpp"

// 00456090..00456126: copy XYZ and prepend to the secondary draw chain.
// This preserves the supplied position through direct BindAnimationScript.
AnimationVmId SecondaryFrontDrawFileView::CreatePositionedFrontSecondaryDrawAnimationVmId(
    const CameraVector *position, int script)
{
    AnimationFileView *file = this;
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    AnimationVmView *vm = AllocateSceneAnimationVm();
    vm->flags.value |= 0x40000000;
    vm->persistent020 = 0;
    CameraVector &vmPosition = *reinterpret_cast<CameraVector *>(&vm->persistent3e8);
    vmPosition = *position;
    BindAnimationScript(file, script, vm);
    AnimationVmId id = PrependSecondaryDrawAnimationVm(vm);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return id;
}

// 00456130..004561D6: translate X by double 32+192 and Y by double 16
// before direct binding and prepend publication.
AnimationVmId SecondaryFrontDrawFileView::CreateOffsetFrontSecondaryDrawAnimationVmId(
    const CameraVector *position, int script)
{
    AnimationFileView *file = this;
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    AnimationVmView *vm = AllocateSceneAnimationVm();
    vm->flags.value |= 0x40000000;
    vm->persistent020 = 0;
    CameraVector &vmPosition = *reinterpret_cast<CameraVector *>(&vm->persistent3e8);
    vmPosition.x = static_cast<float>(position->x + 32.0 + 192.0);
    vmPosition.y = static_cast<float>(position->y + 16.0);
    vmPosition.z = position->z;
    BindAnimationScript(file, script, vm);
    AnimationVmId id = PrependSecondaryDrawAnimationVm(vm);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return id;
}
