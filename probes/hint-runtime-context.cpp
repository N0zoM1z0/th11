#include "HintRuntime.hpp"

extern "C" int __stdcall HintRuntimeProbe(HintRuntimeView *self)
{
    self->DecrementCurrentStageCounts();
    return ReadHintTimelineFrame();
}
