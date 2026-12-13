#include "StageResource.hpp"

// Retained reset of the three time fields, without changing scale or flags.
void __stdcall ResetStageTimerFieldsCopy(StageTimerView *self)
{
    self->ResetFields();
}

// Independent stage-resource load adapter: preserve the native nonzero
// result normalization instead of changing the underlying loader contract.
int __stdcall LoadStageResourceStatus(StageResourceView *self, const char *filename)
{
    return LoadStageResource(self, filename) != 0 ? -1 : 0;
}
