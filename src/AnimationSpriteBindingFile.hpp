#pragma once
#include "AnimationSpriteBinding.hpp"

// The binding path observes the ready flag as an ordinary int.
struct SpriteBindingFileView
{
    unsigned char unknown000[0x108];
    AnimationChunkHeaderView *data;
    int counts[3];
    AnimationSpriteView *sprites;
    unsigned char unknown11c[8];
    int busy;

    int __fastcall BindAnimationSprite(AnimationVmView *vm, int sprite);
};
