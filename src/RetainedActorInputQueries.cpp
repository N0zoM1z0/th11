#include "SecondaryActorRuntime.hpp"
#include "SecondaryDebugHudLifetime.hpp"
#include "SecondaryGameplay.hpp"
#include "InputState.hpp"

// Retained entries over independently established physical state layouts.

int __cdecl ReadRetainedActorCount()
{
    return g_SecondaryMaster->count;
}

int __cdecl ReadRetainedSubroutineCount()
{
    return g_SecondaryMaster->program->subroutineCount;
}

SecondaryProgramView *__cdecl ReadRetainedActorProgram()
{
    return g_SecondaryMaster->program;
}

int __fastcall RetainedActorEffectIsActive(const SecondaryActorEffectView *effect)
{
    return effect->id > 0;
}

unsigned int __stdcall ReadRetainedInputReleasedMask(const InputStateView *input)
{
    return input->released & 0x80001;
}

unsigned int __stdcall ReadRetainedInputPressedMask(const InputStateView *input, unsigned int mask)
{
    return input->pressed & mask;
}

void __stdcall SaveRetainedSelection(SecondaryDebugSelectionView *selection)
{
    selection->previous = selection->current;
}

void __stdcall EnableRetainedSelectionWrap(SecondaryDebugSelectionView *selection)
{
    selection->wrapEnabled = 1;
}

void __stdcall ClearRetainedThreeWords(unsigned int *words)
{
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
}

SecondaryCounterView *__stdcall GetRetainedActorCounter(SecondaryActorStateView *actor)
{
    return &actor->counter;
}

SecondaryActorManagerView *__stdcall GetRetainedTrackedActor(const SecondaryActorReferencesView *references)
{
    return references->tracked;
}

void __stdcall SetRetainedHudResetWord(unsigned int value, SecondaryDebugHudOwned *hud)
{
    hud->reset43fc = value;
}

unsigned int __stdcall ReadRetainedHudFlag4(const SecondaryDebugHudOwned *hud)
{
    return (hud->hudStateFlags >> 4) & 1;
}

unsigned int __stdcall ReadRetainedHudFlag5(const SecondaryDebugHudOwned *hud)
{
    return (hud->hudStateFlags >> 5) & 1;
}
