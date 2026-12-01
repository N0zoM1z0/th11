#include "AnimationTextureUpload.hpp"

extern "C" int __stdcall AnimationTextureUploadProbe(
    AnimationDocumentTextureView *texture, AnimationDocumentTextureView *other,
    const unsigned char *data, unsigned int size, unsigned int format,
    int offsetY, int embedded)
{
    int result = UpdateAnimationTextureData(texture, data, size, format, embedded);
    result += UpdateAnimationTextureData(other, data, size, format, embedded);
    result += UpdateAnimationTextureRegion(texture, data, size, format, offsetY, embedded);
    result += UpdateAnimationTextureRegion(other, data, size, format, offsetY, embedded);
    return result;
}
