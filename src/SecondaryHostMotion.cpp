#include "SecondaryActorInstructions.hpp"
#include "SecondaryMotionMath.hpp"

namespace
{
inline CameraVector OffsetMotionPosition(const CameraVector &origin, const SecondaryVector2 &offset)
{
    CameraVector result = {origin.x + offset.x, origin.y + offset.y,
        static_cast<float>(origin.z + 0.0)};
    return result;
}
}

void __stdcall RecomposeSecondaryHostMotion(SecondaryMotionView *self)
{
    if (self->flags & 1)
    {
        SecondaryVector2 offset;
        if (!(self->flags & 2))
            offset.SetPolar(self->angle, self->radius);
        else
        {
            SecondaryVector2 local;
            float delta = self->angle - self->tilt;
            local.SetPolar(NormalizeAngle(delta), self->radius);
            local.x = self->ellipseRatio * local.x;
            RotateSecondaryVector(&offset, &local, self->tilt);
        }
        self->position = OffsetMotionPosition(self->velocity, offset);
    }
    QuantizeSecondaryMotionPosition(self);
}

void __stdcall ResetSecondaryHostVector(CameraVector *self)
{
    *self = g_AnimationExecutionZero;
}
