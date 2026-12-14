#include "StageTweenTypes.hpp"
#include "SecondaryActorState.hpp"
#include "SecondaryPlayerController.hpp"

int __stdcall ReadRetainedStageVectorDuration(const StageVectorTween *tween);
void __stdcall SetRetainedFogTweenMode(StageFogTween *tween, int mode);
void __stdcall CopyRetainedStageFog(StageFogView *output, const StageFogView *source);
void __stdcall SetRetainedFogTweenTarget(const StageFogView *source, StageFogTween *tween);
void __stdcall StopRetainedFogTween(StageFogTween *tween);
void __stdcall SetRetainedStageVectorMode(StageVectorTween *tween, int mode);
void __stdcall SetRetainedStageVectorDuration(int duration, StageVectorTween *tween);
int __stdcall ReadRetainedStageVectorMode(const StageVectorTween *tween);
void __stdcall SubtractRetainedScriptTime(SecondaryManager *manager, float value);
extern "C" int __stdcall RetainedTweenScriptPublicProbe(int);

extern "C" int __stdcall RetainedTweenScriptProbe(StageVectorTween *vector, StageFogTween *fog, StageFogView *output, const StageFogView *input, SecondaryManager *manager, int value, float amount, int operation)
{
    switch (operation)
    {
    case 1: return ReadRetainedStageVectorDuration(vector);
    case 2: SetRetainedFogTweenMode(fog, value); break;
    case 3: CopyRetainedStageFog(output, input); break;
    case 4: SetRetainedFogTweenTarget(input, fog); break;
    case 5: StopRetainedFogTween(fog); break;
    case 6: SetRetainedStageVectorMode(vector, value); break;
    case 7: SetRetainedStageVectorDuration(value, vector); break;
    case 8: return ReadRetainedStageVectorMode(vector);
    case 9: SubtractRetainedScriptTime(manager, amount); break;
    default: return RetainedTweenScriptPublicProbe(operation);
    }
    return 0;
}
