#include "SecondaryActorInstructionControl.hpp"

SecondaryHostSelectionState *__cdecl ResetRetainedGameplayState();

extern "C" SecondaryHostSelectionState *__stdcall RetainedGameplayStateResetProbe()
{
    return ResetRetainedGameplayState();
}
