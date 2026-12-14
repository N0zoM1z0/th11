#include "SecondaryAuxiliaryOwner.hpp"
#include <string.h>

// The independent entry initializes the same physical auxiliary owner as
// the constructor in the allocation path, including singleton publication.
void __stdcall InitializeRetainedAuxiliaryStorage(SecondaryAuxiliaryOwnerView *self)
{
    memset(self, 0, sizeof(*self));
    self->flags |= 2u;
    g_SecondaryAuxiliaryOwner = self;
}
