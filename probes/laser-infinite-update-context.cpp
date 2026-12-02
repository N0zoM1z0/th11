#include "Laser.hpp"
extern "C" int __stdcall LaserInfiniteUpdateProbe(LaserInfiniteInf *self)
{
    return self->LaserInfiniteInf::Update();
}

#include "StageMesh.hpp"
extern "C" AnimationVmId __stdcall LaserInfinitePositionedVmProbe(AnimationFileView *file,
    const CameraVector *position, int script, int layer)
{
    return file->CreatePositionedVmId(position, script, layer);
}
