#include "ScreenEffectRelease.hpp"
#include "MainRuntime.hpp"
#include <new>

namespace
{
__forceinline void RemoveScreenEffectChain(ChainElement *element)
{
    ChainManagerView *manager = g_ChainManager;
    if (!element) return;
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
        ++g_MainRuntime.criticalDepth[0];
    }
    UnregisterChainElement(manager, element);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
        --g_MainRuntime.criticalDepth[0];
    }
}
}

// 0x448F20: unregister update and draw chains without clearing their slots.
void __stdcall ReleaseSecondaryHudScreenEffect(SecondaryHudScreenEffect *self)
{
    RemoveScreenEffectChain(self->update);
    RemoveScreenEffectChain(self->draw);
}

// 0x4489A0: chain cleanup owns and deletes the effect object.
int __fastcall ScreenEffectCleanup(void *context)
{
    SecondaryHudScreenEffect *self = static_cast<SecondaryHudScreenEffect *>(context);
    if (self)
    {
        ReleaseSecondaryHudScreenEffect(self);
        operator delete(self);
    }
    return 0;
}
