#include "AnimationVm.hpp"
#include "AnimationVmFactory.hpp"

// The native positioned factory is also used at layers other than 22.
extern "C" __declspec(dllexport) unsigned int __stdcall BulletPositionedVmProbe(
    AnimationFileView *file, const CameraVector *position, int script, int layer)
{
    return file->CreatePositionedVmId(script, position, layer).value;
}
