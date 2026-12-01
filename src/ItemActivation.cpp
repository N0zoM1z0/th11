#include "ItemActivation.hpp"

// 0x424590: activate the falling state and bind the kind's animation.
int __stdcall ActivateSecondaryPlayerDrop(SecondaryDropRecord *item)
{
    item->state = 2;
    int script = item->kind + 0x60;
    AnimationFileView *file = g_SecondaryActorFiles->file;
    ResetAnimationVm(&item->animation);
    reinterpret_cast<unsigned char *>(&item->animation)[0x41d] = 0x10;
    reinterpret_cast<unsigned char *>(&item->animation)[0x41c] = 0x10;
    BindAnimationScript(file, script, &item->animation);
    return 0;
}
