#include "ReplayRecordFactories.hpp"
#include "ChainRegistration.hpp"
extern "C" __declspec(dllexport) int __stdcall ReplayInitializationIndependentProbe(ReplayRecordRegistryView *registry, TitleMenuRecordView *record, int mode, ChainElement *chain, int priority)
{
    int status = registry->InitializeRecord(record, mode);
    return status + AddToDrawChain(chain, priority);
}
