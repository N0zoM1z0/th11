#pragma once
#include "ThreadInfLifecycle.hpp"
#include "StageResource.hpp"
#include "AnimationVmId.hpp"

struct AnimationFileView;

// front.cpp's 0x478-byte HUD owner, published at 0x4A8E98.
struct FrontInf
{
    unsigned int flags, unknown004;
    ChainElement *updateChain, *drawChain;
    ThreadInfView loader;
    unsigned int unknown02c;
    StageEmbeddedVm vm;
    AnimationVmId animationId;
    AnimationFileView *animation;
    int animationState, overlayState, frame;

    FrontInf();
    ~FrontInf();
};
typedef char FrontSize[(sizeof(FrontInf) == 0x478) ? 1 : -1];
typedef char FrontVmOffset[(offsetof(FrontInf, vm) == 0x30) ? 1 : -1];
typedef char FrontAnimationOffset[(offsetof(FrontInf, animationId) == 0x464) ? 1 : -1];

extern FrontInf *g_Front;
int __stdcall InitializeFront(FrontInf *self);
int __stdcall UpdateFront(FrontInf *self);
int __stdcall DrawFront(FrontInf *self);
int __fastcall FrontUpdateCallback(FrontInf *self);
int __fastcall FrontDrawCallback(FrontInf *self);
unsigned int __stdcall LoadFrontResources(void *context);
FrontInf *__cdecl CreateFront();
void __cdecl DeleteFront();
