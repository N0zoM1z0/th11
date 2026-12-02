extern "C" __declspec(nothrow) void __cdecl free(void *);
#include "EndingSequence.hpp"
#include "MainRuntime.hpp"
#include "RenderBatch.hpp"
#include <new>
#include <stdlib.h>
#include <string.h>

extern int g_TitleMenuInitializationState;
void __stdcall DestroyAnimationDocument(AnimationDocumentView *file);

namespace
{
__forceinline void RemoveEndingChain(ChainElement *element)
{
    ChainManagerView *manager = g_ChainManager;
    if (element)
    {
        if (g_MainRuntime.flags & 0x8000)
        {
            EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
            ++g_MainRuntime.criticalDepth[0];
        }
        UnregisterChainElement(manager, element);
        if (g_MainRuntime.flags & 0x8000)
        {
            LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
            --g_MainRuntime.criticalDepth[0];
        }
    }
}

__forceinline void ReleaseEndingFile(unsigned int index)
{
    AnimationDocumentView **slot =
        &reinterpret_cast<AnimationDocumentSlotsView *>(g_RenderBatch)->files[index];
    if (*slot)
    {
        DestroyAnimationDocument(*slot);
        operator delete(*slot);
        *slot = 0;
    }
}
}

inline EndingSequenceView::EndingSequenceView()
{
    memset(this, 0, sizeof(*this));
    flags |= 2;
    g_EndingSequence = this;
}

// Complete native 0x40EEC0..0x40F054.
EndingSequenceView::~EndingSequenceView()
{
    RemoveEndingChain(update);
    RemoveEndingChain(draw);
    delete text;
    text = 0;
    ReleaseEndingFile(28);
    ReleaseEndingFile(29);
    ReleaseEndingFile(30);
    ReleaseEndingFile(31);
    if (data)
    {
        free(data);
        data = 0;
    }
    data = 0;
    g_EndingSequence = 0;
    g_TitleMenuInitializationState = 0;
}

void *__cdecl CreateEnding()
{
    EndingSequenceView *self = new EndingSequenceView;
    if (InitializeEndingSequence(self))
    {
        delete self;
        return 0;
    }
    return self;
}

void __cdecl DeleteEnding()
{
    EndingSequenceView *self = g_EndingSequence;
    if (self)
    {
        self->~EndingSequenceView();
        operator delete(self);
    }
}
