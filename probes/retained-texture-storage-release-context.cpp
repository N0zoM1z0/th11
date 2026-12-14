#include "AnimationDocument.hpp"
void __stdcall ReleaseRetainedTextureStorage(AnimationDocumentTextureView *);
extern "C" void __stdcall RetainedTextureStorageReleaseProbe(AnimationDocumentTextureView *self)
{
    ReleaseRetainedTextureStorage(self);
}
