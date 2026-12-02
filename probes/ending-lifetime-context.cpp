#include "EndingSequence.hpp"
#include "StageResource.hpp"

void __stdcall DestroyAnimationDocument(AnimationDocumentView *file);

extern "C" void *__stdcall EndingLifetimeProbe(ChainManagerView *manager,
    ChainElement *element, AnimationDocumentView *file)
{
    UnregisterChainElement(manager, element);
    DestroyAnimationDocument(file);
    DeleteEnding();
    return CreateEnding();
}
