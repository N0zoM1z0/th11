#include "SecondaryActorInstructionAnimation.hpp"
// Independent renderer/index inputs preserve the generic camera selector.
// This is a diagnostic context, not an original game call site.
extern "C" void __stdcall SecondaryHostCameraProbe(SecondaryHostProjectionRenderer *renderer, int index)
{
    SelectSecondaryHostCamera(renderer, index);
}
