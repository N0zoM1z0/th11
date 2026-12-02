#pragma once

#include "SecondaryActorState.hpp"

int __fastcall DamageSecondaryMarkedHosts(SecondaryActorStateView *self);
int __fastcall ActivateSecondaryMarkedHosts(SecondaryActorStateView *self);
int __fastcall ReleaseSecondaryMarkedHosts(SecondaryActorStateView *self);
