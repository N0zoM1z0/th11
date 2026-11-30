#pragma once

#include "Hint.hpp"

// The list prefix used by the unreferenced member at 0x423000.
struct HintRuntimeView
{
    unsigned char unknown000[0x18];
    HintList lists[16];

    void DecrementCurrentStageCounts();
};
typedef char HintRuntimeListsOffset[(offsetof(HintRuntimeView, lists) == 0x18) ? 1 : -1];

int __cdecl ReadHintTimelineFrame();
