#include "EndingSequence.hpp"
#include "SecondaryActorRuntime.hpp"
unsigned int __cdecl LoadEndingAnimationFileCopy();
extern "C" unsigned int __stdcall EndingAnimationCopyProbe(int slot, const char *filename, unsigned int *id)
{
    unsigned int result = LoadEndingAnimationFileCopy();
    AcquireAnimationDocument(slot, filename);
    SignalSecondaryAnimation(id);
    return result;
}
