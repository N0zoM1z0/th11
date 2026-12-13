#include "EndingSequence.hpp"
#include "AsciiLifecycle.hpp"
#include "SecondaryActorRuntime.hpp"

// 0x40EBE0: the independent copy of the ending animation-load callback.
unsigned int __cdecl LoadEndingAnimationFileCopy()
{
    EndingTextPlayerView *self = g_EndingSequence->text;
    AnimationDocumentView *file = AcquireAnimationDocument(
        self->loadingSlot + 28, self->loadingFilename);
    self->files[self->loadingSlot] = file;
    self->flags &= ~4u;
    unsigned int &transition = g_AsciiManager->unknown184b4;
    SignalSecondaryAnimation(&transition);
    transition = 0;
    return 0;
}
