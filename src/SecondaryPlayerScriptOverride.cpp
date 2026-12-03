#include "SecondaryPlayerMovement.hpp"

extern SecondaryPlayerControllerView *g_SecondaryPlayerControllerInstance;

namespace
{
__forceinline void BindPlayerScript(SecondaryPlayerControllerView *player, int script)
{
    SecondaryDamageReferencesView *view = reinterpret_cast<SecondaryDamageReferencesView *>(player);
    BindAnimationScript(view->file, script, &player->animation);
}
}

void __cdecl EnableSecondaryPlayerScriptOverride()
{
    SecondaryPlayerControllerView *player = g_SecondaryPlayerControllerInstance;
    BindPlayerScript(player, 0x1a);
    player->flags |= 2;
    SecondaryPlayerMovementView *movement = reinterpret_cast<SecondaryPlayerMovementView *>(player);
    movement->previousX = 0;
    movement->previousY = 0;
}

void __cdecl DisableSecondaryPlayerScriptOverride()
{
    SecondaryPlayerControllerView *player = g_SecondaryPlayerControllerInstance;
    BindPlayerScript(player, 0);
    player->flags &= ~2u;
    SecondaryPlayerMovementView *movement = reinterpret_cast<SecondaryPlayerMovementView *>(player);
    movement->previousX = 0;
    movement->previousY = 0;
}
