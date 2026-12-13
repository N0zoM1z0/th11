#include "TextSurface.hpp"

// The 32-bit format writes byte 2, as observed in the original.
bool __stdcall SetTextSurfaceAlpha(TextSurfaceView *surface, unsigned char alpha)
{
    int bytes = surface->pitch * surface->height;
    unsigned char *pixels = static_cast<unsigned char *>(surface->pixels);
    switch (surface->format)
    {
    case D3DFMT_A8R8G8B8:
        for (int i = 2; i < bytes; i += 4)
            pixels[i] = alpha;
        break;
    case D3DFMT_A1R5G5B5:
        alpha = alpha ? 0x80 : 0;
        for (int i = 1; i < bytes; i += 2)
            pixels[i] = (pixels[i] & 0x7f) | alpha;
        break;
    case D3DFMT_A4R4G4B4:
        alpha &= 0xf0;
        for (int i = 1; i < bytes; i += 2)
            pixels[i] = (pixels[i] & 0x0f) | alpha;
        break;
    default:
        return false;
    }
    return true;
}
