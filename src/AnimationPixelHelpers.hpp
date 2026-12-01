#pragma once

#include "AnimationTexture.hpp"

struct AnimationPixelSums
{
    unsigned int red, green, blue;
};
struct AnimationArgbPixel
{
    unsigned char blue, green, red, alpha;
};
union AnimationPixel16
{
    unsigned short value;
    struct
    {
        unsigned short blue : 5;
        unsigned short green : 5;
        unsigned short red : 5;
        unsigned short alpha : 1;
    } a1;
    struct
    {
        unsigned short blue : 4;
        unsigned short green : 4;
        unsigned short red : 4;
        unsigned short alpha : 4;
    } a4;
};
unsigned int __stdcall ResolveAnimationTextureFormat(unsigned int index);

// Inline neighbor accumulators. Native keeps only dead out-of-line copies at
// 453440/453460/453490 after the transparent-pixel fixer inlined every call.
inline void __stdcall AccumulateAnimationArgbPixel(AnimationPixelSums *sums,
    const AnimationArgbPixel *pixel, unsigned int *count)
{
    if (pixel->alpha)
    {
        sums->red += pixel->red;
        sums->green += pixel->green;
        sums->blue += pixel->blue;
        ++*count;
    }
}

inline void __stdcall AccumulateAnimationA1Pixel(AnimationPixelSums *sums,
    const AnimationPixel16 *pixel, unsigned int *count)
{
    if (pixel->a1.alpha)
    {
        sums->red += pixel->a1.red;
        sums->green += pixel->a1.green;
        sums->blue += pixel->a1.blue;
        ++*count;
    }
}

inline void __stdcall AccumulateAnimationA4Pixel(AnimationPixelSums *sums,
    const AnimationPixel16 *pixel, unsigned int *count)
{
    if (pixel->a4.alpha)
    {
        sums->red += pixel->a4.red;
        sums->green += pixel->a4.green;
        sums->blue += pixel->a4.blue;
        ++*count;
    }
}
