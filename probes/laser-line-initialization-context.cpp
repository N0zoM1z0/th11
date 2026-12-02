#include "Laser.hpp"
#include "LaserLineInitialization.hpp"

extern "C" int __stdcall LaserLineInitializationProbe(LaserLineInf *self, void *request,
    AnimationVmView *vm, int sprite)
{
    return self->LaserLineInf::Initialize(request) + TransformLaserSprite(vm, sprite);
}
