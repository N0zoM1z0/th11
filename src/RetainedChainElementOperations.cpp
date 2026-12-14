#include "ChainRegistration.hpp"
#include <new>

ChainElement *__stdcall CreateOwnedChainElement(ChainCallback callback);

ChainElement *__stdcall ReleaseRetainedChainElement(ChainElement *element)
{
    element->SetCallback(0);
    ::operator delete(element);
    return element;
}

ChainElement *__stdcall CreateRetainedPausedUpdateElement(ChainCallback callback, void *context, int priority)
{
    ChainElement *element = CreateOwnedChainElement(callback);
    element->flags |= 2;
    element->context = context;
    AddToUpdateChain(element, priority);
    return element;
}

ChainElement *__stdcall CreateRetainedPausedDrawElement(ChainCallback callback, void *context, int priority)
{
    ChainElement *element = CreateOwnedChainElement(callback);
    element->flags |= 2;
    element->context = context;
    AddToDrawChain(element, priority);
    return element;
}

ChainElement *__stdcall CreateRetainedActiveUpdateElement(ChainCallback callback, void *context, int priority)
{
    ChainElement *element = CreateOwnedChainElement(callback);
    element->flags &= ~2u;
    element->context = context;
    AddToUpdateChain(element, priority);
    return element;
}

ChainElement *__stdcall CreateRetainedActiveDrawElement(ChainCallback callback, void *context, int priority)
{
    ChainElement *element = CreateOwnedChainElement(callback);
    element->flags &= ~2u;
    element->context = context;
    AddToDrawChain(element, priority);
    return element;
}
