// Compile-only context: a self-recursive caller, plus independent callers for
// the helpers whose constant arguments LTCG would otherwise absorb.
#include "SecondaryPlayerMovement.hpp"
#include "ChainRegistration.hpp"
#include "AnimationDocument.hpp"
#include "ErrorLog.hpp"

int __stdcall InitializeSecondaryPlayerController(SecondaryDamageReferencesView *self);

extern "C" int __stdcall InitializeSecondaryPlayerControllerProbe(SecondaryDamageReferencesView *self,
    ChainElement *element, AnimationVmView *vm, const char *name, int value, int ctxDepth)
{
    int s = InitializeSecondaryPlayerController(self);
    if (ctxDepth) s += InitializeSecondaryPlayerControllerProbe(self, element, vm, name, value, ctxDepth - 1) * 3;
    s += AddToUpdateChain(element, value);
    s += AddToDrawChain(element, s);
    AnimationDocumentView *document = AcquireAnimationDocument(s, name);
    BindAnimationScript(reinterpret_cast<AnimationFileView *>(document), vm, value);
    return s + 1;
}
