// Compile-only context: one self-recursive caller with independent inputs.
#include "Screenshot.hpp"
#include "InputState.hpp"
#include "FileSystem.hpp"

void __stdcall HandleScreenshotHotkey();

extern "C" int __stdcall HandleScreenshotHotkeyProbe(int ctxDepth)
{
    HandleScreenshotHotkey();
    int s = 0;
    if (ctxDepth) s += HandleScreenshotHotkeyProbe(ctxDepth - 1) * 3;
    return s + 1;
}
