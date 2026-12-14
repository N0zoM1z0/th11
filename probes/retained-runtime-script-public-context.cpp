#include "AsciiLifecycle.hpp"
#include "AnimationVm.hpp"
#include "SecondaryGameplay.hpp"
#include "ReplayInputRepeat.hpp"
#include "InputBackend.hpp"

extern unsigned int g_ReplayModeFlags;

void __fastcall SetRetainedPrimaryStageTint(unsigned int tint);
unsigned int __stdcall ReadRetainedLiveInputMask(unsigned int mask);
unsigned int __cdecl ReadRetainedMasterFlag0();
unsigned int __stdcall ReadRetainedReplayPressedMask(unsigned int mask);
int __cdecl RetainedReplayModeIsClear();

extern "C" unsigned int __stdcall RetainedRuntimeScriptPublicProbe(unsigned int value, int operation)
{
    switch (operation)
    {
    case 0: SetRetainedPrimaryStageTint(value); break;
    case 1: return ReadRetainedLiveInputMask(value);
    case 2: return ReadRetainedMasterFlag0();
    case 3: return ReadRetainedReplayPressedMask(value);
    case 4: return RetainedReplayModeIsClear();
    }
    return 0;
}
