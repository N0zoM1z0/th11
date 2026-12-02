#include "RuntimeSessionResources.hpp"
#include "MainRuntime.hpp"
#include "RuntimeCameraStartup.hpp"
#include "RuntimeSessionRelease.hpp"
#include "RuntimeSoundLoading.hpp"
#include "RuntimeSurfaces.hpp"
#include "AnimationRendererLifecycle.hpp"
#include "TextSurface.hpp"
#include <mmsystem.h>
#include <new>

int __cdecl LoadRuntimeVersionData();
RuntimeFrameTimingOwned *__cdecl CreateRuntimeFrameTiming();
extern RandomStateView g_AnimationSceneRandomState;
typedef void (__cdecl *RuntimePostDrawCallback)();
extern RuntimePostDrawCallback g_RuntimePrimaryPostDraw, g_RuntimeSecondaryPostDraw;
namespace
{
struct RuntimeSessionResourceState
{
    unsigned char unknown000[0x594];
    DWORD startedAt;
    unsigned char unknown598[0x9c0 - 0x598];
    unsigned int clearColor;
};
}
int __cdecl InitializeRuntimeSessionResources()
{
    RuntimeSessionResourceState &state = *reinterpret_cast<RuntimeSessionResourceState *>(&g_MainRuntime);
    LoadRuntimeVersionData();
    g_AnimationTimeScale = 1.0f;
    state.clearColor = 0xff000000;
    reinterpret_cast<RuntimeCameraStartupView *>(&g_MainRuntime)->InitializeCameras();
    DWORD now = timeGetTime();
    state.startedAt = now;
    g_TextRandomState.seed = static_cast<unsigned short>(now);
    g_AnimationSceneRandomState.seed = static_cast<unsigned short>(now);
    DWORD threadId;
    reinterpret_cast<RuntimeSoundOwnerView *>(&g_SoundManagerQueue)->effectWorker =
        CreateThread(0, 0, reinterpret_cast<LPTHREAD_START_ROUTINE>(RuntimeSoundReadThread),
            &g_SoundManagerQueue, 0, &threadId);
    CreateRuntimeFrameTiming();
    InitializeAnimationWorldBuffer();
    InitializeTextResources();
    RuntimeSurfaceOwnerView &surface = *reinterpret_cast<RuntimeSurfaceOwnerView *>(&g_MainRuntime);
    void *primary = new StageEmbeddedVm;
    surface.primaryVm = reinterpret_cast<AnimationVmView *>(primary);
    void *secondary = new StageEmbeddedVm;
    surface.secondaryVm = reinterpret_cast<AnimationVmView *>(secondary);
    void *overlay = new StageEmbeddedVm;
    surface.overlayVm = reinterpret_cast<AnimationVmView *>(overlay);
    g_RuntimePrimaryPostDraw = 0;
    g_RuntimeSecondaryPostDraw = 0;
    return 0;
}
