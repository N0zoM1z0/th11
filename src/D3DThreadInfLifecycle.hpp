#pragma once
#include "ThreadInfLifecycle.hpp"
#include "FrameTickWorker.hpp"

// RTTI identifies D3DThreadInf as a single-inheritance ThreadInf subclass.
// Its tick state starts at +0x20 in the global timer worker.
struct D3DThreadInfView : ThreadInfView
{
    D3DThreadInfView();
    unsigned int unknown1c;
    FrameTickWorkerView tick;
};
typedef char D3DThreadInfStorageSize[(sizeof(D3DThreadInfView) == 0x50) ? 1 : -1];
