#include "SecondaryDebugHudLifetime.hpp"
#include <new>

SecondaryDebugHudOwned *__stdcall ReleaseRetainedDebugHudStorage(SecondaryDebugHudOwned *self);

extern "C" void *__stdcall RetainedDebugHudStorageReleaseProbe(SecondaryDebugHudOwned *self)
{
    return ReleaseRetainedDebugHudStorage(self);
}
