#include "AnimationTextureUpload.hpp"
#include "MainRuntime.hpp"

namespace
{
__forceinline const AnimationEmbeddedTextureView &EmbeddedTextureHeader(const unsigned char *data)
{
    const AnimationChunkHeaderView *chunk = reinterpret_cast<const AnimationChunkHeaderView *>(data);
    return *reinterpret_cast<const AnimationEmbeddedTextureView *>(data + chunk->textureOffset);
}

__forceinline unsigned int SelectUploadFormat(unsigned int format)
{
    if (*reinterpret_cast<const unsigned int *>(g_MainRuntime.unknown00c + 0x1f4) & 1)
    {
        D3DFORMAT mapped = g_AnimationTextureFormats[format];
        if (mapped == D3DFMT_A8R8G8B8 || mapped == D3DFMT_UNKNOWN)
            format = 5;
        else if (mapped == D3DFMT_R8G8B8)
            format = 3;
    }
    return format;
}
}

// 0x453B50..0x453C4B: replace level zero of an existing texture.
int __stdcall UpdateAnimationTextureData(AnimationDocumentTextureView *texture,
    const unsigned char *data, unsigned int size, unsigned int format, int embedded)
{
    format = SelectUploadFormat(format);
    texture->flags &= ~1u;
    texture->sourceSize = size;
    IDirect3DSurface9 *surface = 0;
    texture->texture->GetSurfaceLevel(0, &surface);
    if (!embedded)
    {
        D3DXLoadSurfaceFromFileInMemory(surface, 0, 0, data, size, 0, 1, 0, 0);
    }
    else
    {
        const AnimationChunkHeaderView *chunk =
            reinterpret_cast<const AnimationChunkHeaderView *>(data);
        RECT sourceRect = {0, 0,
            EmbeddedTextureHeader(data).width, EmbeddedTextureHeader(data).height};
        D3DXLoadSurfaceFromMemory(surface, 0, 0,
            data + chunk->textureOffset + sizeof(AnimationEmbeddedTextureView),
            g_AnimationTextureFormats[EmbeddedTextureHeader(data).format],
            EmbeddedTextureHeader(data).width * g_AnimationTextureBytesPerPixel[EmbeddedTextureHeader(data).format],
            0, &sourceRect, 1, 0);
    }
    surface->Release();
    FixAnimationTextureTransparentPixels(texture);
    texture->bytesPerPixel = g_AnimationTextureBytesPerPixel[format];
    return 0;
}

// 0x453C50..0x453D8E: upload with an existing texture's vertical offset.
int __stdcall UpdateAnimationTextureRegion(AnimationDocumentTextureView *texture,
    const unsigned char *data, unsigned int size, unsigned int format,
    int offsetY, int embedded)
{
    format = SelectUploadFormat(format);
    texture->flags &= ~1u;
    texture->sourceSize = size;
    IDirect3DSurface9 *surface = 0;
    texture->texture->GetSurfaceLevel(0, &surface);
    if (!embedded)
    {
        D3DSURFACE_DESC description;
        surface->GetDesc(&description);
        RECT destinationRect = {0, offsetY, description.Width, description.Height};
        D3DXLoadSurfaceFromFileInMemory(surface, 0, &destinationRect,
            data, size, 0, 1, 0, 0);
    }
    else
    {
        const AnimationChunkHeaderView *chunk =
            reinterpret_cast<const AnimationChunkHeaderView *>(data);
        const AnimationEmbeddedTextureView *header =
            reinterpret_cast<const AnimationEmbeddedTextureView *>(data + chunk->textureOffset);
        RECT sourceRect;
        sourceRect.left = sourceRect.top = 0;
        sourceRect.right = header->width;
        sourceRect.bottom = header->height;
        RECT destinationRect = {0, offsetY, header->width, header->height + offsetY};
        D3DXLoadSurfaceFromMemory(surface, 0, &destinationRect,
            reinterpret_cast<const unsigned char *>(header) + sizeof(*header),
            g_AnimationTextureFormats[header->format],
            header->width * g_AnimationTextureBytesPerPixel[header->format],
            0, &sourceRect, 1, 0);
    }
    surface->Release();
    FixAnimationTextureTransparentPixels(texture);
    texture->bytesPerPixel = g_AnimationTextureBytesPerPixel[format];
    return 0;
}
