#include "SecondaryActorRuntime.hpp"
#include "SecondaryDamage.hpp"
#include "SecondaryDebugSessionLifecycle.hpp"
#include "AsciiLifecycle.hpp"
#include <new>

int __fastcall RetainedVmHasInstruction(const AnimationVmView *vm);
AnimationFileView *__cdecl ReadRetainedPlayerAnimationFile();
void __fastcall SetRetainedAsciiColor(unsigned int color);
SecondaryActorRecord *__fastcall ConstructRetainedActorRecord(SecondaryActorRecord *self);

extern "C" unsigned int __stdcall RetainedVmSelectionPublicProbe(const AnimationVmView *vm, SecondaryActorRecord *record, unsigned int color, int operation)
{
    switch (operation)
    {
    case 0: return RetainedVmHasInstruction(vm);
    case 1: return reinterpret_cast<unsigned int>(ReadRetainedPlayerAnimationFile());
    case 2: SetRetainedAsciiColor(color); break;
    case 3: return reinterpret_cast<unsigned int>(ConstructRetainedActorRecord(record));
    }
    return 0;
}
