#include "SecondaryDebugSessionLifecycle.hpp"
#include "ChainRegistration.hpp"
#include "SecondaryDebugOverlay.hpp"
#include <new>

extern unsigned char g_RuntimeStageSelections[];
extern int g_MenuPreviousVariant;

int __fastcall UpdateSecondaryDebugSessionCallback(void *context)
{
    return UpdateSecondaryEclDebug(static_cast<SecondaryEclDebugView *>(context));
}

namespace
{
struct DebugSessionChain : ChainElement
{
    __forceinline DebugSessionChain()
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

__forceinline DebugSessionChain *MakeDebugSessionChain(SecondaryEclDebugOwner *owner,
    ChainCallback callback)
{
    DebugSessionChain *chain = new DebugSessionChain;
    chain->flags |= 3;
    chain->SetCallback(callback);
    chain->context = owner;
    return chain;
}
}

int __stdcall RegisterSecondaryDebugSessionChains(SecondaryEclDebugOwner *owner)
{
    g_SecondaryGameplaySelectionEC8 =
        reinterpret_cast<SecondaryGameplaySelectionView *>(g_RuntimeStageSelections);
    g_StageVariant = 0;
    g_MenuPreviousVariant = 0;
    DebugSessionChain *update = MakeDebugSessionChain(owner, UpdateSecondaryDebugSessionCallback);
    AddToUpdateChain(update, 5);
    owner->updateChain = update;
    DebugSessionChain *draw = MakeDebugSessionChain(owner,
        reinterpret_cast<ChainCallback>(RenderSecondaryDebugOverlayCallback));
    AddToDrawChain(draw, 44);
    owner->drawChain = draw;
    return 0;
}
