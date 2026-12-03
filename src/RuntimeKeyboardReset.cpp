#include <windows.h>

void __cdecl ClearRuntimeKeyboardToggles()
{
    BYTE state[256];
    GetKeyboardState(state);
    for (int key = 0; key < 256; ++key)
        state[key] &= 0x7f;
    SetKeyboardState(state);
}
