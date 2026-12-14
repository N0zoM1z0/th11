#include "TitleMenuRecord.hpp"
#include "SecondaryActorInstructionControl.hpp"
#include "SecondaryPlayerController.hpp"
#include "AnimationVm.hpp"

extern char g_MenuReplayUserLabel[5];
extern unsigned int g_ReplayModeFlags;

void __fastcall SetRetainedHudGauge(int index, int threshold, float fraction);
void __cdecl DecreaseRetainedPlayerLives();
int __fastcall RetainedWordIsZero(const int *word);
unsigned int __cdecl ReadRetainedReplayModeFlags();

extern "C" unsigned int __stdcall RetainedReplayPlayerPublicProbe(const int *word, int value, int other, float fraction, int operation)
{
    switch (operation)
    {
    case 0: SetRetainedHudGauge(value, other, fraction); break;
    case 1: DecreaseRetainedPlayerLives(); break;
    case 2: return RetainedWordIsZero(word);
    case 3: return ReadRetainedReplayModeFlags();
    }
    return 0;
}
