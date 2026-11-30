#include "HintRuntime.hpp"
#include "StageResource.hpp"
#include "SecondaryActorInstructionControl.hpp"

namespace
{
struct HintRemainingRecord
{
    unsigned char unknown000[0x70];
    int remaining;
};
}

// 0x423000: leave zero and negative counters unchanged.
void HintRuntimeView::DecrementCurrentStageCounts()
{
    HintNode *node = lists[g_StageVariant + 8].first;
    while (node)
    {
        HintNode *next = node->next;
        HintRemainingRecord *record = static_cast<HintRemainingRecord *>(node->data);
        int remaining = record->remaining;
        if (remaining > 0) record->remaining = remaining - 1;
        node = next;
    }
}

// 0x423050: choose the secondary timeline when selection is nonzero.
int __cdecl ReadHintTimelineFrame()
{
    int frame = g_SecondaryHostSelectionState.value058;
    if (!g_SecondaryHostSelectionState.selection)
        frame = g_SecondaryHostSelectionState.unknown054;
    return frame;
}
