#include "AnimationVm.hpp"

IDirect3DTexture9 *__stdcall ReadAnimationFileTexture(const AnimationFileView *file, int index);

extern "C" IDirect3DTexture9 *__stdcall AnimationFileTextureProbe(const AnimationFileView *file, int index)
{
    return ReadAnimationFileTexture(file, index);
}
