#include "SecondaryDebugHudLifetime.hpp"
#include <new>

SecondaryDebugHudOwned *__stdcall ReleaseRetainedDebugHudStorage(SecondaryDebugHudOwned *self)
{
    self->~SecondaryDebugHudOwned();
    ::operator delete(self);
    return self;
}
