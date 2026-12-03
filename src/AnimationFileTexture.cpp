#include "AnimationVm.hpp"

// 0x42B650: fetch the Direct3D texture from an animation file's texture entry.
IDirect3DTexture9 *__stdcall ReadAnimationFileTexture(const AnimationFileView *file, int index)
{
    return file->textures[index].texture;
}
