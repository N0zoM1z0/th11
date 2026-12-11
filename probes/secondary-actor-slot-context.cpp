#include "SecondaryActorInstructionControl.hpp"
#include "SecondaryActorSlotAccess.hpp"

// Independent variable inputs preserve all three retained slot bodies.
// This diagnostic caller is not an original game call site.
extern "C" void __stdcall SecondaryActorSlotProbe(SecondaryActorManagerView *self,
    int slot, int life, int limit, const char *script, const char *frameScript)
{
    SetSecondaryHostSlot(self, slot, script, limit);
    SetSecondaryHostLifeSlot(self, slot, life, limit, script, frameScript);
    SetSecondaryHostFrameScript(self, slot, frameScript);
}
