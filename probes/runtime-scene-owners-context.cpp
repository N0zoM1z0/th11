#include "RuntimeSceneOwners.hpp"

extern "C" void __cdecl RuntimeSceneOwnersProbe()
{
    ReleaseRuntimeSceneOwners();
}
