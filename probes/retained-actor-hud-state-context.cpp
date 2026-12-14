#include "SecondaryActorRuntime.hpp"
#include "SecondaryDebugHudLifetime.hpp"

int __cdecl ReadRetainedPlayerDamageMode();
AnimationFileView *__cdecl ReadRetainedActorAnimationFile();
void __cdecl LockRetainedActorTracking();
int __cdecl ReadRetainedHudOwnerMarker();
AnimationFileView *__cdecl ReadRetainedHudAnimationFile();
void __cdecl SetRetainedHudFlag4();
void __cdecl SetRetainedHudFlag5();
int __fastcall ReadRetainedHudDialoguePresent(const SecondaryDebugHudOwned *hud);
int __fastcall RetainedSpellAgeAtLeast60(const SecondaryActorSpellView *spell);

extern "C" unsigned int __stdcall RetainedActorHudStateProbe(const SecondaryDebugHudOwned *hud, const SecondaryActorSpellView *spell, int operation)
{
    switch (operation)
    {
    case 0: return ReadRetainedPlayerDamageMode();
    case 1: return reinterpret_cast<unsigned int>(ReadRetainedActorAnimationFile());
    case 2: LockRetainedActorTracking(); break;
    case 3: return ReadRetainedHudOwnerMarker();
    case 4: return reinterpret_cast<unsigned int>(ReadRetainedHudAnimationFile());
    case 5: SetRetainedHudFlag4(); break;
    case 6: SetRetainedHudFlag5(); break;
    case 7: return ReadRetainedHudDialoguePresent(hud);
    case 8: return RetainedSpellAgeAtLeast60(spell);
    }
    return 0;
}
