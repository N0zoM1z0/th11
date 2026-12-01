#include "SecondarySpellStage.hpp"
#include <stdlib.h>

// Keep both signed division results in caller-owned storage.
static __forceinline void DivideSpellRecord(div_t &result, int value, const int &divisor)
{
    result.quot = value / divisor;
    result.rem = value % divisor;
}

// 0x40BB50..0x40BB9F: validate the obfuscated completion code at stage+0x90C.
int __stdcall CheckSecondarySpellRecordCode(const SecondarySpellStageView *self)
{
    const int code = self->recordCode;
    div_t hundreds, upper, high, low;
    DivideSpellRecord(hundreds, code, 100);
    DivideSpellRecord(upper, hundreds.quot, 100);
    DivideSpellRecord(high, upper.rem + 34, 100);
    DivideSpellRecord(low, hundreds.rem + 67, 100);
    return code / 100000 - 22 != high.rem + low.rem;
}
