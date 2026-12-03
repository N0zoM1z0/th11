#pragma once

#include "SecondaryGameplay.hpp"
#include "StageResource.hpp"
#include <stddef.h>

// Native ThreadInf member at secondary debug root+0x10. The virtual
// destructor is genuine C++ ownership, not a raw vtable-address store.
// Its physical layout matches the runtime thread view (0x1c bytes).
struct SecondaryDebugThreadOwner
{
    SecondaryDebugThreadOwner() : thread(0), unknown008(0), stopRequested(0), pending(0) {}
    virtual ~SecondaryDebugThreadOwner();

    HANDLE thread;
    unsigned int unknown008;
    int stopRequested;
    int pending;
    unsigned int unknown014;
    unsigned int unknown018;
};
typedef char SecondaryDebugThreadOwnerSize[
    (sizeof(SecondaryDebugThreadOwner) == sizeof(RuntimeThreadView)) ? 1 : -1];

struct SecondaryDebugSelectionStorage
{
    int current, previous, count;
    unsigned char unknown00c[0x8c - 0xc];
    int state08c;
    unsigned char unknown090[0xd0 - 0x90];
    int wrapEnabled, excludedCount;

    SecondaryDebugSelectionStorage()
    {
        state08c = 0;
        count = 999;
        current = 0;
        excludedCount = 0;
        wrapEnabled = 1;
    }
};
typedef char SecondaryDebugSelectionStorageSize[
    (sizeof(SecondaryDebugSelectionStorage) == sizeof(SecondaryDebugSelectionView)) ? 1 : -1];

// Owning view of the existing debug-session object. The gameplay-side
// SecondaryEclDebugView is a non-owning physical projection of the same
// storage and retains all of its previously reviewed field offsets.
struct SecondaryEclDebugOwner
{
    unsigned int flags;
    unsigned int unknown004;
    ChainElement *updateChain;
    ChainElement *drawChain;
    SecondaryDebugThreadOwner worker;
    unsigned int unknown02c;
    int state;
    char **filenames;
    int fileCount;
    SecondaryDebugSelectionStorage selections[3];
    unsigned int unknown2c4;
    // Embedded script VM. Its inline destructor frees storage at +0x6C8
    // after the body; the EH unwind map calls the out-of-line 0x402170.
    StageEmbeddedVm vm;
    unsigned char unknown6fc[0x710 - 0x6fc];

    SecondaryEclDebugOwner();
    ~SecondaryEclDebugOwner();
};

typedef char SecondaryDebugSessionOwnerSize[
    (sizeof(SecondaryEclDebugOwner) == 0x710) ? 1 : -1];
typedef char SecondaryDebugOwnerWorkerOffset[
    (offsetof(SecondaryEclDebugOwner, worker) == 0x10) ? 1 : -1];
typedef char SecondaryDebugOwnerFilenamesOffset[
    (offsetof(SecondaryEclDebugOwner, filenames) == 0x34) ? 1 : -1];
typedef char SecondaryDebugOwnerCountOffset[
    (offsetof(SecondaryEclDebugOwner, fileCount) == 0x38) ? 1 : -1];
typedef char SecondaryDebugOwnerVmOffset[
    (offsetof(SecondaryEclDebugOwner, vm) == 0x2c8) ? 1 : -1];

void __stdcall ReleaseSecondaryDebugFilenames(SecondaryEclDebugView *self);
int __stdcall RegisterSecondaryDebugSessionChains(SecondaryEclDebugOwner *owner);
SecondaryEclDebugOwner *__cdecl CreateSecondaryDebugSession();
