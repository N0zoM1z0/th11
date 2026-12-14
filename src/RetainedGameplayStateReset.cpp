#include "SecondaryActorInstructionControl.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryPattern.hpp"
#include <string.h>

namespace
{
// The reset covers the complete observed 0x90-byte global block.
// SecondaryHostSelectionState is only the established prefix view.
struct GameplayStateResetView
{
    SecondaryHostSelectionState selection;
    unsigned char remainder[0x90 - sizeof(SecondaryHostSelectionState)];
};
typedef char GameplayResetSize[(sizeof(GameplayStateResetView) == 0x90) ? 1 : -1];
}

SecondaryHostSelectionState *__cdecl ResetRetainedGameplayState()
{
    GameplayStateResetView *state =
        reinterpret_cast<GameplayStateResetView *>(&g_SecondaryHostSelectionState);
    memset(state, 0, sizeof(*state));
    g_SecondaryActorDifficulty = 1;
    g_SecondaryPatternPowerUnit = 1;
    return &state->selection;
}
