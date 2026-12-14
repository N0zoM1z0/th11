#include "AsciiLifecycle.hpp"
#include "AnimationVm.hpp"
#include "SecondaryGameplay.hpp"
#include "ReplayInputRepeat.hpp"
#include "InputBackend.hpp"

extern unsigned int g_ReplayModeFlags;

// Independent retained operations on reviewed runtime and script layouts.

void __stdcall SetRetainedAsciiDrawModeNine(AsciiManagerObject *ascii)
{
    ascii->drawMode = 9;
}

int __stdcall RetainedStageTimerRemainder(const StageTimerView *timer, int divisor)
{
    return timer->current % divisor;
}

void __fastcall SetRetainedPrimaryStageTint(unsigned int tint)
{
    g_StagePrimary->tint = tint;
}

unsigned int __stdcall ReadRetainedLiveInputMask(unsigned int mask)
{
    return g_InputState.current & mask;
}

void __stdcall ResetRetainedSecondaryStack(SecondaryStack *stack)
{
    stack->top = 0;
    stack->frame = 0;
}

void __stdcall ResetRetainedSecondaryVmStack(SecondaryVm *vm)
{
    vm->stack.top = 0;
    vm->stack.frame = 0;
}

unsigned int __cdecl ReadRetainedMasterFlag0()
{
    return SecondaryHostInstructions::MasterFlags() & 1u;
}

unsigned int __stdcall ReadRetainedReplayPressedMask(unsigned int mask)
{
    return reinterpret_cast<const ReplayInputRepeatView *>(&g_InputState)->pressed & mask;
}

unsigned int __stdcall ReadRetainedReplayCurrentMask(const ReplayInputRepeatView *input, unsigned int mask)
{
    return input->current & mask;
}

int __cdecl RetainedReplayModeIsClear()
{
    return g_ReplayModeFlags == 0;
}

int __stdcall ReadRetainedVmMarker(const AnimationVmView *vm)
{
    return vm->marker;
}

void __stdcall ClearRetainedSelectionExclusion(SecondaryDebugSelectionView *selection)
{
    selection->excludedCount = 0;
}

AnimationDocumentView *__stdcall ReadRetainedAnimationDocumentSlot(int index, AnimationDocumentSlotsView *slots)
{
    return slots->files[index];
}
