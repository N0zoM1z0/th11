#include "StageTweenTypes.hpp"
#include "SecondaryActorState.hpp"
#include "SecondaryPlayerController.hpp"

void __cdecl ClampRetainedControllerGauge();

extern "C" int __stdcall RetainedTweenScriptPublicProbe(int operation)
{
    switch (operation)
    {
    case 0: ClampRetainedControllerGauge(); break;
    }
    return 0;
}
