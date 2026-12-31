#include "SecondaryDialogue.hpp"
#include "StageTween.hpp"

int __stdcall StepSecondaryDialogue(SecondaryDialogueView *self)
{
    if (RunSecondaryDialogue(self)) return 1;
    AdvanceStageTimer(&self->elapsed);
    return 0;
}
