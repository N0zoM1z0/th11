#include "SecondaryActorState.hpp"
#include "StageResource.hpp"
#include <stddef.h>

SecondaryActorManagerView *__fastcall GetSecondarySceneIndexedActor(int index)
{
    return g_SecondaryMaster->Slot(index + 9);
}

SecondaryActorManagerView *__stdcall GetSecondarySceneFirstActor()
{
    return g_SecondaryMaster->Slot(0);
}

void __stdcall ClearPrimaryStageSpellFlag()
{
    g_StagePrimary->flags2ff0 &= ~1u;
}

void __stdcall SetPrimaryStageSpellFlag()
{
    g_StagePrimary->flags2ff0 |= 1u;
}

struct SpellRecordCountersView
{
    unsigned char unknown000[0x80];
    int first, second;
    void IncrementFirst();
    void IncrementSecond();
};
typedef char SpellFirstCounterOffset[(offsetof(SpellRecordCountersView, first) == 0x80) ? 1 : -1];
typedef char SpellSecondCounterOffset[(offsetof(SpellRecordCountersView, second) == 0x84) ? 1 : -1];

void SpellRecordCountersView::IncrementFirst()
{
    if (first < 99999) ++first;
}

void SpellRecordCountersView::IncrementSecond()
{
    if (second < 99999) ++second;
}
