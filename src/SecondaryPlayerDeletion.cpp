#include "SecondaryPlayerStorageLifecycle.hpp"

extern SecondaryPlayerControllerView *g_SecondaryPlayerControllerInstance;

// 0x430270: the storage destructor clears the published controller pointer.
void __cdecl DeleteSecondaryPlayerController()
{
    SecondaryPlayerVmOwner *player = reinterpret_cast<SecondaryPlayerVmOwner *>(g_SecondaryPlayerControllerInstance);
    if (player)
        delete player;
}
