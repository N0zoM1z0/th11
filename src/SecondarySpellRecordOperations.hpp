#pragma once

struct SecondarySpellStageView;
struct SecondaryActorManagerView;
struct CameraVector;

void __stdcall SetSecondarySpellRecordCode(
    SecondarySpellStageView *stage, int seconds, int hundredths);
CameraVector *__stdcall SecondaryActorWorldPosition(SecondaryActorManagerView *actor);
void *__stdcall SecondarySpellStatisticsGroup(void *base, int index);
