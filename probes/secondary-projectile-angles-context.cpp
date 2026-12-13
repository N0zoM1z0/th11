#include "SecondaryProjectileAngles.hpp"

extern "C" void __stdcall SecondaryProjectileAnglesProbe(const SecondaryVector2 *pair,
    const SecondaryVector2 *origin, float *output)
{
    output[0] = SecondaryScalarPairAngle(pair);
    StoreSecondaryScalarPairAngle(pair, &output[1]);
    output[2] = SecondaryPairDeltaAngle(origin, pair);
}

extern "C" __declspec(dllexport) float __fastcall SecondaryScalarPairAngleTail(const SecondaryVector2 *pair)
{ return SecondaryScalarPairAngle(pair); }

extern "C" __declspec(dllexport) float *__fastcall StoreSecondaryScalarPairAngleTail(const SecondaryVector2 *pair, float *output)
{ return StoreSecondaryScalarPairAngle(pair, output); }

extern "C" __declspec(dllexport) float __fastcall SecondaryPairDeltaAngleTail(const SecondaryVector2 *pair, const SecondaryVector2 *origin)
{ return SecondaryPairDeltaAngle(origin, pair); }
