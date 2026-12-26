// Compile-only context: one self-recursive caller with independent inputs.
#include "RuntimeGameRewards.hpp"
#include "AnimationVmFactory.hpp"
#include "AnimationSpriteBinding.hpp"
#include "AsciiLifecycle.hpp"
#include "MeshEffects.hpp"
#include "PauseContinueMenu.hpp"
#include "MenuPartnerSelection.hpp"

void __stdcall ShowRuntimeGameReward(SecondaryActorHudView *hud, int kind, int value);

extern "C" int __stdcall ShowRuntimeGameRewardProbe(SecondaryActorHudView *hud, int kind, int value, int ctxDepth)
{
    ShowRuntimeGameReward(hud, kind, value);
    int s = 0;
    if (ctxDepth) s += ShowRuntimeGameRewardProbe(hud, kind, value, ctxDepth - 1) * 3;
    return s + 1;
}
