#include "AnimationDocument.hpp"
#include <stdlib.h>

void __stdcall ReleaseRetainedTextureStorage(AnimationDocumentTextureView *self)
{
    if (self->texture)
    {
        self->texture->Release();
        self->texture = 0;
    }
    if (self->source)
    {
        free(self->source);
        self->source = 0;
    }
}
