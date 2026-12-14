int __cdecl RetainedEnemyIsActive();
void __cdecl SetRetainedPlayerDamageMode();
unsigned int __cdecl ReadRetainedPlayerSpecialFlag();
unsigned int __cdecl ReadRetainedPlayerSpecialFlagCopy();
extern "C" unsigned int __stdcall RetainedSecondarySceneFlagsProbe(int operation)
{
    switch (operation)
    {
    case 0: return RetainedEnemyIsActive();
    case 1: SetRetainedPlayerDamageMode(); break;
    case 2: return ReadRetainedPlayerSpecialFlag();
    case 3: return ReadRetainedPlayerSpecialFlagCopy();
    }
    return 0;
}
