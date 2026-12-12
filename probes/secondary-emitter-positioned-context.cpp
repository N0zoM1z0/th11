#include "../src/SecondaryEmitterFileView.hpp"

// Dynamically supplied file, position, and script, not a constant-only caller.
extern "C" void __stdcall PositionedSecondaryEmitterProbe(AnimationFileView *file,
    const CameraVector *position, int script)
{
    SecondaryEmitterFileView *owner = reinterpret_cast<SecondaryEmitterFileView *>(file);
    owner->CreatePositionedSecondaryEmitterAnimationVmId(position, script);
    owner->CreateOffsetSecondaryEmitterAnimationVmId(position, script);
}
