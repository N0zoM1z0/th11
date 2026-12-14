#include "Item.hpp"
#include <new>

ItemInf *__stdcall ReleaseRetainedItemManager(ItemInf *self);

extern "C" void *__stdcall RetainedItemStorageReleaseProbe(ItemInf *value0, int operation)
{
    switch (operation)
    {
    case 0: return ReleaseRetainedItemManager(value0);
    }
    return 0;
}
