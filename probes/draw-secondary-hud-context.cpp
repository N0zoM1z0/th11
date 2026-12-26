// Compile-only context: one self-recursive caller with independent inputs.
#include "SecondaryHudDraw.hpp"
#include "SecondaryHud.hpp"
#include "AsciiFormatting.hpp"
#include "AnimationImmediateDraw.hpp"
#include "AnimationImmediateDrawViews.hpp"
#include "SecondaryActorRuntime.hpp"
#include "HudSolidRectangle.hpp"

int __stdcall DrawSecondaryHud(SecondaryHudView *self);

extern "C" int __stdcall DrawSecondaryHudProbe(SecondaryHudView *self, int *ctxOpen, int ctxDepth)
{
    int s = 0;
    for (; ctxDepth; --ctxDepth)
    {
        s += (int)(DrawSecondaryHud(self));
    }
    if (ctxOpen)
    {
        DecodeSecondaryHudBestTime((int *)ctxOpen[0], (int *)ctxOpen[1]);
    }

    return s + 1;
}
