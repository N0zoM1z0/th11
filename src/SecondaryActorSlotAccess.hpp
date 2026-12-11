#pragma once
#include "SecondaryActorState.hpp"

// Retained slot helpers; the original class and compilation-unit identities are unknown.
void __stdcall SetSecondaryHostLifeSlot(SecondaryActorManagerView *self, int slot,
    int lifeThreshold, int frameLimit, const char *lifeScript, const char *frameScript);
// Layout-compatible receiver view; original nominal ownership is unknown.
struct RetainedSlotManagerView : SecondaryActorManagerView
{
    void SetFrameScript(int slot, const char *script);
};
typedef char RetainedSlotManagerViewSize[
    sizeof(RetainedSlotManagerView) == sizeof(SecondaryActorManagerView) ? 1 : -1];
