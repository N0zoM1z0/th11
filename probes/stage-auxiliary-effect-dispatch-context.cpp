#include "StageAuxiliary.hpp"

int __stdcall DispatchStageAuxiliaryEffect(StageAuxiliaryView *self);

extern "C" int __stdcall StageAuxiliaryEffectDispatchProbe(StageAuxiliaryView *self)
{
    return DispatchStageAuxiliaryEffect(self);
}
