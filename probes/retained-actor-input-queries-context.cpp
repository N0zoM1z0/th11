#include "SecondaryActorRuntime.hpp"
#include "SecondaryDebugHudLifetime.hpp"
#include "SecondaryGameplay.hpp"
#include "InputState.hpp"

unsigned int __stdcall ReadRetainedInputReleasedMask(const InputStateView *input);
unsigned int __stdcall ReadRetainedInputPressedMask(const InputStateView *input, unsigned int mask);
void __stdcall SaveRetainedSelection(SecondaryDebugSelectionView *selection);
void __stdcall EnableRetainedSelectionWrap(SecondaryDebugSelectionView *selection);
void __stdcall ClearRetainedThreeWords(unsigned int *words);
SecondaryCounterView *__stdcall GetRetainedActorCounter(SecondaryActorStateView *actor);
SecondaryActorManagerView *__stdcall GetRetainedTrackedActor(const SecondaryActorReferencesView *references);
void __stdcall SetRetainedHudResetWord(unsigned int value, SecondaryDebugHudOwned *hud);
unsigned int __stdcall ReadRetainedHudFlag4(const SecondaryDebugHudOwned *hud);
unsigned int __stdcall ReadRetainedHudFlag5(const SecondaryDebugHudOwned *hud);
extern "C" unsigned int __stdcall RetainedActorInputPublicProbe(const SecondaryActorEffectView *, int);

extern "C" unsigned int __stdcall RetainedActorInputQueriesProbe(const InputStateView *input, SecondaryDebugSelectionView *selection, unsigned int *words, SecondaryActorStateView *actor, const SecondaryActorReferencesView *references, SecondaryDebugHudOwned *hud, const SecondaryActorEffectView *effect, unsigned int value, int operation)
{
    switch (operation)
    {
    case 4: return ReadRetainedInputReleasedMask(input);
    case 5: return ReadRetainedInputPressedMask(input, value);
    case 6: SaveRetainedSelection(selection); break;
    case 7: EnableRetainedSelectionWrap(selection); break;
    case 8: ClearRetainedThreeWords(words); break;
    case 9: return reinterpret_cast<unsigned int>(GetRetainedActorCounter(actor));
    case 10: return reinterpret_cast<unsigned int>(GetRetainedTrackedActor(references));
    case 11: SetRetainedHudResetWord(value, hud); break;
    case 12: return ReadRetainedHudFlag4(hud);
    case 13: return ReadRetainedHudFlag5(hud);
    default: return RetainedActorInputPublicProbe(effect, operation);
    }
    return 0;
}
