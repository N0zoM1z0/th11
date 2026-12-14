#include "RuntimeSoundInitialization.hpp"

RuntimeSoundOwnerView *__cdecl ResetRetainedSoundManager();

extern "C" RuntimeSoundOwnerView *__stdcall RetainedSoundManagerResetProbe()
{
    return ResetRetainedSoundManager();
}
