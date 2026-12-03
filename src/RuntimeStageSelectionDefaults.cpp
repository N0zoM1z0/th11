#include "MenuController.hpp"
#include "SecondaryGameplay.hpp"

extern unsigned g_StageVariant;
extern unsigned char g_RuntimeStageSelections[];

// 0x42B660: restore the stage selection associated with the previous variant.
void __cdecl RestoreRuntimeStageSelection()
{
    unsigned variant = g_MenuPreviousVariant;
    g_StageVariant = variant;
    g_SecondaryGameplaySelectionEC8 = reinterpret_cast<SecondaryGameplaySelectionView *>(
        g_RuntimeStageSelections + variant * 0x40);
}
