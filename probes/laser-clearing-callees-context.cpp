#include "AnimationVm.hpp"
#include "AnimationVmId.hpp"
#include "SecondaryPlayerController.hpp"

extern "C" AnimationVmId __stdcall LaserClearPositionedVmProbe(AnimationFileView *file,
    const CameraVector *point, int script, int layer)
{
    return file->CreatePositionedVmId(point, script, layer);
}

extern "C" int __stdcall LaserClearDropProbe(SecondaryControllerDropManager *manager,
    const CameraVector *point, int kind, unsigned int color, float angle, float speed)
{
    return SpawnSecondaryPlayerDrop(manager, point, kind, color, angle, speed);
}
