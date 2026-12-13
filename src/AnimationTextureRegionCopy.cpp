#include "AnimationDocument.hpp"
#include "AnimationTexture.hpp"
#include "RenderBatch.hpp"

// Copy between level-zero surfaces of two existing animation textures.
void __stdcall CopyAnimationTextureRegion(RenderBatchView *renderer,
    int destinationDocument, int destinationTexture,
    int sourceDocument, int sourceTexture,
    const RECT *destinationRect, const RECT *sourceRect)
{
    AnimationDocumentSlotsView *slots =
        reinterpret_cast<AnimationDocumentSlotsView *>(renderer);
    if (!slots->files[destinationDocument]->textures[destinationTexture].texture)
        return;
    if (!slots->files[sourceDocument]->textures[sourceTexture].texture)
        return;

    FlushRenderBatch(renderer);
    IDirect3DSurface9 *destination;
    if (slots->files[destinationDocument]->textures[destinationTexture].texture->GetSurfaceLevel(0, &destination) != D3D_OK)
        return;

    IDirect3DSurface9 *source;
    if (slots->files[sourceDocument]->textures[sourceTexture].texture->GetSurfaceLevel(0, &source) != D3D_OK)
    {
        destination->Release();
        return;
    }

    if (D3DXLoadSurfaceFromSurface(destination, 0, destinationRect,
            source, 0, sourceRect, static_cast<DWORD>(-1), 0) != D3D_OK)
    {
        destination->Release();
        source->Release();
        return;
    }
    destination->Release();
    source->Release();
}
