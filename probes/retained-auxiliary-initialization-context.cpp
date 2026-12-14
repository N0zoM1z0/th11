#include "SecondaryAuxiliaryOwner.hpp"
void __stdcall InitializeRetainedAuxiliaryStorage(SecondaryAuxiliaryOwnerView *);
extern "C" void __stdcall RetainedAuxiliaryInitializationProbe(SecondaryAuxiliaryOwnerView *self)
{
    InitializeRetainedAuxiliaryStorage(self);
}
