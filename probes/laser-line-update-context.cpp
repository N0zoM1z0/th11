#include "Laser.hpp"
extern "C" int __stdcall LaserLineUpdateProbe(LaserLineInf *self)
{
    return self->LaserLineInf::Update();
}

#include "StageMesh.hpp"
extern "C" AnimationVmId __stdcall LaserLinePositionedVmProbe(AnimationFileView *file,
    const CameraVector *position, int script, int layer)
{
    return file->CreatePositionedVmId(position, script, layer);
}
