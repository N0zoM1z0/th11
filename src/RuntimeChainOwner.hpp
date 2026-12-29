#pragma once

#include "Chain.hpp"

struct RuntimeChainHead : ChainElement
{
    RuntimeChainHead()
    {
        auxiliaryCallback = unknown0c = callback = 0;
        priority = 0;
        flags &= ~1u;
        ChainNode &node = link;
        node.element = this;
        node.previous = node.next = 0;
    }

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
    RuntimeChainOwner() : updatesPaused(0) {}
    ~RuntimeChainOwner();
};

typedef char RuntimeChainOwnerSize[(sizeof(RuntimeChainOwner) == 0x4c) ? 1 : -1];

void __stdcall DrainRuntimeChain(ChainElement *head, ChainManagerView *manager);
