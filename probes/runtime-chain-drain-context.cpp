#include "Chain.hpp"

void __stdcall DrainRuntimeChain(ChainElement *head, ChainManagerView *manager);

extern "C" void __stdcall RuntimeChainDrainProbe(ChainManagerView *manager,
    ChainElement *element)
{
    if (element)
        UnregisterChainElement(manager, element);
    DrainRuntimeChain(&manager->updateHead, manager);
    DrainRuntimeChain(&manager->drawHead, manager);
}
