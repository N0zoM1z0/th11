#include "SecondaryActorRuntime.hpp"
#include "SecondaryDamage.hpp"
#include "SecondaryDebugSessionLifecycle.hpp"
#include "AsciiLifecycle.hpp"
#include <string.h>

// Independent retained entries over reviewed physical fields.

void __stdcall ClearRetainedVmFlag0(AnimationVmView *vm)
{
    vm->flags.value &= ~1u;
}

int __fastcall RetainedVmHasInstruction(const AnimationVmView *vm)
{
    return vm->instruction != 0;
}

CameraVector *__stdcall GetRetainedPlayerPosition(SecondaryActorReferencesView *player)
{
    return &player->position;
}

unsigned int __stdcall ReadRetainedSpellFlag0(const SecondaryActorSpellView *spell)
{
    return spell->flags & 1u;
}

AnimationFileView *__cdecl ReadRetainedPlayerAnimationFile()
{
    return reinterpret_cast<SecondaryDamageReferencesView *>(g_SecondaryActorReferences)->file;
}

void __stdcall SetRetainedVmEvent(unsigned short value, AnimationVmView *vm)
{
    vm->event = value;
}

void __fastcall SetRetainedAsciiColor(unsigned int color)
{
    g_AsciiManager->color = color;
}

void __stdcall InitializeRetainedDebugSelection(SecondaryDebugSelectionStorage *selection)
{
    selection->state08c = 0;
    selection->current = 0;
    selection->excludedCount = 0;
    selection->wrapEnabled = 1;
    selection->count = 999;
}

void __stdcall ClearRetainedEightWords(unsigned int *words)
{
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0;
    words[4] = 0;
    words[5] = 0;
    words[6] = 0;
    words[7] = 0;
}

void __stdcall SetRetainedVmTranslationY(AnimationVmView *vm, float value)
{
    vm->translation.y = value;
}

void __stdcall SetRetainedVmTranslationX(AnimationVmView *vm, float value)
{
    vm->translation.x = value;
}

SecondaryActorRecord *__fastcall ConstructRetainedActorRecord(SecondaryActorRecord *self)
{
    memset(self, 0, sizeof(*self));
    self->parameters.value208 = -1;
    return self;
}
