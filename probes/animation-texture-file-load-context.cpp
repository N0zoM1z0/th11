#include "AnimationTextureFileLoad.hpp"
#include "ResourceFile.hpp"
#include <stdlib.h>

extern "C" int __stdcall AnimationTextureFileLoadProbe(
    AnimationDocumentTextureView *texture, const char *filename,
    unsigned int format, D3DCOLOR colorKey, const char *otherFilename,
    unsigned int *otherSize, int mode)
{
    int result = LoadAnimationTextureFile(texture, filename, format, colorKey);
    unsigned char *data = LoadResourceFile(otherFilename, otherSize, mode);
    free(data);
    return result;
}
