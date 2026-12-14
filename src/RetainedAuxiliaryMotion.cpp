#include "SecondaryActorRuntime.hpp"
#include "AngleMath.hpp"
#include <string.h>

namespace
{
// The auxiliary effect keeps the same 0x34-byte motion record that the
// actor motion routines advance and compose. Its position is copied to
// the VM's translation field after each update.
struct AuxiliaryMotionVm
{
    unsigned char unknown000[0x3e8];
    CameraVector position;
    unsigned char unknown3f4[0xc];
    SecondaryMotionView *motion;
};
typedef char AuxiliaryMotionOffset[(offsetof(AuxiliaryMotionVm, motion) == 0x400) ? 1 : -1];
}

void __stdcall AdvanceRetainedAuxiliaryMotion(SecondaryMotionView *self)
{
    if (!(self->flags & 1))
    {
        reinterpret_cast<SecondaryVector2 *>(&self->velocity)->SetPolar(self->angle, self->speed);
        self->velocity.z = 0.0f;
        ComposeSecondaryMotion(self);
        return;
    }
    self->radius = self->radialVelocity + self->radius;
    self->angle = NormalizeAngle(self->speed + self->angle);
    ComposeSecondaryMotion(self);
}

int __stdcall UpdateRetainedAuxiliaryMotion(AnimationVmView *vm)
{
    AuxiliaryMotionVm *effect = reinterpret_cast<AuxiliaryMotionVm *>(vm);
    SecondaryMotionView *motion = effect->motion;
    AdvanceRetainedAuxiliaryMotion(motion);
    effect->position = motion->position;
    return 0;
}

int __stdcall InstallRetainedAuxiliaryMotion(AnimationVmView *vm, const SecondaryMotionView *source)
{
    AuxiliaryMotionVm *effect = reinterpret_cast<AuxiliaryMotionVm *>(vm);
    SecondaryMotionView *motion = new SecondaryMotionView;
    effect->motion = motion;
    memcpy(motion, source, sizeof(*motion));
    effect->position = motion->position;
    return 0;
}
