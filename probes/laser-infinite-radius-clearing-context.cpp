#include "LaserInfiniteRadiusClearing.hpp"

// Slot 7 is reached through the vtable. Keep its ordinary member ABI in
// the linked probe instead of specializing it to a private LTCG caller.
extern "C" int __stdcall LaserInfiniteRadiusClearingProbe(LaserInfiniteRadiusClearView *self,
    const CameraVector *center, float radius, int effects, int respectProtection)
{
    return self->ClearRadius(center, radius, effects, respectProtection);
}
