#include "MenuController.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryPlayerMovement.hpp"
#include "AnimationDocument.hpp"

void __stdcall MarkRetainedAnimationSlot(int slot);
CameraVector *__stdcall FindRetainedAnimationPosition(RenderBatchView *renderer, AnimationVmId id);
void __stdcall SignalRetainedAnimationIdEvent(const AnimationVmId *id, short event);
void __stdcall ExecuteRetainedAnimationIdEvent(const AnimationVmId *id, short event);
void __stdcall ReleaseRetainedAnimationId(AnimationVmId *id);
void __stdcall PositionRetainedAnimationIdRaw(const AnimationVmId *id, const CameraVector *position);
void __stdcall PositionRetainedAnimationId(const AnimationVmId *id, const CameraVector *position);
extern "C" int __stdcall RetainedAnimationIdPublicProbe(const int *word);
extern "C" unsigned int __stdcall RetainedAnimationIdProbe(RenderBatchView *renderer, AnimationVmId *id, short event, const CameraVector *position, int index, int operation)
{
    switch (operation)
    {
    case 0: MarkRetainedAnimationSlot(index); break;
    case 1: return reinterpret_cast<unsigned int>(FindRetainedAnimationPosition(renderer, *id));
    case 2: SignalRetainedAnimationIdEvent(id, event); break;
    case 3: ExecuteRetainedAnimationIdEvent(id, event); break;
    case 4: ReleaseRetainedAnimationId(id); break;
    case 5: PositionRetainedAnimationIdRaw(id, position); break;
    case 6: PositionRetainedAnimationId(id, position); break;
    default: return RetainedAnimationIdPublicProbe(&index);
    }
    return 0;
}
