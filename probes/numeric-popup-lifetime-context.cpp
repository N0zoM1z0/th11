#include "SmollScoreStorage.hpp"
#include "ChainRegistration.hpp"
#include "AnimationSpriteBinding.hpp"

// Link context with real object lifetimes and an independent sprite index.
extern "C" int __stdcall NumericPopupLifetimeProbe(ReplayFileBrowserView *self,
    ChainElement *chain, int priority, AnimationDocumentView *file,
    int sprite, AnimationVmView *vm)
{
    int result = CreateReplayFileBrowser() != 0;
    result += InitializeReplayFileBrowser(self);
    result += AddToUpdateChain(chain, priority);
    result += AddToDrawChain(chain, priority);
    result += BindAnimationSprite(file, sprite, vm);
    reinterpret_cast<NumericPopupStorage *>(self)->~NumericPopupStorage();
    DeleteReplayFileBrowser();
    return result;
}
