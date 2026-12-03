#include "SecondaryPlayerMovement.hpp"

namespace
{
inline SecondaryPlayerMovementView *PlayerMovement()
{
    return reinterpret_cast<SecondaryPlayerMovementView *>(g_SecondaryControllerMode);
}

struct MovementFlagBits
{
    unsigned int : 1;
    unsigned int bit1 : 1;
    unsigned int : 30;
};
}

SecondaryIntegerPair *__cdecl GetSecondaryPlayerFixedPosition()
{
    return &PlayerMovement()->fixedPosition;
}

CameraVector *__cdecl GetSecondaryPlayerMovement()
{
    return &PlayerMovement()->movement;
}

CameraVector *__cdecl GetSecondaryPlayerRememberedMovement()
{
    return &PlayerMovement()->rememberedMovement;
}

void __stdcall SetSecondaryMovementFlag1(SecondaryPlayerMovementView *self, unsigned int value)
{
    reinterpret_cast<MovementFlagBits *>(&self->flags)->bit1 = value;
}
