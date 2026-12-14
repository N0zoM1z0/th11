#include "MenuController.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryPlayerMovement.hpp"
#include "AnimationDocument.hpp"

// Retained entry boundaries for real animation operations.

void __stdcall MarkRetainedAnimationSlot(int slot)
{
    RenderBatchView *renderer = g_RenderBatch;
    MarkMenuFileAnimations(renderer, reinterpret_cast<AnimationFileView *>(reinterpret_cast<AnimationDocumentSlotsView *>(renderer)->files[slot]));
}

CameraVector *__stdcall FindRetainedAnimationPosition(RenderBatchView *renderer, AnimationVmId id)
{
    AnimationVmView *vm = FindAnimationVmById(renderer, id);
    if (vm) return &reinterpret_cast<SecondaryActorAnimationView *>(vm)->position;
    return 0;
}

void __stdcall SignalRetainedAnimationIdEvent(const AnimationVmId *id, short event)
{
    SignalSecondaryAnimationEvent(*id, event);
}

void __stdcall ExecuteRetainedAnimationIdEvent(const AnimationVmId *id, short event)
{
    SignalAndExecuteConfigurationAnimation(*id, event);
}

void __stdcall ReleaseRetainedAnimationId(AnimationVmId *id)
{
    ReleaseSecondaryAnimation(*id);
    id->value = 0;
}

void __stdcall PositionRetainedAnimationIdRaw(const AnimationVmId *id, const CameraVector *position)
{
    PositionSecondaryAnimationRaw(*id, position);
}

void __stdcall PositionRetainedAnimationId(const AnimationVmId *id, const CameraVector *position)
{
    PositionSecondaryAnimation(*id, position);
}

int __fastcall RetainedWordIsPositive(const int *word)
{
    return *word > 0;
}
