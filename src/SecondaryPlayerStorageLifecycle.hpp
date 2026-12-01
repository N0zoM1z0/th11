#pragma once
#include "SecondaryPlayerController.hpp"
#include "StageResource.hpp"

// Physical 0x8D24-byte lifetime view. The two VM members own their buffers;
// remaining controller fields are accessed through SecondaryPlayerControllerView.
struct SecondaryPlayerVmOwner
{
    unsigned char unknown000[0x14];
    StageEmbeddedVm primary;
    StageEmbeddedVm secondary;
    unsigned char unknown87c[sizeof(SecondaryPlayerControllerView) - 0x87c];
    __forceinline SecondaryPlayerVmOwner() : primary(), secondary() {}
    ~SecondaryPlayerVmOwner();
};
