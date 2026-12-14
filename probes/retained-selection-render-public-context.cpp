#include "SecondaryGameplay.hpp"
#include "EndingSequence.hpp"
#include "RenderBatch.hpp"

void __cdecl ResetRetainedRenderBatch();
extern "C" void __stdcall RetainedSelectionRenderPublicProbe()
{
    ResetRetainedRenderBatch();
}
