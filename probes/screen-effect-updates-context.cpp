#include "ScreenEffectUpdates.hpp"
#include "StageScript.hpp"
#include "Random.hpp"

extern "C" int __stdcall ScreenEffectUpdatesProbe(SecondaryHudScreenEffect *self,
    ChainElement *element, StageTimerView *time, int frame, RandomStateView *random)
{
    element[0].callback = ScreenEffectUpdate0;
    element[1].callback = ScreenEffectUpdate2;
    element[2].callback = ScreenEffectUpdate4;
    element[3].callback = ScreenEffectUpdate6;
    element[4].callback = ScreenEffectUpdate1;
    element[5].callback = ScreenEffectUpdate8;
    int result = ScreenEffectUpdate0(self) + ScreenEffectUpdate2(self) +
        ScreenEffectUpdate4(self) + ScreenEffectUpdate6(self);
    result += ScreenEffectUpdate1(self) + ScreenEffectUpdate8(self);
    SetStageTimer(time, frame);
    return result + AdvanceStageTimer(time) + RandomNext32(random);
}
