#include "SecondaryActorState.hpp"
#include "StageTweenTypes.hpp"

void __stdcall CopyStageTweenTarget405CA0(StageVectorTween *, const CameraVector *);
void __stdcall CopyVector405CC0(CameraVector *, const CameraVector *);
void __stdcall NormalizeAndScale405EF0(CameraVector *, const CameraVector *, float);
void __stdcall NormalizeAndScale408220(CameraVector *, const CameraVector *, float);
SecondaryVector2 *__stdcall SubtractAnimationPair(SecondaryVector2 *, const SecondaryVector2 *, const SecondaryVector2 *);
SecondaryVector2 *__stdcall ScaleAnimationPair(SecondaryVector2 *, const SecondaryVector2 *, float);
SecondaryVector2 *__stdcall AddAnimationPair(SecondaryVector2 *, const SecondaryVector2 *, const SecondaryVector2 *);

extern "C" void __stdcall RetainedVectorOperationsProbe(StageVectorTween *tween,
    CameraVector *output, const CameraVector *input, SecondaryVector2 *pair,
    const SecondaryVector2 *left, const SecondaryVector2 *right, float speed, int mode)
{
    switch (mode)
    {
    case 0: CopyStageTweenTarget405CA0(tween, input); break;
    case 1: CopyVector405CC0(output, input); break;
    case 2: NormalizeAndScale405EF0(output, input, speed); break;
    case 3: NormalizeAndScale408220(output, input, speed); break;
    case 4: SubtractAnimationPair(pair, left, right); break;
    case 5: ScaleAnimationPair(pair, left, speed); break;
    case 6: AddAnimationPair(pair, left, right); break;
    }
}
