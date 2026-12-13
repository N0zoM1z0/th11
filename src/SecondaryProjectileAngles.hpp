#pragma once
#include "SecondaryScript.hpp"

// Independent scalar-pair owners in the projectile math region.
float __stdcall SecondaryScalarPairAngle(const SecondaryVector2 *pair);
float *__stdcall StoreSecondaryScalarPairAngle(const SecondaryVector2 *pair, float *output);
float __stdcall SecondaryPairDeltaAngle(const SecondaryVector2 *origin, const SecondaryVector2 *point);
