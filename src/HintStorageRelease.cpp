#include "HintLifetime.hpp"
#include <new>

// Independent deletion helper returns the previous object address.
HintInf *__stdcall ReleaseHintManagerStorage(HintInf *self)
{
    DestroyRuntimeHintManager(self);
    ::operator delete(self);
    return self;
}
