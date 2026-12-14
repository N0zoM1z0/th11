#include "ScreenEffectRelease.hpp"
SecondaryHudScreenEffect *__stdcall DeleteRetainedScreenEffect(SecondaryHudScreenEffect *);
void __stdcall DeleteRetainedScreenEffectIfPresent(SecondaryHudScreenEffect *);
extern "C" int __stdcall RetainedScreenEffectReleaseProbe(SecondaryHudScreenEffect *self,
    ChainManagerView *manager, ChainElement *element, int operation)
{
    switch (operation)
    {
    case 0: return DeleteRetainedScreenEffect(self) != 0;
    case 1: DeleteRetainedScreenEffectIfPresent(self); break;
    case 2: ReleaseSecondaryHudScreenEffect(self); break;
    case 3: UnregisterChainElement(manager, element); break;
    }
    return 0;
}
