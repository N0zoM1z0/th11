#include "GameInf.hpp"
#include <time.h>

// Standalone adapters at 0x42F4F0, 0x42F530 and 0x42F570.
tm *__stdcall PauseLocalTime(const __time64_t *value)
{
    return _localtime64(value);
}

int __cdecl ReadPauseGameTime()
{
    return g_Game->time014;
}

__time64_t __stdcall ReadPauseSystemTime(__time64_t *value)
{
    return _time64(value);
}
