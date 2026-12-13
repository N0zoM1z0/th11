#include "AnimationVm.hpp"
#include "AnimationVmId.hpp"

AnimationVmId __stdcall FindAnimationChildId(AnimationVmView *parent, int script)
{
    for (AnimationVmNode *node = &parent->drawNode; node; node = node->next)
    {
        if (static_cast<short>(node->vm->scriptId) == script)
            return AnimationVmId(node->vm->unknown000);
    }
    return AnimationVmId(0);
}

AnimationVmView *__stdcall FindAnimationChildVm(AnimationVmView *parent, int script)
{
    for (AnimationVmNode *node = &parent->drawNode; node; node = node->next)
    {
        if (static_cast<short>(node->vm->scriptId) == script)
            return node->vm;
    }
    return 0;
}
