#include "MenuController.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryPlayerMovement.hpp"
#include "AnimationDocument.hpp"

int __fastcall RetainedWordIsPositive(const int *word);
extern "C" int __stdcall RetainedAnimationIdPublicProbe(const int *word)
{
    return RetainedWordIsPositive(word);
}
