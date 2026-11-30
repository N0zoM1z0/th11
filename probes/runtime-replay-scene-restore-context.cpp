#include "RuntimeReplaySceneRestore.hpp"

extern "C" void __stdcall RuntimeReplaySceneRestoreProbe()
{
    RestoreRuntimeReplaySceneState();
}
