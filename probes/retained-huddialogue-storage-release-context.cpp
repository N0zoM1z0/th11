#include "SecondaryDebugHudDialogue.hpp"
#include <new>

SecondaryHudDialogueOwnedView *__stdcall ReleaseRetainedHudDialogueStorage(SecondaryHudDialogueOwnedView *self);

extern "C" void *__stdcall RetainedHudDialogueStorageReleaseProbe(SecondaryHudDialogueOwnedView *self)
{
    return ReleaseRetainedHudDialogueStorage(self);
}
