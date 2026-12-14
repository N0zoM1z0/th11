#include "SecondaryGameplay.hpp"
#include "EndingSequence.hpp"
#include "RenderBatch.hpp"

void __stdcall SetRetainedSelectionCount(int count, SecondaryDebugSelectionView *selection);
int __stdcall ReadRetainedSelectionCurrent(const SecondaryDebugSelectionView *selection);
unsigned int __stdcall ReadRetainedEndingTextFlag1(const EndingTextPlayerView *self);
unsigned int __stdcall ReadRetainedEndingTextFlag2(const EndingTextPlayerView *self);
int __stdcall MoveRetainedSelectionForward(SecondaryDebugSelectionView *selection, int amount);
int __stdcall MoveRetainedSelectionBackward(SecondaryDebugSelectionView *selection, int amount);
void __stdcall ExcludeRetainedSelectionItem(SecondaryDebugSelectionView *selection, int value);
extern "C" void __stdcall RetainedSelectionRenderPublicProbe();
extern "C" int __stdcall RetainedSelectionRenderProbe(SecondaryDebugSelectionView *selection, const EndingTextPlayerView *ending, int value, int operation)
{
    switch (operation)
    {
    case 0: SetRetainedSelectionCount(value, selection); break;
    case 1: return ReadRetainedSelectionCurrent(selection);
    case 2: return ReadRetainedEndingTextFlag1(ending);
    case 3: return ReadRetainedEndingTextFlag2(ending);
    case 4: return MoveRetainedSelectionForward(selection, value);
    case 5: return MoveRetainedSelectionBackward(selection, value);
    case 6: ExcludeRetainedSelectionItem(selection, value); break;
    default: RetainedSelectionRenderPublicProbe(); break;
    }
    return 0;
}
