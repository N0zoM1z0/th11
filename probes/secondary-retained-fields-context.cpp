#include "SecondaryRetainedFields.hpp"

// Independent variable inputs retain the bodies; no original caller is claimed.
extern "C" SecondaryActorNode *__stdcall SecondaryRetainedFieldsProbe(RetainedAnimationColorView *vm, SecondaryMotionView *motion, CameraVector *output, const CameraVector *input, const SecondaryVector2 *point, SecondaryActorNode *node, float speed, unsigned int color, float *results)
{
    results[0] = SecondaryAnimationScaledWidth(vm);
    results[1] = SecondaryAnimationScaledHeight(vm);
    results[2] = GetSecondaryVectorZ(input);
    NormalizeAndScaleSecondaryVector(output, input, speed);
    results[3] = SecondaryVectorLengthSquared(point);
    vm->SetColor2(color);
    results[4] = GetSecondaryMotionAngle(motion);
    CopySecondaryRetainedVector(GetSecondaryMotionVelocity(motion), output);
    SecondaryActorNode *previous = GetSecondaryActorPreviousNode(node);
    UnlinkSecondaryActorNode(node);
    return previous;
}

extern "C" int __stdcall SecondaryRetainedNodeNextProbe(const SecondaryActorNode *node)
{
    return HasSecondaryActorNextNode(node);
}
