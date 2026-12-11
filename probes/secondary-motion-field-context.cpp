#include "SecondaryMotionAccess.hpp"

// Independent variable inputs retain the standalone field accessors. This
// diagnostic entry is not an original native caller or a runtime harness.
extern "C" unsigned int __stdcall SecondaryMotionFieldProbe(SecondaryMotionView *motion,
    SecondaryVector2 *vector, const CameraVector *velocity, float x, float y, float *output)
{
    SetSecondaryMotionRadialVelocity(motion, x);
    SetSecondaryMotionRadius(motion, y);
    SetSecondaryMotionSpeed(motion, x);
    SetSecondaryMotionAngle(motion, y);
    unsigned int mode = GetSecondaryMotionPolarMode(motion);
    SetSecondaryVectorY(vector, y);
    output[0] = GetSecondaryVectorY(vector);
    SetSecondaryVectorX(vector, x);
    output[1] = GetSecondaryVectorX(vector);
    CopySecondaryMotionVelocity(motion, velocity);
    ResetSecondaryMotion(motion);
    return mode;
}
