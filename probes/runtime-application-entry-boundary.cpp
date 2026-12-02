// Ordinary COFF caller models the reviewed four-argument CRT entry boundary.
#include "RuntimeApplication.hpp"
extern "C" int __stdcall CallRuntimeApplication(HINSTANCE instance, HINSTANCE previous,
    LPSTR commandLine, int showCommand)
{
    return WinMain(instance, previous, commandLine, showCommand);
}
