#include "HintLifetime.hpp"
#include "Chain.hpp"

extern "C" int __stdcall HintLifetimeProbe(HintInf *self, void *storage,
    ChainManagerView *manager, ChainElement *element, int priority);
extern "C" int __stdcall HintPersistenceProbe(HintInf *self, const char *filename,
    const void *buffer, unsigned int size);

extern "C" int __stdcall HintPersistenceLifetimeProbe(HintInf *self, void *storage,
    ChainManagerView *manager, ChainElement *element, int priority,
    const char *filename, const void *buffer, unsigned int size)
{
    int result = HintLifetimeProbe(self, storage, manager, element, priority);
    return result + HintPersistenceProbe(self, filename, buffer, size);
}
