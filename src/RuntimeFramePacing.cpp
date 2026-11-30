#include "RuntimeFramePacing.hpp"
#include "RuntimePresent.hpp"
#include "FrameLoop.hpp"
#include "FrameClock.hpp"
#include "Screenshot.hpp"

extern "C" BOOL WINAPI WINNLSEnableIME(HWND window, BOOL enable);

struct PauseRecordTimingView;
extern PauseRecordTimingView *g_PauseRecordTiming;
struct MeshEffectSpellView;
extern MeshEffectSpellView *g_MeshEffectSpell;
void __stdcall SettleSecondarySpellStageTime();

namespace
{
struct RuntimePowerSavingView
{
    unsigned char unknown000[0xb34];
    BOOL screenSaver, lowPower, powerOff;
};

inline RuntimePowerSavingView &PowerSaving()
{
    return *reinterpret_cast<RuntimePowerSavingView *>(&g_MainRuntime);
}
}

// 0x445FB0: preserve the three system settings before disabling them.
void __cdecl SuspendRuntimePowerSaving()
{
    SystemParametersInfoA(SPI_GETSCREENSAVEACTIVE, 0, &PowerSaving().screenSaver, 0);
    SystemParametersInfoA(SPI_GETLOWPOWERACTIVE, 0, &PowerSaving().lowPower, 0);
    SystemParametersInfoA(SPI_GETPOWEROFFACTIVE, 0, &PowerSaving().powerOff, 0);
    SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, 0, 0, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETLOWPOWERACTIVE, 0, 0, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETPOWEROFFACTIVE, 0, 0, SPIF_SENDCHANGE);
    QueryPerformanceFrequency(reinterpret_cast<LARGE_INTEGER *>(&g_FrameClockFrequency));
    QueryPerformanceCounter(reinterpret_cast<LARGE_INTEGER *>(&g_FrameClockCounterBase));
}

// 0x446020: restore the saved settings and re-enable the process IME.
void __cdecl RestoreRuntimePowerSaving()
{
    SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, PowerSaving().screenSaver, 0, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETLOWPOWERACTIVE, PowerSaving().lowPower, 0, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETPOWEROFFACTIVE, PowerSaving().powerOff, 0, SPIF_SENDCHANGE);
    WINNLSEnableIME(0, TRUE);
}

// 0x446060: the timing-only path used when presentation is skipped.
void __cdecl SettleRuntimeFrameTiming()
{
    if (g_PauseRecordTiming) UpdateRuntimeFrameTiming();
    if (g_MeshEffectSpell) SettleSecondarySpellStageTime();
}

// 0x4461F0: adapt a per-mode sleep interval around the scanout wait.
void RuntimeFramePacingView::PresentAdaptive()
{
    frameStart = GetFrameClockSeconds();
    requestedWait = static_cast<int>((lastPresent + 1.0 / 60.0 - frameStart) * 1000.0 - 2.5);
    if (delays[delayMode].milliseconds >= requestedWait)
    {
        if (requestedWait < 0) delays[delayMode].milliseconds = 0;
        else delays[delayMode].milliseconds = requestedWait;
        delays[delayMode].growingFrames = 0;
    }
    else
    {
        ++delays[delayMode].growingFrames;
        if (delays[delayMode].growingFrames >= 15)
        {
            if (delays[delayMode].milliseconds < delays[delayMode].maximum)
                ++delays[delayMode].milliseconds;
            delays[delayMode].growingFrames = 0;
        }
    }
    if (requestedWait < 0) requestedWait = 0;

    D3DRASTER_STATUS raster;
    raster.ScanLine = 0;
    double now = GetFrameClockSeconds();
    if (now < beforePresent) beforePresent = now;
    if (now - beforePresent < 1.0 / 57.0)
    {
        while (GetFrameClockSeconds() - beforePresent < 0.013) Sleep(1);
        unsigned int previousLine = raster.ScanLine;
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->GetRasterStatus(0, &raster);
        while (previousLine <= raster.ScanLine && raster.ScanLine && !raster.InVBlank)
        {
            if (GetFrameClockSeconds() - beforePresent > 1.0 / 57.0)
            {
                if (delays[delayMode].milliseconds > 0) --delays[delayMode].milliseconds;
                break;
            }
            previousLine = raster.ScanLine;
            static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->GetRasterStatus(0, &raster);
        }
    }
    else if (delays[delayMode].milliseconds > 0) --delays[delayMode].milliseconds;

    beforePresent = GetFrameClockSeconds();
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
    GetFrameClockSeconds();
    if (delays[delayMode].milliseconds > 0) Sleep(delays[delayMode].milliseconds);
    lastPresent = GetFrameClockSeconds();
}
