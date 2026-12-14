#include "SecondaryAuxiliaryOwner.hpp"
#include "RuntimeSessionRelease.hpp"
#include "SecondaryActorRuntime.hpp"
#include <new>
#include <string.h>

struct PauseRecordTimingView;
extern PauseRecordTimingView *g_PauseRecordTiming;

// The frame-timing factory allocates this complete 0x8C-byte record.
struct RetainedFrameTimingStorage : RuntimeFrameTimingOwned
{
    unsigned char unknown010[0x7c];
};
typedef char RetainedFrameTimingStorageSize[(sizeof(RetainedFrameTimingStorage) == 0x8c) ? 1 : -1];

void __cdecl DeleteRetainedAuxiliarySingleton();
void __cdecl DeleteRetainedFrameTimingSingleton();
int __cdecl ReadRetainedSpellClock();

extern "C" unsigned int __stdcall RetainedRuntimeOwnerPublicProbe(int operation)
{
    switch (operation)
    {
    case 0: DeleteRetainedAuxiliarySingleton(); break;
    case 1: DeleteRetainedFrameTimingSingleton(); break;
    case 2: return ReadRetainedSpellClock();
    }
    return 0;
}
