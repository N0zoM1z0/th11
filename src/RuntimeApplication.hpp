#pragma once
#include "MainRuntime.hpp"

extern HANDLE g_RuntimeApplicationMutex;

void __cdecl FlushRuntimeLog();
