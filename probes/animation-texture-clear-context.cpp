#include "AnimationDocument.hpp"
void __stdcall ClearAnimationTexturePixels(AnimationDocumentTextureView *texture);
extern "C" void __stdcall AnimationTextureClearProbe(AnimationDocumentTextureView *texture)
{
    ClearAnimationTexturePixels(texture);
}
