#include "ScreenEffectRelease.hpp"

extern "C" int __stdcall ScreenEffectReleaseProbe(SecondaryHudScreenEffect *self,
    ChainManagerView *manager, ChainElement *element)
{
    ReleaseSecondaryHudScreenEffect(self);
    element->auxiliaryCallback = ScreenEffectCleanup;
    UnregisterChainElement(manager, element);
    return ScreenEffectCleanup(self);
}
