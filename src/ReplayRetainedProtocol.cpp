#include "SecondaryReplayState.hpp"
#include "GameInf.hpp"
#include "InputBackend.hpp"
#include <time.h>

extern unsigned int g_StageVariant;

// The retained worker does not apply the extra scene flag gate of the
// registered ReplayAuxiliaryUpdate callback.
int __stdcall GetReplayPacingInterval(ReplayStateView *self)
{
    if (g_Game && self->mode == 1 && (g_InputState.current & 0x200))
    {
        int interval = 6;
        if (self->frame % interval)
            return interval;
    }
    return 1;
}

#pragma pack(push, 4)
struct ReplayRetainedSaveHeader
{
    unsigned char unknown000[0xc];
    __time64_t timestamp;
    unsigned char unknown014[0x68 - 0x14];
    unsigned int stage;
};
#pragma pack(pop)

typedef char RetainedReplayTimestampOffset[(offsetof(ReplayRetainedSaveHeader, timestamp) == 0xc) ? 1 : -1];
typedef char RetainedReplayStageOffset[(offsetof(ReplayRetainedSaveHeader, stage) == 0x68) ? 1 : -1];

int __stdcall StampReplaySaveHeader(int completion)
{
    ReplayStateView *state = g_SecondaryReplayCurrent;
    _time64(&static_cast<ReplayRetainedSaveHeader *>(state->header)->timestamp);
    unsigned int stage = completion ? completion + 7 : g_StageVariant;
    static_cast<ReplayRetainedSaveHeader *>(state->header)->stage = stage;
    return 0;
}

void __cdecl EnableReplayAuxiliaryChains()
{
    ReplayStateView *state = g_SecondaryReplayCurrent;
    if (state->secondaryUpdate)
        state->secondaryUpdate->flags &= ~2u;
    if (state->draw)
        state->draw->flags &= ~2u;
}
