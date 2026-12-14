#include "SecondaryActorRuntime.hpp"
#include "SecondaryDamage.hpp"
#include "SecondaryDebugSessionLifecycle.hpp"
#include "AsciiLifecycle.hpp"
#include <new>

void __stdcall ClearRetainedVmFlag0(AnimationVmView *vm);
CameraVector *__stdcall GetRetainedPlayerPosition(SecondaryActorReferencesView *player);
unsigned int __stdcall ReadRetainedSpellFlag0(const SecondaryActorSpellView *spell);
void __stdcall SetRetainedVmEvent(unsigned short value, AnimationVmView *vm);
void __stdcall InitializeRetainedDebugSelection(SecondaryDebugSelectionStorage *selection);
void __stdcall ClearRetainedEightWords(unsigned int *words);
void __stdcall SetRetainedVmTranslationY(AnimationVmView *vm, float value);
void __stdcall SetRetainedVmTranslationX(AnimationVmView *vm, float value);
extern "C" unsigned int __stdcall RetainedVmSelectionPublicProbe(const AnimationVmView *, SecondaryActorRecord *, unsigned int, int);

extern "C" unsigned int __stdcall RetainedVmSelectionProbe(AnimationVmView *vm, SecondaryActorReferencesView *player, const SecondaryActorSpellView *spell, SecondaryDebugSelectionStorage *selection, unsigned int *words, SecondaryActorRecord *record, unsigned short event, float coordinate, unsigned int color, int operation)
{
    switch (operation)
    {
    case 4: ClearRetainedVmFlag0(vm); break;
    case 5: return reinterpret_cast<unsigned int>(GetRetainedPlayerPosition(player));
    case 6: return ReadRetainedSpellFlag0(spell);
    case 7: SetRetainedVmEvent(event, vm); break;
    case 8: InitializeRetainedDebugSelection(selection); break;
    case 9: ClearRetainedEightWords(words); break;
    case 10: SetRetainedVmTranslationY(vm, coordinate); break;
    case 11: SetRetainedVmTranslationX(vm, coordinate); break;
    default: return RetainedVmSelectionPublicProbe(vm, record, color, operation);
    }
    return 0;
}
