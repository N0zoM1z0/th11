#include "AnimationVm.hpp"
#include "AnimationVmId.hpp"

AnimationVmId __stdcall FindAnimationChildId(AnimationVmView *parent, int script);
AnimationVmView *__stdcall FindAnimationChildVm(AnimationVmView *parent, int script);

extern "C" AnimationVmView *__stdcall AnimationChildLookupProbe(AnimationVmView *parent, int script, AnimationVmId *id)
{
    *id = FindAnimationChildId(parent, script);
    return FindAnimationChildVm(parent, script);
}
