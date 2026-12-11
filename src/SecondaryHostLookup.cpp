#include "SecondaryHostLookup.hpp"
#include "SecondaryHud.hpp"
#include "SecondaryDialogue.hpp"
#include "Laser.hpp"

// The 0x410720 native owner reads the current dialogue's frame delay through
// the HUD, without testing either pointer for null.
int __cdecl ReadSecondaryHostDialogueDelay()
{
    SecondaryHudView *hud = reinterpret_cast<SecondaryHudView *>(g_SecondaryActorHud);
    return hud->dialogue->delay;
}

// Native 0x4108D0: the factory and lookup share the same laser manager.
LaserDataInf *__fastcall FindSecondaryClearObjectByIdentity(int identity)
{
    LaserDataInf *node = g_LaserManager->head.next;
    if (identity != 0)
        for (; node; node = node->next)
            if (node->id == identity) return node;
    return 0;
}
