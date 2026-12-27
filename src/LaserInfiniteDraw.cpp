#include "Laser.hpp"
#include "AnimationImmediateDrawViews.hpp"
#include "AngleMath.hpp"

int LaserInfiniteInf::Draw()
{
    AnimationVmView *first = reinterpret_cast<AnimationVmView *>(&vm);
    reinterpret_cast<AnimationVmView *>(&vm)->position.x = position.x + 32.0 + 192.0;
    reinterpret_cast<AnimationVmView *>(&vm)->position.y = position.y + 16.0;
    reinterpret_cast<AnimationVmView *>(&vm)->position.z = position.z;
    first->rotation.z = AddAngles(angle, 1.5707964f);
    first->flags.value |= 4;
    DrawAnimationVmByMode(g_RenderBatch, reinterpret_cast<AnimationVmView *>(first));
    if (unknown064 == 0.0f)
    {
        AnimationVmView *second = reinterpret_cast<AnimationVmView *>(&vm2);
        reinterpret_cast<AnimationVmView *>(&vm2)->position.x = position.x + 32.0 + 192.0;
        reinterpret_cast<AnimationVmView *>(&vm2)->position.y = position.y + 16.0;
        reinterpret_cast<AnimationVmView *>(&vm2)->position.z = position.z;
        DrawAnimationVmByMode(g_RenderBatch, reinterpret_cast<AnimationVmView *>(second));
    }
    return 0;
}
