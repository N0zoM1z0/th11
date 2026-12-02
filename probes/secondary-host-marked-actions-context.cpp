#include "SecondaryHostMarkedActions.hpp"

typedef int (__fastcall *SecondaryMarkedHostCallback)(SecondaryActorStateView *);

extern "C" SecondaryMarkedHostCallback __stdcall SecondaryMarkedHostDamageProbe()
{
    return DamageSecondaryMarkedHosts;
}

extern "C" SecondaryMarkedHostCallback __stdcall SecondaryMarkedHostActivationProbe()
{
    return ActivateSecondaryMarkedHosts;
}

extern "C" SecondaryMarkedHostCallback __stdcall SecondaryMarkedHostReleaseProbe()
{
    return ReleaseSecondaryMarkedHosts;
}
