#include "SecondaryDebugSessionLifecycle.hpp"
#include <new>

// 0x40D5C0: the deleting entry requires an owner and returns its old address.
SecondaryEclDebugOwner *__stdcall DeleteSecondaryDebugSessionStorage(SecondaryEclDebugOwner *owner)
{
    owner->~SecondaryEclDebugOwner();
    ::operator delete(owner);
    return owner;
}

// 0x40D5E0: the separate optional-owner path returns without touching null.
void __stdcall DeleteSecondaryDebugSession(SecondaryEclDebugOwner *owner)
{
    delete owner;
}
