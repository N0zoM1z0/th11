#include "RuntimeFrameTimingLifecycle.hpp"
#include "RuntimeFrameRate.hpp"
#include "ChainRegistration.hpp"
#include <new>
#include <string.h>

struct PauseRecordTimingView;
extern PauseRecordTimingView *g_PauseRecordTiming;

namespace
{
// The native factory allocates and zeroes this complete 0x8C-byte object.
struct RuntimeFrameTimingState : RuntimeFrameTimingOwned
{
    unsigned char unknown010[0x7c];
    RuntimeFrameTimingState()
    {
        memset(this, 0, sizeof(*this));
        *reinterpret_cast<unsigned int *>(this) |= 2;
        g_PauseRecordTiming = reinterpret_cast<PauseRecordTimingView *>(this);
    }
};
typedef char RuntimeFrameTimingStateSize[(sizeof(RuntimeFrameTimingState) == 0x8c) ? 1 : -1];

struct TimingChainElement : ChainElement
{
    TimingChainElement()
    {
        flags &= ~1u;
        callback = 0;
        unknown0c = 0;
        auxiliaryCallback = 0;
        priority = 0;
        link.element = this;
        link.next = 0;
        link.previous = 0;
    }
};
}

int __fastcall RuntimeFrameTimingDrawCallback(void *context)
{
    return DrawRuntimeFrameRate(reinterpret_cast<const RuntimeFrameRateView *>(context));
}

int __stdcall RegisterRuntimeFrameTiming(RuntimeFrameTimingOwned *self)
{
    TimingChainElement *element = new TimingChainElement;
    element->flags |= 3;
    element->SetCallback(RuntimeFrameTimingDrawCallback);
    element->context = self;
    AddToDrawChain(element, 59);
    self->chain = element;
    return 0;
}

RuntimeFrameTimingOwned *__cdecl CreateRuntimeFrameTiming()
{
    RuntimeFrameTimingState *self = new RuntimeFrameTimingState;
    if (RegisterRuntimeFrameTiming(self))
    {
        delete self;
        return 0;
    }
    return self;
}
