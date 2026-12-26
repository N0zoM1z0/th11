#pragma once

#include "MenuController.hpp"

// Native indexed ID storage starts at2C4; only observed indices are used by
// maintained callers. This does not declare the original array capacity.
__forceinline AnimationVmId &MenuAnimationId(MenuControllerView *self, int script)
{
    return *reinterpret_cast<AnimationVmId *>(
        reinterpret_cast<unsigned char *>(self) + 0x2c4 + script * 4);
}

extern int g_MenuPreferredDifficulty;
void __stdcall StartMenuAnimation(MenuControllerView *self, int script);
void __stdcall StopMenuAnimation(MenuControllerView *self, int script);
void __stdcall SignalLockedMenuEntry(MenuControllerView *self, int script);
int __cdecl IsMenuExtraUnlocked();
// 0x40DF10, a header function that the original never expands, not even for
// constant arguments. VC9 /GL keeps no register or memory summary for such a
// call, and callers rely on that. The private convention passes the value in
// ECX and the selection in EDX.
__declspec(noinline) inline int __stdcall SelectMenuItem(
    SecondaryDebugSelectionView *selection, int value)
{
    if (selection->count)
        selection->current = value >= selection->count ? selection->count - 1 :
            value < 0 ? 0 : value;
    else selection->current = value;
    return selection->current;
}
