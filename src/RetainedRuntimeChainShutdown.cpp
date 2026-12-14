#include "RuntimeChainOwner.hpp"
#include "FrameLoop.hpp"

// The independent shutdown entry drains both chains without destroying the owner.
void __stdcall ShutdownRetainedRuntimeChain(ChainManagerView *self)
{
    StopRuntimeThread(&FrameRuntime().worker);
    self->updatesPaused = 1;
    self->ExecuteUpdateChain();
    DrainRuntimeChain(&self->updateHead, self);
    DrainRuntimeChain(&self->drawHead, self);
}
