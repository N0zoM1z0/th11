#include "SecondaryDebugHudDialogue.hpp"
#include <new>

SecondaryHudDialogueOwnedView *__stdcall ReleaseRetainedHudDialogueStorage(SecondaryHudDialogueOwnedView *self)
{
    DestroySecondaryHudDialogue(self);
    ::operator delete(self);
    return self;
}
