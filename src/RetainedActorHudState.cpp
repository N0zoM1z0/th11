#include "SecondaryActorRuntime.hpp"
#include "SecondaryDebugHudLifetime.hpp"

// Separate retained state entries over the existing actor and HUD layouts.

int __cdecl ReadRetainedPlayerDamageMode()
{
    return g_SecondaryActorReferences->damageMode;
}

AnimationFileView *__cdecl ReadRetainedActorAnimationFile()
{
    return g_SecondaryActorFiles->file;
}

void __cdecl LockRetainedActorTracking()
{
    g_SecondaryActorReferences->trackingLocked = 1;
}

int __cdecl ReadRetainedHudOwnerMarker()
{
    return reinterpret_cast<SecondaryDebugHudOwned *>(g_SecondaryActorHud)->ownerMarker;
}

AnimationFileView *__cdecl ReadRetainedHudAnimationFile()
{
    return reinterpret_cast<SecondaryDebugHudOwned *>(g_SecondaryActorHud)->retainedAnimationFile;
}

void __cdecl SetRetainedHudFlag4()
{
    SecondaryDebugHudOwned *hud = reinterpret_cast<SecondaryDebugHudOwned *>(g_SecondaryActorHud);
    hud->hudStateFlags |= 0x10;
    *reinterpret_cast<int *>(hud->unknown4450 + 4) = 0;
}

void __cdecl SetRetainedHudFlag5()
{
    reinterpret_cast<SecondaryDebugHudOwned *>(g_SecondaryActorHud)->hudStateFlags |= 0x20;
}

int __fastcall ReadRetainedHudDialoguePresent(const SecondaryDebugHudOwned *hud)
{
    return hud->dialogue != 0;
}

int __fastcall RetainedSpellAgeAtLeast60(const SecondaryActorSpellView *spell)
{
    return spell->age >= 60;
}
