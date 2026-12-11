#include "SecondaryMotionAccess.hpp"

// Keep the accessors callable with independent values in a small diagnostic
// context. The original standalone copies have no observed incoming calls.
extern "C" void __stdcall SecondaryMotionAccessProbe(SecondaryMotionView *motion,
    SecondaryVector2 *vector, float x, float y, float *output)
{
    output[0] = GetSecondaryMotionTilt(motion);
    output[1] = GetSecondaryMotionEllipseRatio(motion);
    EnableSecondaryEllipticalMotion(motion);
    SetSecondaryMotionEllipseRatio(motion, x);
    SetSecondaryMotionTilt(motion, y);
    SetSecondaryMotionVelocityY(motion, y);
    SetSecondaryMotionVelocityX(motion, x);
    output[2] = GetSecondaryMotionRadius(motion);
    output[3] = GetSecondaryMotionRadialVelocity(motion);
    EnableSecondaryPolarMotion(motion);
    SetSecondaryVectorComponents(vector, x, y);
    output[4] = GetSecondaryMotionSpeed(motion);
    DisableSecondaryEllipticalMotion(motion);
    DisableSecondaryPolarMotion(motion);
}
