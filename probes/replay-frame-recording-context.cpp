#include "ReplayFrameRecording.hpp"

int __fastcall ReplayRecordUpdate(void *context);

typedef int (__fastcall *ReplayRecordingCallback)(void *);
extern "C" ReplayRecordingCallback __stdcall ReplayRecordingProbe()
{
    return ReplayRecordUpdate;
}
