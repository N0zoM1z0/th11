#include "Laser.hpp"
#include "LaserLineInitialization.hpp"
#include "AnimationVmFactory.hpp"
#include "BulletCommands.hpp"
#include "SecondaryActorRuntime.hpp"

int LaserInfiniteInf::Initialize(void *request)
{
    params = *static_cast<LaserInfiniteParams *>(request);
    state = 3;
    unknown010 = 1;
    spriteType = params.spriteType;
    spriteColor = params.spriteColor;

    AnimationVmView *first = reinterpret_cast<AnimationVmView *>(&vm);
    ResetAnimationVm(first);
    reinterpret_cast<AnimationVmView *>(&vm)->spriteTransform = TransformLaserSprite;
    reinterpret_cast<AnimationVmView *>(&vm)->unknown430 = reinterpret_cast<unsigned int>(this);
    BindAnimationFileScript(reinterpret_cast<AnimationFileView *>(g_LaserManager->document),
        g_BulletTypes[spriteType].script, first);
    reinterpret_cast<AnimationVmView *>(&vm)->event = 2;
    ExecuteAnimationVm(first);
    if (params.flags & 2) first->flags.value = (first->flags.value & ~0x60u) | 0x10u;
    reinterpret_cast<AnimationVmView *>(&vm)->flags.value =
        (reinterpret_cast<AnimationVmView *>(&vm)->flags.value & 0xfc63ffffu) | 0x600000u;

    int script = params.spriteColor + 47;
    AnimationFileView *file = reinterpret_cast<AnimationFileView *>(g_LaserManager->document);
    AnimationVmView *second = reinterpret_cast<AnimationVmView *>(&vm2);
    ResetAnimationVm(second);
    reinterpret_cast<unsigned char *>(second)[0x41d] = 16;
    reinterpret_cast<unsigned char *>(second)[0x41c] = 16;
    BindAnimationScript(file, script, second);
    reinterpret_cast<AnimationVmView *>(&vm2)->event = 2;
    ExecuteAnimationVm(second);
    second->flags.value = (second->flags.value & ~0x60u) | 0x10u;
    reinterpret_cast<AnimationVmView *>(&vm2)->flags.value =
        (reinterpret_cast<AnimationVmView *>(&vm2)->flags.value & 0xfc7fffffu) | 0x400000u;

    if (params.spawnSound >= 0) QueueSecondaryActorSound(params.spawnSound, 0.0f);
    unknown058 = params.initialLength;
    position = params.position;
    unknown05c = 2.0f;
    speed = params.speed;
    angle = params.angle;
    unknown644 = 0;
    if (params.flags & 4) id = params.id;
    return 0;
}
