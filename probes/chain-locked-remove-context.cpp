#include "Chain.hpp"

void __stdcall UnregisterChainElementLocked(ChainElement *element, ChainManagerView *manager);

extern "C" void __stdcall ChainLockedRemoveProbe(ChainElement *element,
    ChainManagerView *manager, ChainElement *other)
{
    UnregisterChainElementLocked(element, manager);
    UnregisterChainElement(manager, other);
}
