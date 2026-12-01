#include "SecondaryDrawPositioned.hpp"

extern "C" unsigned int __stdcall SecondaryDrawPositionedProbe(AnimationFileView *file,
    const CameraVector *position, int script)
{
    SecondaryDrawFileView *owner = reinterpret_cast<SecondaryDrawFileView *>(file);
    AnimationVmId first = owner->CreatePositionedSecondaryDrawAnimationVmId(position, script);
    AnimationVmId second = owner->CreateOffsetSecondaryDrawAnimationVmId(position, script);
    return first.value + second.value;
}
