#pragma once
#include "SecondaryActorState.hpp"

// Retained slot helpers; the original class and compilation-unit identities are unknown.
void __stdcall SetSecondaryHostLifeSlot(SecondaryActorManagerView *self, int slot,
    int lifeThreshold, int frameLimit, const char *lifeScript, const char *frameScript);
void __stdcall SetSecondaryHostFrameScript(SecondaryActorManagerView *self, int slot,
    const char *script);
