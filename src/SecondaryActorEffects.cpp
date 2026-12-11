#include "SecondaryActorState.hpp"
#include "SecondaryPlayerController.hpp"
#include "SecondaryEffectPolar.hpp"
#include "Random.hpp"
#include "AngleMath.hpp"
#include <string.h>

extern RandomStateView g_TextRandomState;

namespace
{
// The input is a full unsigned 32-bit sample. VC9 retains the unsigned
// conversion in x87 through normalization; the centered/unit values are
// stored as floats before the following scaling operations.
__forceinline float EffectRandomAngle()
{
    float sample = static_cast<float>(RandomNext32(&g_TextRandomState));
    float centered = static_cast<float>(sample * 4.656612873077392578125e-10 - 1.0);
    return static_cast<float>(centered * 3.1415927410125732421875);
}
__forceinline float EffectRandomScale()
{
    float sample = static_cast<float>(RandomNext32(&g_TextRandomState));
    float unit = static_cast<float>(sample * 2.3283064365386962890625e-10);
    return static_cast<float>(0.5 + unit * 0.5);
}
}

// Complete native 004101D0..00410398: independent effect-emission owner.
// The actor's twelve physical counter slots occupy bytes +4..+0x33; the
// original walks indices 0..10, then zeroes all 48 bytes, not only eleven.
void __stdcall EmitSecondaryActorEffects(SecondaryActorEffectView *effect,
    const CameraVector *origin)
{
    float angle = EffectRandomAngle();
    int category = 0;
    int *counts = reinterpret_cast<int *>(effect) + 1;
    int *current = counts;
    for (; category < 11; ++category, ++current)
    {
        for (int count = 0; count < *current; ++count)
        {
            // The native ellipse output shares the XY words of the drop position.
            CameraVector position;
            SecondaryEffectPolarVector &ellipse = *reinterpret_cast<SecondaryEffectPolarVector *>(&position);
            ellipse.SetPolar(angle, effect->width, effect->height);
            float scale = EffectRandomScale();
            // Round each scaled component before adding the origin.
            position.x = static_cast<float>(scale * position.x);
            position.y = static_cast<float>(scale * position.y);
            position.x = static_cast<float>(origin->x + position.x);
            position.y = static_cast<float>(origin->y + position.y);
            position.z = static_cast<float>(origin->z + 0.0);
            SpawnSecondaryPlayerDrop(g_SecondaryControllerDrops, &position,
                category + 1, 0xffffffffu, -1.5707963705062866f, 2.200000047683716f);
            float variation = EffectRandomAngle();
            float adjusted = static_cast<float>(angle + 1.57079637050628662109375 +
                variation * 0.25);
            angle = NormalizeAngle(adjusted);
        }
    }
    memset(counts, 0, 0x30);
}
