#include "SecondaryDebugSessionLifecycle.hpp"

SecondaryEclDebugOwner *__stdcall DeleteSecondaryDebugSessionStorage(SecondaryEclDebugOwner *owner);
void __stdcall DeleteSecondaryDebugSession(SecondaryEclDebugOwner *owner);

// Link-only consumers of both lifetime contracts, using a dynamic owner.
extern "C" SecondaryEclDebugOwner *__stdcall SecondaryDebugSessionDeleteProbe(
    SecondaryEclDebugOwner *owner, int optional)
{
    if (optional)
    {
        DeleteSecondaryDebugSession(owner);
        return 0;
    }
    return DeleteSecondaryDebugSessionStorage(owner);
}
