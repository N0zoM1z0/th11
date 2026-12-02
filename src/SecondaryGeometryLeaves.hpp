#pragma once
#include "SecondaryActorState.hpp"

struct SecondaryPointGeometryView : SecondaryVector2
{
    float DistanceTo(const SecondaryVector2 *other) const;
    float Angle() const;
};

struct SecondaryMotionGeometryView : SecondaryMotionView
{
    float VelocityAngle() const;
};

float __cdecl SecondaryFloatAbsolute(float value);
