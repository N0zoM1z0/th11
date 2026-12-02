#pragma once
#include <stddef.h>

// Partial view of the global game-state object at 0x004A56E0.
struct SecondaryStageProgressView
{
    unsigned char unknown000[0x50];
    int progress;
    unsigned char unknown054[4];
    int dialogueProgressCounter;

    void SetProgress(int next);
};

typedef char SecondaryStageProgressOffset[(offsetof(SecondaryStageProgressView, progress) == 0x50) ? 1 : -1];
typedef char SecondaryStageProgressCounterOffset[(offsetof(SecondaryStageProgressView, dialogueProgressCounter) == 0x58) ? 1 : -1];
