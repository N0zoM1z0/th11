#include "SecondaryActorInstructions.hpp"
#include "SecondaryMotionMath.hpp"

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
            local.SetPolar(NormalizeAngle(self->angle - self->tilt), self->radius);
            local.x = self->ellipseRatio * local.x;
            RotateSecondaryVector(&offset, &local, self->tilt);
        }
        CameraVector position = {
            self->velocity.x + offset.x,
            self->velocity.y + offset.y,
            static_cast<float>(self->velocity.z + 0.0)
        };
        self->position = position;
    }
    QuantizeSecondaryMotionPosition(self);
}

void __stdcall ResetSecondaryHostVector(CameraVector *self)
{
    *self = g_SecondaryHostVectorPreset;
}
