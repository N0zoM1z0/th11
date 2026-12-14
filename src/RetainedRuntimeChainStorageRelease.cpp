#include "RuntimeChainOwner.hpp"
#include <new>

RuntimeChainOwner *__stdcall ReleaseRetainedRuntimeChainStorage(RuntimeChainOwner *self)
{
    self->~RuntimeChainOwner();
    ::operator delete(self);
    return self;
}
