#include "SecondaryPlayerDeath.hpp"

// The native death transition is the penalty's only known caller.
extern "C" void __stdcall SecondaryDeathEffectProbe(SecondaryDamageReferencesView *player)
{
    BeginSecondaryPlayerDeath(player);
}
