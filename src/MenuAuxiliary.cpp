#include "MenuPrimary.hpp"
#include "Front.hpp"
#include "SecondaryDialogue.hpp"
#include "SecondaryPlayerMovement.hpp"
#include "StageMesh.hpp"
#include <new>

// The indexed menu animation helpers share the VM IDs at 0x2C4.
void __stdcall ExecuteMenuAnimationEvent2(int script, MenuControllerView *menu)
{
    SignalAndExecuteConfigurationAnimation(MenuAnimationId(menu, script), 2);
}

void __stdcall SignalMenuAnimationEvent(int script, MenuControllerView *menu, short event)
{
    SignalSecondaryAnimationEvent(MenuAnimationId(menu, script), event);
}

AnimationVmId __stdcall FindMenuAnimationChild(int script, MenuControllerView *menu, int childScript)
{
    return FindSecondaryDialogueChild(&MenuAnimationId(menu, script).value, childScript);
}

int __stdcall HasMenuAnimation(int script, MenuControllerView *menu)
{
    return FindAnimationVmById(g_RenderBatch, MenuAnimationId(menu, script)) != 0;
}

void __cdecl ReleaseMenuPreviewAnimationDocument()
{
    AnimationDocumentSlotsView *slots = reinterpret_cast<AnimationDocumentSlotsView *>(g_RenderBatch);
    AnimationDocumentView **slot = &slots->files[1];
    AnimationDocumentView *document = *slot;
    if (document)
    {
        DestroyAnimationDocument(document);
        ::operator delete(*slot);
        *slot = 0;
    }
}

int __cdecl ReadMenuFrontFrame()
{
    return g_Front->frame;
}

int __stdcall ReadMenuPlayerUnlockFlag(const signed char *statistics, int character)
{
    return statistics[0x2ddf0 + character] & 0x10;
}

int __stdcall ReadMenuCharacterClearCount(int character, int difficulty)
{
    const int *counts = reinterpret_cast<const int *>(g_SecondaryGameplayStatistics);
    return counts[character * (0x68d4 / 4) + difficulty + (0x598 / 4)];
}
