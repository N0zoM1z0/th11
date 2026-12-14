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

// Retained physical initialization and release boundaries.

SecondaryAuxiliaryOwnerView *__stdcall ReleaseRetainedAuxiliaryOwnerStorage(SecondaryAuxiliaryOwnerView *self)
{
    DestroySecondaryAuxiliaryOwner(self);
    ::operator delete(self);
    return self;
}

void __cdecl DeleteRetainedAuxiliarySingleton()
{
    SecondaryAuxiliaryOwnerView *self = g_SecondaryAuxiliaryOwner;
    if (self)
    {
        DestroySecondaryAuxiliaryOwner(self);
        ::operator delete(self);
    }
}

RetainedFrameTimingStorage *__stdcall InitializeRetainedFrameTimingStorage(RetainedFrameTimingStorage *self)
{
    memset(self, 0, sizeof(*self));
    *reinterpret_cast<unsigned int *>(self) |= 2u;
    g_PauseRecordTiming = reinterpret_cast<PauseRecordTimingView *>(self);
    return self;
}

RuntimeFrameTimingOwned *__stdcall ReleaseRetainedFrameTimingStorage(RuntimeFrameTimingOwned *self)
{
    self->~RuntimeFrameTimingOwned();
    ::operator delete(self);
    return self;
}

void __cdecl DeleteRetainedFrameTimingSingleton()
{
    RuntimeFrameTimingOwned *self = reinterpret_cast<RuntimeFrameTimingOwned *>(g_PauseRecordTiming);
    if (self)
    {
        self->~RuntimeFrameTimingOwned();
        ::operator delete(self);
    }
}

int __cdecl ReadRetainedSpellClock()
{
    return *reinterpret_cast<const int *>(reinterpret_cast<const unsigned char *>(g_MeshEffectSpell) + 0x8f8);
}
