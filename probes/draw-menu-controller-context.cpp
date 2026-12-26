// Compile-only context: one caller with independent inputs.
#include "MenuController.hpp"

int __fastcall DrawMenuController(MenuControllerView *self);

extern "C" int __stdcall DrawMenuControllerProbe(MenuControllerView *self)
{
    return (int)(DrawMenuController(self));
}
