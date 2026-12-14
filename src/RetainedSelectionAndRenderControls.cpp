#include "SecondaryGameplay.hpp"
#include "EndingSequence.hpp"
#include "RenderBatch.hpp"

// Independent retained operations over the existing physical layouts.

void __stdcall SetRetainedSelectionCount(int count, SecondaryDebugSelectionView *selection)
{
    selection->count = count;
}

int __stdcall ReadRetainedSelectionCurrent(const SecondaryDebugSelectionView *selection)
{
    return selection->current;
}

unsigned int __stdcall ReadRetainedEndingTextFlag1(const EndingTextPlayerView *self)
{
    return (self->flags >> 1) & 1u;
}

unsigned int __stdcall ReadRetainedEndingTextFlag2(const EndingTextPlayerView *self)
{
    return (self->flags >> 2) & 1u;
}

int __stdcall MoveRetainedSelectionForward(SecondaryDebugSelectionView *selection, int amount)
{
    return MoveSecondaryDebugSelection(selection, amount);
}

int __stdcall MoveRetainedSelectionBackward(SecondaryDebugSelectionView *selection, int amount)
{
    return MoveSecondaryDebugSelection(selection, -amount);
}

void __stdcall ExcludeRetainedSelectionItem(SecondaryDebugSelectionView *selection, int value)
{
    int *excluded = reinterpret_cast<int *>(selection->unknown00c + (0x90 - 0xc));
    excluded[selection->excludedCount] = value;
    ++selection->excludedCount;
}

void __cdecl ResetRetainedRenderBatch()
{
    RenderBatchView *renderer = g_RenderBatch;
    RenderVertex *first = renderer->vertices;
    renderer->quadCount = 0;
    renderer->nextVertex = first;
    renderer->batchStart = first;
}
