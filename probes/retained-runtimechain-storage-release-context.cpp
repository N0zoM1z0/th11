#include "RuntimeChainOwner.hpp"
#include <new>

RuntimeChainOwner *__stdcall ReleaseRetainedRuntimeChainStorage(RuntimeChainOwner *self);

extern "C" void *__stdcall RetainedRuntimeChainStorageReleaseProbe(RuntimeChainOwner *self)
{
    return ReleaseRetainedRuntimeChainStorage(self);
}
