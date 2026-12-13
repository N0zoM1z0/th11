#include "SecondaryAuxiliaryOwner.hpp"

// Registered as two separate chain entries by InitializeSecondaryAuxiliaryOwner.
// Neither native body accesses its receiver.
int __fastcall SecondaryAuxiliaryUpdateCallback(SecondaryAuxiliaryOwnerView *)
{
    return 1;
}

int __fastcall SecondaryAuxiliaryDrawCallback(SecondaryAuxiliaryOwnerView *)
{
    return 1;
}
