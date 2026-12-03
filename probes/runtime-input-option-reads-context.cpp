#include "RuntimeInputInitialization.hpp"

int __stdcall ReadRuntimeInputOption0(const RuntimeInputOwnerView *self);
int __stdcall ReadRuntimeInputOption1(const RuntimeInputOwnerView *self);
int __stdcall ReadRuntimeInputOption2(const RuntimeInputOwnerView *self);
int __stdcall ReadRuntimeInputOption3(const RuntimeInputOwnerView *self);
int __stdcall ReadRuntimeInputOption5(const RuntimeInputOwnerView *self);
int __stdcall ReadRuntimeInputOption6(const RuntimeInputOwnerView *self);

extern "C" int __stdcall RuntimeInputOptionReadsProbe(const RuntimeInputOwnerView *self, int bit)
{
    switch (bit)
    {
    case 0: return ReadRuntimeInputOption0(self);
    case 1: return ReadRuntimeInputOption1(self);
    case 2: return ReadRuntimeInputOption2(self);
    case 3: return ReadRuntimeInputOption3(self);
    case 5: return ReadRuntimeInputOption5(self);
    case 6: return ReadRuntimeInputOption6(self);
    }
    return 0;
}
