#pragma once

#include "Chain.hpp"

struct RuntimeChainHead : ChainElement
{
    ~RuntimeChainHead()
    {
        callback = 0;
        unknown0c = 0;
        auxiliaryCallback = 0;
    }
};

struct RuntimeChainOwner
{
    RuntimeChainHead update, draw;
    int updatesPaused;
    ~RuntimeChainOwner();
};

typedef char RuntimeChainOwnerSize[(sizeof(RuntimeChainOwner) == 0x4c) ? 1 : -1];

void __stdcall DrainRuntimeChain(ChainElement *head, ChainManagerView *manager);
