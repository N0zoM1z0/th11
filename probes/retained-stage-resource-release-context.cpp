#include "StageResource.hpp"
StageResourceView *__stdcall DeleteRetainedStageResource(StageResourceView *);
void __stdcall DeleteRetainedStageResourceIfPresent(StageResourceView *);
void __stdcall DestroyRetainedEmbeddedVm(StageEmbeddedVm *);
extern "C" int __stdcall RetainedStageResourceReleaseProbe(StageResourceView *stage,
    StageEmbeddedVm *vm, int operation)
{
    switch (operation)
    {
    case 0: return DeleteRetainedStageResource(stage) != 0;
    case 1: DeleteRetainedStageResourceIfPresent(stage); break;
    case 2: DestroyRetainedEmbeddedVm(vm); break;
    }
    return 0;
}
