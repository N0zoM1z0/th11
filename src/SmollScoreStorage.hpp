#pragma once
#include "SmollScoreRuntime.hpp"
#include <string.h>

// Owning physical layout used by the standalone constructor at 0x437D00.
struct NumericPopupStorage
{
    NumericPopupStorage()
    {
        memset(this, 0, sizeof(*this));
        flags |= 2;
        g_ReplayFileBrowser = reinterpret_cast<ReplayFileBrowserView *>(this);
    }
    ~NumericPopupStorage();

    unsigned int flags, unknown004;
    ChainElement *update, *draw;
    AnimationDocumentView *animation;
    int nextSlot;
    StageEmbeddedVm vm;
    NumericPopupSlotView slots[13];
};
typedef char NumericPopupStorageSize[(sizeof(NumericPopupStorage) == 0x78c) ? 1 : -1];
typedef char NumericPopupStorageSlots[(offsetof(NumericPopupStorage, slots) == 0x44c) ? 1 : -1];
