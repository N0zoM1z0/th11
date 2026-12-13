#include "StageResource.hpp"
#include "SecondaryActorRuntime.hpp"

// The independently retained entries use the existing stage draw state.
// These two vector and animation-ID arrays describe only the observed storage.
void __stdcall SetStageAccentVectors(StageResourceView *self,
    const CameraVector *first, const CameraVector *second)
{
    self->accent = 1;
    CameraVector *vectors = reinterpret_cast<CameraVector *>(self->unknown2330);
    vectors[0] = *first;
    vectors[1] = *second;
}

void __stdcall StartStageDrawCounter(StageResourceView *self)
{
    self->drawCount = 1;
}

void __stdcall StopStageDrawCounter(StageResourceView *self)
{
    AnimationVmId *ids = reinterpret_cast<AnimationVmId *>(self->unknown302c);
    AnimationVmId first = ids[0];
    self->drawCount = 0;
    ReleaseSecondaryAnimation(first);
    ReleaseSecondaryAnimation(ids[1]);
}
