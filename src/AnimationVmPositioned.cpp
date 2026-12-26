#include "AnimationVmFactory.hpp"
#include "MainRuntime.hpp"
#include "Camera.hpp"
#include <string.h>
#include "DirectPositionAnimationFileView.hpp"

// 00455A70..00455B08: append a VM at the supplied world position.
// Unlike InitializeSceneAnimationVm, this path binds without clearing the
// position at 0x3E8, and has a caller-selected draw layer.
AnimationVmId DirectPositionAnimationFileView::CreateDirectPositionAnimationVmId(
    const CameraVector *position, int script, int layer)
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    AnimationVmView *vm = AllocateSceneAnimationVm();
    vm->persistent020 = layer;
    vm->flags.value |= 0x40000000;
    memcpy(&vm->persistent3e8, position, sizeof(*position));
    BindAnimationScript(this, vm, script);
    AnimationVmId id = PublishSceneAnimationVm(vm);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return id;
}
