#include "AnimationTextureFileLoad.hpp"
#include "ResourceFile.hpp"
#include "MainRuntime.hpp"
#include <stdio.h>
#include <stdlib.h>

// 0x453A60..0x453B4C: retain the loaded source after successful texture creation.
int __stdcall LoadAnimationTextureFile(AnimationDocumentTextureView *texture,
    const char *filename, unsigned int format, D3DCOLOR colorKey)
{
    char path[MAX_PATH];
    unsigned int size;
    if (*reinterpret_cast<const unsigned int *>(g_MainRuntime.unknown00c + 0x1f4) & 1)
    {
        D3DFORMAT mapped = g_AnimationTextureFormats[format];
        if (mapped == D3DFMT_A8R8G8B8 || mapped == D3DFMT_UNKNOWN)
            format = 5;
        else if (mapped == D3DFMT_R8G8B8)
            format = 3;
    }
    sprintf(path, "%s", filename);
    unsigned char *data = LoadResourceFile(path, &size, 1);
    if (!data)
        return -1;
    texture->sourceSize = size;
    if (D3DXCreateTextureFromFileInMemoryEx(
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice),
        data, size, 0, 0, 0, 0, g_AnimationTextureFormats[format],
        D3DPOOL_MANAGED, 1, ~0u, colorKey, 0, 0, &texture->texture) != D3D_OK)
    {
        free(data);
        return -1;
    }
    texture->flags &= ~1u;
    FixAnimationTextureTransparentPixels(texture);
    texture->bytesPerPixel = g_AnimationTextureBytesPerPixel[format];
    texture->source = data;
    return 0;
}
