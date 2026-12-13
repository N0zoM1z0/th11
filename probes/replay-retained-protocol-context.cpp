#include "SecondaryReplayState.hpp"

int __stdcall GetReplayPacingInterval(ReplayStateView *);
int __stdcall StampReplaySaveHeader(int);
void __cdecl EnableReplayAuxiliaryChains();

extern "C" int __stdcall ReplayRetainedProtocolProbe(ReplayStateView *state, int completion, int operation)
{
    switch (operation)
    {
    case 0: return GetReplayPacingInterval(state);
    case 1: return StampReplaySaveHeader(completion);
    default: EnableReplayAuxiliaryChains(); return 0;
    }
}
