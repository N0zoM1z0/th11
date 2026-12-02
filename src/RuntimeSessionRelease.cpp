#include "RuntimeSessionRelease.hpp"
#include "RuntimeInputInitialization.hpp"
#include "RuntimeSoundInitialization.hpp"
#include "FrameLoop.hpp"
#include "RuntimeSurfaces.hpp"
#include "AnimationRendererLifecycle.hpp"
#include "RenderBatch.hpp"
#include "TextSurface.hpp"
#include "Archive.hpp"
#include "PbgResourceSession.hpp"
#include <stdlib.h>
#include <new>

struct PauseRecordTimingView;
extern PauseRecordTimingView *g_PauseRecordTiming;
void __cdecl ReleaseRuntimeSceneOwners();

namespace
{
struct RuntimeSessionStorageView
{
    unsigned char unknown000[0x9a4];
    void *temporary;
};
inline RuntimeSessionStorageView &SessionStorage()
{
    return *reinterpret_cast<RuntimeSessionStorageView *>(&g_MainRuntime);
}
}

RuntimeFrameTimingOwned::~RuntimeFrameTimingOwned()
{
    ChainElement *element = chain;
    ChainManagerView *manager = g_ChainManager;
    if (element)
    {
        if (g_MainRuntime.flags & 0x8000)
        {
            EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
            ++g_MainRuntime.criticalDepth[0];
        }
        UnregisterChainElement(manager, element);
        if (g_MainRuntime.flags & 0x8000)
        {
            LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
            --g_MainRuntime.criticalDepth[0];
        }
    }
    g_PauseRecordTiming = 0;
}

int __stdcall ReleaseRuntimeSession(MainRuntimeView *self)
{
    while (ProcessSoundQueue()) {}
    reinterpret_cast<RuntimeSoundOwnerView *>(&g_SoundManagerQueue)->stopEffects = 2;
    StopRuntimeThread(&FrameRuntime().worker);
    if (SessionStorage().temporary)
    {
        free(SessionStorage().temporary);
        SessionStorage().temporary = 0;
    }
    ReleaseRuntimeSceneOwners();
    RuntimeFrameTimingOwned *timing = reinterpret_cast<RuntimeFrameTimingOwned *>(g_PauseRecordTiming);
    if (timing)
    {
        timing->~RuntimeFrameTimingOwned();
        operator delete(timing);
    }

    IDirect3DVertexBuffer9 *&worldBuffer = reinterpret_cast<AnimationRenderer *>(g_RenderBatch)->worldBuffer;
    if (worldBuffer)
    {
        worldBuffer->Release();
        worldBuffer = 0;
    }
    EnqueueSoundCommand(&g_SoundManagerQueue, 4, 0, "dummy");
    ReleaseTextSurface();
    DeleteObject(g_LargeGothicFont);
    DeleteObject(g_SmallGothicFont);
    DeleteObject(g_LargeMinchoFont);
    DeleteObject(g_SmallMinchoFont);

    RuntimeInputOwnerView &input = *reinterpret_cast<RuntimeInputOwnerView *>(self);
    if (input.keyboard)
    {
        input.keyboard->Unacquire();
        if (input.keyboard)
        {
            input.keyboard->Release();
            input.keyboard = 0;
        }
    }
    if (input.joystick)
    {
        input.joystick->Unacquire();
        if (input.joystick)
        {
            input.joystick->Release();
            input.joystick = 0;
        }
    }
    if (input.input)
    {
        input.input->Release();
        input.input = 0;
    }
    ReleasePbgResourceSession(reinterpret_cast<PbgResourceSessionView *>(&g_GameArchive));

    RuntimeSurfaceOwnerView &surface = *reinterpret_cast<RuntimeSurfaceOwnerView *>(&g_MainRuntime);
    delete reinterpret_cast<StageEmbeddedVm *>(surface.primaryVm);
    surface.primaryVm = 0;
    delete reinterpret_cast<StageEmbeddedVm *>(surface.secondaryVm);
    surface.secondaryVm = 0;
    delete reinterpret_cast<StageEmbeddedVm *>(surface.overlayVm);
    surface.overlayVm = 0;
    return 0;
}
