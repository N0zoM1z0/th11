#include "TitleMenuRecord.hpp"
#include "SecondaryActorInstructionControl.hpp"
#include "SecondaryPlayerController.hpp"
#include "AnimationVm.hpp"

extern char g_MenuReplayUserLabel[5];
extern unsigned int g_ReplayModeFlags;

const char *__stdcall GetRetainedReplayUserLabel(const TitleMenuRecordView *record);
void __stdcall InitializeRetainedReplayUserTag(char *tag);
SecondarySubroutine *__stdcall ReadRetainedSubroutineTable(const SecondaryProgramView *program);
const char *__stdcall ReadRetainedSubroutineName(int index, const SecondaryProgramView *program);
int __stdcall ReadRetainedSignedVmScript(const AnimationVmView *vm);
void __stdcall SetRetainedPowerUnit(int value);
void __stdcall SetRetainedMaximumPower(int value);
void __stdcall WriteRetainedStageFlag4(unsigned int value);
extern "C" unsigned int __stdcall RetainedReplayPlayerPublicProbe(const int *, int, int, float, int);

extern "C" unsigned int __stdcall RetainedReplayPlayerProbe(const TitleMenuRecordView *record, char *tag, const SecondaryProgramView *program, const AnimationVmView *vm, const int *word, int value, int other, float fraction, int operation)
{
    switch (operation)
    {
    case 4: return reinterpret_cast<unsigned int>(GetRetainedReplayUserLabel(record));
    case 5: InitializeRetainedReplayUserTag(tag); break;
    case 6: return reinterpret_cast<unsigned int>(ReadRetainedSubroutineTable(program));
    case 7: return reinterpret_cast<unsigned int>(ReadRetainedSubroutineName(value, program));
    case 8: return ReadRetainedSignedVmScript(vm);
    case 9: SetRetainedPowerUnit(value); break;
    case 10: SetRetainedMaximumPower(value); break;
    case 11: WriteRetainedStageFlag4(value); break;
    default: return RetainedReplayPlayerPublicProbe(word, value, other, fraction, operation);
    }
    return 0;
}
