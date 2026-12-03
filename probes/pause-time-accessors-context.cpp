#include <time.h>

tm *__stdcall PauseLocalTime(const __time64_t *value);
int __cdecl ReadPauseGameTime();
__time64_t __stdcall ReadPauseSystemTime(__time64_t *value);

extern "C" tm *__stdcall PauseTimeAccessorsProbe(__time64_t *value, int mode)
{
    if (mode)
        ReadPauseSystemTime(value);
    return ReadPauseGameTime() ? PauseLocalTime(value) : 0;
}
