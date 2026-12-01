#include "SecondaryDialogue.hpp"
extern "C" int __stdcall SecondaryDialogueClearValueProbe(SecondaryHostSelectionState *self)
{
    return SecondaryDialogueClearValue(self);
}
