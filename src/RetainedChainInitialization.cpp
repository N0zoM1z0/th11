#include "Chain.hpp"

namespace
{
__forceinline void InitializeChainHead(ChainElement *head)
{
    head->flags &= ~1u;
    head->SetCallback(0);
    head->priority = 0;
    head->link.element = head;
    head->link.next = 0;
    head->link.previous = 0;
}
}

// Independently retained initialization of the two sentinel chain elements.
void __stdcall InitializeRetainedChainManager(ChainManagerView *self)
{
    InitializeChainHead(&self->updateHead);
    InitializeChainHead(&self->drawHead);
    self->updatesPaused = 0;
}
