#include "SecondaryDialogueInitialization.hpp"
#include <new>

extern "C" SecondaryDialogueInstance *__stdcall SecondaryDialogueInitializationProbe(
    void *storage, SecondaryDialogueInstruction *script)
{
    return new (storage) SecondaryDialogueInstance(script);
}
