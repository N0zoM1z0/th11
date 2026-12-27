#include "SecondaryProjectile.hpp"

namespace
{
__forceinline AnimationVmView *SpecialDamageVm(unsigned int id)
{
    if (!id) return 0;
    BoundVmListsView *lists = reinterpret_cast<BoundVmListsView *>(g_RenderBatch);
    for (BoundVmNodeView *node = lists->first; node; node = node->next)
        if (node->vm->id == id) return reinterpret_cast<AnimationVmView *>(node->vm);
    for (BoundVmNodeView *node = lists->second; node; node = node->next)
        if (node->vm->id == id) return reinterpret_cast<AnimationVmView *>(node->vm);
    return 0;
}
}

int __stdcall SampleSecondarySpecialDamage3(SecondaryDamageEnemyView *self,
    const CameraVector *position, const float *extent)
{
    float distance = (position->x - self->x) * (position->x - self->x) +
        (position->y - self->y) * (position->y - self->y);
    if (distance < 2304.0f) return 50;
    SecondaryVector2 minimum, maximum;
    minimum.x = static_cast<float>(position->x - extent[0] * 0.5);
    minimum.y = static_cast<float>(position->y - extent[1] * 0.5);
    maximum.x = static_cast<float>(position->x + extent[0] * 0.5);
    maximum.y = static_cast<float>(position->y + extent[1] * 0.5);
    SecondaryVector2 lower, upper;
    lower.x = static_cast<float>(self->x - 16.0);
    lower.y = static_cast<float>((self->y - 224.0) - 224.0);
    upper.x = static_cast<float>(self->x + 16.0);
    upper.y = static_cast<float>((self->y - 224.0) + 224.0);
    if (lower.x > maximum.x || lower.y > maximum.y || upper.x < minimum.x || upper.y < minimum.y) return 0;
    return 8;
}

inline AnimationVmView *FindChildVm(AnimationVmView *root, int script)
{
    for (BoundVmNodeView *node = reinterpret_cast<BoundVmNodeView *>(
            reinterpret_cast<unsigned int>(root) + 0x10); node; node = node->next)
        if (reinterpret_cast<SecondaryProjectileAnimationView *>(node->vm)->script == script) return reinterpret_cast<AnimationVmView *>(node->vm);
    return 0;
}
inline CameraVector SumPosition(const CameraVector &left, const CameraVector &right)
{
    CameraVector result = {left.x + right.x, left.y + right.y, left.z + right.z};
    return result;
}
int __stdcall SampleSecondarySpecialDamage4(SecondaryDamageEnemyView *self, const CameraVector *position)
{
    int damage = 0;
    for (int i = 0; i < 5; ++i)
    {
        const int script = g_SecondarySpecialDamageScripts[i];
        AnimationVmView *vm = SpecialDamageVm(self->animationId);
        if (!vm) self->animationId = 0;
        SecondaryProjectileAnimationView *animation =
            reinterpret_cast<SecondaryProjectileAnimationView *>(FindChildVm(vm, script));
        if (animation)
        {
            CameraVector world = SumPosition(SumPosition(animation->position3dc, animation->position3e8), animation->position3f4);
            world.x = static_cast<float>(world.x - 224.0);
            world.y = static_cast<float>(world.y - 16.0);
            float distance = (position->x - world.x) * (position->x - world.x) +
                (position->y - world.y) * (position->y - world.y);
            if (distance < animation->scale40 * animation->scale40) damage += 20;
        }
    }
    return damage;
}
