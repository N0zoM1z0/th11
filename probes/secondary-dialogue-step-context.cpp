#include "SecondaryDialogue.hpp"

int __stdcall StepSecondaryDialogue(SecondaryDialogueView *self);

extern "C" int __stdcall SecondaryDialogueStepProbe(SecondaryDialogueView *self)
{
    return StepSecondaryDialogue(self);
}
