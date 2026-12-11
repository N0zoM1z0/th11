#include "SecondaryActorInstructionControl.hpp"

void __stdcall SetSecondaryHostSlot(SecondaryActorManagerView *self, int slot,
    const char *script, int frameLimit)
{
    self->state.slots[slot].frameLimit = frameLimit;
    self->state.slots[slot].lifeScript = script;
    self->state.slots[slot].frameScript = script;
}
