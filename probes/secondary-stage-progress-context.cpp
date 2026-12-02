#include "SecondaryStageProgress.hpp"

extern "C" void __stdcall SecondaryStageProgressProbe(SecondaryStageProgressView *state, int next)
{
    state->SetProgress(next);
}
