#include "SecondaryFrontDrawPositioned.hpp"

extern "C" unsigned int __stdcall SecondaryFrontDrawPositionedProbe(AnimationFileView *file,
    const CameraVector *position, int script)
{
    SecondaryFrontDrawFileView *owner = reinterpret_cast<SecondaryFrontDrawFileView *>(file);
    AnimationVmId first = owner->CreatePositionedFrontSecondaryDrawAnimationVmId(position, script);
    AnimationVmId second = owner->CreateOffsetFrontSecondaryDrawAnimationVmId(position, script);
    return first.value + second.value;
}
