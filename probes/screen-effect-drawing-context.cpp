#include "ScreenEffectDrawing.hpp"
#include "SecondaryHudDraw.hpp"
#include "RenderBatch.hpp"

extern "C" int __stdcall ScreenEffectDrawingProbe(SecondaryHudScreenEffect *self,
    ChainElement *element, const float *rectangle, unsigned int color, RenderBatchView *renderer)
{
    element[0].callback = ScreenEffectDraw0;
    element[1].callback = ScreenEffectDraw2;
    element[2].callback = ScreenEffectDraw4;
    element[3].callback = ScreenEffectDraw6;
    element[4].callback = ScreenEffectDraw7;
    int result = ScreenEffectDraw0(self) + ScreenEffectDraw2(self) +
        ScreenEffectDraw4(self) + ScreenEffectDraw6(self) + ScreenEffectDraw7(self);
    DrawHudSolidRectangle(rectangle, color);
    FlushRenderBatch(renderer);
    return result;
}
