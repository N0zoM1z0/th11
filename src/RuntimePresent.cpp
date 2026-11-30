#include "RuntimePresent.hpp"
#include "FrameLoop.hpp"
#include "FrameClock.hpp"
#include "GameInf.hpp"
#include "Screenshot.hpp"

struct PauseRecordTimingView;
extern PauseRecordTimingView *g_PauseRecordTiming;
struct MeshEffectSpellView;
extern MeshEffectSpellView *g_MeshEffectSpell;
void __stdcall SettleSecondarySpellStageTime();

namespace
{
#pragma pack(push, 4)
struct RuntimeFrameTimingView
{
    unsigned char unknown000[0x14];
    double sampleTime;
    int fastWindows;
    unsigned int frames;
    double elapsed, limit;
    float fps;
};
#pragma pack(pop)
}

// 0x4465D0: present, recover a failed device, then settle both timing owners.
void __cdecl PresentRuntimeDevice()
{
    HandleScreenshotHotkey();
    if (FAILED(static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->Present(0, 0, 0, 0)))
    {
        ReleaseRuntimeSurfaces();
        PrepareRendererForReset();
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->Reset(&FrameRuntime().presentation);
        RestoreRendererAfterReset();
        EnsureRuntimeSurfaces(&g_MainRuntime);
        ResetDeviceRenderStates();
        FrameRuntime().presentationState = 2;
    }
    if (g_PauseRecordTiming) UpdateRuntimeFrameTiming();
    if (g_MeshEffectSpell) SettleSecondarySpellStageTime();
}

// 0x419D90: one-second FPS samples also feed the record timing counters.
int __cdecl UpdateRuntimeFrameTiming()
{
    RuntimeFrameTimingView *time = reinterpret_cast<RuntimeFrameTimingView *>(g_PauseRecordTiming);
    double now = GetFrameClockSeconds();
    if (now < time->sampleTime) time->sampleTime = now;
    double elapsed = now - time->sampleTime;
    if (elapsed >= 1.0)
    {
        time->sampleTime += elapsed;
        time->fps = static_cast<float>(time->frames / elapsed);
        if (time->fps > 65.0f) ++time->fastWindows;
        else time->fastWindows = 0;
        if (g_Game)
        {
            if (!g_Game->flag2 && !g_Game->flag4)
            {
                time->limit += 60.0;
                if (time->fps > 57.0) time->elapsed += 60.0;
                else time->elapsed += time->fps;
            }
            g_Game->flag7 = 0;
        }
        time->frames = 0;
    }
    time->frames += FrameRuntime().frameSkip + 1;
    return 1;
}
