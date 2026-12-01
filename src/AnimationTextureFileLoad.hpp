#pragma once

#include "AnimationTexture.hpp"

int __stdcall LoadAnimationTextureFile(AnimationDocumentTextureView *texture,
    const char *filename, unsigned int format, D3DCOLOR colorKey);
