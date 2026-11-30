#include "HintLifetime.hpp"
#include "VmBindings.hpp"
#include "MainRuntime.hpp"
#include <new>

void __stdcall SaveRuntimeHintLists(HintInf *self);

namespace
{
typedef void (WINAPI *HintCriticalOperation)(LPCRITICAL_SECTION);

__forceinline void RemoveHintChain(ChainElement *element, HintCriticalOperation enter,
    HintCriticalOperation leave)
{
    ChainManagerView *manager = g_ChainManager;
    if (element)
    {
        if (g_MainRuntime.flags & 0x8000)
        {
            enter(&g_MainRuntime.criticalSections[0]);
            ++g_MainRuntime.criticalDepth[0];
        }
        UnregisterChainElement(manager, element);
        if (g_MainRuntime.flags & 0x8000)
        {
            leave(&g_MainRuntime.criticalSections[0]);
            --g_MainRuntime.criticalDepth[0];
        }
    }
}

__forceinline void ReleaseHintVm(unsigned int &id)
{
    if (id)
    {
        BoundVmView *vm = FindBoundVm(id);
        if (vm)
        {
            vm->flags |= 0x04000000;
            if (!vm->marker018)
                for (BoundVmNodeView *node = vm->related; node; node = node->next)
                    node->vm->flags |= 0x04000000;
        }
    }
    id = 0;
}
}

// 0x4210A0: detach chains, retire ten VM IDs and release the hint lists.
void __stdcall DestroyRuntimeHintManager(HintInf *self)
{
    HintCriticalOperation enter = EnterCriticalSection;
    HintCriticalOperation leave = LeaveCriticalSection;
    RemoveHintChain(self->updateElement, enter, leave);
    RemoveHintChain(self->drawElement, enter, leave);
    unsigned int *id = self->vmIds;
    for (int remaining = 10; remaining; ++id, --remaining) ReleaseHintVm(*id);
    if (*(reinterpret_cast<const unsigned char *>(&g_MainRuntime) + 0x1ea) == 2)
        SaveRuntimeHintLists(self);
    FreeHintLists(self);
    g_HintManager = 0;
}

// 0x421270: retain the original initialization-failure cleanup.
HintInf *__cdecl CreateHintManager()
{
    HintInf *self = new HintInf;
    if (InitializeHintManager(self))
    {
        if (self)
        {
            DestroyRuntimeHintManager(self);
            ::operator delete(self);
        }
        return 0;
    }
    return self;
}

// 0x4212E0: destroy and free the saved singleton allocation when present.
void __cdecl DeleteHintManager()
{
    HintInf *self = g_HintManager;
    if (self)
    {
        DestroyRuntimeHintManager(self);
        ::operator delete(self);
    }
}
