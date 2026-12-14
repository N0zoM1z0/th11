#include "ChainRegistration.hpp"

ChainElement *__stdcall ReleaseRetainedChainElement(ChainElement *);
ChainElement *__stdcall CreateRetainedPausedUpdateElement(ChainCallback, void *, int);
ChainElement *__stdcall CreateRetainedPausedDrawElement(ChainCallback, void *, int);
ChainElement *__stdcall CreateRetainedActiveUpdateElement(ChainCallback, void *, int);
ChainElement *__stdcall CreateRetainedActiveDrawElement(ChainCallback, void *, int);

extern "C" ChainElement *__stdcall RetainedChainElementOperationsProbe(
    ChainElement *element, ChainCallback callback, void *context, int priority, int operation)
{
    switch (operation)
    {
    case 0: return ReleaseRetainedChainElement(element);
    case 1: return CreateRetainedPausedUpdateElement(callback, context, priority);
    case 2: return CreateRetainedPausedDrawElement(callback, context, priority);
    case 3: return CreateRetainedActiveUpdateElement(callback, context, priority);
    default: return CreateRetainedActiveDrawElement(callback, context, priority);
    }
}
