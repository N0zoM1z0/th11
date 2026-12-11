#include "SecondaryActorSlotAccess.hpp"

void __stdcall SetSecondaryHostLifeSlot(SecondaryActorManagerView *self, int slot,
    int lifeThreshold, int frameLimit, const char *lifeScript, const char *frameScript)
{
    self->state.slots[slot].lifeThreshold = lifeThreshold;
    if (lifeThreshold >= 0)
    {
        self->state.slots[slot].frameLimit = frameLimit;
        self->state.slots[slot].lifeScript = lifeScript;
        self->state.slots[slot].frameScript = frameScript;
    }
}

void __stdcall SetSecondaryHostFrameScript(SecondaryActorManagerView *self, int slot,
    const char *script)
{
    self->state.slots[slot].frameScript = script;
}
