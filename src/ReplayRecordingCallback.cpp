#include "ReplayFrameRecording.hpp"

// The recording chain callback forwards to the private frame recorder.
int __fastcall ReplayRecordUpdate(void *context)
{
    return RecordReplayInputFrame(static_cast<ReplayFrameRecordingView *>(context));
}
