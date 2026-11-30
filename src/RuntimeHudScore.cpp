#include "SecondaryGameplay.hpp"
#include "RuntimeGameRewards.hpp"

extern const int g_RuntimeNormalLifeThresholds[];
extern const int g_RuntimeSpecialLifeThresholds[];

namespace
{
struct HudScoreView
{
    unsigned char unknown000[0x43e4];
    int displayedScore, step;
    unsigned char unknown43ec[0x4420 - 0x43ec];
    unsigned int flags;
};

struct ScoreGameValues
{
    int highScore, score;
    unsigned char unknown008[0x40 - 8];
    int difficulty;
    unsigned char unknown044[0x5c - 0x44];
    int currentScoreTag, highScoreTag;
    unsigned char unknown064[0x70 - 0x64];
    unsigned int lifeThresholdIndex;
    unsigned char unknown074[4];
    unsigned int flags;
};

__forceinline ScoreGameValues &Values()
{
    return *reinterpret_cast<ScoreGameValues *>(&g_SecondaryHostSelectionState);
}
}

// 0x41EF00: advance the displayed score and award at most one threshold life.
void __cdecl UpdateSecondaryGameplayHud()
{
    HudScoreView *self = reinterpret_cast<HudScoreView *>(g_SecondaryActorHud);
    if (Values().score != self->displayedScore)
    {
        int step = (Values().score - self->displayedScore) / 32;
        if (step >= 578910) step = 578910;
        else if (!step) step = 1;
        if (self->step < step) self->step = step;
        if (self->step > Values().score - self->displayedScore)
            self->step = Values().score - self->displayedScore;
        self->displayedScore += self->step;
        if (self->displayedScore >= Values().score) self->step = 0;
    }
    if (Values().highScore < self->displayedScore)
    {
        Values().highScore = self->displayedScore;
        Values().highScoreTag = Values().currentScoreTag;
        Values().flags |= 4;
        if (!(Values().flags & 4))
            ShowRuntimeGameReward(g_SecondaryActorHud, 3, 0);
    }
    if (!(self->flags & 0x20))
    {
        if (Values().difficulty != 4)
        {
            if (self->displayedScore < g_RuntimeNormalLifeThresholds[Values().lifeThresholdIndex])
                return;
        }
        else if (self->displayedScore < g_RuntimeSpecialLifeThresholds[Values().lifeThresholdIndex])
            return;
        AddRuntimeGameLife();
        ++Values().lifeThresholdIndex;
    }
}
