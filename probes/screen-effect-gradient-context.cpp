#include "ScreenEffectGradient.hpp"
#include "RenderBatch.hpp"

extern "C" void __stdcall ScreenEffectGradientProbe(const float *rectangle, unsigned int color0,
    unsigned int color1, unsigned int color2, unsigned int color3, RenderBatchView *renderer)
{
    DrawHudColoredRectangle(rectangle, color0, color1, color2, color3);
    FlushRenderBatch(renderer);
}
