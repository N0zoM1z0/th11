#include "SmollScoreStorage.hpp"
#include <new>

// Retained storage release after the real object destructor.

NumericPopupStorage *__stdcall ReleaseRetainedNumericPopup(NumericPopupStorage *self)
{
    self->~NumericPopupStorage();
    ::operator delete(self);
    return self;
}
