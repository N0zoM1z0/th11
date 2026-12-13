#include "StageResource.hpp"
void __stdcall SetStageAccentVectors(StageResourceView *, const CameraVector *, const CameraVector *);
void __stdcall StartStageDrawCounter(StageResourceView *);
void __stdcall StopStageDrawCounter(StageResourceView *);

extern "C" void __stdcall StageDrawControlsProbe(StageResourceView *self,
    const CameraVector *first, const CameraVector *second, int operation)
{
    switch (operation)
    {
    case 0: SetStageAccentVectors(self, first, second); break;
    case 1: StartStageDrawCounter(self); break;
    case 2: StopStageDrawCounter(self); break;
    }
}
