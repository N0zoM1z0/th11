#include "RuntimeGameLifetime.hpp"
#include "FrameLoop.hpp"
#include "ReplayHeaderStorageInitialization.hpp"
#include <process.h>
#include <new>
#include <string.h>

namespace
{
struct RuntimeGameObject : GameInf
{
    RuntimeGameObject()
    {
        *reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(this) + 0x20) &= ~1u;
        InitializeReplayHeaderStorage(reinterpret_cast<ReplayHeaderStorageView *>(
            reinterpret_cast<unsigned char *>(this) + 0x24));
        memset(this, 0, sizeof(*this));
    }

    ~RuntimeGameObject()
    {
        DestroyRuntimeGameScene(this);
    }
};

inline int &FrameDelayMode()
{
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0xb80);
}
}

// 0x4202D0: construct, publish and start the game loader.
GameInf *__stdcall CreateRuntimeGame(int mode)
{
    RuntimeGameObject *game = new RuntimeGameObject;
    FrameDelayMode() = 0;
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->EvictManagedResources();
    game->flag2 = 1;
    g_Game = game;
    game->mode = mode;
    StartRuntimeGameThread();
    return game;
}

// 0x420340: scene cleanup clears the global; release the saved allocation.
void __cdecl DeleteRuntimeGame()
{
    GameInf *game = g_Game;
    FrameDelayMode() = 0;
    if (game) delete static_cast<RuntimeGameObject *>(game);
}

// 0x42A500: replace the worker while holding critical section six.
int __cdecl StartRuntimeGameThread()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[6]);
        ++g_MainRuntime.criticalDepth[6];
    }
    RuntimeThreadView &worker = FrameRuntime().worker;
    StopRuntimeThread(&worker);
    worker.unknown18 = reinterpret_cast<unsigned int>(RuntimeGameThreadEntry);
    worker.pending = 1;
    worker.stopRequested = 0;
    worker.thread = reinterpret_cast<HANDLE>(_beginthreadex(0, 0,
        reinterpret_cast<unsigned (__stdcall *)(void *)>(RuntimeGameThreadEntry),
        0, 0, &worker.unknown08));
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[6]);
        --g_MainRuntime.criticalDepth[6];
    }
    return 0;
}

// 0x41FE00: the observed zero-input entry forwards the scene status.
int __cdecl RuntimeGameThreadEntry()
{
    return InitializeRuntimeGameScene();
}
