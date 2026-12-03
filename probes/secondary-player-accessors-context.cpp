#include "SecondaryPlayerMovement.hpp"

SecondaryIntegerPair *__cdecl GetSecondaryPlayerFixedPosition();
CameraVector *__cdecl GetSecondaryPlayerMovement();
CameraVector *__cdecl GetSecondaryPlayerRememberedMovement();
void __stdcall SetSecondaryMovementFlag1(SecondaryPlayerMovementView *self, unsigned int value);

typedef void (__cdecl *ReadPlayerMotion)(const SecondaryIntegerPair *, const CameraVector *, const CameraVector *);

extern "C" void __stdcall SecondaryPlayerAccessorsProbe(SecondaryPlayerMovementView *self,
    unsigned int flag, ReadPlayerMotion read)
{
    SetSecondaryMovementFlag1(self, flag);
    read(GetSecondaryPlayerFixedPosition(), GetSecondaryPlayerMovement(), GetSecondaryPlayerRememberedMovement());
}
