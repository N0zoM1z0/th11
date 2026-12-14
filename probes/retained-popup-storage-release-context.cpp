#include "SmollScoreStorage.hpp"
#include <new>

NumericPopupStorage *__stdcall ReleaseRetainedNumericPopup(NumericPopupStorage *self);

extern "C" void *__stdcall RetainedPopupStorageReleaseProbe(NumericPopupStorage *value0, int operation)
{
    switch (operation)
    {
    case 0: return ReleaseRetainedNumericPopup(value0);
    }
    return 0;
}
