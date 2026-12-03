#include <stddef.h>

#pragma pack(push, 4)
struct PauseRecordTimingView
{
    unsigned char unknown000[0x24];
    double elapsed, limit;
};
#pragma pack(pop)

typedef char PauseRateElapsedOffset[(offsetof(PauseRecordTimingView, elapsed) == 0x24) ? 1 : -1];
typedef char PauseRateLimitOffset[(offsetof(PauseRecordTimingView, limit) == 0x2c) ? 1 : -1];
extern PauseRecordTimingView *g_PauseRecordTiming;

// 0x42BA50: report the slow-frame percentage, rounding the ratio to float first.
float __cdecl ReadPauseSlowRate()
{
    float progress = static_cast<float>(g_PauseRecordTiming->elapsed / g_PauseRecordTiming->limit);
    return static_cast<float>(100.0 - progress * 100.0);
}
