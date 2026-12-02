#include "RuntimeApplication.hpp"
#include "RuntimeSessionRelease.hpp"
#include "StartupPath.hpp"
#include "RuntimeConfiguration.hpp"
#include "WindowInitialization.hpp"
#include "DeviceInitialization.hpp"
#include "ExecutableChecksum.hpp"
#include "RuntimeInputInitialization.hpp"
#include "RuntimeSoundLoading.hpp"
#include "RuntimeFramePacing.hpp"
#include "RuntimeFrameModes.hpp"
#include "FrameLoop.hpp"
#include "FrameClock.hpp"
#include "Chain.hpp"
#include "AnimationRendererLifecycle.hpp"
#include "RenderBatch.hpp"
#include "RuntimeSurfaces.hpp"
#include "ReplayHeaderStorageInitialization.hpp"
#include "ErrorLog.hpp"
#include "WholeFile.hpp"
#include <mmsystem.h>
#include <new>

extern "C" BOOL WINAPI WINNLSEnableIME(HWND, BOOL);
extern unsigned int *g_RuntimeProcessToken;
extern RuntimeThreadView g_RuntimeSessionWorker;
extern const char g_RuntimeApplicationStartLog[], g_RuntimeApplicationRestartLog[];
extern const char g_RuntimeApplicationMutexName[], g_RuntimeApplicationAlreadyRunning[];
extern const char g_RuntimeApplicationD3dUnavailable[], g_RuntimeConfigurationFilename[];

// Independently observed call boundaries; these bodies remain separate frontiers.
int __cdecl InitializeLegacyRuntimeJoystick();
void __cdecl ClearRuntimeKeyboardToggles();
INT_PTR CALLBACK RuntimeStartupDialog(HWND, UINT, WPARAM, LPARAM);
int __cdecl InitializeRuntimeSession();
void __stdcall DestroyRuntimeChains(ChainManagerView *self);

namespace
{
struct RuntimeApplicationView
{
    HINSTANCE instance;
    IDirect3D9 *d3d;
    IDirect3DDevice9 *device;
    unsigned char unknown00c[4];
    RECT windowRect;
    unsigned char unknown020[0xf4 - 0x20];
    D3DPRESENT_PARAMETERS presentation, savedPresentation;
    unsigned char unknown164[0x1a4 - 0x164];
    unsigned int desktopRefresh;
    D3DFORMAT desktopFormat;
    IDirect3DSurface9 *primarySurface, *secondarySurface, *backBuffer;
    unsigned char unknown1b8[0x1c8 - 0x1b8];
    ReplayHeaderStorageView settings;
    unsigned char unknown204[0x574 - 0x204];
    int presentationState;
    unsigned char unknown578[0xb08 - 0x578];
    HWND window;
    int quitRequested;
    HINSTANCE processInstance;
    unsigned int active;
    int inactive;
    signed char skippedFrames;
    unsigned char unknownb1d[0xb34 - 0xb1d];
    BOOL screenSaver, lowPower, powerOff;
    unsigned int flags;
    int resetCountdown;
    double frameStart, previousStart, nextFrame;
    double elapsed;
    double lastPresent, beforePresent;
};
typedef char ApplicationSettingsOffset[(offsetof(RuntimeApplicationView, settings) == 0x1c8) ? 1 : -1];
typedef char ApplicationWindowOffset[(offsetof(RuntimeApplicationView, window) == 0xb08) ? 1 : -1];
typedef char ApplicationFlagsOffset[(offsetof(RuntimeApplicationView, flags) == 0xb40) ? 1 : -1];
typedef char ApplicationFrameOffset[(offsetof(RuntimeApplicationView, frameStart) == 0xb48) ? 1 : -1];

inline RuntimeApplicationView &Application()
{
    return *reinterpret_cast<RuntimeApplicationView *>(&g_MainRuntime);
}

struct RuntimeChainHead : ChainElement
{
    RuntimeChainHead()
    {
        auxiliaryCallback = unknown0c = callback = 0;
        priority = 0;
        flags &= ~1u;
        link.element = this;
        link.previous = link.next = 0;
    }
};
struct RuntimeChainOwner
{
    RuntimeChainHead update, draw;
    int updatesPaused;
    RuntimeChainOwner() : updatesPaused(0) {}
};
typedef char RuntimeChainOwnerSize[(sizeof(RuntimeChainOwner) == 0x4c) ? 1 : -1];

__forceinline void HideRuntimeCursor()
{
    WINNLSEnableIME(0, FALSE);
    while (ShowCursor(FALSE) >= 0) {}
    SetCursor(0);
}

__forceinline void ShowRuntimeCursor()
{
    while (ShowCursor(TRUE) < 0) {}
}

__forceinline void ResizeRuntimeWindow()
{
    RuntimeApplicationView &state = Application();
    unsigned int mode = (state.flags >> 2) & 3;
    if (mode > 0u)
    {
        int width, height;
        if (mode == 3)
        {
            width = GetSystemMetrics(SM_CXFIXEDFRAME) * 2 + 1280;
            height = GetSystemMetrics(SM_CYFIXEDFRAME) * 2 + 960;
        }
        else if (mode == 2)
        {
            width = GetSystemMetrics(SM_CXFIXEDFRAME) * 2 + 960;
            height = GetSystemMetrics(SM_CYFIXEDFRAME) * 2 + 720;
        }
        else
        {
            width = GetSystemMetrics(SM_CXFIXEDFRAME) * 2 + 640;
            height = GetSystemMetrics(SM_CYFIXEDFRAME) * 2 + 480;
        }
        height += GetSystemMetrics(SM_CYCAPTION);
        SetWindowLongA(state.window, GWL_STYLE,
            WS_VISIBLE | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX);
        SetWindowPos(state.window, 0, state.windowRect.left, state.windowRect.top,
            width, height, SWP_FRAMECHANGED | SWP_SHOWWINDOW);
        ShowWindow(state.window, SW_SHOWNORMAL);
        WINNLSEnableIME(0, TRUE);
        ShowRuntimeCursor();
    }
    else
    {
        SetWindowLongA(state.window, GWL_STYLE, WS_POPUP | WS_VISIBLE);
        SetWindowPos(state.window, 0, 0, 0, 640, 480, SWP_FRAMECHANGED);
        HideRuntimeCursor();
        state.inactive = 0;
    }
}
}

// 0x445510: four-argument application entry; native RET16 and final EAX zero.
int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int)
{
    int status = 0;
    MSG message;
    BYTE keyboard[256];
    Application().processInstance = instance;
    timeBeginPeriod(1);
    unsigned int *token = new unsigned int(0);
    g_MainRuntime.flags |= 0x8000;
    g_RuntimeProcessToken = token;
    {
        CRITICAL_SECTION *section = g_MainRuntime.criticalSections;
        int count = 12;
        do { InitializeCriticalSection(section); ++section; } while (--count);
    }
    AppendLog(&g_RuntimeLog.buffer, g_RuntimeApplicationStartLog);
    g_RuntimeApplicationMutex = CreateMutexA(0, TRUE, g_RuntimeApplicationMutexName);
    if (GetLastError() == ERROR_ALREADY_EXISTS)
    {
        AppendErrorLog(&g_RuntimeLog, g_RuntimeApplicationAlreadyRunning);
        goto shutdown;
    }
    if (CheckStartupPath() == -1) goto shutdown;
    Application().instance = instance;
    SuspendRuntimePowerSaving();
    if (LoadRuntimeConfiguration(&g_MainRuntime)) goto shutdown;
    GetKeyboardState(keyboard);
    if ((Application().settings.flags & 0x100) || (keyboard[VK_SHIFT] & 0x80))
        DialogBoxParamA(instance, MAKEINTRESOURCEA(203), 0, RuntimeStartupDialog, 0);
    if (Application().flags & 0x60) goto shutdown;
    Application().flags = (Application().flags & ~0xcu) | (static_cast<unsigned int>(Application().settings.byte01d) * 4 & 0xc);
    ComputeExecutableChecksum();

restart:
    void *chains = new RuntimeChainOwner;
    g_ChainManager = reinterpret_cast<ChainManagerView *>(chains);
    InitializeLegacyRuntimeJoystick();
    ClearRuntimeKeyboardToggles();
    g_MainRuntime.flags &= ~0xc00u;
    InitializeRuntimeInput(&g_MainRuntime);
    {
        RuntimeInputOwnerView &input = *reinterpret_cast<RuntimeInputOwnerView *>(&g_MainRuntime);
        struct InputAvailabilityBits
        {
            unsigned int unknown0 : 10, keyboard : 1, joystick : 1, unknown12 : 20;
        };
        InputAvailabilityBits &flags = *reinterpret_cast<InputAvailabilityBits *>(&g_MainRuntime.flags);
        flags.keyboard = input.keyboard != 0;
        flags.joystick = input.joystick != 0;
    }
    StopRuntimeThread(&g_RuntimeSessionWorker);
    Application().d3d = Direct3DCreate9(D3D_SDK_VERSION);
    if (!Application().d3d)
    {
        AppendErrorLog(&g_RuntimeLog, g_RuntimeApplicationD3dUnavailable);
        goto shutdown;
    }
    if (InitializeMainWindow(instance)) goto shutdown;
    StartRuntimeSoundLoading(Application().window);
    if (InitializeD3DDevice()) goto shutdown;
    void *renderer = new AnimationRenderer;
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(renderer);
    if (!Application().presentation.Windowed) HideRuntimeCursor();
    Application().elapsed = 0.0;
    Application().previousStart = Application().frameStart = Application().nextFrame = GetFrameClockSeconds();
    Application().lastPresent = Application().beforePresent = GetFrameClockSeconds();
    SetForegroundWindow(Application().window);
    status = InitializeRuntimeSession();
    if (status != 0)
    {
        if (status != -1) status = 2;
        goto session_end;
    }
    {
        Application().flags |= 1;
        status = 0;
        Application().skippedFrames = -4;
        while (!Application().quitRequested)
        {
            if (PeekMessageA(&message, 0, 0, 0, PM_REMOVE))
            {
                TranslateMessage(&message);
                DispatchMessageA(&message);
                continue;
            }
            HRESULT cooperative = Application().device->TestCooperativeLevel();
            unsigned char presentationFlags = static_cast<unsigned char>(Application().flags);
            if (cooperative == D3D_OK && !(presentationFlags & 2))
            {
                RuntimeFrameScheduleView *frame = reinterpret_cast<RuntimeFrameScheduleView *>(&Application().window);
                if (presentationFlags & 0x10) status = RunAdaptiveFrame(frame);
                else if (Application().presentation.PresentationInterval == D3DPRESENT_INTERVAL_ONE && !Application().settings.byte01e)
                    status = RunFrame(reinterpret_cast<FrameLoopView *>(frame));
                else status = RunFixedRateFrame(frame);
                if (status) break;
                g_MainRuntime.flags &= ~0x10u;
                continue;
            }
            if (cooperative != D3D_OK && cooperative != D3DERR_DEVICENOTRESET) continue;
            Application().resetCountdown = 10;
            if (presentationFlags & 2)
            {
                if (!(presentationFlags & 0xc))
                {
                    GetWindowRect(Application().window, &Application().windowRect);
                    Application().savedPresentation = Application().presentation;
                    unsigned char intervalFlags = *reinterpret_cast<unsigned char *>(&Application().flags);
                    unsigned int interval = intervalFlags & 0x10 ? D3DPRESENT_INTERVAL_IMMEDIATE : D3DPRESENT_INTERVAL_ONE;
                    Application().presentation.FullScreen_RefreshRateInHz = 60;
                    Application().presentation.PresentationInterval = interval;
                    Application().presentation.Windowed = FALSE;
                    Application().presentation.BackBufferFormat = Application().settings.byte01a ? D3DFMT_R5G6B5 : D3DFMT_X8R8G8B8;
                }
                else
                {
                    Application().presentation.BackBufferFormat = Application().desktopFormat;
                    Application().presentation.FullScreen_RefreshRateInHz = 0;
                    if (presentationFlags & 0x10)
                        Application().presentation.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
                    else
                        Application().presentation.PresentationInterval = Application().desktopRefresh != 60
                            ? D3DPRESENT_INTERVAL_IMMEDIATE : D3DPRESENT_INTERVAL_ONE;
                    Application().presentation.Windowed = TRUE;
                }
            }
            ReleaseRuntimeSurfaces();
            PrepareRendererForReset();
            HRESULT reset = Application().device->Reset(&Application().presentation);
            if (reset != D3D_OK)
            {
                if (reset == D3DERR_DEVICELOST) continue;
                break;
            }
            ResetDeviceRenderStates();
            RestoreRendererAfterReset();
            g_MainRuntime.flags |= 0x10;
            Application().presentationState = 3;
            if (Application().flags & 2) ResizeRuntimeWindow();
            EnsureRuntimeSurfaces(&g_MainRuntime);
            Application().flags &= ~2u;
        }
    }
session_end:
    Application().settings.byte01d = static_cast<unsigned char>((Application().flags >> 2) & 3);
    if (Application().settings.byte01d)
    {
        GetWindowRect(Application().window, &Application().windowRect);
        Application().settings.value028 = Application().windowRect.left;
        Application().settings.value02c = Application().windowRect.top;
    }
    ReleaseRuntimeSession(&g_MainRuntime);
    {
        ChainManagerView *chains = g_ChainManager;
        if (chains)
        {
            DestroyRuntimeChains(chains);
            ::operator delete(chains);
        }
    }
    g_ChainManager = 0;

shutdown:
    reinterpret_cast<RuntimeSoundOwnerView *>(&g_SoundManagerQueue)->stopEffects = 2;
    StopRuntimeSoundThreads();
    ReleaseRuntimeSoundDevice();
    delete reinterpret_cast<AnimationRenderer *>(g_RenderBatch);
    g_RenderBatch = 0;
    if (Application().primarySurface) { Application().primarySurface->Release(); Application().primarySurface = 0; }
    if (Application().secondarySurface) { Application().secondarySurface->Release(); Application().secondarySurface = 0; }
    if (Application().backBuffer) { Application().backBuffer->Release(); Application().backBuffer = 0; }
    if (Application().device) { Application().device->Release(); Application().device = 0; }
    if (Application().d3d) { Application().d3d->Release(); Application().d3d = 0; }
    if (Application().window)
    {
        ShowWindow(Application().window, SW_HIDE);
        MoveWindow(Application().window, 0, 0, 0, 0, FALSE);
        DestroyWindow(Application().window);
        Application().window = 0;
    }
    ShowRuntimeCursor();
    if (status == 2)
    {
        g_RuntimeLog.buffer.end = g_RuntimeLog.buffer.text;
        g_RuntimeLog.buffer.text[0] = 0;
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeApplicationRestartLog);
        if (!Application().presentation.Windowed) WINNLSEnableIME(0, TRUE);
        for (int i = 0; i != 60; ++i)
        {
            if (PeekMessageA(&message, 0, 0, 0, PM_REMOVE))
            {
                TranslateMessage(&message);
                DispatchMessageA(&message);
            }
        }
        g_MainRuntime.flags &= ~0x180u;
        goto restart;
    }
    WriteWholeFile(g_RuntimeConfigurationFilename, &Application().settings, sizeof(Application().settings));
    timeEndPeriod(1);
    FlushRuntimeLog();
    g_MainRuntime.flags &= ~0x8000u;
    {
        CRITICAL_SECTION *section = g_MainRuntime.criticalSections;
        int count = 12;
        do { DeleteCriticalSection(section); ++section; } while (--count);
    }
    SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, Application().screenSaver, 0, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETLOWPOWERACTIVE, Application().lowPower, 0, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETPOWEROFFACTIVE, Application().powerOff, 0, SPIF_SENDCHANGE);
    WINNLSEnableIME(0, TRUE);
    if (g_RuntimeProcessToken) ::operator delete(g_RuntimeProcessToken);
    return 0;
}
