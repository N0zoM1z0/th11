#include "ReplayFrameRecording.hpp"

int __fastcall ReplayRecordUpdate(void *context)
{
    return RecordReplayInputFrame(static_cast<ReplayFrameRecordingView *>(context));
}

typedef int (__fastcall *ReplayRecordingCallback)(void *);
extern "C" ReplayRecordingCallback __stdcall ReplayRecordingProbe()
{
    return ReplayRecordUpdate;
}
