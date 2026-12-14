#include "TitleMenuRecord.hpp"
#include "SecondaryActorInstructionControl.hpp"
#include "SecondaryPlayerController.hpp"
#include "AnimationVm.hpp"

extern char g_MenuReplayUserLabel[5];
extern unsigned int g_ReplayModeFlags;

// Independent retained operations over established replay and player layouts.

const char *__stdcall GetRetainedReplayUserLabel(const TitleMenuRecordView *record)
{
    const char *filename = reinterpret_cast<const char *>(record) + 0x1dc;
    memcpy(g_MenuReplayUserLabel, filename + 7, 4);
    g_MenuReplayUserLabel[4] = 0;
    return g_MenuReplayUserLabel;
}

void __stdcall InitializeRetainedReplayUserTag(char *tag)
{
    memcpy(tag, "USER", 4);
}

SecondarySubroutine *__stdcall ReadRetainedSubroutineTable(const SecondaryProgramView *program)
{
    return program->subroutines;
}

const char *__stdcall ReadRetainedSubroutineName(int index, const SecondaryProgramView *program)
{
    return program->subroutines[index].name;
}

void __fastcall SetRetainedHudGauge(int index, int threshold, float fraction)
{
    SecondaryHostHudGauge &gauge = SecondaryHostInstructions::ControlHud()->gauges[index];
    gauge.fraction = fraction;
    gauge.threshold = threshold;
}

int __stdcall ReadRetainedSignedVmScript(const AnimationVmView *vm)
{
    return static_cast<short>(vm->scriptId);
}

void __cdecl DecreaseRetainedPlayerLives()
{
    --g_SecondaryPlayerLives;
}

void __stdcall SetRetainedPowerUnit(int value)
{
    g_SecondaryPatternPowerUnit = value;
}

void __stdcall SetRetainedMaximumPower(int value)
{
    g_SecondaryPatternMaximumPower = value;
}

void __stdcall WriteRetainedStageFlag4(unsigned int value)
{
    g_StageResourceFlags = (g_StageResourceFlags & ~0x10u) | ((value & 1u) << 4);
}

int __fastcall RetainedWordIsZero(const int *word)
{
    return *word == 0;
}

unsigned int __cdecl ReadRetainedReplayModeFlags()
{
    return g_ReplayModeFlags;
}
