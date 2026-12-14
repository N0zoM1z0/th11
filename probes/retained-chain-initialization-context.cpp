#include "Chain.hpp"
void __stdcall InitializeRetainedChainManager(ChainManagerView *);
extern "C" void __stdcall RetainedChainInitializationProbe(ChainManagerView *self)
{
    InitializeRetainedChainManager(self);
}
