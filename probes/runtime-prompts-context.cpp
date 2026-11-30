#include "RuntimePrompts.hpp"
#include "AnimationVmFactory.hpp"

void __stdcall SignalSecondaryAnimationEvent(AnimationVmId id, short event);
void __stdcall PositionSecondaryAnimationRaw(AnimationVmId id, const CameraVector *position);

extern "C" void __stdcall RuntimePromptsProbe(MainRuntimeView *first, MainRuntimeView *second,
    const CameraVector *position, AnimationFileView *file, AnimationVmId id, short event,
    int script, int layer)
{
    CreateAnimationVmId(file, script, layer);
    PositionSecondaryAnimationRaw(id, position);
    SignalSecondaryAnimationEvent(id, event);
    BeginRuntimePrompt(first, position);
    BeginRuntimePromptAlternate(second, position);
    DismissRuntimePrompt(first);
    CompleteRuntimePrompt(second);
}
