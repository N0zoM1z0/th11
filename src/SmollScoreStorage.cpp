#include "SmollScoreStorage.hpp"
#include <new>

// 0x437F60: initialization failure destroys the complete owning object.
ReplayFileBrowserView *__cdecl CreateReplayFileBrowser()
{
    NumericPopupStorage *storage = new NumericPopupStorage;
    ReplayFileBrowserView *self = reinterpret_cast<ReplayFileBrowserView *>(storage);
    if (InitializeReplayFileBrowser(self))
    {
        delete storage;
        return 0;
    }
    return self;
}
