#include "SecondaryPlayerStorageLifecycle.hpp"
#include <new>

// A physical RAII view of the 0x8D24-byte allocation, deliberately not
// claiming the original game's nominal class or complete C++ hierarchy.
int __stdcall InitializeSecondaryPlayerController(SecondaryDamageReferencesView *);

SecondaryPlayerControllerView *__cdecl CreateSecondaryPlayerController()
{
    SecondaryPlayerVmOwner *owner = new SecondaryPlayerVmOwner;
    if (InitializeSecondaryPlayerController(
            reinterpret_cast<SecondaryDamageReferencesView *>(owner)))
    {
        delete owner;
        return 0;
    }
    return reinterpret_cast<SecondaryPlayerControllerView *>(owner);
}
