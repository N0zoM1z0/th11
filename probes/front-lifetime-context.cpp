#include "Front.hpp"
#include "ChainRegistration.hpp"
#include "AnimationDocument.hpp"

extern "C" int __stdcall FrontLifetimeProbe(FrontInf *self, ChainElement *element,
    int priority, RuntimeThreadView *thread, AnimationDocumentView *document)
{
    FrontInf *created = CreateFront();
    delete self;
    DeleteFront();
    StopRuntimeThread(thread);
    DestroyAnimationDocument(document);
    int result = AddToUpdateChain(element, priority) + AddToDrawChain(element, priority);
    UnregisterChainElement(g_ChainManager, element);
    return result + (created != 0);
}
