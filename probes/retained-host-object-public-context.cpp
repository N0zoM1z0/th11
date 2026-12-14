#include "SecondaryActorInstructionRecords.hpp"
#include "Chain.hpp"

void __stdcall SetRetainedProjectileScale(float value);

extern "C" unsigned int __stdcall RetainedHostObjectPublicProbe(float value, int operation)
{
    switch (operation)
    {
    case 0: SetRetainedProjectileScale(value); break;
    }
    return 0;
}
