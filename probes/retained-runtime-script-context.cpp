#include "AsciiLifecycle.hpp"
#include "AnimationVm.hpp"
#include "SecondaryGameplay.hpp"
#include "ReplayInputRepeat.hpp"
#include "InputBackend.hpp"

extern unsigned int g_ReplayModeFlags;

void __stdcall SetRetainedAsciiDrawModeNine(AsciiManagerObject *ascii);
int __stdcall RetainedStageTimerRemainder(const StageTimerView *timer, int divisor);
void __stdcall ResetRetainedSecondaryStack(SecondaryStack *stack);
void __stdcall ResetRetainedSecondaryVmStack(SecondaryVm *vm);
unsigned int __stdcall ReadRetainedReplayCurrentMask(const ReplayInputRepeatView *input, unsigned int mask);
int __stdcall ReadRetainedVmMarker(const AnimationVmView *vm);
void __stdcall ClearRetainedSelectionExclusion(SecondaryDebugSelectionView *selection);
AnimationDocumentView *__stdcall ReadRetainedAnimationDocumentSlot(int index, AnimationDocumentSlotsView *slots);
extern "C" unsigned int __stdcall RetainedRuntimeScriptPublicProbe(unsigned int, int);

extern "C" unsigned int __stdcall RetainedRuntimeScriptProbe(AsciiManagerObject *ascii, const StageTimerView *timer, SecondaryStack *stack, SecondaryVm *vm, const ReplayInputRepeatView *input, const AnimationVmView *animation, SecondaryDebugSelectionView *selection, AnimationDocumentSlotsView *slots, int value, int operation)
{
    switch (operation)
    {
    case 5: SetRetainedAsciiDrawModeNine(ascii); break;
    case 6: return RetainedStageTimerRemainder(timer, value);
    case 7: ResetRetainedSecondaryStack(stack); break;
    case 8: ResetRetainedSecondaryVmStack(vm); break;
    case 9: return ReadRetainedReplayCurrentMask(input, value);
    case 10: return ReadRetainedVmMarker(animation);
    case 11: ClearRetainedSelectionExclusion(selection); break;
    case 12: return reinterpret_cast<unsigned int>(ReadRetainedAnimationDocumentSlot(value, slots));
    default: return RetainedRuntimeScriptPublicProbe(value, operation);
    }
    return 0;
}
