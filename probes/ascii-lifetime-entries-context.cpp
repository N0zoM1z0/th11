#include "AsciiLifecycle.hpp"

AsciiManagerObject *__stdcall DeleteAsciiManagerStorage(AsciiManagerObject *);
void __cdecl DestroyAsciiManagerSingletonCopy();

extern "C" AsciiManagerObject *__stdcall AsciiLifetimeEntriesProbe(AsciiManagerObject *self)
{
    AsciiManagerObject *storage = DeleteAsciiManagerStorage(self);
    DestroyAsciiManagerSingletonCopy();
    return storage;
}
