#pragma once
#include "MainRuntime.hpp"
#include "Chain.hpp"

// Physical prefix consumed by the frame-timing destructor.
struct RuntimeFrameTimingOwned
{
    unsigned char unknown000[0xc];
    ChainElement *chain;
    ~RuntimeFrameTimingOwned();
};

int __stdcall ReleaseRuntimeSession(MainRuntimeView *self);
