#include "Laser.hpp"
#include "LaserLineInitialization.hpp"
#include "AnimationVmFactory.hpp"
#include "BulletCommands.hpp"
#include "SecondaryPlayerController.hpp"

struct LaserInitialPolarVector
{
    float x, y;
    void SetPolar(float angle, float magnitude);
};

namespace
{
__forceinline void SetInitialTimer(StageTimerView *time, int frame)
{
    if (!(time->flags & 1))
    {
        time->fraction = 0.0f;
        time->current = 0;
        time->previous = -999999;
        time->scale = &g_AnimationTimeScale;
        time->flags |= 1;
    }
    time->current = frame;
    time->fraction = static_cast<float>(frame);
    time->previous = frame - 1;
}
}

// Shared by the line and infinite laser VMs (0x425330).
int __fastcall TransformLaserSprite(AnimationVmView *vm, int sprite)
{
    LaserDataInf *laser = reinterpret_cast<LaserDataInf *>(vm->unknown430);
    int type = laser->spriteType;
    if (g_BulletTypes[type].sprites[0] < 0) return sprite;
    return g_BulletTypes[type].sprites[sprite + laser->spriteColor * 3];
}

int LaserLineInf::Initialize(void *request)
{
    params = *static_cast<LaserLineParams *>(request);
    state = 2;
    unknown010 = 0;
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
    if (params.flags & 1) first->flags.value = (first->flags.value & ~0x60u) | 0x10u;
    reinterpret_cast<AnimationVmView *>(&vm)->flags.value = (reinterpret_cast<AnimationVmView *>(&vm)->flags.value & 0xfc63ffffu) | 0x600000u;

    int script = params.spriteColor + 0x2f;
    AnimationFileView *file = reinterpret_cast<AnimationFileView *>(g_LaserManager->document);
    AnimationVmView *second = reinterpret_cast<AnimationVmView *>(&vm2);
    ResetAnimationVm(second);
    reinterpret_cast<unsigned char *>(second)[0x41d] = 16;
    reinterpret_cast<unsigned char *>(second)[0x41c] = 16;
    BindAnimationScript(file, script, second);
    reinterpret_cast<AnimationVmView *>(&vm2)->event = 2;
    ExecuteAnimationVm(second);
    second->flags.value = (second->flags.value & ~0x60u) | 0x10u;
    reinterpret_cast<AnimationVmView *>(&vm2)->flags.value = (reinterpret_cast<AnimationVmView *>(&vm2)->flags.value & 0xfc7fffffu) | 0x400000u;

    SetInitialTimer(&timer424, 30);
    if (params.spawnSound >= 0) QueueSecondaryActorSound(params.spawnSound, 0.0f);
    timer028.SetFrame(-1);
    position = params.position;
    unknown058 = params.value014;
    unknown05c = params.value01c;
    speed = params.speed;
    angle = params.angle;
    if (unknown058 > 0.0f) unknown064 = 0.01f;
    else unknown064 = 0.0f;
    reinterpret_cast<LaserInitialPolarVector *>(&velocity)->SetPolar(angle, speed);
    return 0;
}
