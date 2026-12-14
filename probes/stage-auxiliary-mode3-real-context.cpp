#include "StageAuxiliary.hpp"
#include "Random.hpp"
#include "StageMesh.hpp"
extern "C" int __stdcall StageAuxiliaryMode3RealProbe(StageAuxiliaryView *self, RandomStateView *random)
{
    RandomNext32(random);
    return UpdateStageAuxiliary(self);
}
