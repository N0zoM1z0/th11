#include "StageAuxiliary.hpp"
#include <new>

StageAuxiliaryView *__stdcall ReleaseRetainedStageAuxiliary(StageAuxiliaryView *self);

extern "C" void *__stdcall RetainedStageAuxStorageReleaseProbe(StageAuxiliaryView *value0, int operation)
{
    switch (operation)
    {
    case 0: return ReleaseRetainedStageAuxiliary(value0);
    }
    return 0;
}
