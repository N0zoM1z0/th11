#include "AnimationVmFactory.hpp"

// Same scene registry view used by AnimationVmFactory.cpp. The execution
// member itself does not access the registry's storage.
struct SceneVmRegistryView
{
    unsigned char unknown000[0x7b562c];
    AnimationVmNode *first, *tail, *second;
    unsigned char unknown7b5638[0x7bd888 - 0x7b5638];
    AnimationVmId nextId;

    int Execute(AnimationVmView *vm);
};

// 0x405D60: the file-script binder invokes the common interpreter once.
int SceneVmRegistryView::Execute(AnimationVmView *vm)
{
    return ExecuteAnimationVm(vm);
}
