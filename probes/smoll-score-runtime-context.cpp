#include "SmollScoreRuntime.hpp"
#include "AnimationImmediateDrawViews.hpp"
#include "ChainRegistration.hpp"
#include "AnimationVmDraw.hpp"

extern "C" int __stdcall SmollScoreRuntimeProbe(NumericPopupManagerView *self,
    int value, const CameraVector *position, unsigned int color,
    ChainElement *chain, int priority, RenderBatchView *renderer, AnimationVmView *vm, unsigned char mode)
{
    int result = InitializeReplayFileBrowser(reinterpret_cast<ReplayFileBrowserView *>(self));
    result += AddToUpdateChain(chain, priority);
    result += AddToDrawChain(chain, priority);
    ShowSmallScorePopup(value, position, color);
    result += UpdateSmallScorePopups(self);
    result += reinterpret_cast<ImmediateVmView *>(vm)->DrawByMode(renderer);
    result += DrawAnimationVm(renderer, vm, mode);
    return result;
}
