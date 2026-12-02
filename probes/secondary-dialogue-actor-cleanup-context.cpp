void __cdecl ClearSecondaryDialogueActors();

extern "C" void __stdcall SecondaryDialogueActorCleanupProbe()
{
    ClearSecondaryDialogueActors();
}
