#include "SecondarySpellRecordOperations.hpp"
#include "SecondarySpellStage.hpp"
#include "SecondaryActorState.hpp"
#include <stdlib.h>

static __forceinline void DivideSpellRecord(div_t &result, int value, const int &divisor)
{
    result.quot = value / divisor;
    result.rem = value % divisor;
}

// Complete 47-byte owner at 0x40BBA0.
void __stdcall SetSecondarySpellRecordCode(
    SecondarySpellStageView *stage, int seconds, int hundredths)
{
    // The encoding wraps in 32 bits before adding the signed remainder.
    unsigned int value = (static_cast<unsigned int>(seconds) +
        static_cast<unsigned int>(hundredths)) * 1000u;
    value += static_cast<unsigned int>(seconds) + 0x5632u;
    value *= 100u;
    div_t low;
    DivideSpellRecord(low, static_cast<int>(static_cast<unsigned int>(hundredths) + 33u), 100);
    stage->recordCode = static_cast<int>(value + static_cast<unsigned int>(low.rem));
}

// Complete 6-byte owner at 0x40BBD0.
CameraVector *__stdcall SecondaryActorWorldPosition(SecondaryActorManagerView *actor)
{
    return &actor->state.world.position;
}

// Complete 11-byte owner at 0x40BC60.
void *__stdcall SecondarySpellStatisticsGroup(void *base, int index)
{
    return static_cast<unsigned char *>(base) + index * 0x68d4u + 8;
}
