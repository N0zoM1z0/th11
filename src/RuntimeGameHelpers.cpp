#include "RuntimeGameHelpers.hpp"
#include "RenderBatch.hpp"
#include <string.h>

extern char g_SecondaryProgramFilename[];

namespace
{
struct GameDrawCounters
{
    unsigned char unknown000[0xa0];
    unsigned int count0, count1, count2, count3;
};

__forceinline void ClearDrawCounters()
{
    GameDrawCounters *renderer = reinterpret_cast<GameDrawCounters *>(g_RenderBatch);
    renderer->count1 = 0;
    renderer->count2 = 0;
    renderer->count0 = 0;
    renderer->count3 = 0;
}

struct ScreenPosition : CameraVector
{
    ScreenPosition() {}
};
}

// 0x420810: clear renderer counters before gameplay drawing.
int __cdecl ResetRuntimeGameDrawCounters()
{
    ClearDrawCounters();
    return 1;
}

// 0x420850: a frozen scene leaves the counters untouched.
int __fastcall RuntimeGameDrawCallback(GameInf *self)
{
    if (!self->flag2) ClearDrawCounters();
    return 1;
}

// 0x420B50: the same reset is also used directly.
void __cdecl ClearRuntimeGameDrawCounters()
{
    ClearDrawCounters();
}

// 0x420B70: advance both adjacent game-clock values together.
void __stdcall AdvanceRuntimeGameClock(RuntimeGameClockView *self)
{
    ++self->previous;
    ++self->current;
}

// 0x420900: replace the shared secondary-program filename.
char *__cdecl SetRuntimeGameProgramFilename(const char *filename)
{
    g_SecondaryProgramFilename[0] = '\0';
    strcat(g_SecondaryProgramFilename, filename);
    return g_SecondaryProgramFilename;
}

// 0x4208B0: return a persistent screen-space conversion of the supplied point.
CameraVector *__cdecl RuntimeGameScreenPosition(const CameraVector *position)
{
    static ScreenPosition output;
    output.x = static_cast<float>(position->x + 32.0 + 192.0);
    output.y = static_cast<float>(position->y + 16.0);
    output.z = position->z;
    return &output;
}
