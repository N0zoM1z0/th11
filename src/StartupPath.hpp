#pragma once

#include "MainRuntime.hpp"

extern HANDLE g_RuntimeApplicationMutex;
extern const char g_ShortcutExtension[];

int __stdcall ReadShortcutTarget(const char *filename, char *destination);
int __cdecl CheckStartupPath();
