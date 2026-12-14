#include "SecondaryGameplay.hpp"
extern "C" int __stdcall SecondaryEclDebugRealProbe(SecondaryEclDebugView *self, SecondaryGameplayView *game)
{
    return self ? UpdateSecondaryEclDebug(self) : SecondaryGameplayUpdateCallback(game);
}
