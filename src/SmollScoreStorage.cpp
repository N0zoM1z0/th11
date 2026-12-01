#include "SmollScoreStorage.hpp"
#include <string.h>

// 0x437D00: the VM and thirteen slot timers are constructed before the clear.
NumericPopupStorage::NumericPopupStorage()
{
    memset(this, 0, sizeof(*this));
    flags |= 2;
    g_ReplayFileBrowser = reinterpret_cast<ReplayFileBrowserView *>(this);
}
