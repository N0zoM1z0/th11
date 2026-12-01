#include "SecondaryPlayerStorageLifecycle.hpp"
#include "Chain.hpp"
#include "MainRuntime.hpp"
#include "MenuController.hpp"
#include <stdlib.h>
#include <string.h>
#include <new>

// Original nominal C++ owner unknown. Both globals are physically observed.
extern SecondaryPlayerControllerView *g_SecondaryPlayerControllerInstance;
extern SecondaryPatternConfigurationView *g_SecondaryPlayerPreparedConfiguration;


typedef char PlayerVmOwnerSize[
    (sizeof(SecondaryPlayerVmOwner) == sizeof(SecondaryPlayerControllerView)) ? 1 : -1];
typedef char PlayerEmbeddedVmPrimaryOffset[
    (offsetof(SecondaryPlayerVmOwner, primary) == 0x14) ? 1 : -1];
typedef char PlayerEmbeddedVmSecondaryOffset[
    (offsetof(SecondaryPlayerVmOwner, secondary) == 0x448) ? 1 : -1];
typedef char PlayerFirstVmStorageOffset[
    (offsetof(SecondaryPlayerVmOwner, primary) +
     offsetof(StageEmbeddedVm, storage400) == 0x414) ? 1 : -1];
typedef char PlayerSecondVmStorageOffset[
    (offsetof(SecondaryPlayerVmOwner, secondary) +
     offsetof(StageEmbeddedVm, storage400) == 0x848) ? 1 : -1];

typedef char PlayerPatternOffset[(offsetof(SecondaryPlayerVmOwner, patternTime) == 0x930) ? 1 : -1];
typedef char PlayerRegionsOffset[(offsetof(SecondaryPlayerVmOwner, regions) == 0x96c) ? 1 : -1];
typedef char PlayerEmittersOffset[(offsetof(SecondaryPlayerVmOwner, emitters) == 0x7570) ? 1 : -1];
typedef char PlayerDamageRegionsOffset[(offsetof(SecondaryPlayerVmOwner, damageRegions) == 0x7c9c) ? 1 : -1];
typedef char PlayerStatusOffset[(offsetof(SecondaryPlayerVmOwner, statusTime) == 0x8bb0) ? 1 : -1];

namespace
{
// The native destructor conditionally locks separately around each chain
// unregister call. C++ scoped cleanup also preserves the EH/unwind lifetime.
struct ScopedPlayerChainLock
{
    ScopedPlayerChainLock()
    {
        if (g_MainRuntime.flags & 0x8000)
        {
            EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
            ++g_MainRuntime.criticalDepth[0];
        }
    }
    ~ScopedPlayerChainLock()
    {
        if (g_MainRuntime.flags & 0x8000)
        {
            LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
            --g_MainRuntime.criticalDepth[0];
        }
    }
};

static __forceinline void RemovePlayerChain(ChainManagerView *manager, ChainElement *element)
{
    if (!element)
        return;
    ScopedPlayerChainLock lock;
    UnregisterChainElement(manager, element);
}
}

// 0x430010..0x4301AE: member lifetimes also provide the two native unwind actions.
SecondaryPlayerVmOwner::~SecondaryPlayerVmOwner()
{
    SecondaryPlayerControllerView *owner = reinterpret_cast<SecondaryPlayerControllerView *>(this);
    unsigned char *base = reinterpret_cast<unsigned char *>(owner);
    RemovePlayerChain(g_ChainManager, *reinterpret_cast<ChainElement **>(base + 8));
    RemovePlayerChain(g_ChainManager, *reinterpret_cast<ChainElement **>(base + 12));
    g_SecondaryPlayerControllerInstance = 0;

    if (g_StageResourceFlags & 1)
    {
        AnimationFileView *file = *reinterpret_cast<AnimationFileView **>(
            base + 0x10);
        MarkMenuFileAnimations(g_RenderBatch, file);
        g_SecondaryPlayerPreparedConfiguration = owner->configuration;
    }
    else
    {
        AnimationDocumentView **slot =
            &reinterpret_cast<AnimationDocumentSlotsView *>(g_RenderBatch)->files[7];
        if (*slot)
        {
            DestroyAnimationDocument(*slot);
            void *memory = *slot;
            ::operator delete(memory);
            *slot = 0;
        }
        if (owner->configuration)
        {
            free(owner->configuration);
            owner->configuration = 0;
        }
        g_SecondaryPlayerPreparedConfiguration = 0;
    }
}

// 0x42F760..0x42F86F: construct every member before clearing and publishing storage.
SecondaryPlayerVmOwner::SecondaryPlayerVmOwner()
{
    memset(this, 0, sizeof(*this));
    g_SecondaryPlayerControllerInstance = reinterpret_cast<SecondaryPlayerControllerView *>(this);
}
