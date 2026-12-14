#include "Item.hpp"
#include <new>

// Retained storage release after the real object destructor.

ItemInf *__stdcall ReleaseRetainedItemManager(ItemInf *self)
{
    self->~ItemInf();
    ::operator delete(self);
    return self;
}
