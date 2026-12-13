#include "TextSurface.hpp"
struct TextColorSum;
void __fastcall FillTextBackground4444(DWORD color);
const TextPixelFormat *__stdcall LookupTextPixelFormat(D3DFORMAT format);
void __stdcall AccumulateTextPixel32(TextColorSum *, const unsigned char *, unsigned int *);
void __stdcall AccumulateTextPixel16(TextColorSum *, const unsigned short *, unsigned int *);

extern "C" const TextPixelFormat *__stdcall TextPixelOperationsProbe(DWORD color,
    D3DFORMAT format, TextColorSum *sum, const unsigned char *pixel32,
    const unsigned short *pixel16, unsigned int *count)
{
    FillTextBackground4444(color);
    AccumulateTextPixel32(sum, pixel32, count);
    AccumulateTextPixel16(sum, pixel16, count);
    return LookupTextPixelFormat(format);
}
