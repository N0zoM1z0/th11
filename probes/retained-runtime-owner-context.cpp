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

SecondaryAuxiliaryOwnerView *__stdcall ReleaseRetainedAuxiliaryOwnerStorage(SecondaryAuxiliaryOwnerView *self);
RetainedFrameTimingStorage *__stdcall InitializeRetainedFrameTimingStorage(RetainedFrameTimingStorage *self);
RuntimeFrameTimingOwned *__stdcall ReleaseRetainedFrameTimingStorage(RuntimeFrameTimingOwned *self);
extern "C" unsigned int __stdcall RetainedRuntimeOwnerPublicProbe(int);

extern "C" unsigned int __stdcall RetainedRuntimeOwnerProbe(SecondaryAuxiliaryOwnerView *auxiliary, RuntimeFrameTimingOwned *frame, RetainedFrameTimingStorage *storage, int operation)
{
    switch (operation)
    {
    case 3: return reinterpret_cast<unsigned int>(ReleaseRetainedAuxiliaryOwnerStorage(auxiliary));
    case 4: return reinterpret_cast<unsigned int>(InitializeRetainedFrameTimingStorage(storage));
    case 5: return reinterpret_cast<unsigned int>(ReleaseRetainedFrameTimingStorage(frame));
    default: return RetainedRuntimeOwnerPublicProbe(operation);
    }
}
