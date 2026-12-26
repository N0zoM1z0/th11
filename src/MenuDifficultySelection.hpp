#pragma once

#include "MenuController.hpp"

static __forceinline AnimationVmId &MenuDifficultyFooterId(MenuControllerView *self)
{
    return *reinterpret_cast<AnimationVmId *>(
        reinterpret_cast<unsigned char *>(self) + 0x5c8);
}

// 0x439230 is a member: as a free function VC9 swaps its two registers.
struct MenuAnimationOwner : MenuControllerView
{
    void ExecuteEvent3(int script);
};
