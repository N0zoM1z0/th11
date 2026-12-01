#pragma once

#include "AnimationTexture.hpp"

extern "C" HRESULT WINAPI D3DXLoadSurfaceFromFileInMemory(
    IDirect3DSurface9 *destination, const PALETTEENTRY *destinationPalette,
    const RECT *destinationRect, const void *sourceData, UINT sourceSize,
    const RECT *sourceRect, DWORD filter, D3DCOLOR colorKey, D3DXIMAGE_INFO *info);

int __stdcall UpdateAnimationTextureData(AnimationDocumentTextureView *texture,
    const unsigned char *data, unsigned int size, unsigned int format, int embedded);
int __stdcall UpdateAnimationTextureRegion(AnimationDocumentTextureView *texture,
    const unsigned char *data, unsigned int size, unsigned int format,
    int offsetY, int embedded);
