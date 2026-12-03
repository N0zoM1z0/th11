#include "RuntimeInputInitialization.hpp"

// Standalone bit readers adjacent to runtime input teardown.
int __stdcall ReadRuntimeInputOption6(const RuntimeInputOwnerView *self)
{
    return (self->options >> 6) & 1u;
}

int __stdcall ReadRuntimeInputOption5(const RuntimeInputOwnerView *self)
{
    return (self->options >> 5) & 1u;
}

int __stdcall ReadRuntimeInputOption3(const RuntimeInputOwnerView *self)
{
    return (self->options >> 3) & 1u;
}

int __stdcall ReadRuntimeInputOption1(const RuntimeInputOwnerView *self)
{
    return (self->options >> 1) & 1u;
}

int __stdcall ReadRuntimeInputOption0(const RuntimeInputOwnerView *self)
{
    return self->options & 1u;
}

int __stdcall ReadRuntimeInputOption2(const RuntimeInputOwnerView *self)
{
    return (self->options >> 2) & 1u;
}
