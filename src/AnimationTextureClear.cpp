#include "AnimationDocument.hpp"
#include <string.h>

// Clear the level-zero surface using its actual pitch and height.
void __stdcall ClearAnimationTexturePixels(AnimationDocumentTextureView *texture)
{
    IDirect3DSurface9 *surface;
    D3DLOCKED_RECT locked;
    D3DSURFACE_DESC description;
    texture->texture->GetSurfaceLevel(0, &surface);
    surface->GetDesc(&description);
    surface->LockRect(&locked, 0, 0);
    memset(locked.pBits, 0, locked.Pitch * description.Height);
    surface->UnlockRect();
    if (surface)
        surface->Release();
}
