#include "SecondaryActorState.hpp"
#include "StageTweenTypes.hpp"
#include "PerspectiveCamera.hpp"

// Separate retained entries in the original stage, actor and ANM ranges.
// Layout-compatible views describe the observed fields, not nominal types.
void __stdcall CopyStageTweenTarget405CA0(StageVectorTween *tween, const CameraVector *value)
{
    tween->target = *value;
}

void __stdcall CopyVector405CC0(CameraVector *output, const CameraVector *input)
{
    *output = *input;
}

void __stdcall NormalizeAndScale405EF0(CameraVector *output, const CameraVector *input, float speed)
{
    D3DXVec3Normalize(output, input);
    output->x *= speed;
    output->y *= speed;
    output->z *= speed;
}

void __stdcall NormalizeAndScale408220(CameraVector *output, const CameraVector *input, float speed)
{
    D3DXVec3Normalize(output, input);
    output->x *= speed;
    output->y *= speed;
    output->z *= speed;
}

SecondaryVector2 *__stdcall SubtractAnimationPair(SecondaryVector2 *output,
    const SecondaryVector2 *left, const SecondaryVector2 *right)
{
    output->x = left->x - right->x;
    output->y = left->y - right->y;
    return output;
}

SecondaryVector2 *__stdcall ScaleAnimationPair(SecondaryVector2 *output,
    const SecondaryVector2 *input, float scale)
{
    output->x = input->x * scale;
    output->y = input->y * scale;
    return output;
}

SecondaryVector2 *__stdcall AddAnimationPair(SecondaryVector2 *output,
    const SecondaryVector2 *left, const SecondaryVector2 *right)
{
    // The other retained pair-add entry has the same ordered x87 reads.
    const volatile SecondaryVector2 *l = left;
    const volatile SecondaryVector2 *r = right;
    output->x = r->x + l->x;
    output->y = r->y + l->y;
    return output;
}
