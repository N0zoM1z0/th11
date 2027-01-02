#include "SecondaryDialogueLifetime.hpp"
#include "SecondaryDebugHudDialogue.hpp"
#include "SecondaryHud.hpp"
#include <new>

extern int g_StageSpellProgress;
extern int g_SecondaryDialogueProgressCounter;

namespace
{
inline SecondaryDialogueInstruction *DialogueScript(SecondaryHudView *hud, int index)
{
    unsigned char *data = reinterpret_cast<unsigned char *>(hud->unknown443c);
    unsigned int offset = reinterpret_cast<const unsigned int *>(data)[index * 2 + 1];
    return reinterpret_cast<SecondaryDialogueInstruction *>(offset + data);
}
}

void __stdcall StartSecondaryDialogue(int index)
{
    SecondaryHudView *hud = reinterpret_cast<SecondaryHudView *>(g_SecondaryActorHud);
    SecondaryHudDialogueOwnedView *previous =
        reinterpret_cast<SecondaryHudDialogueOwnedView *>(hud->dialogue);
    if (previous)
    {
        DestroySecondaryHudDialogue(previous);
        ::operator delete(previous);
        hud->dialogue = 0;
    }

    hud->dialogue = new SecondaryDialogueInstance(DialogueScript(hud, index));
    hud->dialogue->mode = index;
    int progress = static_cast<int>(static_cast<unsigned int>(index) + 1);
    if (g_StageSpellProgress != progress) g_SecondaryDialogueProgressCounter = 0;
    g_StageSpellProgress = progress;
}
