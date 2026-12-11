#include "SecondaryActorInstructionControl.hpp"

void __stdcall SetSecondaryHostSlot(SecondaryActorManagerView *self, int slot,
    const char *script, int frameLimit)
{
    SecondaryActorSlot &entry = self->state.slots[slot];
    entry.frameLimit = frameLimit;
    entry.lifeScript = script;
    entry.frameScript = script;
}
