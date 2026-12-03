#include "MainRuntime.hpp"

MainRuntimeView *__cdecl ResetRuntimeDefaults();

extern "C" MainRuntimeView *__cdecl RuntimeDefaultsProbe()
{
    return ResetRuntimeDefaults();
}
