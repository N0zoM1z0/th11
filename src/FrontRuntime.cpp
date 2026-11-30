#include "Front.hpp"
#include "AsciiLifecycle.hpp"
#include "ChainRegistration.hpp"
#include "MainRuntime.hpp"
#include "AnimationVmFactory.hpp"
#include "MenuPracticeStage.hpp"
#include <new>
#include <process.h>

namespace
{
struct FrontChainElement : ChainElement
{
    FrontChainElement()
    {
        flags &= ~1u;
        callback = 0;
        unknown0c = 0;
        auxiliaryCallback = 0;
        priority = 0;
        link.element = this;
        link.next = 0;
        link.previous = 0;
    }
};
}

// 0x428B40: register both callbacks, then start the resource worker.
int __stdcall InitializeFront(FrontInf *self)
{
    FrontChainElement *update = new FrontChainElement;
    update->callback = reinterpret_cast<ChainCallback>(FrontUpdateCallback);
    update->unknown0c = 0;
    update->auxiliaryCallback = 0;
    update->context = self;
    update->flags = (update->flags & ~2u) | 1u;
    AddToUpdateChain(update, 3);
    self->updateChain = update;
    FrontChainElement *draw = new FrontChainElement;
    draw->callback = reinterpret_cast<ChainCallback>(FrontDrawCallback);
    draw->unknown0c = 0;
    draw->auxiliaryCallback = 0;
    draw->context = self;
    draw->flags = (draw->flags & ~2u) | 1u;
    AddToDrawChain(draw, 53);
    self->drawChain = draw;
    RuntimeThreadView *thread = reinterpret_cast<RuntimeThreadView *>(&self->loader);
    StopRuntimeThread(thread);
    thread->unknown18 = reinterpret_cast<unsigned int>(LoadFrontResources);
    thread->pending = 1;
    thread->stopRequested = 0;
    thread->thread = reinterpret_cast<HANDLE>(_beginthreadex(
        0, 0, reinterpret_cast<unsigned (__stdcall *)(void *)>(LoadFrontResources),
        self, 0, &thread->unknown08));
    return 0;
}

// 0x428ED0: leave the loading state on the first update.
int __stdcall UpdateFront(FrontInf *self)
{
    if (self->flags & 2)
    {
        EnsureRuntimeSurfaces(&g_MainRuntime);
        *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0xb80) = 1;
        AsciiManagerObject *ascii = g_AsciiManager;
        ascii->updateChain->flags |= 2;
        ascii->drawChain->flags |= 2;
        ascii->overlayChain->flags |= 2;
        g_MainRuntime.flags &= ~0x2000u;
        *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x558) = 4;
        self->flags &= ~2u;
    }
    return 1;
}

// 0x428F30: publish the loaded animation and start the transition once.
int __stdcall DrawFront(FrontInf *self)
{
    if (self->animationState == 1)
    {
        self->animationId = CreateAnimationVmId(self->animation, 0, 22);
        ++self->animationState;
    }
    if (self->overlayState == 1)
    {
        StartMenuTransitionOverlay(480.0f, 392.0f);
        ++self->overlayState;
    }
    ++self->frame;
    return 1;
}

int __fastcall FrontUpdateCallback(FrontInf *self) { return UpdateFront(self); }
int __fastcall FrontDrawCallback(FrontInf *self) { return DrawFront(self); }
