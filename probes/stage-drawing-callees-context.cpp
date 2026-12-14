#include "StageDrawing.hpp"
#include "SecondaryHud.hpp"
#include "SecondaryActorState.hpp"

// Independent arguments retain the nonconstant game call contracts in the
// stage drawing graph. The linked diagnostic image is never executed.
extern "C" __declspec(dllexport) void __stdcall StageDrawingCalleesProbe(
    MainRuntimeView *runtime, int camera, StageTimerView *timer, int frame,
    float amount, int mode, int duration, int color0, int color1, int priority)
{
    SelectRuntimeCamera(runtime, camera);
    SetStageTimer(timer, frame);
    OffsetSecondaryTimer(timer, amount);
    CreateSecondaryHudScreenEffect(mode, duration, color0, color1, priority);
}
