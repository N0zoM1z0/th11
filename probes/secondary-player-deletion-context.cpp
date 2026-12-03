#include "SecondaryPlayerStorageLifecycle.hpp"

SecondaryPlayerControllerView *__cdecl CreateSecondaryPlayerController();
void __cdecl DeleteSecondaryPlayerController();

// Retain the real allocation-failure cleanup and global delete paths.
extern "C" int __stdcall SecondaryPlayerDeletionProbe(int replace)
{
    DeleteSecondaryPlayerController();
    return replace && CreateSecondaryPlayerController() != 0;
}
