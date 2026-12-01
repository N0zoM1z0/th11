#include "SmollScoreStorage.hpp"
#include <new>

extern "C" unsigned int __stdcall SmollScoreStorageProbe(
    NumericPopupStorage *self, StageEmbeddedVm *externalVm)
{
    NumericPopupStorage *created = new (self) NumericPopupStorage;
    new (externalVm) StageEmbeddedVm;
    return created->flags;
}
