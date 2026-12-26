#pragma once

#include "SecondaryActorRuntime.hpp"
#include "AngleMath.hpp"

// Inlined copy of the motion advance: polar velocity, or orbital radius and angle.
static __forceinline void StepSecondaryMotion(SecondaryMotionView &motion)
{
    if (!(motion.flags & 1))
    {
        reinterpret_cast<SecondaryVector2 *>(&motion.velocity)->SetPolar(
            motion.angle, motion.speed);
        motion.velocity.z = 0.0f;
    }
    else
    {
        motion.radius = motion.radialVelocity + motion.radius;
        motion.angle = NormalizeAngle(motion.speed + motion.angle);
    }
}
