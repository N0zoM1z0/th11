#include "AsciiLifecycle.hpp"
#include <new>

// 0x401440 is the non-null storage deletion entry. Its caller supplies
// constructed storage; the destructor and operator delete are separate calls.
AsciiManagerObject *__stdcall DeleteAsciiManagerStorage(AsciiManagerObject *self)
{
    self->~AsciiManagerObject();
    ::operator delete(self);
    return self;
}

// 0x401460: independently retained singleton teardown.
void __cdecl DestroyAsciiManagerSingletonCopy()
{
    AsciiManagerObject *self = g_AsciiManager;
    if (self)
    {
        self->~AsciiManagerObject();
        ::operator delete(self);
    }
}
