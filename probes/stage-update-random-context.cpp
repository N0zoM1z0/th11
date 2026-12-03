#include "AnimationExecution.hpp"

// Keep the real dynamic-state caller live alongside the stage's text RNG.
extern "C" __declspec(dllexport) float __stdcall StageRandomConsumer(RandomStateView *rng)
{
    return AnimationRandomUnit(rng);
}
