// Compile-only context: one caller with independent inputs.
#include "SecondaryPlayerController.hpp"
#include "PauseContinueMenu.hpp"
#include "PauseOverlayRectangle.hpp"
#include "SecondaryDamage.hpp"
#include "SecondaryDialogue.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryGameplay.hpp"
#include "MusicWaveRequest.hpp"
#include "SoundQueue.hpp"
#include "MainRuntime.hpp"

void __stdcall EnterSecondaryContinueMenu();

extern "C" void __stdcall EnterSecondaryContinueMenuProbe()
{
    EnterSecondaryContinueMenu();
}
