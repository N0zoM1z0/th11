#include "TextSurface.hpp"

// 0x443780: fill the 16-bit text workspace with RGB444 and zero alpha.
void __fastcall FillTextBackground4444(DWORD color)
{
    int rgb = (color >> 20) & 15;
    rgb = (rgb << 4) | ((color >> 12) & 15);
    rgb = (rgb << 4) | ((color >> 4) & 15);
    unsigned char *pixels = static_cast<unsigned char *>(g_TextSurface.pixels);
    const long &bytes = reinterpret_cast<const long &>(g_TextSurface.imageBytes);
    int i = 0;
    if (i < bytes) do
    {
        *reinterpret_cast<unsigned short *>(pixels) = static_cast<unsigned short>(rgb);
        i += 2;
        pixels += 2;
    } while (i < bytes);
}

// 0x4437D0: the format table terminates with a -1 sentinel.
const TextPixelFormat *__stdcall LookupTextPixelFormat(D3DFORMAT format)
{
    unsigned int index = 0;
    while (g_TextPixelFormats[index].format != -1 && g_TextPixelFormats[index].format != format)
        ++index;
    return format == static_cast<D3DFORMAT>(-1) ? 0 : &g_TextPixelFormats[index];
}

struct TextColorSum { unsigned int red, green, blue; };

// 0x443810 / 0x443830: only alpha-bearing neighbors contribute color.
void __stdcall AccumulateTextPixel32(TextColorSum *sum, const unsigned char *pixel,
    unsigned int *count)
{
    if (pixel[3])
    {
        sum->red += pixel[2];
        sum->green += pixel[1];
        sum->blue += pixel[0];
        ++*count;
    }
}

void __stdcall AccumulateTextPixel16(TextColorSum *sum, const unsigned short *pixel,
    unsigned int *count)
{
    unsigned short value = *pixel;
    if (value & 0xf000)
    {
        sum->red += (value >> 8) & 15;
        sum->green += (value >> 4) & 15;
        sum->blue += value & 15;
        ++*count;
    }
}
