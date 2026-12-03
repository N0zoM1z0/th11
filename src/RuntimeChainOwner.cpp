#include "RuntimeChainOwner.hpp"
#include "FrameLoop.hpp"

RuntimeChainOwner::~RuntimeChainOwner()
{
    ChainManagerView *manager = reinterpret_cast<ChainManagerView *>(this);
    StopRuntimeThread(&FrameRuntime().worker);
    updatesPaused = 1;
    manager->ExecuteUpdateChain();
    DrainRuntimeChain(&update, manager);
    DrainRuntimeChain(&draw, manager);
}
