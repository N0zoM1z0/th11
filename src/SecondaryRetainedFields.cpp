#include "SecondaryRetainedFields.hpp"
#include "PerspectiveCamera.hpp"

float __stdcall SecondaryAnimationScaledWidth(const AnimationVmView *vm)
{
    float width = vm->width * vm->scale.x;
    return width;
}
float __stdcall SecondaryAnimationScaledHeight(const AnimationVmView *vm)
{
    float height = vm->height * vm->scale.y;
    return height;
}
float __stdcall GetSecondaryVectorZ(const CameraVector *vector)
{
    return vector->z;
}
void __stdcall NormalizeAndScaleSecondaryVector(CameraVector *output, const CameraVector *input, float speed)
{
    D3DXVec3Normalize(output, input);
    output->x *= speed;
    output->y *= speed;
    output->z *= speed;
}
float __stdcall SecondaryVectorLengthSquared(const SecondaryVector2 *vector)
{
    float squared = vector->x * vector->x + vector->y * vector->y;
    return squared;
}
void RetainedAnimationColorView::SetColor2(unsigned int color)
{
    color2 = color;
}
float __stdcall GetSecondaryMotionAngle(const SecondaryMotionView *motion)
{
    return motion->angle;
}
CameraVector *__stdcall GetSecondaryMotionVelocity(SecondaryMotionView *motion)
{
    return &motion->velocity;
}
void __stdcall UnlinkSecondaryActorNode(SecondaryActorNode *node)
{
    if (node->next) node->next->previous = node->previous;
    if (node->previous) node->previous->next = node->next;
    // Keep the two observed link-clearing stores in their original order.
    SecondaryActorNode *volatile &previous = node->previous;
    SecondaryActorNode *volatile &next = node->next;
    previous = 0;
    next = 0;
}
SecondaryActorNode *__stdcall GetSecondaryActorPreviousNode(SecondaryActorNode *node)
{
    return node->previous;
}
void __stdcall CopySecondaryRetainedVector(CameraVector *output, const CameraVector *input)
{
    *output = *input;
}

int __fastcall HasSecondaryActorNextNode(const SecondaryActorNode *node)
{
    return node->next != 0;
}
