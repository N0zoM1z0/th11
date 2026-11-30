#include "Front.hpp"
#include "AsciiLifecycle.hpp"
#include "RenderBatch.hpp"
#include "MainRuntime.hpp"
#include <new>
#include <stdlib.h>
#include <string.h>

int __cdecl ReleaseFrontDocuments();
int __cdecl SaveSecondaryGameplayStatisticsFile();

struct FrontAuxiliaryBuffers
{
    void *first, *second;
    ~FrontAuxiliaryBuffers()
    {
        if (first) { free(first); first = 0; }
        if (second) { free(second); second = 0; }
    }
};
extern FrontAuxiliaryBuffers *g_FrontAuxiliaryBuffers;

namespace
{
__forceinline void RemoveFrontChain(ChainElement *element)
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

__forceinline void ReleaseFrontSlot(int index)
{
    AnimationDocumentView **slot =
        &reinterpret_cast<AnimationDocumentSlotsView *>(g_RenderBatch)->files[index];
    if (*slot)
    {
        DestroyAnimationDocument(*slot);
        operator delete(*slot);
        *slot = 0;
    }
}
}

inline FrontInf::FrontInf()
{
    memset(this, 0, sizeof(*this));
    flags |= 2;
    g_Front = this;
}

// 0x428C30: vm and loader members finish cleanup in reverse order.
FrontInf::~FrontInf()
{
    StopRuntimeThread(reinterpret_cast<RuntimeThreadView *>(&loader));
    RemoveFrontChain(updateChain);
    RemoveFrontChain(drawChain);
    ReleaseFrontDocuments();
    ReleaseFrontSlot(1);
    g_Front = 0;
    AsciiManagerObject *ascii = g_AsciiManager;
    if (ascii)
    {
        ascii->~AsciiManagerObject();
        operator delete(ascii);
    }
    ReleaseFrontSlot(0);
    SaveSecondaryGameplayStatisticsFile();
    delete g_FrontAuxiliaryBuffers;
    g_FrontAuxiliaryBuffers = 0;
}

// 0x428E10: initialization failure deletes the partially initialized owner.
FrontInf *__cdecl CreateFront()
{
    FrontInf *self = new FrontInf;
    if (InitializeFront(self))
    {
        delete self;
        return 0;
    }
    return self;
}

// 0x428EB0
void __cdecl DeleteFront()
{
    FrontInf *self = g_Front;
    if (self)
    {
        self->~FrontInf();
        operator delete(self);
    }
}
