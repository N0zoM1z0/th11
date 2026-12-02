#include "SecondaryDialogue.hpp"
#include "SecondaryPlayerController.hpp"
#include "VmBindings.hpp"

namespace
{
__forceinline BoundVmView *FindBoundVm(BoundVmListsView *lists, unsigned int id)
{
    if (!id) return 0;
    for (BoundVmNodeView *node = lists->first; node; node = node->next)
        if (node->vm->id == id) return node->vm;
    for (BoundVmNodeView *node = lists->second; node; node = node->next)
        if (node->vm->id == id) return node->vm;
    return 0;
}

__forceinline void PauseBoundVm(BoundVmListsView *lists, unsigned int id)
{
    BoundVmView *vm = FindBoundVm(lists, id);
    if (vm)
    {
        reinterpret_cast<SecondaryActorAnimationView *>(vm)->event = 3;
        if (!vm->marker018)
            for (BoundVmNodeView *node = vm->related; node; node = node->next)
                reinterpret_cast<SecondaryActorAnimationView *>(node->vm)->event = 3;
    }
}
}

void __cdecl MarkSecondaryDialoguePlayerClear()
{
    BoundVmListsView *lists = reinterpret_cast<BoundVmListsView *>(g_RenderBatch);
    SecondaryPlayerControllerView *self =
        reinterpret_cast<SecondaryPlayerControllerView *>(g_SecondaryActorReferences);
    self->flags |= 8u;
    unsigned int *ids = reinterpret_cast<unsigned int *>(
        reinterpret_cast<unsigned char *>(self) + 0x7624);
    for (int remaining = 8; remaining; --remaining)
    {
        PauseBoundVm(lists, ids[-1]);
        PauseBoundVm(lists, ids[0]);
        ids += 0xe4 / sizeof(*ids);
    }
    self->unknown8bc8 = 0;
}
