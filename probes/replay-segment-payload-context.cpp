struct ReplaySegmentPayloadView;
int __stdcall ReplaySegmentEventBytes(const ReplaySegmentPayloadView *);
int __stdcall ReplaySegmentEventCount(const ReplaySegmentPayloadView *);
int __stdcall AppendReplaySegmentEvent(ReplaySegmentPayloadView *, unsigned short, unsigned short, unsigned short);

extern "C" int __stdcall ReplaySegmentPayloadProbe(ReplaySegmentPayloadView *self,
    unsigned short current, unsigned short pressed, unsigned short released)
{
    int result = AppendReplaySegmentEvent(self, current, pressed, released);
    return result + ReplaySegmentEventBytes(self) + ReplaySegmentEventCount(self);
}

int __stdcall AppendReplaySegmentSample(ReplaySegmentPayloadView *, unsigned char);
extern "C" __declspec(dllexport) int __stdcall ReplaySegmentSampleProbe(
    ReplaySegmentPayloadView *self, unsigned char sample)
{
    return AppendReplaySegmentSample(self, sample);
}
