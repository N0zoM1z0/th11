// The C allocator release does not throw C++ exceptions. Under /EHs the
// chain calls still need the VM member's exception cleanup.
extern "C" __declspec(nothrow) void __cdecl free(void *);

#include "SmollScoreStorage.hpp"
#include "MainRuntime.hpp"
#include <new>

namespace
{
__forceinline void RemoveReplayBrowserChain(ChainElement *element)
{
    ChainManagerView *manager = g_ChainManager;
    if (element)
    {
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
}

// 0x437E40: the embedded VM finishes cleanup after the two chains and global.
NumericPopupStorage::~NumericPopupStorage()
{
    RemoveReplayBrowserChain(update);
    RemoveReplayBrowserChain(draw);
    g_ReplayFileBrowser = 0;
}

// Complete native 0x438000..0x43801B, null-guarded singleton destruction
// and scalar delete. The dtor owns the global reset, not this leaf.
void __cdecl DeleteReplayFileBrowser()
{
    NumericPopupStorage *self = reinterpret_cast<NumericPopupStorage *>(g_ReplayFileBrowser);
    if (self)
    {
        self->~NumericPopupStorage();
        ::operator delete(self);
    }
}
