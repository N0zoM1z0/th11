#include "RuntimeGameLifetime.hpp"
#include "FrameLoop.hpp"
#include "ReplayHeaderStorageInitialization.hpp"

extern "C" GameInf *__stdcall RuntimeGameLifetimeProbe(int mode,
    RuntimeThreadView *thread, ReplayHeaderStorageView *settings)
{
    StopRuntimeThread(thread);
    InitializeReplayHeaderStorage(settings);
    GameInf *game = CreateRuntimeGame(mode);
    StartRuntimeGameThread();
    DeleteRuntimeGame();
    return game;
}
