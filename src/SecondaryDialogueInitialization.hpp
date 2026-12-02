#pragma once
#include "SecondaryDialogue.hpp"

struct SecondaryDialogueInstance : SecondaryDialogueView
{
    explicit SecondaryDialogueInstance(SecondaryDialogueInstruction *script);
};

typedef char SecondaryDialogueInstanceSize[(sizeof(SecondaryDialogueInstance) == 0xac) ? 1 : -1];
